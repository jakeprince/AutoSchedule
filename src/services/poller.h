#pragma once

#include <vector>
#include <wx/event.h>
#include <wx/timer.h>
#include "school_api.h"
#include "structures.h"

wxDECLARE_EVENT(EVT_SECTIONS_UPDATED, wxCommandEvent);

class Poller : public wxEvtHandler
{
public:
	// Default ten minutes between polls
	Poller(int interval, SchoolApi& api, Prefs& preferences, std::vector<Class>& courses, std::unordered_map<Class, std::vector<Course>>& availableSections, wxString& term);

	void Start();
	void Stop();
	void PollNow();
	void SetInterval(int interval);
	bool TurnedOn();
	int getTime();
	void searchClass(const wxString& name, std::function<void(bool ok, const Class& srch)> done, std::unordered_map<Class, Class>& linked);
	bool IsSearching() const { return searching; }

private:
	void OnTimer(wxTimerEvent&);
	void OnReturn(bool ok, const std::unordered_map<Class, std::vector<Course>>& sections);

	SchoolApi& api;
	Prefs& preferences;
	std::unordered_map<Class, std::vector<Course>>& sections;
	wxTimer timer;
	int interval;
	bool busy = false;
	wxString& term;
	std::vector<Class>& courses;
	SchoolApi searchApi;
	bool searching = false;
	bool pending = false;
};