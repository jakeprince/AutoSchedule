#pragma once
#include <wx/wx.h>
#include <wx/grid.h>
#include <vector>
#include <unordered_map>
#include "section.h"


class Calendar : public wxPanel
{
public:
	Calendar(wxWindow* parent);
	void loadSchedules(const std::vector<std::vector<Course>>& schedules, int deflt);

private:
	std::vector<std::vector<Course>> schedules;
	void setSchedule(int scheduleNum);
	wxGrid* view;
	std::unordered_map<wxString, wxColour> colors = {
		{"CS", wxColour(50, 120, 200)},
		{"MAT", wxColour(60, 160, 90)},
		{"ENG", wxColour(120, 50, 80)}
	};
	wxChoice* schedChoice;
};