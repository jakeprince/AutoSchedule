#pragma once

#include <wx/wx.h>
#include <wx/scrolwin.h>
#include <vector>
#include "structures.h"
#include "group.h"
#include <utility>
#include "../services/poller.h"


class Courses : public wxScrolledWindow
{
public:
	Courses(wxWindow* parent, std::vector<std::pair<int, std::vector<Class>>>& coursePriorities, Poller& poller, std::unordered_map<Class, Class>& linked);

private:
	std::vector<Group*> groups;
	std::vector<std::pair<int, std::vector<Class>>>& coursePriorities;
	std::unordered_map<Class, Class>& linked;

	wxStaticBoxSizer* sizer;

	Poller& poller;

	void OnNewGroup(wxCommandEvent&);
};