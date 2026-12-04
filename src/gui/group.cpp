#include "group.h"
#include <wx/spinctrl.h>
#include <wx/textdlg.h>
#include <utility>
#include <algorithm>


wxDEFINE_EVENT(EVT_PRIORITIES_UPDATED, wxCommandEvent);
wxDEFINE_EVENT(EVT_GROUP_NUM_UPDATED, wxCommandEvent);

Group::Group(wxWindow* parent, std::vector<std::pair<int, std::vector<Class>>>& priorities, int ind, Poller& poller, std::unordered_map<Class, Class>& linked) : wxScrolledWindow(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxHSCROLL), priorities(priorities), ind(ind), poller(poller), linked(linked)
{
	sizer = new wxStaticBoxSizer(wxHORIZONTAL, this, "");

	wxSpinCtrl* spinner = new wxSpinCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(50, 50), wxSP_ARROW_KEYS | wxALIGN_CENTRE_HORIZONTAL, 0, 9, 0);
	spinner->SetFont(spinner->GetFont().Scale(2));
	spinner->SetValue(priorities[ind].first);
	spinner->Bind(wxEVT_SPINCTRL, &Group::OnSpin, this);
	sizer->Add(spinner, 0);

	for (Class course : priorities[ind].second) {
		buttons.push_back(new wxButton(sizer->GetStaticBox(), wxID_ANY, course.subject + " " + course.number, wxDefaultPosition, wxSize(70, 50)));
	}
	for (wxButton* button : buttons) {
		button->Bind(wxEVT_BUTTON, &Group::OnClick, this);
		sizer->Add(button, 0);
	}
	add = new wxButton(sizer->GetStaticBox(), wxID_ANY, "Add", wxDefaultPosition, wxSize(50, 30));
	add->Bind(wxEVT_BUTTON, &Group::OnAdd, this);
	add->Bind(wxEVT_UPDATE_UI, 
		[this](wxUpdateUIEvent& evt) {
			evt.Enable(!this->poller.IsSearching());
		}
	);
	sizer->Add(add, 0, wxALIGN_CENTER);
	
	SetSizer(sizer);
	SetScrollRate(FromDIP(10), 0);
	SetMinSize(wxSize(-1, 80));
}

int Group::getInd() { return ind; }

void Group::setInd(int index) { ind = index; }


void Group::OnAdd(wxCommandEvent& evt) {
	wxTextEntryDialog prompt(this, "Enter a course to add it to your priorities:", "Course Addition", "");
	if (prompt.ShowModal() != wxID_OK) return;
	wxString input = prompt.GetValue().Trim().Trim(false).Upper();
	add->Disable();

	poller.searchClass(input,
		[=](bool ok, const Class& srch) {
			add->Enable();
			if (ok) {
				for (const std::pair<int, std::vector<Class>>& grp : priorities) {
					for (const Class& cls : grp.second) {
						if (srch == cls) {
							wxMessageBox("You have already added this course to your priorities.", "Course Addition");
							return;
						}
					}
				}
				priorities[ind].second.push_back(srch);
				wxButton* button = new wxButton(sizer->GetStaticBox(), wxID_ANY, srch.subject + " " + srch.number, wxDefaultPosition, wxSize(70, 50));
				button->Bind(wxEVT_BUTTON, &Group::OnClick, this);
				buttons.push_back(button);
				sizer->Insert(sizer->GetItemCount() - 1, buttons.back(), 0);
				FitInside();
				this->Layout();
				wxQueueEvent(this, new wxCommandEvent(EVT_PRIORITIES_UPDATED));
			} else wxMessageBox("The course you entered is invalid or unavailable this semester.", "Course Addition");
		}
	, linked);
}

void Group::OnSpin(wxSpinEvent& evt) {
	priorities[ind].first = evt.GetValue();
	wxQueueEvent(this, new wxCommandEvent(EVT_GROUP_NUM_UPDATED));
}

void Group::OnClick(wxCommandEvent& evt) {
	wxButton* button = (wxButton*)evt.GetEventObject();
	int position = std::find(buttons.begin(), buttons.end(), button) - buttons.begin();
	Class cls = priorities[ind].second[position];
	wxMenu menu;
	menu.Append(wxID_ANY, cls.title)->Enable(false);
	menu.AppendSeparator();

	enum {
		ID_LEFT = wxID_HIGHEST + 1,
		ID_RIGHT,
		ID_DELETE
	};
	menu.Append(ID_LEFT, L"\U0001F868 Move Left \U0001F868")->Enable(position > 0);
	menu.Append(ID_RIGHT, L"\U0001F86A Move Right \U0001F86A")->Enable(position < (buttons.size() - 1));
	menu.Append(ID_DELETE, "Remove");

	int choice = button->GetPopupMenuSelectionFromUser(menu);

	switch (choice) {
	case ID_LEFT:
		std::swap(buttons[position], buttons[position - 1]);
		std::swap(priorities[ind].second[position], priorities[ind].second[position - 1]);
		sizer->Detach(button);
		sizer->Insert(position, button);
		break;
	case ID_RIGHT:
		std::swap(buttons[position], buttons[position + 1]);
		std::swap(priorities[ind].second[position], priorities[ind].second[position + 1]);
		sizer->Detach(button);
		sizer->Insert(position + 2, button);
		break;
	case ID_DELETE:
		sizer->Detach(button);
		button->Hide();
		buttons.erase(buttons.begin() + position);
		priorities[ind].second.erase(priorities[ind].second.begin() + position);
		CallAfter([button] {button->Destroy();});
		break;
	default:
		return;
		break;
	}

	FitInside();
	Layout();
	wxQueueEvent(this, new wxCommandEvent(EVT_GROUP_NUM_UPDATED));
}