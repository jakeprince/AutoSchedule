#pragma once

#include <wx/wx.h>
#include <wx/scrolwin.h>
#include <wx/timectrl.h>

class Preferences : public wxScrolledWindow
{
public:
	Preferences(wxWindow* parent);
	
private:
	wxTimePickerCtrl* startTime;
};