#include "poller.h"
#include "../services/parsing.h"

wxDEFINE_EVENT(EVT_SECTIONS_UPDATED, wxCommandEvent);

Poller::Poller(int interval, SchoolApi& api, Prefs& preferences, std::vector<Class>& courses, std::unordered_map<Class, std::vector<Course>>& availableSections, wxString& term)
				: timer(this), interval(interval), api(api), preferences(preferences), courses(courses), sections(availableSections), term(term)
{
	Bind(wxEVT_TIMER, &Poller::OnTimer, this);
}


void Poller::SetInterval(int interval) {
	Poller::interval = interval;
	if (timer.IsRunning()) timer.Start(interval);
}


void Poller::Start() {
	PollNow();
	timer.Start(interval);
}

void Poller::Stop() {
	timer.Stop();
}

void Poller::OnTimer(wxTimerEvent&) {
	PollNow();
}


void Poller::PollNow() {
	if (busy) {
		pending = true;
		return;
	}
	busy = true;
	pending = false;

	api.FetchSectionsForClasses(term, courses, 
		[this](bool ok, const std::unordered_map<Class, std::vector<Course>>& sections) {
			OnReturn(ok, sections);
		}, false, ""
	);
}

void Poller::OnReturn(bool ok, const std::unordered_map<Class, std::vector<Course>>& sections) {
	busy = false;

	if (pending) {
		PollNow();
		return;
	}

	if (ok) {
		this->sections = sections;
		wxQueueEvent(this, new wxCommandEvent(EVT_SECTIONS_UPDATED));
	}
	busy = false;
}

bool Poller::TurnedOn() {
	return timer.IsRunning();
}


void Poller::searchClass(const wxString& name, std::function<void(bool ok, const Class& srch)> done, std::unordered_map<Class, Class>& linked) {
	wxString sub, num;
	
	if (searching || !SplitCourseInput(name, sub, num)) {
		done(false, Class());
		return;
	}
	searching = true;

	searchApi.SearchClass(term, sub, num, 
		[this, done](bool ok, const Class& srch) {
			searching = false;
			done(ok, srch);
		}
	, linked);
}