#include <wx/wx.h>
#include "structures.h"
#include <vector>


class AutoSchedule : public wxApp
{
public:
    virtual bool OnInit();
private:
    // For testing
    Course cs1440 = { "Computer Science I", "1440", "CS", "12345", "In-Person", "Rankine", "Boone", "101", 3, 24, 22, 2, true, {
        {0, 9 * 60, 9 * 60 + 50, "Anne Belk", "301D"},
        {2, 9 * 60, 9 * 60 + 75, "Anne Belk", "311"},
        {4, 9 * 60, 9 * 60 + 50, "Anne Belk", "301D"}
    } };
    Course mat2240 = { "Linear Algebra", "2240", "MAT", {
        {1, 11 * 60, 11 * 60 + 75, "Walker", "221"},
        {3, 11 * 60, 11 * 60 + 75, "Walker", "221"}
    } };
    Course eng3695 = { "Technical Writing", "3695", "ENG", {
        {0, 10 * 60 + 30, 10 * 60 + 80, "Sanford", "316"},
        {2, 10 * 60 + 30, 10 * 60 + 80, "Sanford", "316"},
        {3, 13 * 60, 13 * 60 + 50, "I.G. Greer", "102"}
    } };
    Course cs2440 = { "Computer Science II", "2440", "CS", {
        {0, 9 * 60, 9 * 60 + 50, "Anne Belk", "301D"},
        {4, 9 * 60, 9 * 60 + 50, "Anne Belk", "301D"}
    } };
    Course mat1120 = { "Calculus II", "1120", "MAT", {
        {0, 11 * 60, 11 * 60 + 75, "Walker", "221"},
        {2, 9 * 60, 9 * 60 + 75, "Walker", "221"}
    } };
    Course uc1000 = { "Freshman Seminar", "1000", "UC", {
        {1, 10 * 60 + 30, 10 * 60 + 80, "Anne Belk", "316"},
        {2, 10 * 60 + 30, 10 * 60 + 80, "Anne Belk", "316"},
        {3, 13 * 60, 13 * 60 + 50, "Anne Belk", "102"}
    } };
    std::vector<std::vector<Course>> schedules = {
        {cs1440, mat2240, eng3695},
        {cs2440, mat1120, uc1000},
        {cs1440, mat2240, eng3695},
        {cs2440, mat1120, uc1000},
        {cs1440, mat2240, eng3695},
        {cs2440, mat1120, uc1000},
        {cs1440, mat2240, eng3695},
        {cs2440, mat1120, uc1000},
        {cs1440, mat2240, eng3695},
        {cs2440, mat1120, uc1000}
    };

    Prefs preferences = {
        wxDateTime(0, 0, 0),
        wxDateTime(8, 0, 0),
        {"Chad Waters", "Joel Swanson"},
        "Hickory",
        {true, true, false},
        {true, true, true, true, false},
        6,
        12,
        18,
        {cs1440, cs2440, mat2240}
    };
    // For testing
};