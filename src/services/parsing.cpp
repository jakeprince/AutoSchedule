//  parsing.cpp
//  

#include "parsing.h"


// GetOr gets a keys value, or give a fallback
// Essential because keys might be missing or be set to null
// A simple .get would throw an exception

// template <typename T> means that this function works for any type

// Params:
//  jsonObject - the JSON object
//  keyName    - the name of the field
//  fallback   - what to return if field is missing or null
template <typename ValueType>
static ValueType GetOr(const json& jsonObject, const char* keyName, ValueType fallback)
{
    // find() looks for the key without throwing if missing
    // Either points at the etry or equal to end() meaning not found
    auto foundEntry = jsonObject.find(keyName);
    
    if (foundEntry == jsonObject.end() || foundEntry->is_null())
    {
        return fallback;
    }
    
    // key exists and has real value, so convert it to ValueType
    return foundEntry->get<ValueType>();
}

// from_json for Meeting
// nlohmann calls this when we .get<Meeting>()
// meetingTimeJson is the meetingTime object, and we fill in meeting
void from_json(const json& meetingTimeJson, Meeting& meeting)
{
    // the "" fallback means null or missing value
    // having std::string in <> chooses which type GetOr returns
    meeting.beginTime = GetOr<std::string>(meetingTimeJson, "beginTime", "");
    meeting.endTime   = GetOr<std::string>(meetingTimeJson, "endTime", "");
    meeting.building  = GetOr<std::string>(meetingTimeJson, "building", "");
    meeting.room      = GetOr<std::string>(meetingTimeJson, "room", "");
    meeting.startDate = GetOr<std::string>(meetingTimeJson, "startDate", "");
    meeting.endDate   = GetOr<std::string>(meetingTimeJson, "endDate", "");
    
    // checks the boolean in the JSON, false is the fallback if any of them are empty or null
    if (GetOr<bool>(meetingTimeJson, "monday", false)) meeting.days += 'M';
    if (GetOr<bool>(meetingTimeJson, "tuesday", false)) meeting.days += 'T';
    if (GetOr<bool>(meetingTimeJson, "wednesday", false)) meeting.days += 'W';
    if (GetOr<bool>(meetingTimeJson, "thursday", false)) meeting.days += 'R';
    if (GetOr<bool>(meetingTimeJson, "friday", false)) meeting.days += 'F';
}


// from_json for Section
// nlohmann calls this when we .get<Section>()
// sectionJson is the section object, and we fill in section
void from_json(const json& sectionJson, Section& section)
{
    // Same format as above
    section.crn                 = GetOr<std::string>(sectionJson, "courseReferenceNumber", "");
    section.subject             = GetOr<std::string>(sectionJson, "subject", "");
    section.courseNumber        = GetOr<std::string>(sectionJson, "courseNumber", "");
    section.instructionalMethod = GetOr<std::string>(sectionJson, "instructionalMethodDescription", "");
    
    // title is a stored as server sent it
    // ** GUI will have to decode HTML later!! **
    // or we can decode here, i dont really care
    section.title = GetOr<std::string>(sectionJson, "courseTitle", "");
    
    // fallback type must match TypeValue - int
    section.maxEnrollment  = GetOr<int>(sectionJson, "maximumEnrollment", 0);
    section.enrollment     = GetOr<int>(sectionJson, "enrollment", 0);
    section.seatsAvailable = GetOr<int>(sectionJson, "seatsAvailable", 0);
    // fallback type must match TypeValue - bool
    section.open = GetOr<bool>(sectionJson, "openSection", false);
    
    // credits is also kinda weird
    // credits seem to either be stored in creditHours or creditHourLow or creditHourHigh, this checks them in correct order
    section.credits = GetOr<int>(sectionJson, "creditHours", GetOr<int>(sectionJson, "creditHourLow", GetOr<int>(sectionJson, "creditHourHigh", 0)));
    
    // faculty seems to be an array, I don't know why so we're just gonna take the first entry
    // Might need to change this later if we find out courses can have more than one instructor
    section.instructor = "Staff";
    auto facultyList = sectionJson.find("faculty");
    if (facultyList != sectionJson.end() && facultyList->is_array() && !facultyList->empty())
    {
        section.instructor = GetOr<std::string>((*facultyList)[0], "displayName", "Staff");
    }
    
    // Meetings
    // meetingsfaculty is an array, "meetingTime" is the object in there that we want
    auto meetingsList = sectionJson.find("meetingsFaculty");
    if (meetingsList != sectionJson.end() && meetingsList->is_array())
    {
        for (const auto& meetingEntry : *meetingsList)
        {
            // make sure "meetingTime" exists and is not null
            auto meetingTimeField = meetingEntry.find("meetingTime");
            if (meetingTimeField != meetingEntry.end() && meetingTimeField->is_object())
            {
                // get<Meeting>() triggers the from_json(json, Meeting&)
                // push_back adds it to the end of the vector
                section.meetings.push_back(meetingTimeField->get<Meeting>());
            }
        }
    }
}

// ParseSearchResult
// This is what the GUI calls
// Runs all the steps
// we build everything in a local 'parsedResult' and copy it into 'resultOut' at the end
// ^ this avoids returning a hald empty resultOut
bool ParseSearchResult(const std::string& jsonText, SearchResult& resultOut, std::string& errorMessage)
{
    errorMessage.clear();
    
    // nlohmann reports problems by throwing so everything needs to happen in a try-catch
    try
    {
        // Syntax Check
        // Turns the text into a tree
        // Throws json::parse_error if text isn't valid JSON
        json rootJson = json::parse(jsonText);
        
        // Make sure object at top level
        if (!rootJson.is_object())
        {
            errorMessage = "Expected a JSON object at top level";
            return false;
        }
        
        SearchResult parsedResult;
        parsedResult.success    = GetOr<bool>(rootJson, "success", false);
        parsedResult.totalCount = GetOr<int>(rootJson, "totalCount", 0);
        
        // looking for the data array that holds the sections
        auto sectionsJson = rootJson.find("data");
        if (sectionsJson != rootJson.end() && !sectionsJson->is_null())
        {
            // Exists but is not array
            // Obviously shouldn't happen, is an error
            if (!sectionsJson->is_array())
            {
                errorMessage = "\"data\" is not an array";
                return false;
            }
            
            // Structure
            // Important Line
            // nlohmann sees we want a vector<Section> so it loops over the JSON array
            // calls the from_json(json, Sectio&) for each element
            // each of those section elements then calls the meeting version
            parsedResult.sections = sectionsJson->get<std::vector<Section>>();
        }
        resultOut = parsedResult;
        return true;
        
    }
    // .what() returns a readable description of the error
    catch (const json::exception& jsonException)
    {
        errorMessage = jsonException.what();
        return false;
    }
}
