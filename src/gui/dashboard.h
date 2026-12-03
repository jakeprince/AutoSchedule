#pragma once

#include <wx/wx.h>
#include <wx/frame.h>
#include "../services/school_api.h"
#include "preferences.h"
#include "structures.h"
#include <utility>
#include "calendar.h"
#include "../services/poller.h"


class Tray;

class Dashboard : public wxFrame
{
public:
    Dashboard(Settings& settings, Prefs& prefs, std::vector<std::vector<std::vector<Course>>>& schedules, std::vector<std::pair<int, std::vector<Class>>>& priorities, Poller& poller, std::unordered_map<Class, Class>& linked);
    void UpdateCalendar(int deflt);

private:
    void OnSettings(wxCommandEvent& event);
    void OnMenuExit(wxCommandEvent& event);
    void OnAbout(wxCommandEvent& event);
    void OnClose(wxCloseEvent& event);

    Settings& settings;
    
    Tray* tray = nullptr;
    Calendar* calPanel;
    wxMenu* menuTracker;

    Poller& poller;
    std::unordered_map<Class, Class>& linked;
};


enum
{
    ID_NotificationSettings = 1,
    ID_TrackerSettings = 2,
    ID_AppSettings = 3,
    ID_TrackerPoll = 4,
    ID_TrackerPause = 5,
    ID_TrackerTime = 6
};
