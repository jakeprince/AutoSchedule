//  course_card.h
//
// Small widget that shows one course info
#pragma once
#include <wx/wx.h>
#include "services/parsing.h"

class CourseCard : public wxPanel
{
public:
    CourseCard(wxWindow* parent, const Section& section);
    
    // full data of card
    const Section& GetSection() const { return courseSection;}
private:
    Section courseSection;
};
