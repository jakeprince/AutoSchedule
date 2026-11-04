#pragma once

#include <wx/wx.h>
#include <wx/frame.h>
#include "../services/school_api.h"
#include "preferences.h"
#include "../section.h"


class Tray;

class Dashboard : public wxFrame
{
public:
    Dashboard(Settings& settings, std::vector<std::vector<Course>>& schedules);
    
private:
    void OnSettings(wxCommandEvent& event);
    void OnMenuExit(wxCommandEvent& event);
    void OnAbout(wxCommandEvent& event);
    void OnClose(wxCloseEvent& event);

    Tray* tray = nullptr;

};


enum
{
    ID_Settings = 1
};
