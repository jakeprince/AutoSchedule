#include "dashboard.h"
#include <wx/notebook.h>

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

    wxPanel* parentPanel = new wxPanel(this);
    
    wxPanel* fetchPanel = new wxPanel(parentPanel);
    
    courseInput = new wxTextCtrl(fetchPanel, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);
    
    courseInput->SetHint("Input Course Number");
    
    fetchButton = new wxButton(fetchPanel, wxID_ANY, "Fetch Classes");
    
    // Multi-line, read only text box, only temporary
    fetchOutput = new wxTextCtrl(fetchPanel, wxID_ANY, "", wxDefaultPosition, wxSize(500, 300), wxTE_MULTILINE | wxTE_READONLY);
    
    // Sizer handles resizing
    wxBoxSizer* fetchSizer = new wxBoxSizer(wxVERTICAL);
    fetchSizer->Add(courseInput, 0, wxALL | wxEXPAND, 10);
    fetchSizer->Add(fetchButton, 0, wxALL, 10);
    fetchSizer->Add(fetchOutput, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);
    fetchPanel->SetSizer(fetchSizer);
    
    // Frame will fir the panels contents
    fetchSizer->SetSizeHints(fetchPanel);

    wxNotebook* inputPanel = new wxNotebook(parentPanel, wxID_ANY);
    wxPanel* courses = new wxPanel(inputPanel);
    inputPanel->AddPage(courses, "Course Priorities");
    wxPanel* preferences = new wxPanel(inputPanel);
    inputPanel->AddPage(preferences, "Schedule Preferences");

    
    wxBoxSizer* parentSizer = new wxBoxSizer(wxHORIZONTAL);
    parentSizer->Add(fetchPanel, 1);
    parentSizer->Add(inputPanel, 1);
    parentPanel->SetSizer(parentSizer);
    parentSizer->SetSizeHints(this);

    
    Bind(wxEVT_MENU, &Dashboard::OnSettings, this, ID_Settings);
    Bind(wxEVT_MENU, &Dashboard::OnAbout, this, wxID_ABOUT);
    Bind(wxEVT_MENU, &Dashboard::OnExit, this, wxID_EXIT);
    

    // When button clicked, call OnFetchClicked
    fetchButton->Bind(wxEVT_BUTTON, &Dashboard::OnFetchClicked, this);
    // Pressing enter in text-box starts a fetch
    courseInput->Bind(wxEVT_TEXT_ENTER, &Dashboard::OnFetchClicked, this);

}

void Dashboard::OnFetchClicked(wxCommandEvent& event)
{
    // Reading what is in text box
    wxString courseNumber = courseInput->GetValue();
    // Trim off spaces from both ends
    courseNumber.Trim(true).Trim(false);
    
    // Prevent a second fetch while one is running
    fetchButton->Disable();
    fetchOutput->SetValue("Fetching...");
    SetStatusText("Fetching classes from Banner...");
    
    m_banner.FetchClasses("202640", courseNumber,
            [this](bool ok, const wxString& text)
            {
                fetchButton->Enable();
        
                if(ok)
                {
                    // Will be parsing the JSON here
                    fetchOutput->SetValue(text);
                    SetStatusText("Fetch Complete");
                }
                else
                {
                    fetchOutput->SetValue("Fetch failed:\n" + text);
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
