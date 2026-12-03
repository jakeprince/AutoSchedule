#pragma once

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
    virtual int OnExit();
    
private:
    Settings settings{};
    
    void LoadConfig();
    void SaveConfig();
    
    void LoadData();
    void SaveData();
    wxString DataFilePath() const;
    
    Dashboard* frame;

    // For testing, this will be created on demand
    Course cs1440 = { "COMPUTER SCIENCE I", "1440", "C S", "12345", "In-Person", "Rankine", "Boone", "101", 3, 24, 22, 2, true, {
        {0, 900, 950, "Anne Belk", "301D"},
        {2, 900, 1015, "Anne Belk", "311"},
        {4, 900, 950, "Anne Belk", "301D"}
    } };
    Course mat2240 = { "INTROD TO LINEAR ALG", "2240", "MAT", {
        {1, 1100, 1215, "Walker", "221"},
        {3, 1100, 1215, "Walker", "221"}
    } };
    Course cs2440 = { "Computer Science II", "2440", "C S", {
        {0, 900, 950, "Anne Belk", "301D"},
        {4, 900, 950, "Anne Belk", "301D"}
    } };

    // For testing
    std::vector<std::vector<std::vector<Course>>> schedules = std::vector<std::vector<std::vector<Course>>>(1, std::vector<std::vector<Course>>(1));
    /* This messed with stuff, better to have clean slate on load
    { // Schedules
        { // Arrangements
            {cs1440, mat2240} // Arrangement
        } 
    };
     */

    // This will be loaded from config when done
    Prefs preferences =
    {
        000,
        800,
        {},
        "Boone",
        {true, true, false},
        {true, true, true, true, true},
        6,
        12,
        18,
        {cs1440, cs2440, mat2240}
    };
    
    std::vector<std::pair<int, std::vector<Class>>> priorities;
    
    // Demo Defaults?
    /*=
    {
        {2, {{"COMPUTER SYSTEMS I", "3481", "C S"}, {"DATA STRUCTURES", "3460", "C S"}, {"PROGRAMMING LANGUAGES", "3490", "C S"}, {"SOFTWARE ENGINEERING", "3667", "C S"}, {"DATABASE", "3430", "C S"}}},
        {1, {{"TECHNICAL WRITING FOR COMP SCI", "3695", "ENG"}, {"JUNIOR SEMINAR", "3100", "C S"}}},
        {1, {{"INTROD TO LINEAR ALG", "2240", "MAT"}, {"STATISTICAL DATA ANALYSIS", "3850", "STT"}}},
        {1, {{"APPLIED NEURAL NETWORKS", "3750", "C S"}, {"Simulation", "3463", "C S"}, {"Computational Cryptography", "3770", "C S"}, {"System Administration and Security", "3760", "C S"}, {"Client-side Web Programming", "3440", "C S"}}}
    };
     */

    std::unordered_map<Class, std::vector<Course>> availableSections;
    std::unordered_map<Class, Class> linked;
    std::vector<Class> wanted;
    wxString term = "202710";

    std::unique_ptr<SchoolApi> api;
    std::unique_ptr<Poller> poller;

    void OnPreferences(wxCommandEvent&);
    void OnPriorities(wxCommandEvent&);
    void OnSections(wxCommandEvent&);

    void SwitchTracker(wxUpdateUIEvent& evt);
    void TrackerTime(wxUpdateUIEvent& evt);
    void RefreshTracker(wxCommandEvent&);
    void TrackerAction(wxCommandEvent&);

    std::vector<Class> flatten(const std::vector<std::pair<int, std::vector<Class>>>& pre, const std::unordered_map<Class, Class>& linked);
};

wxDECLARE_APP(AutoSchedule);
