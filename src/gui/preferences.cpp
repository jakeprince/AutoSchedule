#include "preferences.h"

Preferences::Preferences(wxWindow* parent) : wxScrolledWindow(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxVSCROLL)
{
	wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);

	startTime = new wxTimePickerCtrl(this, wxID_ANY, wxDateTime(0, 0, 0));
	sizer->Add(startTime, 0);

	SetSizer(sizer);
	SetScrollRate(0, FromDIP(10));
	SetMinSize(FromDIP(wxSize(300, 600)));
}