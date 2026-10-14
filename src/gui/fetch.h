#pragma once

#include <wx/wx.h>
#include "../services/school_api.h"

class Fetch : public wxPanel
{
public:
    Fetch(wxWindow* parent);

private:
    void OnFetchClicked(wxCommandEvent& event);

    wxButton* fetchButton;
    wxTextCtrl* fetchOutput;
    SchoolApi m_banner;
    wxTextCtrl* courseInput;
};