#include "fetch.h"
#include "course_card.h"

Fetch::Fetch(wxWindow* parent) : wxPanel(parent)
{
    courseInput = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);
    courseInput->SetHint("Input Course Number");

    fetchButton = new wxButton(this, wxID_ANY, "Fetch Classes");
    fetchOutput = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxSize(-1, 50), wxTE_MULTILINE | wxTE_READONLY);

    // Scrollable List of Cards
    // Vertical Scrolling only
    resultsArea = new wxScrolledWindow(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxVSCROLL);
    resultsArea->SetScrollRate(0,10);
    resultsSizer = new wxBoxSizer(wxVERTICAL);
    resultsArea->SetSizer(resultsSizer);
    
    wxBoxSizer* fetchSizer = new wxBoxSizer(wxVERTICAL);
    fetchSizer->Add(courseInput, 0, wxALL | wxEXPAND, 10);
    fetchSizer->Add(fetchButton, 0, wxALL, 10);
    fetchSizer->Add(fetchOutput, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);
    fetchSizer->Add(resultsArea, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);
    this->SetSizer(fetchSizer);
    fetchSizer->SetSizeHints(this);


    // When button clicked, call OnFetchClicked
    fetchButton->Bind(wxEVT_BUTTON, &Fetch::OnFetchClicked, this);
    // Pressing enter in text-box starts a fetch
    courseInput->Bind(wxEVT_TEXT_ENTER, &Fetch::OnFetchClicked, this);
    
    // Listen for the result of any FetchClasses call
    // Runs OnClasses whenever a ClassesEvent is posted to the app
    wxTheApp->Bind(EVT_CLASSES_LOADED, &Fetch::OnClasses, this);
}

void Fetch::ClearResults()
{
    // delete the card windows
    resultsSizer->Clear(true);
    // Recompute scrollable size
    resultsArea->FitInside();
}

void Fetch::ShowResults(const SearchResult& result)
{
    // Freeze stops repainting until thaw
    resultsArea->Freeze();
    resultsSizer->Clear(true);
    for (const Section& section : result.sections)
    {
        CourseCard* card = new CourseCard(resultsArea, section);
        resultsSizer->Add(card, 0, wxEXPAND | wxALL, 4);
    }
    resultsArea->FitInside();
    resultsArea->Layout();
    resultsArea->Thaw();
}


void Fetch::OnFetchClicked(wxCommandEvent& event)
{
    // Reading what is in text box
    wxString courseNumber = courseInput->GetValue();
    // Trim off spaces from both ends
    courseNumber.Trim(true).Trim(false);

    // An empty course number would search every course in term, gotta prevent that
    if (courseNumber.empty())
    {
        fetchOutput->SetValue("Enter a course number first");
        return;
    }
    
    // Prevent a second fetch while one is running
    fetchButton->Disable();
    fetchOutput->SetValue("Fetching...");
    ClearResults();
    
    // Returns immediately, answer arrives later in OnClasses
    m_banner.FetchClasses("202710", courseNumber);
}

void Fetch::OnClasses(ClassesEvent& evt)
{
    fetchButton->Enable();

    // Network Failure
    if (!evt.Ok())
    {
        fetchOutput->SetValue("Fetch Failed");
        return;
    }
    
    const SearchResult& result = evt.Result();
    
    // Request worked and JSON parsed but no classes matched
    if (result.sections.empty())
    {
        fetchOutput->SetValue("No Classes Found");
        return;
    }

    wxString status = wxString::Format("Found %d section(s)", result.totalCount);
    fetchOutput->SetValue(status);

    ShowResults(result);
}
