#include "app.h"
#include "../logic/scheduling.h"
#include <wx/config.h>
#include "../Notifications/ntfy.h"

wxIMPLEMENT_APP(AutoSchedule);


bool AutoSchedule::OnInit()
{
    LoadConfig();
    
    api = std::make_unique<SchoolApi>();
    wanted = flatten(priorities, linked);
    poller = std::make_unique<Poller>(600000, *api, preferences, wanted, availableSections, term);

    Bind(EVT_PREFERENCES_UPDATED, &AutoSchedule::OnPreferences, this);
    Bind(EVT_PRIORITIES_UPDATED, &AutoSchedule::OnPriorities, this);
    Bind(EVT_SECTIONS_UPDATED, &AutoSchedule::OnSections, this);
    // Need to make a master ID sheet and change this
    Bind(wxEVT_UPDATE_UI, &AutoSchedule::SwitchTracker, this, 5);

    Bind(wxEVT_MENU, &AutoSchedule::RefreshTracker, this, 4);
    Bind(wxEVT_MENU, &AutoSchedule::TrackerAction, this, 5);

    frame = new Dashboard(settings, preferences, schedules, priorities, *poller, linked);
    frame->Show(true);
    poller->Start();
    
    return true;
}

int AutoSchedule::OnExit() {
    SaveConfig();
    return wxApp::OnExit();
}

// Loading config variables on init
void AutoSchedule::LoadConfig()
{
    wxConfigBase* config = wxConfigBase::Get();
    
    // 50 is placeholder for when user has not entered a max schedules
    settings.maxSchedules = config->ReadLong("maxSchedules", 50);
    // 20 is placeholder for when user has not entered a max arrangements
    settings.maxArrangements = config->ReadLong("maxArrangements", 20);
    settings.ntfyEnabled = config->ReadBool("ntfyEnabled", false);
    settings.ntfyTopic = config->Read("ntfyTopic");
    
    // No topic in config
    if(settings.ntfyTopic.empty())
    {
        settings.ntfyTopic = Ntfy::GenerateTopic();
    }
}

// Saving config variables on exit
void AutoSchedule::SaveConfig()
{
    wxConfigBase* config = wxConfigBase::Get();
    
    config->Write("maxSchedules", settings.maxSchedules);
    config->Write("maxArrangements", settings.maxArrangements);
    config->Write("ntfyEnabled", settings.ntfyEnabled);
    config->Write("ntfyTopic", settings.ntfyTopic);
    config->Flush();
}

void AutoSchedule::OnPreferences(wxCommandEvent&) {
    poller->PollNow();
}

void AutoSchedule::OnPriorities(wxCommandEvent&) {
    wanted = flatten(priorities, linked);
    poller->PollNow();
}

void AutoSchedule::OnSections(wxCommandEvent&) {
    std::vector<std::vector<Course>> curr = std::move(schedules[0]);
    schedules = generateSchedules(availableSections, priorities, preferences, 999, 999, linked);
    schedules.insert(schedules.begin(), std::move(curr));
    frame->UpdateCalendar(schedules.size() > 1 ? 1 : 0);
}

std::vector<Class> AutoSchedule::flatten(const std::vector<std::pair<int, std::vector<Class>>>& pre, const std::unordered_map<Class, Class>& linked) {
    std::vector<Class> ret;
    for (const std::pair<int, std::vector<Class>>& group : pre)
    {
        for (const Class& cls : group.second) {
            if (linked.find(cls) != linked.end()) {
                ret.push_back(linked.at(cls));
            }
        }
        ret.insert(ret.end(), group.second.begin(), group.second.end());
    }
    return ret;
}

void AutoSchedule::SwitchTracker(wxUpdateUIEvent& evt) {
    if (poller->TurnedOn()) {
        evt.SetText("Pause");
    } else {
        evt.SetText("Resume");
    }
}

void AutoSchedule::TrackerTime(wxUpdateUIEvent& evt)
{


}

void AutoSchedule::RefreshTracker(wxCommandEvent&) {
    poller->PollNow();
}


void AutoSchedule::TrackerAction(wxCommandEvent&) {
    if (poller->TurnedOn()) {
        poller->Stop();
    } else {
        poller->Start();
    }
}
