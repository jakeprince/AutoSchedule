#pragma once

#include <wx/wx.h>
#include <wx/frame.h>
#include "../services/school_api.h"

class Dashboard : public wxFrame
{
public:
    Dashboard();
    
private:
    void OnSettings(wxCommandEvent& event);
    void OnExit(wxCommandEvent& event);
    void OnAbout(wxCommandEvent& event);
    void OnFetchClicked(wxCommandEvent& event);
    
    wxButton* fetchButton;
    wxTextCtrl* fetchOutput;
    school_api m_banner;

};


enum
{
    ID_Settings = 1
};
