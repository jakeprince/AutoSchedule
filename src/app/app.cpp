#include "app.h"
#include "../logic/scheduling.h"
#include <wx/config.h>
#include <random>
#include <string_view>
#include <string>

wxIMPLEMENT_APP(AutoSchedule);

namespace
{
    // Generating topic name, 8 char long, random from alphabet
    wxString GenerateTopic()
    {
        size_t length = 8;
        const std::string_view alphabet = "abcdefghijklmnopqrstuvwxyz0123456789";
    
        std::random_device rando;
        std::uniform_int_distribution<size_t> pick(0, alphabet.size() - 1);
    
        wxString topic;
        for(size_t i = 0; i < length; ++i)
        {
            topic += alphabet[pick(rando)];
        }
        return topic;
    }
}

bool AutoSchedule::OnInit() {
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

    frame = new Dashboard(preferences, schedules, priorities, *poller, linked);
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
    
    ntfyEnabled = config->ReadBool("ntfyEnabled", false);
    ntfyTopic = config->Read("ntfyTopic");
    
    // No topic in config
    if(ntfyTopic.empty())
    {
        ntfyTopic = GenerateTopic();
    }
    /*
    As is the generated topic only saves on exit
    So if there was an unexpected crash then next time app is opened a new topic would be generated
    */
}

// Saving config variables on exit
void AutoSchedule::SaveConfig()
{
    wxConfigBase* config = wxConfigBase::Get();
    
    config->Write("ntfyEnabled", ntfyEnabled);
    config->Write("ntfyTopic", ntfyTopic);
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
