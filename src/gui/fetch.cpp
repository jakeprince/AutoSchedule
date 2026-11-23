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

    // Event hook ups

    // When button clicked, call OnFetchClicked
    fetchButton->Bind(wxEVT_BUTTON, &Fetch::OnFetchClicked, this);
    // Pressing enter in text-box starts a fetch
    courseInput->Bind(wxEVT_TEXT_ENTER, &Fetch::OnFetchClicked, this);
    
    // Listen for the result of any FetchSections call
    // SchoolApi posts its results to the whole app (wxTheApp), so we bind there
    // Runs OnSections whenever a SectionEvent is posted to the app
    wxTheApp->Bind(EVT_SECTION_LOADED, &Fetch::OnSections, this);
}


// Removes every card from results area
void Fetch::ClearResults()
{
    // delete the card windows
    resultsSizer->Clear(true);
    
    // Recompute scrollable size
    resultsArea->FitInside();
}


// Builds one card per section and shows in results area
void Fetch::ShowResults(const SearchResult& result)
{
    // Freeze stops repainting until thaw
    // Without it screen can flicker
    resultsArea->Freeze();
    
    // Clear again just to be safe
    resultsSizer->Clear(true);
    
    for (const auto& entry : result.sections)
    {
        for (const Course& course : entry.second)
        {
            CourseCard* card = new CourseCard(resultsArea, course);
            resultsSizer->Add(card, 0, wxEXPAND | wxALL, 4);
        }
    }
    
    
    resultsArea->FitInside();
    resultsArea->Layout();
    
    // resumes painting
    resultsArea->Thaw();
}


// Runs when fetch button is clicked or enter is pressed in input box
void Fetch::OnFetchClicked(wxCommandEvent& event)
{
    
    // Ignore the click/enter is fetch is already running
    if(!fetchButton->IsEnabled())
    {
        return;
    }
    
    wxString subject, courseNumber;
    
    if (!SplitCourseInput(courseInput->GetValue(), subject, courseNumber))
    {
        // One generic message for any bad input
        fetchOutput->SetValue("Enter a course like: C S 1440");
        return;
    }
    
    // Prevent a second fetch while one is running
    fetchButton->Disable();
    fetchOutput->SetValue("Fetching...");
    
    // Remove previous search's cards
    ClearResults();
    
    
    // Returns immediately, answer arrives later in OnClasses
    m_banner.FetchSections("202710", subject, courseNumber);
}

void Fetch::OnSections(SectionEvent& evt)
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
