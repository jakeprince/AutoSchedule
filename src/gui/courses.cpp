#include "courses.h"
#include "group.h"


Courses::Courses(wxWindow* parent, std::vector<std::pair<int, std::vector<Class>>>& coursePriorities, Poller& poller, std::unordered_map<Class, Class>& linked) : wxScrolledWindow(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxVSCROLL), coursePriorities(coursePriorities), poller(poller), linked(linked)
{
	sizer = new wxStaticBoxSizer(wxVERTICAL, this, "");

	for (int i = 0; i < coursePriorities.size(); i++) {
		groups.push_back(new Group(sizer->GetStaticBox(), coursePriorities, i, poller, linked));
	}
	for (Group* group : groups) {
		sizer->Add(group, 0, wxEXPAND);
	}

	wxButton* newGroup = new wxButton(sizer->GetStaticBox(), wxID_ANY, "New Group", wxDefaultPosition, wxSize(70, 35));
	newGroup->Bind(wxEVT_BUTTON, &Courses::OnNewGroup, this);
	sizer->Add(newGroup, 0, wxALIGN_CENTER);

	SetSizer(sizer);
	SetScrollRate(0, FromDIP(10));
}

void Courses::OnNewGroup(wxCommandEvent&) {
	coursePriorities.push_back({0,{}});
	groups.push_back(new Group(sizer->GetStaticBox(), coursePriorities, coursePriorities.size() - 1, poller, linked));
	sizer->Insert(sizer->GetItemCount() - 1, groups.back(), 0, wxEXPAND);
	FitInside();
	this->Layout();
}