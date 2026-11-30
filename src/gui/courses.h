#pragma once

#include <wx/wx.h>
#include <wx/scrolwin.h>
#include <vector>
#include "structures.h"
#include "group.h"
#include <utility>

class Courses : public wxScrolledWindow
{
public:
	Courses(wxWindow* parent, std::vector<std::pair<int, std::vector<Class>>>& coursePriorities);

private:
	std::vector<Group*> groups;
	std::vector<std::pair<int, std::vector<Class>>>& coursePriorities;
};