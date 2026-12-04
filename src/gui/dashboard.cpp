#include "dashboard.h"
#include "courses.h"
#include "app/tray.h"
#include <wx/notebook.h>
#include <wx/hyperlink.h>
#include <wx/config.h>
#include "notificationMenu.h"
#include "../app/app.h"

// Toggle Button for Enabled/Disabled Button
#include <wx/tglbtn.h>

Dashboard::Dashboard(Settings& s, Prefs& prefs, std::vector<std::vector<std::vector<Course>>>& schedules, std::vector<std::pair<int, std::vector<Class>>>& priorities, Poller& poller, std::unordered_map<Class, Class>& linked) : settings(s), wxFrame(NULL, wxID_ANY, "AutoSchedule"), poller(poller), linked(linked)
{
    
    // File
    wxMenu* menuFile = new wxMenu;
    menuFile->Append(wxID_ABOUT, "About");
    menuFile->AppendSeparator();
    menuFile->Append(wxID_EXIT, "Exit");

    // Settings
    wxMenu* menuSettings = new wxMenu;
    menuSettings->Append(ID_NotificationSettings, "Notifications");
    menuSettings->Append(ID_TrackerSettings, "Tracker");
    menuSettings->Append(ID_AppSettings, "App");

    // Tracker
    menuTracker = new wxMenu;
    menuTracker->Append(ID_TrackerPoll, "Poll now");
    menuTracker->Append(ID_TrackerPause, "Pause");
    menuTracker->AppendSeparator();
    menuTracker->Append(ID_TrackerTime, " mins since last poll");

    // Menu Bar
    wxMenuBar* menuBar = new wxMenuBar;
    menuBar->Append(menuFile, "File");
    menuBar->Append(menuSettings, "Settings");
    menuBar->Append(menuTracker, "Tracker");

    SetMenuBar(menuBar);


    // Panel Section
    wxPanel* parentPanel = new wxPanel(this);

    calPanel = new Calendar(parentPanel, schedules, settings);

    wxNotebook* inputPanel = new wxNotebook(parentPanel, wxID_ANY);
    Courses* courses = new Courses(inputPanel, priorities, poller, linked);
    inputPanel->AddPage(courses, "Course Priorities");
    Preferences* preferences = new Preferences(inputPanel, prefs);
    inputPanel->AddPage(preferences, "Schedule Preferences");

    
    wxBoxSizer* parentSizer = new wxBoxSizer(wxHORIZONTAL);
    parentSizer->Add(calPanel, 1, wxEXPAND);
    parentSizer->Add(inputPanel, 1, wxEXPAND);
    parentPanel->SetSizer(parentSizer);
    SetMinClientSize(FromDIP(wxSize(875, 425)));
    SetClientSize(FromDIP(wxSize(875, 425)));

    tray = new Tray(this);
    
    // Binds
    Bind(wxEVT_MENU, &Dashboard::OnSettings, this, ID_AppSettings);
    Bind(wxEVT_MENU, &Dashboard::OnSettings, this, ID_NotificationSettings);
    
    Bind(wxEVT_MENU, &Dashboard::OnAbout, this, wxID_ABOUT);
    Bind(wxEVT_MENU, &Dashboard::OnMenuExit, this, wxID_EXIT);
    Bind(wxEVT_CLOSE_WINDOW, &Dashboard::OnClose, this);
}

void Dashboard::OnMenuExit(wxCommandEvent& event)
{
    Close(true);
}

void Dashboard::OnAbout(wxCommandEvent& event)
{
    wxMessageBox("This is a capstone project by Jake Prince and Jonathon Lechman as part of Appalachian State University coursework.",
        "About our project", wxOK | wxICON_INFORMATION);
}

void Dashboard::OnSettings(wxCommandEvent& event)
{
    // User Pressed Notifications
    if (event.GetId() == ID_NotificationSettings)
    {
        NotificationMenu dlg(this, settings.ntfyTopic, settings.ntfyEnabled);
        
        // When user clicks OK to close dialog box,
        if (dlg.ShowModal() == wxID_OK)
        {
            settings.ntfyEnabled = dlg.IsNtfyEnabled();
        }
    }
    
    
    // User Pressed Tracker
    
    
    // User Pressed App
    
}

void Dashboard::OnClose(wxCloseEvent& event)
{
    if (event.CanVeto())
    {
        Hide();
        event.Veto();
        return;
    }

    if (tray)
    {
        tray->RemoveIcon();
        tray->Destroy();
        tray = nullptr;
    }
    event.Skip();
}

void Dashboard::UpdateCalendar(int deflt)
{
    calPanel->loadSchedules(deflt);
}
