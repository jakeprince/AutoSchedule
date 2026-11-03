#include "dashboard.h"
#include "calendar.h"
#include "courses.h"
#include "preferences.h"
#include "app/tray.h"
#include <wx/notebook.h>

Dashboard::Dashboard() : wxFrame(NULL, wxID_ANY, "AutoSchedule")
{
    // For testing
    Course cs1440 = { "Computer Science I", "1440", "CS", {
        {0, 9 * 60, 9 * 60 + 50, "Anne Belk", "301D"},
        {2, 9 * 60, 9 * 60 + 75, "Anne Belk", "311"},
        {4, 9 * 60, 9 * 60 + 50, "Anne Belk", "301D"}
    } };
    Course mat2240 = { "Linear Algebra", "2240", "MAT", {
        {1, 11 * 60, 11 * 60 + 75, "Walker", "221"},
        {3, 11 * 60, 11 * 60 + 75, "Walker", "221"}
    } };
    Course eng3695 = { "Technical Writing", "3695", "ENG", {
        {0, 10 * 60 + 30, 10 * 60 + 80, "Sanford", "316"},
        {2, 10 * 60 + 30, 10 * 60 + 80, "Sanford", "316"},
        {3, 13 * 60, 13 * 60 + 50, "I.G. Greer", "102"}
    } };
    std::vector<std::vector<Course>> schedules = {
        {cs1440, mat2240, eng3695},
        {cs1440, mat2240, eng3695}
    };
    // For testing


    wxMenu* menuFile = new wxMenu;
    menuFile->Append(wxID_ABOUT, "About");
    menuFile->AppendSeparator();
    menuFile->Append(wxID_EXIT, "Exit");

    wxMenu* menuSettings = new wxMenu;
    menuSettings->Append(ID_Settings, "Notification Settings");

    wxMenuBar* menuBar = new wxMenuBar;
    menuBar->Append(menuFile, "File");
    menuBar->Append(menuSettings, "Settings");

    SetMenuBar(menuBar);


    wxPanel* parentPanel = new wxPanel(this);

    Calendar* calPanel = new Calendar(parentPanel);
    // For testing
    calPanel->loadSchedules(schedules, 0);
    // For testing

    wxNotebook* inputPanel = new wxNotebook(parentPanel, wxID_ANY);
    Courses* courses = new Courses(inputPanel, schedules);
    inputPanel->AddPage(courses, "Course Priorities");
    Preferences* preferences = new Preferences(inputPanel);
    inputPanel->AddPage(preferences, "Schedule Preferences");

    
    wxBoxSizer* parentSizer = new wxBoxSizer(wxHORIZONTAL);
    parentSizer->Add(calPanel, 1, wxEXPAND);
    parentSizer->Add(inputPanel, 1, wxEXPAND);
    parentPanel->SetSizer(parentSizer);
    SetMinClientSize(FromDIP(wxSize(875, 425)));
    SetClientSize(FromDIP(wxSize(875, 425)));

    tray = new Tray(this);
    
    Bind(wxEVT_MENU, &Dashboard::OnSettings, this, ID_Settings);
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
    wxLogMessage("Settings menu here");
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