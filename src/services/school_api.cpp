// school_api.cpp
// Implementation of two-step Banner fetch

#include "school_api.h"
#include "../gui/dashboard.h"
#include <cctype>
#include <map>
#include <iterator>


// The start of every Banner url
static const wxString kBase = "https://bannerxe.appstate.edu/StudentRegistrationSsb/ssb/";


// Creates the event objects
// Don't add this anywhere else
wxDEFINE_EVENT(EVT_SECTION_LOADED, SectionEvent);


// Constructor
SchoolApi::SchoolApi()
{
    // Whenever we request state changes, call OnState function
    Bind(wxEVT_WEBREQUEST_STATE, &SchoolApi::OnState, this);
}


// %-encodes a string for use in URL/form body
// For example: C S contains a space which is not accepted
static wxString UrlEncode(const wxString& s)
{
    wxString out;
    
    // percent encoding works on bytes, not characters
    const wxScopedCharBuffer utf8 = s.utf8_str();
    
    // size_t cause thats what length() returns
    for (size_t i = 0; i < utf8.length(); ++i)
    {
        unsigned char c = (unsigned char)utf8[i];
        
        // Letters, digits, and - _ . ~ are always safe in a URL, copy them as-is
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~')
        {
            out += (char)c;
            
        }
        else
        {
            // Everything else becomes %XX
            // "%%" is a literal percent sign
            // "%02X" is the byte as two uppercase hex digits, padded with a leading zero
            out += wxString::Format("%%%02X", (unsigned)c);
        }
    }
    
    return out;
}


// maps what user might type to exact subject code
// cs -> C S
// CS -> C S
static wxString NormalizeSubject(const wxString& subject)
{
    
    // Left side is what user might type
    // Right side is what banner needs
    static const std::map<wxString, wxString> aliases =
    {
        {"CS", "C S"},
        {"COMPSCI", "C S"},
        {"AS", "A S"},
        {"AT", "A T"},
        {"CJ", "C J"},
        {"CI", "C I"},
        {"ES", "E S"},
        {"GS", "G S"},
        {"PA", "P A"},
        {"PE", "P E"},
        {"PH", "P H"},
        {"PS", "P S"},
        {"RC", "R C"},
        {"RE", "R E"},
        {"RM", "R M"},
        {"SD", "S D"},
        {"SW", "S W"},
        {"US", "U S"},
    };
    
    
    // Removes spaces so stuff like "Comp Sci" still returns C S
    wxString key = subject;
    key.Replace(" ", "");
    
    // find() returns the match or aliases.end() if isn't one
    auto it = aliases.find(key);
    
    // if found a match, return banner code
    if (it != aliases.end())
    {
        return it->second;
    }

    return subject;
}


// Sends one request and remembers what to do when it finishes
void SchoolApi::Send(const wxString& url, Callback onOk, Callback onFail, const wxString& postBody)
{
    // Saves what do to next so OnState can find it later
    m_onOk = onOk;
    m_onFail = onFail;
    
    // Create the request from our session
    // "this" means deliver the result events to this object
    m_req = m_session.CreateRequest(this, url);
    
    // If a body was supplied, turn this into a POST
    // Otherwise its a GET
    if (!postBody.empty())
    {
        m_req.SetMethod("POST");
        
        // Second arguement is the Content-Type header
        // Tells the server the body is form data like key=value&key2=value2
        m_req.SetData(postBody, "application/x-www-form-urlencoded");
    }
    
    // This returns immediately
    // OnState gets called when something changes
    m_req.Start();
}


// wxWidgets calls this as the request progresses
void SchoolApi::OnState(wxWebRequestEvent& evt)
{
    switch (evt.GetState())
    {
        case wxWebRequest::State_Completed:
        {
            //Copy the callback into a local variable
            Callback ok = m_onOk;
            
            if (ok)
            {
                // Run the success code
                // GetResponse().AsString() will return:
                // HTML for the first GET
                // JSON for the second GET
                ok(true, evt.GetResponse().AsString());
            }
            break;
        }
        // Network error
        case wxWebRequest::State_Failed:
        // Server asked for login
        case wxWebRequest::State_Unauthorized:
        // The request was cancelled
        case wxWebRequest::State_Cancelled:
        {
            // Copy the callback into a local variable
            Callback fail = m_onFail;
            if (fail)
            {
                // Run the fail code
                fail(false, evt.GetErrorDescription());
            }
            break;
        }
        default:
        {
            break;
        }
    }
}


void SchoolApi::FetchPage(const wxString& url, int offset, const SearchResult& soFar, SearchCallback done, Callback fail) {
    wxString searchURL = url + "&pageOffset=" + std::to_string(offset) + "&pageMaxSize=" + std::to_string(500);

    Send(searchURL,

        // Runs if step 2 was success
        // Parse the body
        [=](bool, const wxString& responseBody)
        {
            // wxString -> UTF-8
            // JSON library works in UTF-8
            std::string jsonText = std::string(responseBody.utf8_str());

            SearchResult result;
            std::string errorMessage;


            // Parse failure, log the reason, tell callers it fail
            if (!ParseSearchResult(jsonText, result, errorMessage))
            {
                wxLogDebug("Could not parse classes: %s", wxString::FromUTF8(errorMessage.c_str()));
                done(false, SearchResult());
                return;
            }

            // Banner said search failed
            if (!result.success)
            {
                //wxLogDebug("Banner reported failure for %s %s", subject, courseNumber);
                done(false, SearchResult());
                return;
            }

            SearchResult merged = soFar;
            size_t pageCount = 0;

            for (const std::pair<const Class, std::vector<Course>>& cls : result.sections) {
                std::vector<Course>& sections = merged.sections[cls.first];
                sections.insert(sections.end(), cls.second.begin(), cls.second.end());
                pageCount += cls.second.size();
            }

            merged.success = true;
            merged.totalCount = result.totalCount;

            int nextOffset = offset + 500;

            if (pageCount == 0 || nextOffset >= result.totalCount) done(true, merged);
            else FetchPage(url, nextOffset, merged, done, fail);
            // Handing parsed sections back to whoever called
        },

        // If step 2 fails, tell the GUI
        fail);
}


// The POST, GET, parse, call done
void SchoolApi::RunSearch(const wxString& term, const wxString& subject, const wxString& courseNumber, SearchCallback done, const wxString& campus, const wxString& instrMethod, const bool openSections)
{
    
    // Turning user typed subject into subject accepted by banner
    const wxString bannerSubject = NormalizeSubject(subject);
    
    // sessionID only needs to be the same input for the POST and the GET
    // doesn't actually need to be anything specific
    // getting the UTC pretty much makes sure that it wont be the same as any other
    // since identical timestamps down to the millisecond is very unlikely
    wxString sessionID = wxString::Format("%s%lld", wxString::FromUTF8("ab12c"),
            (long long)wxGetUTCTimeMillis().GetValue());
    
    // Every failure reports the same way
    // Defined once so I dont have to repeat for each step
    auto fail = [done](bool, const wxString& errorText)
    {
        wxLogDebug("Banner request failed: %s", errorText);
        done(false, SearchResult());
    };
    
    // [=] in each lambda essentially means "copy the variables I use into this piece of code so it can use them later"
        
    // Step 1: POST the term
    Send(kBase + "term/search?mode=search",
                 
    // Runs if step 1 was successful
        [=](bool, const wxString&)
        {
                    
            // Step 2: GET the class data
            wxString url = kBase + "searchResults/searchResults"
                    "?uniqueSessionId=" + sessionID +
                    "&txt_term=" + UrlEncode(term) +
                    "&txt_subject=" + UrlEncode(bannerSubject) +
                    "&txt_courseNumber=" + UrlEncode(courseNumber) +
                    "&startDatepicker="
                    "&endDatepicker="
                    "&sortColumn=subjectDescription"
                    "&sortDirection=asc";
                
        
            // Adding instructional method if one was provided
            if(!instrMethod.empty())
            {
                url += "&txt_instructionalMethod=" + UrlEncode(instrMethod);
            }
            // Adding the only open sections constraint if sent as true
            if(openSections)
            {
                url += "&chk_open_only=true";
            }
            // Adding campus is one was provided
            if(!campus.empty())
            {
                url+= "&txt_campus=" + UrlEncode(campus);
            }
            
            FetchPage(url, 0, SearchResult(), done, fail);
            
        },
         
    // If step 1 fails, tell the GUI
    fail,
    // The POST body (non-empty, so it's a POST)
    "term=" + UrlEncode(term) + "&uniqueSessionId=" + sessionID);
}


// Fetches all sections, passed along whole
void SchoolApi::FetchSections(const wxString& term, const wxString& subject, const wxString& courseNumber, const wxString& campus, const wxString& instrMethod, const bool openSections)
{
    // empty subject: search by course number alone
    RunSearch(term, subject, courseNumber, [](bool ok, const SearchResult& result)
    {
        wxTheApp->QueueEvent(new SectionEvent(ok, result));
    }, campus, instrMethod, openSections);
}


void SchoolApi::SearchClass(const wxString& term, const wxString& subject, const wxString& courseNumber, std::function<void(bool ok, const Class& srch)> done, std::unordered_map<Class, Class>& linked) {
    RunSearch(term, subject, courseNumber, 
        [courseNumber, done, &linked](bool ok, const SearchResult& res) {
            if (ok && res.success && res.totalCount != 0 && !res.sections.empty()) {
                if (res.sections.size() == 1) {
                    done(true, res.sections.begin()->first);
                } else if (res.sections.size() == 2) {
                    if (res.sections.begin()->second[0].credits == 0) {
                        linked[std::next(res.sections.begin())->first] = res.sections.begin()->first;
                        done(true, std::next(res.sections.begin())->first);
                    } else {
                        linked[res.sections.begin()->first] = std::next(res.sections.begin())->first;
                        done(true, res.sections.begin()->first);
                    }
                } else {
                    done(false, Class());
                }
                return;
            } else done(false, Class());
        }
    );
}


// Fetching the sections for a list of classes
// Only really gonna be used by the algorithm I think, maybe the poller
// openOnly for fetching only the open sections
void SchoolApi::FetchSectionsForClasses(const wxString& term, const std::vector<Class>& wanted, ClassSectionsCallback done, bool openOnly, const wxString& campus)
{
    
    // Making a comma separated list of distinct subjects
    // std::set only keeps one copy of each value, skips repeat subjects
    std::set<wxString> seen;
    wxString subjects;
    
    // Always loopin through
    for (const Class& c : wanted)
    {
        const wxString subject = NormalizeSubject(c.subject);
        
        
        // set.insert() returns a pair
        // .second is true if the value was new, false if it was already there
        if(seen.insert(subject).second)
        {
            // Putting commas between subjects
            if(!subjects.empty())
            {
                subjects += ",";
            }
            
            subjects += subject;
        }
    }
    
    // Nothing was asked for, so it worked, but no sections
    if (subjects.empty())
    {
        done(true, ClassSections());
        return;
    }
    
    // Course number empty - every sections in those subjects
    // lambda runs when response arrives
    RunSearch(term, subjects, "", [wanted, done](bool ok, const SearchResult& result)
    {
        // request failed so returns empty map
        if(!ok)
        {
            done(false, ClassSections());
            return;
        }
        
        // Fewer sections than Banner reports means the response was cut short
        size_t received = 0;
        for (const auto& entry : result.sections)
        {
            // entry.first is the Class key
            // entry.second is the vector of courses
            // only need the vectors size here
            received += entry.second.size();
        }
        wxLogDebug("Banner totalCount=%d, received=%zu", result.totalCount, received);
        
        // failing is safer than returning an incomplete list
        if((size_t)result.totalCount > received)
        {
            done(false, ClassSections());
            return;
        }
        
        
        ClassSections out;
        
        // Every wanted class gets a key, with an empty vector if nothing matched
        for (const Class& c : wanted)
        {
            // find() returns end() when the key isn't there
            auto found = result.sections.find(c);
            if (found != result.sections.end())
            {
                // building an entry in the map
                // if the key is already in the map, does nothing
                out.emplace(c, found->second);
            }
            else
            {
                // Class not in the result, still add the key
                // paired with an empty vector
                out.emplace(c, std::vector<Course>{});
            }
        }
        // giving the finished map to whoever called FetchSectionsForClasses
        done(true, out);
    }, campus, "", openOnly);
}
