#include <wx/wx.h>
#include "../gui/dashboard.h"


class AutoSchedule : public wxApp
{
public:
    virtual bool OnInit();
};

wxIMPLEMENT_APP(AutoSchedule);

bool AutoSchedule::OnInit()
{
    Dashboard* frame = new Dashboard();
    frame->Show(true);
    return true;
}
