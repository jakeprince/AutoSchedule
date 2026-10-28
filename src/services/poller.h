#pragma once

#include <vector>
#include <wx/event.h>
#include <wx/timer.h>
#include "school_api.h"

wxDECLARE_EVENT(EVT_POLL_SUCCESS, wxThreadEvent);
wxDECLARE_EVENT(EVT_POLL_FAILURE, wxThreadEvent);

class Poller : public wxEventHandler
{
public:
	// Default ten minutes between polls
	Poller(int interval = 10 * 60 * 1000);

	void SetQueries(const wxString& term, const wxArrayString& courses);
	void Start();
	void Stop();
	void PollNow();
	void SetInterval(int interval);

private:
	void OnTimer(wxTimerEvent&);

	SchoolApi api;
	wxTimer timer;
	int interval;
	bool busy = false;
	wxString term;
};