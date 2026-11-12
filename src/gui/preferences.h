#pragma once

#include <wx/wx.h>
#include <wx/scrolwin.h>
#include <wx/timectrl.h>
#include <vector>
#include "section.h"


struct Settings {
	wxDateTime startTime;
	wxDateTime endTime;
	wxArrayString bannedProfs;
	wxString campus; // Either Boone, Hickory, or Online
	bool modalities[3]; // 0: In-Person, 1: Hybrid, 2: Online
	bool days[5]; // 0: Monday, 1: Tuesday, 2: Wednesday, 3: Thursday, 4: Friday
	int numClasses;
	int minCredits;
	int maxCredits;
	std::vector<Course> classes; // Already registered classes
};

class Preferences : public wxScrolledWindow
{
public:
	Preferences(wxWindow* parent, Settings& initial);
private:
	Settings& settings;
};