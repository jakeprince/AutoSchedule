#include <wx/config.h>
#include <wx/stdpaths.h>
#include <wx/filename.h>
#include <fstream>
#include "app.h"
#include "../logic/scheduling.h"
#include "../Notifications/ntfy.h"
#include "../services/parsing.h"

wxIMPLEMENT_APP(AutoSchedule);


bool AutoSchedule::OnInit()
{
    LoadConfig();
    LoadData();
    
    api = std::make_unique<SchoolApi>();
    wanted = flatten(priorities, linked);
    poller = std::make_unique<Poller>(600000, *api, preferences, wanted, availableSections, term);

    Bind(EVT_PREFERENCES_UPDATED, &AutoSchedule::OnPreferences, this);
    Bind(EVT_GROUP_NUM_UPDATED, &AutoSchedule::OnSections, this);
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

int AutoSchedule::OnExit()
{
    SaveConfig();
    SaveData();
    return wxApp::OnExit();
}

// Loading config variables on init
void AutoSchedule::LoadConfig()
{
    wxConfigBase* config = wxConfigBase::Get();
    
    // 100 is placeholder for when user has not entered a max schedules
    settings.maxSchedules = config->ReadLong("maxSchedules", 100);
    // 100 is placeholder for when user has not entered a max arrangements
    settings.maxArrangements = config->ReadLong("maxArrangements", 100);
    settings.ntfyEnabled = config->ReadBool("ntfyEnabled", false);
    settings.ntfyTopic = config->Read("ntfyTopic");
    
    // No topic in config
    if(settings.ntfyTopic.empty())
    {
        settings.ntfyTopic = Ntfy::GenerateTopic();
        config->Write("ntfyTopic", settings.ntfyTopic);
        config->Flush();
    }
}

// Saving config variables on exit
void AutoSchedule::SaveConfig()
{
    wxConfigBase* config = wxConfigBase::Get();
    
    config->Write("maxSchedules", settings.maxSchedules);
    config->Write("maxArrangements", settings.maxArrangements);
    config->Write("ntfyEnabled", settings.ntfyEnabled);
    config->Flush();
}

wxString AutoSchedule::DataFilePath() const
{
    wxString dir = wxStandardPaths::Get().GetUserDataDir();
    if (!wxFileName::DirExists(dir))
    {
        wxFileName::Mkdir(dir, wxS_DIR_DEFAULT, wxPATH_MKDIR_FULL);
    }
    return wxFileName(dir, "data.json").GetFullPath();
}

// Saving certain data
void AutoSchedule::SaveData()
{
    json root;
    
    if (!schedules.empty() && !schedules[0].empty())
    {
        root["schedule"] = ScheduleToJson(schedules[0][0]);
    }
    else
    {
        root["schedule"] = json::array();
    }
    
    wxString path = DataFilePath();
    std::ofstream out(std::string(path.utf8_str().data()));
    if (!out)
    {
        wxLogDebug("SaveData: could not open %s for writing", path);
        return;
    }
    out << root.dump(2);
}

// Loading certain data
void AutoSchedule::LoadData()
{
    std::ifstream in(std::string(DataFilePath().utf8_str().data()));
    
    if (!in)
    {
        return;
    }
    
    try
    {
        json root = json::parse(in);
        auto it = root.find("schedule");
        if (it != root.end())
        {
            std::vector<Course> loaded = ScheduleFromJson(*it);
            if (!loaded.empty())
            {
                std::vector<std::vector<Course>> group;
                group.push_back(std::move(loaded));
                schedules.clear();
                schedules.push_back(std::move(group));
            }
        }
    }
    catch (const std::exception& e)
    {
        wxLogDebug("LoadData: %s", e.what());
    }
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
    schedules = generateSchedules(availableSections, priorities, preferences, settings.maxSchedules, settings.maxArrangements, linked);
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
