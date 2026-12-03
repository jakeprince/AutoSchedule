//  parsing.h

#pragma once

#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include <unordered_map>
#include "structures.h"

// json is now the type that holds a parsed JSON tree
using json = nlohmann::json;

// SearchResult
struct SearchResult
{
    // success flag from banner
    bool success = false;
    // How many matches from banner
    int totalCount = 0;
    // unordered map for the returned classes
    std::unordered_map<Class, std::vector<Course>> sections;
};


enum class CourseCheck
{
    // At least one section was found
    Exists,
    // Search worked but not classes found
    NotOffered,
    // Search Failed
    CouldNotCheck
};

CourseCheck CheckCourse(bool ok, const SearchResult& result);

bool SplitCourseInput(const wxString& input, wxString& subject, wxString& number);

// Translate the JSON into the structs
void from_json(const json& sectionJson, Course& section);

// The function the rest of the program calls
bool ParseSearchResult(const std::string& jsonText, SearchResult& resultOut, std::string& errorMessage);


// Save File Stuff
json MeetingToJson(const Meeting& m);
Meeting MeetingFromJson(const json& j);

json CourseToJson(const Course& c);
Course CourseFromJson(const json& j);

json ScheduleToJson(const std::vector<Course>& schedule);
std::vector<Course> ScheduleFromJson(const json& j);

