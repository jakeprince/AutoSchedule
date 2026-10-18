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
    // Need to finish this, will do that later
}
