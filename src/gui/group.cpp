#include "group.h"

Group::Group(wxWindow* parent, std::vector<Course> priorities) : wxScrolledWindow(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxHSCROLL)
{
	wxStaticBoxSizer* sizer = new wxStaticBoxSizer(wxHORIZONTAL, this, "");
	Group::priorities = priorities;
	for (Course course : Group::priorities) {
		buttons.push_back(new wxButton(sizer->GetStaticBox(), wxID_ANY, course.subject + " " + course.number, wxDefaultPosition, wxSize(70, 50)));
	}
	for (wxButton* button : buttons) {
		sizer->Add(button, 0);
	}
	wxButton* add = new wxButton(sizer->GetStaticBox(), wxID_ANY, "Add", wxDefaultPosition, wxSize(50, 30));
	sizer->Add(add, 0, wxALIGN_CENTER);
	
	SetSizer(sizer);
	SetScrollRate(FromDIP(10), 0);
	SetMinSize(wxSize(-1, 70));
}