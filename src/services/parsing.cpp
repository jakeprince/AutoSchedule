//  parsing.cpp
//  

#include "parsing.h"


// checking to see if course exists
CourseCheck CheckCourse(bool ok, const SearchResult& result)
{
    if (!ok)
    {
        return CourseCheck::CouldNotCheck;
    }
    if (result.sections.empty())
    {
        return CourseCheck::NotOffered;
    }
    return CourseCheck::Exists;
}


// Splits the input into subject and course number
// returns false if there is no course number
// Subject is optional though
bool SplitCourseInput(const wxString& input, wxString& subject, wxString& number)
{
    wxString text = input;
    text.Trim(true).Trim(false);
    text.MakeUpper();
    
    
    wxString cleanSubject;
    wxString rawNumber;
    
    bool inNumber = false;
    
    // when a space detected, checks to see if char after space like C S
    // if more space after first space, removes extra space C  S -> C S
    bool pendingSpace = false;
    
    for (size_t i = 0; i < text.length(); ++i)
    {
        wxUniChar c = text[i];
        bool isDigit = (c >= '0' && c <= '9');
        bool isLetter = (c >= 'A' && c <= 'Z');
        
        if(!inNumber)
        {
            if (isDigit)
            {
                inNumber = true;
                rawNumber += c;
            }
            else if (c == ' ' || c == '\t')
            {
                // Remembering the space, but only if we already have subject letters
                pendingSpace = !cleanSubject.empty();
            }
            else if (isLetter)
            {
                // Adding that remembered space before the letter
                if(pendingSpace)
                {
                    cleanSubject += ' ';
                }
                pendingSpace = false;
                cleanSubject += c;
            }
            else
            {
                // Anything else in the subject like punctuation is invalid
                return false;
            }
        }
        else
        {
            if (isDigit || isLetter)
            {
                rawNumber += c;
            }
            else
            {
                return false;
            }
        }
    }
    
    // Never reached a digit so no course number
    if (rawNumber.empty() || cleanSubject.empty())
    {
        return false;
    }
    
    subject = cleanSubject;
    number = rawNumber;
    return true;
}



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
    meeting.start     = std::stoi(GetOr<std::string>(meetingTimeJson, "beginTime", ""));
    meeting.end       = std::stoi(GetOr<std::string>(meetingTimeJson, "endTime", ""));
    meeting.building  = GetOr<std::string>(meetingTimeJson, "building", "");
    meeting.room      = GetOr<std::string>(meetingTimeJson, "room", "");
    //meeting.startDate = GetOr<std::string>(meetingTimeJson, "startDate", "");
    //meeting.endDate   = GetOr<std::string>(meetingTimeJson, "endDate", "");
    
    
    // checks the boolean in the JSON, false is the fallback if any of them are empty or null
    //if (GetOr<bool>(meetingTimeJson, "sunday", false)) meeting.days += 'U';
    //if (GetOr<bool>(meetingTimeJson, "monday", false)) meeting.days += 'M';
    //if (GetOr<bool>(meetingTimeJson, "tuesday", false)) meeting.days += 'T';
    //if (GetOr<bool>(meetingTimeJson, "wednesday", false)) meeting.days += 'W';
    //if (GetOr<bool>(meetingTimeJson, "thursday", false)) meeting.days += 'R';
    //if (GetOr<bool>(meetingTimeJson, "friday", false)) meeting.days += 'F';
    //if (GetOr<bool>(meetingTimeJson, "saturday", false)) meeting.days += 'S';

}


// from_json for Section
// nlohmann calls this when we .get<Section>()
// sectionJson is the section object, and we fill in section
void from_json(const json& sectionJson, Course& section)
{
    section.crn      = GetOr<std::string>(sectionJson, "courseReferenceNumber", "");
    section.subject  = GetOr<std::string>(sectionJson, "subject", "");
    section.number   = GetOr<std::string>(sectionJson, "courseNumber", "");
    section.modality = GetOr<std::string>(sectionJson, "instructionalMethodDescription", "");
    section.section  = GetOr<std::string>(sectionJson, "sequenceNumber", "");
    
    section.title = GetOr<std::string>(sectionJson, "courseTitle", "");
    
    section.maxEnrollment  = GetOr<int>(sectionJson, "maximumEnrollment", 0);
    section.enrollment     = GetOr<int>(sectionJson, "enrollment", 0);
    section.seatsAvailable = GetOr<int>(sectionJson, "seatsAvailable", 0);

    section.open = GetOr<bool>(sectionJson, "openSection", false);
    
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
                
                wxString code = GetOr<std::string>(*meetingTimeField, "campus", "");
                if (!code.empty())
                {
                    // first campus code seen
                    if (section.campus.empty())
                    {
                        section.campus = code;
                    }
                    // In person beats online
                    else if (section.campus == "ONL" && code != "ONL")
                    {
                        section.campus = code;
                    }
                }
                
                bool noStart = GetOr<std::string>(*meetingTimeField, "beginTime", "").empty();
                bool noEnd = GetOr<std::string>(*meetingTimeField, "endTime", "").empty();
                if (noStart && noEnd)
                {
                    continue;
                }
                int meetStart = std::stoi(GetOr<std::string>(*meetingTimeField, "beginTime", ""));
                int meetEnd = std::stoi(GetOr<std::string>(*meetingTimeField, "endTime", ""));
                wxString meetBuilding = GetOr<std::string>(*meetingTimeField, "building", "");
                wxString meetRoom = GetOr<std::string>(*meetingTimeField, "room", "");

                if (GetOr<bool>(*meetingTimeField, "sunday", false)) section.meetings.push_back({6, meetStart, meetEnd, meetBuilding, meetRoom});
                if (GetOr<bool>(*meetingTimeField, "monday", false)) section.meetings.push_back({ 0, meetStart, meetEnd, meetBuilding, meetRoom });
                if (GetOr<bool>(*meetingTimeField, "tuesday", false)) section.meetings.push_back({ 1, meetStart, meetEnd, meetBuilding, meetRoom });
                if (GetOr<bool>(*meetingTimeField, "wednesday", false)) section.meetings.push_back({ 2, meetStart, meetEnd, meetBuilding, meetRoom });
                if (GetOr<bool>(*meetingTimeField, "thursday", false)) section.meetings.push_back({ 3, meetStart, meetEnd, meetBuilding, meetRoom });
                if (GetOr<bool>(*meetingTimeField, "friday", false)) section.meetings.push_back({ 4, meetStart, meetEnd, meetBuilding, meetRoom });
                if (GetOr<bool>(*meetingTimeField, "saturday", false)) section.meetings.push_back({ 5, meetStart, meetEnd, meetBuilding, meetRoom });
                
                // get<Meeting>() triggers the from_json(json, Meeting&)
                // push_back adds it to the end of the vector
                //section.meetings.push_back(meetingTimeField->get<Meeting>());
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
            
            // Looping manually
            for (const auto& sectionEntry : *sectionsJson)
            {
                //get<Course>() triggers from_json
                Course course = sectionEntry.get<Course>();
                
                // key is the title, course number, and subject
                Class key{course.title, course.number, course.subject};
                
                // adding the sections to the correct vector within the map
                parsedResult.sections[key].push_back(std::move(course));
            }
            
        }
        resultOut = parsedResult;
        return true;
        
    }
    // .what() returns a readable description of the error
    catch (const std::exception& exception)
    {
        errorMessage = exception.what();
        return false;
    }
}


// Save File Stuff
static std::string ToStd(const wxString& s)
{
    return std::string(s.utf8_str().data());
}

static wxString FromStd(const std::string& s)
{
    return wxString::FromUTF8(s.c_str());
}

json MeetingToJson(const Meeting& m)
{
    return
    {
        {"day", m.day}, {"start", m.start}, {"end", m.end},
        {"building", ToStd(m.building)}, {"room", ToStd(m.room)}
    };
}

Meeting MeetingFromJson(const json& j)
{
    Meeting m{};
    m.day = GetOr<int>(j, "day", 0);
    m.start = GetOr<int>(j, "start", 0);
    m.end = GetOr<int>(j, "end", 0);
    m.building = FromStd(GetOr<std::string>(j, "building", ""));
    m.room = FromStd(GetOr<std::string>(j, "room", ""));
    return m;
}

json CourseToJson(const Course& c)
{
    json meetings = json::array();
    for (const Meeting& m : c.meetings)
    {
        meetings.push_back(MeetingToJson(m));
    }
    
    return
    {
        {"title", ToStd(c.title)}, {"number", ToStd(c.number)}, {"subject", ToStd(c.subject)},
        {"crn", ToStd(c.crn)}, {"modality", ToStd(c.modality)}, {"instructor", ToStd(c.instructor)},
        {"campus", ToStd(c.campus)}, {"section", ToStd(c.section)}, {"credits", c.credits},
        {"maxEnrollment", c.maxEnrollment}, {"enrollment", c.enrollment}, {"seatsAvailable", c.seatsAvailable},
        {"open", c.open}, {"meetings", meetings}
    };
}

Course CourseFromJson(const json& j)
{
    Course c;
    
    //
    c.title = FromStd(GetOr<std::string>(j, "title", ""));
    c.number = FromStd(GetOr<std::string>(j, "number", ""));
    c.subject = FromStd(GetOr<std::string>(j, "subject", ""));
    c.crn = FromStd(GetOr<std::string>(j, "crn", ""));
    c.modality = FromStd(GetOr<std::string>(j, "modality", ""));
    c.instructor = FromStd(GetOr<std::string>(j, "instructor", ""));
    c.campus = FromStd(GetOr<std::string>(j, "campus", ""));
    c.section = FromStd(GetOr<std::string>(j, "section", ""));
    
    c.credits = GetOr<int>(j, "credits", -1);
    c.maxEnrollment = GetOr<int>(j, "maxEnrollment", -1);
    c.enrollment = GetOr<int>(j, "enrollment", -1);
    c.seatsAvailable = GetOr<int>(j, "seatsAvailable", -1);
    c.open = GetOr<bool>(j, "open", false);
    
    auto meetings = j.find("meetings");
    if (meetings != j.end() && meetings->is_array())
    {
        for (const auto& m : *meetings)
        {
            c.meetings.push_back(MeetingFromJson(m));
        }
    }
    return c;
}

json ScheduleToJson(const std::vector<Course>& schedule)
{
    json arr = json::array();
    for (const Course& c : schedule)
    {
        arr.push_back(CourseToJson(c));
    }
    return arr;
}

std::vector<Course> ScheduleFromJson(const json& j)
{
    std::vector<Course> schedule;
    if (j.is_array())
    {
        for (const auto& c : j)
        {
            schedule.push_back(CourseFromJson(c));
        }
    }
    return schedule;
}
