#pragma once

#include <wx/wx.h>
#include <wx/scrolwin.h>
#include <vector>
#include "structures.h"
#include "group.h"

class Courses : public wxScrolledWindow
{
public:
	Courses(wxWindow* parent, std::vector<std::vector<Course>>& coursePriorities);

private:
	std::vector<Group*> groups;
	std::vector<std::vector<Course>>& coursePriorities;
};