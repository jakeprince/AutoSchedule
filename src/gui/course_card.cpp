//  course_card.cpp
//  

#include "course_card.h"
#include "wx_text.h"
// ^ Thats gonna have the formatting stuff

// Creates a one-line description of when the section meets
// No meetings - "TBA"
// Meeting but no days - "Online"
// Else - "MWF 0900-0950" - **need to format time later**
static wxString MeetingSummary(const Section& section)
{
    if (section.meetings.empty())
    {
        return "TBA";
    }
    wxString summary;
    for (const Meeting& meeting : section.meetings)
    {
        if (!summary.empty())
        {
            summary << "; ";
        }
        if (meeting.days.empty())
        {
            summary << "Online";
        }
        else
        {
            summary << meeting.days << " " << meeting.beginTime << "-" << meeting.endTime;
        }
    }
    return summary;
}

CourseCard::CourseCard(wxWindow* parent, const Section& section)
    : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBORDER_SIMPLE), courseSection(section)
{
    // Gonna need to use wx_text method to format the session.title
    wxStaticText* titleLabel = new wxStaticText(this, wxID_ANY, section.title,
                        wxDefaultPosition, wxDefaultSize, wxST_ELLIPSIZE_END);
                            titleLabel->SetFont(titleLabel->GetFont().Bold());
    
    // Don't seem to need to format any of this, works as is
    wxStaticText* idLabel = new wxStaticText(this, wxID_ANY,
                wxString::Format("%s %s  |  CRN %s  |  %d credits",
                        section.subject, section.courseNumber, section.crn, section.credits));
    
    wxStaticText* meetsLabel = new wxStaticText(this, wxID_ANY, MeetingSummary(section));
    
    wxStaticText* teachLabel = new wxStaticText(this, wxID_ANY,
                                                wxString::Format("%s  |  %s", section.instructor, section.instructionalMethod));
    
    wxStaticText* seatsLabel = new wxStaticText(this, wxID_ANY,
                                                wxString::Format("Seats: %d open of %d%s", section.seatsAvailable, section.maxEnrollment,
                                                                 section. open ? "" : " (closed)"));
    
    // If section closed, color is red
    if(!section.open)
    {
        seatsLabel->SetForegroundColour(wxColour(180, 0, 0));
    }
    
    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    sizer->Add(titleLabel, 0, wxEXPAND | wxLEFT | wxRIGHT | wxTOP, 8);
    sizer->Add(idLabel,    0, wxEXPAND | wxLEFT | wxRIGHT, 8);
    sizer->Add(meetsLabel, 0, wxEXPAND | wxLEFT | wxRIGHT, 8);
    sizer->Add(teachLabel, 0, wxEXPAND | wxLEFT | wxRIGHT, 8);
    sizer->Add(seatsLabel, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 8);
    SetSizer(sizer);
}
