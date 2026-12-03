#pragma once

#include <wx/wx.h>
#include <wx/scrolwin.h>
#include <wx/timectrl.h>
#include <vector>
#include "../structures.h"
#include <wx/event.h>
#include <wx/dateevt.h>
#include <wx/listctrl.h>


wxDECLARE_EVENT(EVT_PREFERENCES_UPDATED, wxCommandEvent);

class Preferences : public wxScrolledWindow
{
public:
	Preferences(wxWindow* parent, Prefs& initial);
private:
	Prefs& settings;
	wxArrayString coursesToStrings(std::vector<Course> classes);

    void OnProfessorDelete(wxListEvent& event, wxString& prof);
    void OnProfessorAdd(wxListEvent& event, wxString& oldText);
    
    void OnCampusChange(const wxString& campus);
    
    void OnClassDelete(wxListEvent& event, wxString& input);
};
