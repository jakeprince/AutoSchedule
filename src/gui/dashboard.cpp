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

    
    wxPanel* panel = new wxPanel(this);
    
    m_fetchButton = new wxButton(panel, wxID_ANY, "Fetch Classes");
    
    // Multi-line, read only text box, only temporary
    m_output = new wxTextCtrl(panel, wxID_ANY, "", wxDefaultPosition, wxSize(500, 300), wxTE_MULTILINE | wxTE_READONLY);
    
    // Sizer handles resizing
    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    sizer->Add(m_fetchButton, 0, wxALL, 10);
    sizer->Add(m_output, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);
    panel->SetSizer(sizer);
    
    // Frame will fir the panels contents
    sizer->SetSizeHints(this);
    
    
    Bind(wxEVT_MENU, &Dashboard::OnSettings, this, ID_Settings);
    Bind(wxEVT_MENU, &Dashboard::OnAbout, this, wxID_ABOUT);
    Bind(wxEVT_MENU, &Dashboard::OnExit, this, wxID_EXIT);
    
    //When button clicked, call OnFetchClicked
    m_fetchButton->Bind(wxEVT_BUTTON, &Dashboard::OnFetchClicked, this);
}

void Dashboard::OnFetchClicked(wxCommandEvent& event)
{
    // Prevent a second fetch while one is running
    m_fetchButton->Disable();
    m_output->SetValue("Fetching...");
    SetStatusText("Fetching classes from Banner...");
    
    m_banner.FetchClasses("202640",
            [this](bool ok, const wxString& text)
            {
                m_fetchButton->Enable();
        
                if(ok)
                {
                    // Will be parsing the JSON here
                    m_output->SetValue(text);
                    SetStatusText("Fetch Complete");
                }
                else
                {
                    m_output->SetValue("Fetch failed:\n" + text);
                    SetStatusText("Fetch failed.");
                }
    });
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
