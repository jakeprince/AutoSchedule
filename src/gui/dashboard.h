#pragma once

#include <wx/wx.h>
#include <wx/frame.h>

class Dashboard : public wxFrame
{
public:
    Dashboard();
    
private:
    void OnSettings(wxCommandEvent& event);
    void OnExit(wxCommandEvent& event);
    void OnAbout(wxCommandEvent& event);
};


enum
{
    ID_Settings = 1
};
