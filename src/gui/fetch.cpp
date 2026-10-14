#include "fetch.h"

Fetch::Fetch(wxWindow* parent) : wxPanel(parent)
{
    courseInput = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);
    courseInput->SetHint("Input Course Number");

    fetchButton = new wxButton(this, wxID_ANY, "Fetch Classes");
    fetchOutput = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxSize(500, 300), wxTE_MULTILINE | wxTE_READONLY);

    wxBoxSizer* fetchSizer = new wxBoxSizer(wxVERTICAL);
    fetchSizer->Add(courseInput, 0, wxALL | wxEXPAND, 10);
    fetchSizer->Add(fetchButton, 0, wxALL, 10);
    fetchSizer->Add(fetchOutput, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);
    this->SetSizer(fetchSizer);
    fetchSizer->SetSizeHints(this);


    // When button clicked, call OnFetchClicked
    fetchButton->Bind(wxEVT_BUTTON, &Fetch::OnFetchClicked, this);
    // Pressing enter in text-box starts a fetch
    courseInput->Bind(wxEVT_TEXT_ENTER, &Fetch::OnFetchClicked, this);
}


void Fetch::OnFetchClicked(wxCommandEvent& event)
{
    // Reading what is in text box
    wxString courseNumber = courseInput->GetValue();
    // Trim off spaces from both ends
    courseNumber.Trim(true).Trim(false);

    // Prevent a second fetch while one is running
    fetchButton->Disable();
    fetchOutput->SetValue("Fetching...");

    m_banner.FetchClasses("202640", courseNumber,
        [this](bool ok, const wxString& text)
        {
            fetchButton->Enable();

            if (ok)
            {
                // Will be parsing the JSON here
                fetchOutput->SetValue(text);
            }
            else
            {
                fetchOutput->SetValue("Fetch failed:\n" + text);
            }
        });
}