//  course_card.h
//
// Small widget that shows one course info
#pragma once
#include <wx/wx.h>
#include "services/parsing.h"
#include "structures.h"

class CourseCard : public wxPanel
{
public:
    CourseCard(wxWindow* parent, const Course& section);
    
    // full data of card
    const Course& GetSection() const { return courseSection;}
private:
    Course courseSection;
};
