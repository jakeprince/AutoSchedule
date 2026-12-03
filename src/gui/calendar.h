#pragma once
#include <wx/wx.h>
#include <wx/grid.h>
#include <vector>
#include <unordered_map>
#include "structures.h"


class Calendar : public wxPanel
{
public:
	Calendar(wxWindow* parent, std::vector<std::vector<std::vector<Course>>>& schedules, int deflt = 0);
	void loadSchedules(int deflt = 0);

private:
	std::vector<std::vector<std::vector<Course>>>& schedules;
	void setSchedule(int scheduleNum, int arrangementNum);
	wxGrid* view;
	std::unordered_map<wxString, wxColour> colors = {
		{"C S", wxColour(50, 120, 200)},
		{"MAT", wxColour(60, 160, 90)},
		{"ENG", wxColour(120, 50, 80)},
		{"UC", wxColour(45, 32, 150)},
		{"STT", wxColour(25, 25, 25)}
	};
	wxChoice* schedChoice;
	wxChoice* arrangChoice;
	wxTextCtrl* asynchs;
	void resetCal();

	void OnScheduleChange(wxCommandEvent& event);
	void OnArrangementChange(wxCommandEvent& event);
	void OnRegister(wxCommandEvent& event);

	int convertTime(int time);

	const int ROWS = 50;
};