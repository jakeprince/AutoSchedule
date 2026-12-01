#include "dashboard.h"
#include "courses.h"
#include "app/tray.h"
#include <wx/notebook.h>
#include <wx/hyperlink.h>
#include <wx/config.h>

// Toggle Button for Enabled/Disabled Button
#include <wx/tglbtn.h>

Dashboard::Dashboard(Prefs& settings, std::vector<std::vector<std::vector<Course>>>& schedules, std::vector<std::pair<int, std::vector<Class>>>& priorities) : wxFrame(NULL, wxID_ANY, "AutoSchedule")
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

    calPanel = new Calendar(parentPanel, schedules);

    wxNotebook* inputPanel = new wxNotebook(parentPanel, wxID_ANY);
    Courses* courses = new Courses(inputPanel, priorities);
    inputPanel->AddPage(courses, "Course Priorities");
    Preferences* preferences = new Preferences(inputPanel, settings);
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
    // users specific ntfy topic name
    wxConfigBase* config = wxConfig::Get();
    wxString topic = config->Read( "ntfyTopic", "");
    
    // Ntfy Enabled from config
    // Default false so if they don't set it up, we aren't sending unnecessary notifications
    bool ntfyEnabled = wxConfigBase::Get()->ReadBool("NtfyEnabled", false);
    
    // User Pressed Notifications
    if (event.GetId() == ID_NotificationSettings)
    {
        // Dialog Box in order to link directl
        wxDialog dlgBox(this, wxID_ANY, "Notifications");
        wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
        
        dlgBox.SetSizer(sizer);
        
        sizer->Add(new wxStaticText(&dlgBox, wxID_ANY, "Get Mobile Notifications via the ntfy app"), 0, wxALL, 10);
        sizer->Add(new wxHyperlinkCtrl(&dlgBox, wxID_ANY, "Apple App Store", "https://apps.apple.com/us/app/ntfy/id1625396347"), 0, wxLEFT | wxRIGHT | wxBOTTOM, 10);
        sizer->Add(new wxHyperlinkCtrl(&dlgBox, wxID_ANY, "Google Play Store", "https://play.google.com/store/apps/details?id=io.heckel.ntfy&pcampaignid=web_share"), 0, wxLEFT | wxRIGHT | wxBOTTOM, 10);
        sizer->Add(new wxStaticText(&dlgBox, wxID_ANY, wxString::Format("Once Downloaded:\n" "Open the App \n" "Tap + in Top Right Corner \n" "Add Your Topic Name \n" "Tap Subscribe \n \n" "Your Topic Name: %s \n \n", topic)), 0, wxALL, 10);
        sizer->Add(new wxStaticText(&dlgBox, wxID_ANY, "Ntfy Notifications:\n" "(click to enable/disable)"), 0, wxALIGN_CENTER_HORIZONTAL, 10);
        wxToggleButton* toggle = new wxToggleButton(&dlgBox, wxID_ANY, ntfyEnabled ? "Enabled" : "Disabled");
                
        toggle->SetValue(ntfyEnabled);
        toggle->SetMinSize(wxSize(100, -1));
        
        toggle->Bind(wxEVT_TOGGLEBUTTON, [toggle](wxCommandEvent& e)
        {
            toggle->SetLabel(e.IsChecked() ? "Enabled" : "Disabled");
        });
        
        sizer->Add(toggle, 0, wxALIGN_CENTER_HORIZONTAL | wxRIGHT, 8);
        sizer->Add(dlgBox.CreateButtonSizer(wxOK), 0, wxALIGN_CENTER | wxALL, 10);

        dlgBox.SetMinSize(wxSize(800, 200));
        dlgBox.SetSizerAndFit(sizer);
        
        // When user clicks OK to close dialog box, save NtfyEnabled into Config
        if (dlgBox.ShowModal() == wxID_OK)
        {
            wxConfigBase::Get()->Write("NtfyEnabled", toggle->GetValue());
            // flush so written immediately
            wxConfigBase::Get()->Flush();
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
