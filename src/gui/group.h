#pragma once

#include <wx/wx.h>
#include <wx/scrolwin.h>
#include <vector>
#include "section.h"

class Group : public wxScrolledWindow
{
public:
	Group(wxWindow* parent, std::vector<Course> priorities);

private:
	std::vector<Course> priorities;
	std::vector<wxButton*> buttons;
};