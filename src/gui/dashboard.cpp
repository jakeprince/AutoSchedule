#include "dashboard.h"


Dashboard::Dashboard() : wxFrame(NULL, wxID_ANY, "AutoSchedule")
{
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

    CreateStatusBar();
    SetStatusText("This is a proof of concept for our Capstone project.");

    Bind(wxEVT_MENU, &Dashboard::OnSettings, this, ID_Settings);
    Bind(wxEVT_MENU, &Dashboard::OnAbout, this, wxID_ABOUT);
    Bind(wxEVT_MENU, &Dashboard::OnExit, this, wxID_EXIT);
}

void Dashboard::OnExit(wxCommandEvent& event)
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