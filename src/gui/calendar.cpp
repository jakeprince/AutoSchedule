#include "calendar.h"
#include <wx/choice.h>

Calendar::Calendar(wxWindow* parent, std::vector<std::vector<std::vector<Course>>>& schedules, int deflt) : wxPanel(parent), schedules(schedules)
{
	wxBoxSizer* controls = new wxBoxSizer(wxHORIZONTAL);
	wxArrayString dropLabels;
	dropLabels.Add("Current Schedule");
	for (int i = 1; i < schedules.size(); i++) dropLabels.Add("Schedule " + std::to_string(i));
	schedChoice = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, dropLabels);
	schedChoice->SetSelection(deflt);
	schedChoice->Bind(wxEVT_CHOICE, &Calendar::OnScheduleChange, this);
	wxArrayString arrangLabels;
	if(deflt < schedules.size()) for (int i = 0; i < schedules[deflt].size(); i++) arrangLabels.Add("Arrangement " + std::to_string(i + 1));
	arrangChoice = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, arrangLabels);
	arrangChoice->SetSelection(0);
	arrangChoice->Bind(wxEVT_CHOICE, &Calendar::OnArrangementChange, this);
	controls->Add(schedChoice, 1, wxEXPAND);
	controls->Add(arrangChoice, 1, wxEXPAND);
	wxButton* regi = new wxButton(this, wxID_ANY, "Register");
	controls->Add(regi, 0, wxALIGN_CENTER_VERTICAL);

	asynchs = new wxTextCtrl(this, wxID_ANY, "No asynchronous classes.", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY | wxTE_DONTWRAP | wxTE_NO_VSCROLL | wxTE_RICH2);
	asynchs->SetMinSize(wxSize(-1, FromDIP(40)));

	view = new wxGrid(this, wxID_ANY);
	view->CreateGrid(ROWS, 5);
	const std::string days[] = { "Monday", "Tuesday", "Wednesday", "Thursday", "Friday" };
	for (int i = 0; i < 5; i++) view->SetColLabelValue(i, days[i]);
	resetCal();
	setSchedule(deflt, 0);
	
	view->EnableEditing(false);
	view->DisableDragRowSize();
	view->DisableDragColSize();
	view->DisableDragGridSize();
	view->SetCellHighlightPenWidth(0);
	view->SetCellHighlightROPenWidth(0);
	view->SetDefaultRowSize(FromDIP(14), true);
	view->SetRowLabelSize(FromDIP(50));
	view->SetDefaultCellAlignment(wxALIGN_CENTER, wxALIGN_TOP);
	view->SetDefaultRenderer(new wxGridCellAutoWrapStringRenderer);
	view->SetMinSize(FromDIP(wxSize(400, 400)));
	view->SetDefaultColSize(FromDIP(72), true);


	wxBoxSizer* calSizer = new wxBoxSizer(wxVERTICAL);
	calSizer->Add(controls, 0, wxEXPAND);
	calSizer->Add(asynchs, 0, wxEXPAND | wxALL);
	calSizer->Add(view, 1, wxEXPAND);
	this->SetSizer(calSizer);
	calSizer->SetSizeHints(this);
}

void Calendar::loadSchedules(int deflt) {
	if (schedules.empty()) {
		resetCal();
		schedChoice->Set(wxArrayString({"No Schedules"}));
		schedChoice->SetSelection(0);
		arrangChoice->Set(wxArrayString({"No Arrangements"}));
		arrangChoice->SetSelection(0);
		return;
	}
	wxArrayString dropLabels;
	dropLabels.Add("Current Schedule");
	for (int i = 1; i < schedules.size(); i++) dropLabels.Add("Schedule " + std::to_string(i));
	schedChoice->Set(dropLabels);
	schedChoice->SetSelection(deflt);
	wxArrayString arrangLabels;
	for (int i = 0; i < schedules[deflt].size(); i++) arrangLabels.Add("Arrangement " + std::to_string(i + 1));
	arrangChoice->Set(arrangLabels);
	arrangChoice->SetSelection(0);
	setSchedule(deflt, 0);
}

void Calendar::setSchedule(int scheduleNum, int arrangementNum) {
	if (scheduleNum >= schedules.size() || arrangementNum >= schedules[scheduleNum].size()) return;
	resetCal();
	std::vector<Course> schedule = schedules[scheduleNum][arrangementNum];
	
	for (Course course : schedule) {
		if (course.modality == "Online - Asynchronous") {
			if (asynchs->GetValue() == "No asynchronous classes.") asynchs->ChangeValue("Asynchronous Classes: " + course.title);
			else asynchs->AppendText(", " + course.title);
		} else {
			for (Meeting meeting : course.meetings) {
				int start = convertTime(meeting.start);
				int end = convertTime(meeting.end);

				view->SetCellSize(start, meeting.day, end - start, 1);
				view->SetCellBackgroundColour(start, meeting.day, colors[course.subject]);
				view->SetCellValue(start, meeting.day, course.title + "\n" + course.subject + " " + course.number/* + "\n" + meeting.building + " " + meeting.room*/);
			}
		}
	}
}

void Calendar::resetCal() {
	if (view->GetNumberRows() > 0) view->DeleteRows(0, view->GetNumberRows());
	view->AppendRows(ROWS);

	asynchs->ChangeValue("No asynchronous classes.");

	const std::string times[] = { ":00", ":15", ":30", ":45" };
	for (int i = 0; i < ROWS; i++) {
		std::string labelStr = std::to_string(((i / 4 + 8) + 11) % 12 + 1) + times[i % 4];
		view->SetRowLabelValue(i, labelStr);
	}
}

void Calendar::OnScheduleChange(wxCommandEvent& event) {
	if (schedules.empty()) return;
	wxArrayString arrangLabels;
	for (int i = 0; i < schedules[schedChoice->GetSelection()].size(); i++) arrangLabels.Add("Arrangement " + std::to_string(i + 1));
	arrangChoice->Set(arrangLabels);
	arrangChoice->SetSelection(0);
	setSchedule(schedChoice->GetSelection(), 0);
}

void Calendar::OnArrangementChange(wxCommandEvent& event) {
	setSchedule(schedChoice->GetSelection(), arrangChoice->GetSelection());
}

int Calendar::convertTime(int time) {
	int hr = time / 100;
	hr -= 8;
	int min = time % 100;
	return ((hr * 4) + ((min + 10) / 15));
}