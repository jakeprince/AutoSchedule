#pragma once
#include <wx/wx.h>
#include <wx/grid.h>
#include <vector>
#include <unordered_map>
#include <memory>
#include "structures.h"
#include "../Notifications/ntfy.h"


class Calendar : public wxPanel
{
public:
	Calendar(wxWindow* parent, std::vector<std::vector<std::vector<Course>>>& schedules, Settings& settings, int deflt = 0);
	void loadSchedules(int deflt = 0);

private:
	std::vector<std::vector<std::vector<Course>>>& schedules;
	void setSchedule(int scheduleNum, int arrangementNum);
	wxGrid* view;
	std::unordered_map<wxString, wxColour> colors = {
		{"C S", wxColour(102, 178, 255)},
		{"MAT", wxColour(255, 153, 51)},
		{"ENG", wxColour(102, 255, 102)},
		{"STT", wxColour(204, 153, 255)},
		{"CHE", wxColour(0, 204, 204)}
	};
	wxChoice* schedChoice;
	wxChoice* arrangChoice;
	wxTextCtrl* asynchs;
	std::unique_ptr<Ntfy> ntfy;
	Settings& settings;

	void resetCal();

	void OnScheduleChange(wxCommandEvent& event);
	void OnArrangementChange(wxCommandEvent& event);
	void OnRegister(wxCommandEvent& event);

	int convertTime(int time);

	const int ROWS = 50;
};