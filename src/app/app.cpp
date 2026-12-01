#include "app.h"
#include "../logic/scheduling.h"

wxIMPLEMENT_APP(AutoSchedule);

bool AutoSchedule::OnInit()
{
    api = std::make_unique<SchoolApi>();
    wanted = flatten(priorities);
    poller = std::make_unique<Poller>(600000, *api, preferences, wanted, availableSections, term);

    Bind(EVT_PREFERENCES_UPDATED, &AutoSchedule::OnPreferences, this);
    Bind(EVT_PRIORITIES_UPDATED, &AutoSchedule::OnPriorities, this);
    Bind(EVT_SECTIONS_UPDATED, &AutoSchedule::OnSections, this);
    // Need to make a master ID sheet and change this
    Bind(wxEVT_UPDATE_UI, &AutoSchedule::SwitchTracker, this, 5);
    Bind(wxEVT_MENU, &AutoSchedule::RefreshTracker, this);

    frame = new Dashboard(preferences, schedules, priorities);
    frame->Show(true);
    poller->Start();
    return true;
}

void AutoSchedule::OnPreferences(wxCommandEvent&) {
    poller->PollNow();
}
void AutoSchedule::OnPriorities(wxCommandEvent&) {
    wanted = flatten(priorities);
    poller->PollNow();
}
void AutoSchedule::OnSections(wxCommandEvent&) {
    schedules = generateSchedules(availableSections, priorities, preferences, 50, 50);
    frame->UpdateCalendar(0);
}

std::vector<Class> AutoSchedule::flatten(const std::vector<std::pair<int, std::vector<Class>>>& pre) {
    std::vector<Class> ret;
    for (const std::pair<int, std::vector<Class>>& group : pre) {
        ret.insert(ret.end(), group.second.begin(), group.second.end());
    }
    return ret;
}

void AutoSchedule::SwitchTracker(wxUpdateUIEvent& evt) {
    if (poller->TurnedOn()) {
        poller->Stop();
        evt.SetText("Resume");
    } else {
        poller->Start();
        evt.SetText("Pause");
    }
}

void AutoSchedule::RefreshTracker(wxCommandEvent&) {
    poller->PollNow();
}