#include "preferences.h"
#include "fetch.h"
#include <wx/editlbox.h>
#include <wx/tglbtn.h>
#include <wx/spinctrl.h>

wxDEFINE_EVENT(EVT_PREFERENCES_UPDATED, wxCommandEvent);

Preferences::Preferences(wxWindow* parent, Prefs& initial) : wxScrolledWindow(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxVSCROLL), settings(initial)
{
	wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
	int DIST = 8;

	wxStaticBoxSizer* startTime = new wxStaticBoxSizer(wxHORIZONTAL, this, "");
	wxStaticText* startTimeLabel = new wxStaticText(this, wxID_ANY, "Do not schedule classes that start before ");
	startTimeLabel->SetFont(startTimeLabel->GetFont().Scale(1.25));
	wxTimePickerCtrl* startTimePicker = new wxTimePickerCtrl(this, wxID_ANY, settings.startTime);
	startTimePicker->Bind(wxEVT_TIME_CHANGED, &Preferences::OnStartTime, this);
	startTime->Add(startTimeLabel, 0, wxALIGN_CENTER_VERTICAL);
	startTime->Add(startTimePicker, 0, wxALIGN_CENTER_VERTICAL);
	sizer->Add(startTime, 0, wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));

	wxStaticBoxSizer* endTime = new wxStaticBoxSizer(wxHORIZONTAL, this, "");
	wxStaticText* endTimeLabel = new wxStaticText(this, wxID_ANY, "Do not schedule classes that end after ");
	endTimeLabel->SetFont(endTimeLabel->GetFont().Scale(1.25));
	wxTimePickerCtrl* endTimePicker = new wxTimePickerCtrl(this, wxID_ANY, settings.endTime);
	endTime->Add(endTimeLabel, 0, wxALIGN_CENTER_VERTICAL);
	endTime->Add(endTimePicker, 0, wxALIGN_CENTER_VERTICAL);
	sizer->Add(endTime, 0, wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));

	wxStaticBoxSizer* banned = new wxStaticBoxSizer(wxVERTICAL, this, "");
	wxStaticText* bannedLabel = new wxStaticText(this, wxID_ANY, "Do not schedule classes taught by these professors:");
	bannedLabel->SetFont(bannedLabel->GetFont().Scale(1.25));
	wxEditableListBox* bannedBox = new wxEditableListBox(this, wxID_ANY, "");
	bannedBox->SetStrings(settings.bannedProfs);
	banned->Add(bannedLabel, 0, wxALIGN_CENTER_HORIZONTAL);
	banned->Add(bannedBox, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, FromDIP(5));
	sizer->Add(banned, 0, wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));

	wxStaticBoxSizer* campus = new wxStaticBoxSizer(wxVERTICAL, this, "");
	wxStaticText* campusLabel = new wxStaticText(this, wxID_ANY, "Schedule classes on this campus:");
	campusLabel->SetFont(campusLabel->GetFont().Scale(1.25));
	wxArrayString campuses;
	campuses.Add("Boone");
	campuses.Add("Hickory");
	campuses.Add("Online");
	wxRadioBox* campusRadio = new wxRadioBox(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, campuses, 1, wxRA_SPECIFY_ROWS);
	campusRadio->SetStringSelection(settings.campus);
	campus->Add(campusLabel, 0, wxALIGN_CENTER_HORIZONTAL);
	campus->Add(campusRadio, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, FromDIP(5));
	sizer->Add(campus, 0, wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));

	wxStaticBoxSizer* mode = new wxStaticBoxSizer(wxVERTICAL, this, "");
	wxStaticText* modeLabel = new wxStaticText(this, wxID_ANY, "Schedule classes with these modalities:");
	modeLabel->SetFont(modeLabel->GetFont().Scale(1.25));
	wxBoxSizer* modeCheck = new wxBoxSizer(wxHORIZONTAL);
	wxCheckBox* personBox = new wxCheckBox(this, wxID_ANY, "In-Person");
	personBox->SetValue(settings.modalities[0]);
	modeCheck->Add(personBox);
	wxCheckBox* hybridBox = new wxCheckBox(this, wxID_ANY, "Hybrid");
	hybridBox->SetValue(settings.modalities[1]);
	modeCheck->Add(hybridBox);
	wxCheckBox* onlineBox = new wxCheckBox(this, wxID_ANY, "Online");
	onlineBox->SetValue(settings.modalities[2]);
	modeCheck->Add(onlineBox);
	mode->Add(modeLabel, 0, wxALIGN_CENTER_HORIZONTAL);
	mode->Add(modeCheck, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, FromDIP(5));
	sizer->Add(mode, 0, wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));

	wxStaticBoxSizer* days = new wxStaticBoxSizer(wxVERTICAL, this, "");
	wxStaticText* daysLabel = new wxStaticText(this, wxID_ANY, "Schedule classes only on these days:");
	daysLabel->SetFont(daysLabel->GetFont().Scale(1.25));
	wxBoxSizer* daysToggle = new wxBoxSizer(wxVERTICAL);
	wxBoxSizer* daysTop = new wxBoxSizer(wxHORIZONTAL);
	//wxBoxSizer* daysBot = new wxBoxSizer(wxHORIZONTAL);
	daysToggle->Add(daysTop);
	//daysToggle->Add(daysBot);
	wxToggleButton* mon = new wxToggleButton(this, wxID_ANY, "Monday");
	mon->SetValue(settings.days[0]);
	daysTop->Add(mon);
	wxToggleButton* tue = new wxToggleButton(this, wxID_ANY, "Tuesday");
	tue->SetValue(settings.days[1]);
	daysTop->Add(tue);
	wxToggleButton* wed = new wxToggleButton(this, wxID_ANY, "Wednesday");
	wed->SetValue(settings.days[2]);
	daysTop->Add(wed);
	wxToggleButton* thu = new wxToggleButton(this, wxID_ANY, "Thursday");
	thu->SetValue(settings.days[3]);
	daysTop->Add(thu);
	wxToggleButton* fri = new wxToggleButton(this, wxID_ANY, "Friday");
	fri->SetValue(settings.days[4]);
	daysTop->Add(fri);
	//wxToggleButton* sat = new wxToggleButton(this, wxID_ANY, "Saturday");
	//daysBot->Add(sat);
	//wxToggleButton* sun = new wxToggleButton(this, wxID_ANY, "Sunday");
	//daysBot->Add(sun);
	days->Add(daysLabel);
	days->Add(daysToggle);
	sizer->Add(days, 0, wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));

	wxStaticBoxSizer* numClasses = new wxStaticBoxSizer(wxHORIZONTAL, this, "");
	wxStaticText* numClassesLeft = new wxStaticText(this, wxID_ANY, "Do not schedule more than ");
	wxStaticText* numClassesRight = new wxStaticText(this, wxID_ANY, " classes per day.");
	numClassesLeft->SetFont(numClassesLeft->GetFont().Scale(1.25));
	numClassesRight->SetFont(numClassesRight->GetFont().Scale(1.25));
	wxSpinCtrl* numClassesSpinner = new wxSpinCtrl(this, wxID_ANY);
	numClassesSpinner->SetRange(1, 12);
	numClassesSpinner->SetValue(settings.numClasses);
	numClasses->Add(numClassesLeft, 0, wxALIGN_CENTER_VERTICAL);
	numClasses->Add(numClassesSpinner, 0, wxALIGN_CENTER_VERTICAL);
	numClasses->Add(numClassesRight, 0, wxALIGN_CENTER_VERTICAL);
	sizer->Add(numClasses, 0, wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));

	wxStaticBoxSizer* credits = new wxStaticBoxSizer(wxHORIZONTAL, this, "");
	wxStaticText* creditsLeft = new wxStaticText(this, wxID_ANY, "Schedule between ");
	wxStaticText* creditsCenter = new wxStaticText(this, wxID_ANY, " and ");
	wxStaticText* creditsRight = new wxStaticText(this, wxID_ANY, " credit hours.");
	creditsLeft->SetFont(creditsLeft->GetFont().Scale(1.25));
	creditsCenter->SetFont(creditsCenter->GetFont().Scale(1.25));
	creditsRight->SetFont(creditsRight->GetFont().Scale(1.25));
	wxSpinCtrl* minCredits = new wxSpinCtrl(this, wxID_ANY);
	wxSpinCtrl* maxCredits = new wxSpinCtrl(this, wxID_ANY);
	minCredits->SetRange(1, 30);
	maxCredits->SetRange(1, 30);
	minCredits->SetValue(settings.minCredits);
	maxCredits->SetValue(settings.maxCredits);
	credits->Add(creditsLeft, 0, wxALIGN_CENTER_VERTICAL);
	credits->Add(minCredits, 0, wxALIGN_CENTER_VERTICAL);
	credits->Add(creditsCenter, 0, wxALIGN_CENTER_VERTICAL);
	credits->Add(maxCredits, 0, wxALIGN_CENTER_VERTICAL);
	credits->Add(creditsRight, 0, wxALIGN_CENTER_VERTICAL);
	sizer->Add(credits, 0, wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));

	wxStaticBoxSizer* classSizer = new wxStaticBoxSizer(wxVERTICAL, this, "");
	wxStaticText* classesLabel = new wxStaticText(this, wxID_ANY, "I have already registered these classes:");
	classesLabel->SetFont(classesLabel->GetFont().Scale(1.25));
	classSizer->Add(classesLabel);
	wxEditableListBox* registeredClasses = new wxEditableListBox(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxEL_ALLOW_DELETE | wxEL_NO_REORDER);
	registeredClasses->SetStrings(coursesToStrings(settings.classes));
	classSizer->Add(registeredClasses, 0, wxEXPAND);
	Fetch* classSearch = new Fetch(this);
	classSearch->SetMinSize(FromDIP(wxSize(-1, 400)));
	classSizer->Add(classSearch, 1, wxEXPAND);
	sizer->Add(classSizer, 0, wxEXPAND| wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));


	SetSizer(sizer);
	SetScrollRate(0, FromDIP(10));
	//SetMinSize(FromDIP(wxSize(300, 100)));
}

wxArrayString Preferences::coursesToStrings(std::vector<Course> classes) {
	wxArrayString ret;
	for (Course crs : classes) {
		ret.Add(crs.subject + " " + crs.number + ": " + crs.title);
	}
	return ret;
}

void Preferences::OnStartTime(wxDateEvent& event) {
	settings.startTime = event.GetDate();
	wxLogMessage(settings.startTime.FormatISOTime());
	wxCommandEvent evt(EVT_PREFERENCES_UPDATED, GetId());
	evt.SetEventObject(this);
	ProcessWindowEvent(evt);
}