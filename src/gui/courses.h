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
	Courses(wxWindow* parent, std::vector<std::pair<int, std::vector<Class>>>& coursePriorities, Poller& poller);

private:
	std::vector<Group*> groups;
	std::vector<std::pair<int, std::vector<Class>>>& coursePriorities;

	wxStaticBoxSizer* sizer;

	Poller& poller;

	void OnNewGroup(wxCommandEvent&);
};