#pragma once

#include <wx/wx.h>
#include <wx/scrolwin.h>
#include "../services/school_api.h"
#include "../services/parsing.h"

class Fetch : public wxPanel
{
public:
    Fetch(wxWindow* parent);

private:
    void OnFetchClicked(wxCommandEvent& event);
    void OnSections(SectionEvent& evt);

    wxButton* fetchButton;
    wxTextCtrl* fetchOutput;
    SchoolApi m_banner;
    wxTextCtrl* courseInput;
    
    wxScrolledWindow* resultsArea;
    wxBoxSizer* resultsSizer;
    
    void ShowResults(const SearchResult& result);
    void ClearResults();
};
