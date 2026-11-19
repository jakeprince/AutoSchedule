#include "app.h"
#include "../gui/dashboard.h"

wxIMPLEMENT_APP(AutoSchedule);

bool AutoSchedule::OnInit()
{
    Dashboard* frame = new Dashboard(preferences, schedules, priorities);
    frame->Show(true);
    return true;
}
