#pragma once

#include <wx/wx.h>
#include <wx/scrolwin.h>
#include <vector>
#include "section.h"
#include "group.h"

class Courses : public wxScrolledWindow
{
public:
	Courses(wxWindow* parent, std::vector<std::vector<Course>> initial);

private:
	std::vector<Group*> groups;
};