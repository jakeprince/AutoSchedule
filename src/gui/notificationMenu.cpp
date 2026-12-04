//  notificationMenu.cpp
//  
#include "notificationMenu.h"
#include <wx/hyperlink.h>
#include <wx/notebook.h>

NotificationMenu::NotificationMenu(wxWindow* parent, const wxString& topic, bool enabled) : wxDialog(parent, wxID_ANY, "Notifications")
{
    
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    wxNotebook* notebook = new wxNotebook(this, wxID_ANY);
    
    // Ntfy Page
    wxPanel* ntfyPage = new wxPanel(notebook);
    wxBoxSizer* ntfySizer = new wxBoxSizer(wxVERTICAL);
    ntfyPage->SetSizer(ntfySizer);
    
    ntfySizer->Add(new wxStaticText(ntfyPage, wxID_ANY, "Get Mobile Notifications via the ntfy app"), 0, wxALL, 10);
    ntfySizer->Add(new wxHyperlinkCtrl(ntfyPage, wxID_ANY, "Apple App Store", "https://apps.apple.com/us/app/ntfy/id1625396347"), 0, wxLEFT | wxRIGHT | wxBOTTOM, 10);
    ntfySizer->Add(new wxHyperlinkCtrl(ntfyPage, wxID_ANY, "Google Play Store", "https://play.google.com/store/apps/details?id=io.heckel.ntfy&pcampaignid=web_share"), 0, wxLEFT | wxRIGHT | wxBOTTOM, 10);
    ntfySizer->Add(new wxStaticText(ntfyPage, wxID_ANY, wxString::Format("Once Downloaded:\n" " 1. Open the App \n" " 2. Tap + in Top Right Corner \n" " 3. Add Your Topic Name \n" " 4. Tap Subscribe \n \n" "Your Topic Name: %s \n \n", topic)), 0, wxALL, 10);
    
    ntfySizer->Add(new wxStaticText(ntfyPage, wxID_ANY, "Ntfy Notifications:\n" "(click to enable/disable)"), 0, wxALIGN_CENTER_HORIZONTAL, 10);
    
    
    toggle = new wxToggleButton(ntfyPage, wxID_ANY, enabled ? "Enabled" : "Disabled");
    toggle->SetValue(enabled);
    toggle->SetMinSize(wxSize(100, -1));
    toggle->Bind(wxEVT_TOGGLEBUTTON, &NotificationMenu::OnToggle, this);
    
    ntfySizer->Add(toggle, 0, wxALIGN_CENTER_HORIZONTAL | wxRIGHT, 8);
    
    notebook->AddPage(ntfyPage, "Ntfy");
    
    
    // SMS Page - For When Implemented
    wxPanel* smsPage = new wxPanel(notebook);
    wxBoxSizer* smsSizer = new wxBoxSizer(wxVERTICAL);
    smsPage->SetSizer(smsSizer);
    
    
    
    notebook->AddPage(smsPage, "SMS");

    
    // Email Page - For When Implemented
    wxPanel* emailPage = new wxPanel(notebook);
    wxBoxSizer* emailSizer = new wxBoxSizer(wxVERTICAL);
    emailPage->SetSizer(emailSizer);
    
    
    
    notebook->AddPage(emailPage, "Email");
    
    
    // Add more Pages down here
    
    
    
    mainSizer->Add(notebook, 1, wxEXPAND | wxALL, 5);
    mainSizer->Add(this->CreateButtonSizer(wxOK), 0, wxALIGN_CENTER | wxALL, 10);

    this->SetMinSize(wxSize(800, 200));
    this->SetSizerAndFit(mainSizer);
}

void NotificationMenu::OnToggle(wxCommandEvent& event)
{
    toggle->SetLabel(event.IsChecked() ? "Enabled" : "Disabled");
}
