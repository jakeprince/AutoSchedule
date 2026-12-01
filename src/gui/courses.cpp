#include "courses.h"
#include "group.h"

wxDEFINE_EVENT(EVT_PRIORITIES_UPDATED, wxCommandEvent);

Courses::Courses(wxWindow* parent, std::vector<std::pair<int, std::vector<Class>>>& coursePriorities) : wxScrolledWindow(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxVSCROLL), coursePriorities(coursePriorities)
{
	wxStaticBoxSizer* sizer = new wxStaticBoxSizer(wxVERTICAL, this, "");

	for (std::pair<int, std::vector<Class>> group : coursePriorities) {
		groups.push_back(new Group(sizer->GetStaticBox(), group.second));
	}
	for (Group* group : groups) {
		sizer->Add(group, 0, wxEXPAND);
	}

	wxButton* newGroup = new wxButton(sizer->GetStaticBox(), wxID_ANY, "New Group", wxDefaultPosition, wxSize(70, 35));
	sizer->Add(newGroup, 0, wxALIGN_CENTER);

	SetSizer(sizer);
	SetScrollRate(0, FromDIP(10));
}