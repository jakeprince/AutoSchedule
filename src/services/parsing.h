//  parsing.h

#pragma once

// The JSON library
#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include "structures.h"

// json is now the type that holds a parsed JSON tree
using json = nlohmann::json;

// Meeting
// One meeting pattern for a class
// Keeping everything as text here, can convert to other things in the GUI



// Section
// One course section
// Each element of the JSON array becomes one of these



// SearchResult
struct SearchResult
{
    // success flag from banner
    bool success = false;
    // How many matches from banner
    int totalCount = 0;
    // Vector for containing sections that arrived in this response
    std::vector<Course> sections;
};

// Functions
// Translate the JSON into the structs
// Keep naming as is, nlohmann knows to look for from_json
// When using a .get<> for JSON, library calls the from_json
void from_json(const json& meetingTimeJson, Meeting& meeting);
void from_json(const json& sectionJson, Course& section);

// The function the rest of the program calls
// Params
//      jsonText - The raw JSON as UTF-8 text
//      resultOut - filled with the parsed result on success
//      errorMessage - readable message on failure
bool ParseSearchResult(const std::string& jsonText, SearchResult& resultOut, std::string& errorMessage);
