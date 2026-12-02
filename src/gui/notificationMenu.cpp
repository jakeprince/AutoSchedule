//  notificationMenu.cpp
//  
#include "notificationMenu.h"
#include <wx/hyperlink.h>

NotificationMenu::NotificationMenu(wxWindow* parent, const wxString& topic, bool enabled) : wxDialog(parent, wxID_ANY, "Notifications")
{
    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    
    this->SetSizer(sizer);
    
    sizer->Add(new wxStaticText(this, wxID_ANY, "Get Mobile Notifications via the ntfy app"), 0, wxALL, 10);
    sizer->Add(new wxHyperlinkCtrl(this, wxID_ANY, "Apple App Store", "https://apps.apple.com/us/app/ntfy/id1625396347"), 0, wxLEFT | wxRIGHT | wxBOTTOM, 10);
    sizer->Add(new wxHyperlinkCtrl(this, wxID_ANY, "Google Play Store", "https://play.google.com/store/apps/details?id=io.heckel.ntfy&pcampaignid=web_share"), 0, wxLEFT | wxRIGHT | wxBOTTOM, 10);
    sizer->Add(new wxStaticText(this, wxID_ANY, wxString::Format("Once Downloaded:\n" "Open the App \n" "Tap + in Top Right Corner \n" "Add Your Topic Name \n" "Tap Subscribe \n \n" "Your Topic Name: %s \n \n", topic)), 0, wxALL, 10);
    
    sizer->Add(new wxStaticText(this, wxID_ANY, "Ntfy Notifications:\n" "(click to enable/disable)"), 0, wxALIGN_CENTER_HORIZONTAL, 10);
    
    toggle = new wxToggleButton(this, wxID_ANY, enabled ? "Enabled" : "Disabled");
            
    toggle->SetValue(enabled);
    toggle->SetMinSize(wxSize(100, -1));
    
    toggle->Bind(wxEVT_TOGGLEBUTTON, &NotificationMenu::OnToggle, this);
    
    sizer->Add(toggle, 0, wxALIGN_CENTER_HORIZONTAL | wxRIGHT, 8);
    sizer->Add(this->CreateButtonSizer(wxOK), 0, wxALIGN_CENTER | wxALL, 10);

    this->SetMinSize(wxSize(800, 200));
    this->SetSizerAndFit(sizer);
}

void NotificationMenu::OnToggle(wxCommandEvent& event)
{
    toggle->SetLabel(event.IsChecked() ? "Enabled" : "Disabled");
}
