//  notificationMenu.h
//
#pragma once
#include <wx/wx.h>
#include <wx/tglbtn.h>

class NotificationMenu : public wxDialog
{
public:
    NotificationMenu(wxWindow* parent, const wxString& topic, bool enabled);
    bool IsNtfyEnabled() const {return toggle->GetValue();}

private:
    void OnToggle(wxCommandEvent& event);
    wxToggleButton* toggle;
};
