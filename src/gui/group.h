#pragma once

#include <wx/wx.h>
#include <wx/scrolwin.h>
#include <vector>
#include "structures.h"
#include "../services/poller.h"


wxDECLARE_EVENT(EVT_PRIORITIES_UPDATED, wxCommandEvent);
wxDECLARE_EVENT(EVT_GROUP_NUM_UPDATED, wxCommandEvent);

class Group : public wxScrolledWindow
{
public:
	Group(wxWindow* parent, std::vector<std::pair<int, std::vector<Class>>>& priorities, int ind, Poller& poller, std::unordered_map<Class, Class>& linked);
	int getInd();
	void setInd(int index);
private:
	std::vector<wxButton*> buttons;
	std::vector<std::pair<int, std::vector<Class>>>& priorities;
	int ind;
	Poller& poller;
	wxStaticBoxSizer* sizer;
	wxButton* add;
	std::unordered_map<Class, Class>& linked;

	void OnAdd(wxCommandEvent& evt);
	void OnSpin(wxSpinEvent& evt);

	void OnClick(wxCommandEvent& evt);
};