#include "preferences.h"
#include <wx/editlbox.h>

Preferences::Preferences(wxWindow* parent) : wxScrolledWindow(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxVSCROLL)
{
	wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
	int DIST = 8;

	wxStaticBoxSizer* startTime = new wxStaticBoxSizer(wxHORIZONTAL, this, "");
	wxStaticText* startTimeLabel = new wxStaticText(this, wxID_ANY, "Do not schedule classes that start before ");
	startTimeLabel->SetFont(startTimeLabel->GetFont().Scale(1.25));
	wxTimePickerCtrl* startTimePicker = new wxTimePickerCtrl(this, wxID_ANY, wxDateTime(0, 0, 0));
	startTime->Add(startTimeLabel, 0, wxALIGN_CENTER_VERTICAL);
	startTime->Add(startTimePicker, 0, wxALIGN_CENTER_VERTICAL);
	sizer->Add(startTime, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, FromDIP(DIST));

	wxStaticBoxSizer* endTime = new wxStaticBoxSizer(wxHORIZONTAL, this, "");
	wxStaticText* endTimeLabel = new wxStaticText(this, wxID_ANY, "Do not schedule classes that end after ");
	endTimeLabel->SetFont(endTimeLabel->GetFont().Scale(1.25));
	wxTimePickerCtrl* endTimePicker = new wxTimePickerCtrl(this, wxID_ANY, wxDateTime(23, 59, 59));
	endTime->Add(endTimeLabel, 0, wxALIGN_CENTER_VERTICAL);
	endTime->Add(endTimePicker, 0, wxALIGN_CENTER_VERTICAL);
	sizer->Add(endTime, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, FromDIP(DIST));

	wxStaticBoxSizer* banned = new wxStaticBoxSizer(wxVERTICAL, this, "");
	wxStaticText* bannedLabel = new wxStaticText(this, wxID_ANY, "Do not schedule classes taught by these professors:");
	bannedLabel->SetFont(bannedLabel->GetFont().Scale(1.25));
	wxEditableListBox* bannedBox = new wxEditableListBox(this, wxID_ANY, "");
	bannedBox->SetStrings({ "Chad Waters (hypothetical)" });
	banned->Add(bannedLabel, 0, wxALIGN_CENTER_HORIZONTAL);
	banned->Add(bannedBox, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, FromDIP(5));
	sizer->Add(banned, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, FromDIP(DIST));

	wxStaticBoxSizer* campus = new wxStaticBoxSizer(wxVERTICAL, this, "");
	wxStaticText* campusLabel = new wxStaticText(this, wxID_ANY, "Schedule classes on this campus:");
	campusLabel->SetFont(campusLabel->GetFont().Scale(1.25));
	wxArrayString campuses;
	campuses.Add("Boone");
	campuses.Add("Hickory");
	campuses.Add("Online");
	wxRadioBox* campusRadio = new wxRadioBox(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, campuses, 1, wxRA_SPECIFY_ROWS);
	campus->Add(campusLabel, 0, wxALIGN_CENTER_HORIZONTAL);
	campus->Add(campusRadio, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, FromDIP(5));
	sizer->Add(campus, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, FromDIP(DIST));

	wxStaticBoxSizer* mode = new wxStaticBoxSizer(wxVERTICAL, this, "");
	wxStaticText* modeLabel = new wxStaticText(this, wxID_ANY, "Schedule classes with these modalities:");
	modeLabel->SetFont(modeLabel->GetFont().Scale(1.25));
	wxBoxSizer* modeCheck = new wxBoxSizer(wxHORIZONTAL);
	wxCheckBox* personBox = new wxCheckBox(this, wxID_ANY, "In-Person");
	personBox->SetValue(true);
	modeCheck->Add(personBox);
	wxCheckBox* hybridBox = new wxCheckBox(this, wxID_ANY, "Hybrid");
	modeCheck->Add(hybridBox);
	wxCheckBox* onlineBox = new wxCheckBox(this, wxID_ANY, "Online");
	modeCheck->Add(onlineBox);
	mode->Add(modeLabel, 0, wxALIGN_CENTER_HORIZONTAL);
	mode->Add(modeCheck, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, FromDIP(5));
	sizer->Add(mode, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, FromDIP(DIST));


	SetSizer(sizer);
	SetScrollRate(0, FromDIP(10));
	//SetMinSize(FromDIP(wxSize(300, 100)));
}