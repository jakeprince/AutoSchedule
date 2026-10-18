//  parsing.h

#pragma once

// The JSON library
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

// json is now the type that holds a parsed JSON tree
using json = nlohmann::json;

// Meeting
// One meeting pattern for a class
// Keeping everything as text here, can convert to other things in the GUI
struct Meeting
{
    std::string days;
    std::string beginTime;
    std::string endTime;
    std::string building;
    std::string room;
    std::string startDate;
    std::string endDate;
};


// Section
// One course section
// Each element of the JSON array becomes one of these
struct Section
{
    std::string crn;
    std::string subject;
    std::string courseNumber;
    std::string title;
    std::string instructor;
    std::string instructionalMethod;
    
    // Gotta have default value or they're just gonna hold garbage
    int credits = 0.0;
    int maxEnrollment = 0;
    int enrollment = 0;
    int seatsAvailable = 0;
    // if sections has seats open
    bool open = false;
    
    // Vector of the different meeting patterns
    std::vector<Meeting> meetings;
};


// SearchResult
struct SearchResult
{
    // success flag from banner
    bool success = false;
    // How many matches from banner
    int totalCount = 0;
    // Vector for containing sections that arrived in this response
    std::vector<Section> sections;
};

// Functions
// Translate the JSON into the structs
// Keep naming as is, nlohmann knows to look for from_json
// When using a .get<> for JSON, library calls the from_json
void from_json(const json& meetingTimeJson, Meeting& meeting);
void from_json(const json& sectionJson, Section& section);

// The function the rest of the program calls
// Params
//      jsonText - The raw JSON as UTF-8 text
//      resultOut - filled with the parsed result on success
//      errorMessage - readable message on failure
bool ParseSearchResult(const std::string& jsonText, SearchResult& resultOut, std::string& errorMessage);
