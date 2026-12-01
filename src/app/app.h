#include <wx/wx.h>
#include "structures.h"
#include <vector>
#include <unordered_map>
#include <memory>
#include "../services/school_api.h"
#include "../services/poller.h"
#include "../gui/dashboard.h"
#include "../gui/courses.h"


class AutoSchedule : public wxApp
{
public:
    virtual bool OnInit();
private:
    Dashboard* frame;

    // For testing, this will be created on demand
    Course cs1440 = { "Computer Science I", "1440", "C S", "12345", "In-Person", "Rankine", "Boone", "101", 3, 24, 22, 2, true, {
        {0, 900, 950, "Anne Belk", "301D"},
        {2, 900, 1015, "Anne Belk", "311"},
        {4, 900, 950, "Anne Belk", "301D"}
    } };
    Course mat2240 = { "Linear Algebra", "2240", "MAT", {
        {1, 1100, 1215, "Walker", "221"},
        {3, 1100, 1215, "Walker", "221"}
    } };
    Course eng3695 = { "Technical Writing", "3695", "ENG", {
        {0, 1030, 1120, "Sanford", "316"},
        {2, 1030, 1120, "Sanford", "316"},
        {3, 1300, 1350, "I.G. Greer", "102"}
    } };
    Course cs2440 = { "Computer Science II", "2440", "C S", {
        {0, 900, 950, "Anne Belk", "301D"},
        {4, 900, 950, "Anne Belk", "301D"}
    } };
    Course mat1120 = { "Calculus II", "1120", "MAT", {
        {0, 1100, 1215, "Walker", "221"},
        {2, 900, 1015, "Walker", "221"}
    } };
    Course uc1000 = { "Freshman Seminar", "1000", "UC", {
        {1, 1030, 1120, "Anne Belk", "316"},
        {2, 1030, 1120, "Anne Belk", "316"},
        {3, 1300, 1350, "Anne Belk", "102"}
    } };
    std::vector<std::vector<std::vector<Course>>> schedules = { {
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
    } };
    // For testing


    // This will be loaded from config when done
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
    std::vector<std::pair<int, std::vector<Class>>> priorities = {
        {3, {{"Linear Algebra", "2240", "MAT" }, {"Computer Science I", "1440", "C S"}, {"Calculus I", "1110", "MAT"}}}
        //{1, {{"Software Engineering", "5666", "CS"} , {"Neural Networks", "5160", "CS"}, {"Applied Machine Learning", "4755", "CS"}, {"Deep Learning", "5700", "CS"}}},
        //{1, {{"Industrial Products", "2200", "IND"}, {"Visual Art", "3300", "VSA"}}},
        //{1, {{"Model Design", "4150", "CS"}, {"Technical Writing", "5300", "CS"}, {"English I", "2010", "ENG"}}}
    };

    std::unordered_map<Class, std::vector<Course>> availableSections;
    std::vector<Class> wanted;
    wxString term = "202710";

    std::unique_ptr<SchoolApi> api;
    std::unique_ptr<Poller> poller;

    void OnPreferences(wxCommandEvent&);
    void OnPriorities(wxCommandEvent&);
    void OnSections(wxCommandEvent&);

    void SwitchTracker(wxUpdateUIEvent& evt);
    void RefreshTracker(wxCommandEvent&);

    std::vector<Class> flatten(const std::vector<std::pair<int, std::vector<Class>>>& pre);
};