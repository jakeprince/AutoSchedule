#include "preferences.h"
#include "fetch.h"
#include <wx/editlbox.h>
#include <wx/tglbtn.h>
#include <wx/spinctrl.h>
#include <algorithm>

wxDEFINE_EVENT(EVT_PREFERENCES_UPDATED, wxCommandEvent);

Preferences::Preferences(wxWindow* parent, Prefs& initial) : wxScrolledWindow(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxVSCROLL), settings(initial)
{
	wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
	int DIST = 8;

    // Starting Time
	wxStaticBoxSizer* startTime = new wxStaticBoxSizer(wxHORIZONTAL, this, "");
	wxStaticText* startTimeLabel = new wxStaticText(this, wxID_ANY, "Do not schedule classes that start before ");
	startTimeLabel->SetFont(startTimeLabel->GetFont().Scale(1.25));
	wxTimePickerCtrl* startTimePicker = new wxTimePickerCtrl(this, wxID_ANY);
    startTimePicker->SetTime(8, 0, 0);
	startTime->Add(startTimeLabel, 0, wxALIGN_CENTER_VERTICAL);
	startTime->Add(startTimePicker, 0, wxALIGN_CENTER_VERTICAL);
	sizer->Add(startTime, 0, wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));
    // Event Bind - Start Time
    startTimePicker->Bind(wxEVT_TIME_CHANGED, [this](wxDateEvent& event)
    {
        wxDateTime t = event.GetDate();
        settings.startTime = (t.GetHour() * 100) + t.GetMinute();
    });


    // Ending Time
	wxStaticBoxSizer* endTime = new wxStaticBoxSizer(wxHORIZONTAL, this, "");
	wxStaticText* endTimeLabel = new wxStaticText(this, wxID_ANY, "Do not schedule classes that end after ");
	endTimeLabel->SetFont(endTimeLabel->GetFont().Scale(1.25));
	wxTimePickerCtrl* endTimePicker = new wxTimePickerCtrl(this, wxID_ANY);
    endTimePicker->SetTime(18, 0, 0);
	endTime->Add(endTimeLabel, 0, wxALIGN_CENTER_VERTICAL);
	endTime->Add(endTimePicker, 0, wxALIGN_CENTER_VERTICAL);
	sizer->Add(endTime, 0, wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));
    // Event Bind - End Time
    endTimePicker->Bind(wxEVT_TIME_CHANGED, [this](wxDateEvent& event)
    {
        wxDateTime t = event.GetDate();
        settings.endTime = (t.GetHour() * 100) + t.GetMinute();
    });

    
    // Professor
	wxStaticBoxSizer* banned = new wxStaticBoxSizer(wxVERTICAL, this, "");
	wxStaticText* bannedLabel = new wxStaticText(this, wxID_ANY, "Do not schedule classes taught by these professors:");
	bannedLabel->SetFont(bannedLabel->GetFont().Scale(1.25));
	wxEditableListBox* bannedBox = new wxEditableListBox(this, wxID_ANY, "");
	bannedBox->SetStrings(settings.bannedProfs);
	banned->Add(bannedLabel, 0, wxALIGN_CENTER_HORIZONTAL);
	banned->Add(bannedBox, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, FromDIP(5));
	sizer->Add(banned, 0, wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));
    // Event Bind - Professor
    bannedBox->GetListCtrl()->Bind(wxEVT_LIST_DELETE_ITEM, [this, bannedBox](wxListEvent& event)
    {
        wxString oldText = bannedBox->GetListCtrl()->GetItemText(event.GetIndex());
        OnProfessorDelete(event, oldText);
    });
    bannedBox->GetListCtrl()->Bind(wxEVT_LIST_END_LABEL_EDIT, [this, bannedBox](wxListEvent& event)
    {
        wxString oldText = bannedBox->GetListCtrl()->GetItemText(event.GetIndex());
        OnProfessorAdd(event, oldText);
    });

    
    // Campus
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
    // Event Bind - Campus
    campusRadio->Bind(wxEVT_RADIOBOX, [this, campusRadio](wxCommandEvent& event)
    {
        OnCampusChange(campusRadio->GetStringSelection());
    });
    
    // Modality
	wxStaticBoxSizer* mode = new wxStaticBoxSizer(wxVERTICAL, this, "");
	wxStaticText* modeLabel = new wxStaticText(this, wxID_ANY, "Schedule classes with these modalities:");
	modeLabel->SetFont(modeLabel->GetFont().Scale(1.25));
    
	wxBoxSizer* row1 = new wxBoxSizer(wxHORIZONTAL);
    wxBoxSizer* row2 = new wxBoxSizer(wxHORIZONTAL);
    
	wxCheckBox* ftfBox = new wxCheckBox(this, wxID_ANY, "Face to Face  ");
    ftfBox->SetValue(settings.modalities[1]);
	row1->Add(ftfBox);
    
    wxCheckBox* onlineAsynchBox = new wxCheckBox(this, wxID_ANY, "Online - Asynchronous  ");
    onlineAsynchBox->SetValue(settings.modalities[5]);
    row1->Add(onlineAsynchBox);
    
    wxCheckBox* onlineSynchBox = new wxCheckBox(this, wxID_ANY, "Online - Synchronous  ");
    onlineSynchBox->SetValue(settings.modalities[6]);
    row1->Add(onlineSynchBox);
    
	wxCheckBox* hybridOnlineBox = new wxCheckBox(this, wxID_ANY, "Hybrid Primarily Online  ");
    hybridOnlineBox->SetValue(settings.modalities[9]);
	row2->Add(hybridOnlineBox);
    
    wxCheckBox* hybridFTFBox = new wxCheckBox(this, wxID_ANY, "Hybrid Primarily Face to Face  ");
    hybridFTFBox->SetValue(settings.modalities[10]);
    row2->Add(hybridFTFBox);
    
	mode->Add(modeLabel, 0, wxALIGN_CENTER_HORIZONTAL);
	mode->Add(row1, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, FromDIP(5));
    mode->Add(row2, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP, FromDIP(5));
	sizer->Add(mode, 0, wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));
    
    ftfBox->Bind(wxEVT_CHECKBOX, [this] (wxCommandEvent& event)
    {
        bool check = event.IsChecked();
        // 01 - Face to Face
        settings.modalities[1] = check;
    });
    onlineAsynchBox->Bind(wxEVT_CHECKBOX, [this] (wxCommandEvent& event)
    {
        bool check = event.IsChecked();
        // 05 - Online Asynchronous
        settings.modalities[5] = check;
    });
    onlineSynchBox->Bind(wxEVT_CHECKBOX, [this] (wxCommandEvent& event)
    {
        bool check = event.IsChecked();
        // 06 - Online Synchronous
        settings.modalities[6] = check;
    });
    hybridOnlineBox->Bind(wxEVT_CHECKBOX, [this] (wxCommandEvent& event)
    {
        bool check = event.IsChecked();
        // 09 - Hybrid Primarily Online
        settings.modalities[9] = check;
    });
    hybridFTFBox->Bind(wxEVT_CHECKBOX, [this] (wxCommandEvent& event)
    {
        bool check = event.IsChecked();
        // 10 - Hybrid Primarily Face to Face
        settings.modalities[10] = check;
    });
    

    // Days of the Week
	wxStaticBoxSizer* days = new wxStaticBoxSizer(wxVERTICAL, this, "");
	wxStaticText* daysLabel = new wxStaticText(this, wxID_ANY, "Schedule classes only on these days:");
	daysLabel->SetFont(daysLabel->GetFont().Scale(1.25));
	wxBoxSizer* daysToggle = new wxBoxSizer(wxVERTICAL);
	wxBoxSizer* daysTop = new wxBoxSizer(wxHORIZONTAL);
    daysToggle->Add(daysTop);
    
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
    
	days->Add(daysLabel);
	days->Add(daysToggle);
	sizer->Add(days, 0, wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));
    
    // Event Bindings - Days of Week
    mon->Bind(wxEVT_TOGGLEBUTTON, [this](wxCommandEvent& event)
    {
        bool on = event.IsChecked();
        settings.days[0] = on;
        
    });
    tue->Bind(wxEVT_TOGGLEBUTTON, [this](wxCommandEvent& event)
    {
        bool on = event.IsChecked();
        settings.days[1] = on;
        
    });
    wed->Bind(wxEVT_TOGGLEBUTTON, [this](wxCommandEvent& event)
    {
        bool on = event.IsChecked();
        settings.days[2] = on;
        
    });
    thu->Bind(wxEVT_TOGGLEBUTTON, [this](wxCommandEvent& event)
    {
        bool on = event.IsChecked();
        settings.days[3] = on;
        
    });
    fri->Bind(wxEVT_TOGGLEBUTTON, [this](wxCommandEvent& event)
    {
        bool on = event.IsChecked();
        settings.days[4] = on;
        
    });

    
    // Classes per Day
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
    
    // Event Binding - Classes Per Day
    // Spin Event
    numClassesSpinner->Bind(wxEVT_SPINCTRL, [this](wxSpinEvent& event)
    {
        settings.numClasses = event.GetValue();
    });
    // Text Event
    numClassesSpinner->Bind(wxEVT_TEXT, [this, numClassesSpinner](wxCommandEvent& event)
    {
        settings.numClasses = numClassesSpinner->GetValue();
    });
    
    
    // Credit Hours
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
    
    // Event Bindings - Min Credits
    //  Spin Event
    minCredits->Bind(wxEVT_SPINCTRL, [this](wxSpinEvent& event)
    {
        settings.minCredits = event.GetValue();
    });
    // Text Event
    minCredits->Bind(wxEVT_TEXT, [this, minCredits](wxCommandEvent& event)
    {
        settings.minCredits = minCredits->GetValue();
    });
    
    // Event Bindings - Max Credits
    //  Spin Event
    maxCredits->Bind(wxEVT_SPINCTRL, [this](wxSpinEvent& event)
    {
        settings.maxCredits = event.GetValue();
    });
    // Text Event
    maxCredits->Bind(wxEVT_TEXT, [this, maxCredits](wxCommandEvent& event)
    {
        settings.maxCredits = maxCredits->GetValue();
    });

    
    // Already Registered
	wxStaticBoxSizer* classSizer = new wxStaticBoxSizer(wxVERTICAL, this, "");
	wxStaticText* classesLabel = new wxStaticText(this, wxID_ANY, "I have already registered these classes:");
	classesLabel->SetFont(classesLabel->GetFont().Scale(1.25));
	classSizer->Add(classesLabel);
	wxEditableListBox* registeredClasses = new wxEditableListBox(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxEL_ALLOW_DELETE | wxEL_NO_REORDER);
	registeredClasses->SetStrings(coursesToStrings(settings.classes));
	classSizer->Add(registeredClasses, 0, wxEXPAND);
    
    // Event Bind - Already Registered
    registeredClasses->GetListCtrl()->Bind(wxEVT_LIST_DELETE_ITEM, [this, registeredClasses](wxListEvent& event)
    {
        wxString oldText = registeredClasses->GetListCtrl()->GetItemText(event.GetIndex());
        wxLogDebug("Delete event: index=%ld text='%s'", event.GetIndex(), oldText);
        OnClassDelete(event, oldText);
    });
    
    
    // Course Search
    Fetch* classSearch = new Fetch(this);
	classSearch->SetMinSize(FromDIP(wxSize(-1, 400)));
	classSizer->Add(classSearch, 1, wxEXPAND);
	sizer->Add(classSizer, 0, wxEXPAND| wxLEFT | wxTOP | wxRIGHT, FromDIP(DIST));

	SetSizer(sizer);
	SetScrollRate(0, FromDIP(10));
	//SetMinSize(FromDIP(wxSize(300, 100)));
}

wxArrayString Preferences::coursesToStrings(std::vector<Course> classes)
{
	wxArrayString ret;
	for (Course crs : classes)
    {
		ret.Add(crs.subject + " " + crs.number + ": " + crs.title);
	}
	return ret;
}

void Preferences::OnProfessorDelete(wxListEvent& event, wxString& prof)
{
    if (prof.IsEmpty())
    {
        return;
    }
    
    int pos = settings.bannedProfs.Index(prof);
    if (pos != wxNOT_FOUND)
    {
        settings.bannedProfs.Remove(prof);
    }
}

void Preferences::OnProfessorAdd(wxListEvent& event, wxString& oldText)
{
    if(event.IsEditCancelled())
    {
        return;
    }
    wxString newText = event.GetLabel();
    
    int pos = settings.bannedProfs.Index(oldText);
    
    // User edited existing row and made it empty - remove prof
    if (newText.IsEmpty())
    {
        if (!oldText.IsEmpty())
        {
            if (pos != wxNOT_FOUND)
            {
                settings.bannedProfs.Remove(oldText);
            }
            return;
        }
        if (oldText.IsEmpty())
        {
            return;
        }
    }
    
    // old text empty -> newly added row
    if (oldText.IsEmpty())
    {
        settings.bannedProfs.Add(newText);
    }
    // old text not empty -> editted row -> delete old prof, add new prof
    else
    {
        if (pos != wxNOT_FOUND)
        {
            settings.bannedProfs.Remove(oldText);
            settings.bannedProfs.Add(newText);
        }
    }
}


void Preferences::OnCampusChange(const wxString& campus)
{
    if(campus.IsEmpty())
    {
        return;
    }
    else if(campus == "Boone")
    {
        settings.campus = "MC";
    }
    else if(campus == "Online")
    {
        settings.campus = "ONL";
    }
    else if(campus == "Hickory")
    {
        settings.campus = "HKY";
    }
    else
    {
        return;
    }
}

void Preferences::OnClassDelete(wxListEvent& event, wxString& input)
{
    
    long i = event.GetIndex();
    
    if (i < 0 || i >= static_cast<long>(settings.classes.size()))
    {
        return;
    }

    settings.classes.erase(settings.classes.begin() + i);
}
