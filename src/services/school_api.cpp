// school_api.cpp
// Implementation of three-step Banner fetch

#include "school_api.h"
#include "../gui/dashboard.h"

// The start of every Banner url
static const wxString kBase = "https://bannerxe.appstate.edu/StudentRegistrationSsb/ssb/";

// Finds "NAME=value" inside the Cookie and returns just the value
static wxString ExtractCookieValue(const wxString& header, const wxString& name)
{
    wxString key = name + "=";
    int start = header.Find(key);
    if(start == wxNOT_FOUND)
    {
        return "";
    }
    
    //Skipping past the name
    start += key.length();
    
    // Value ends at ;
    size_t end = header.find(';', start);
    if(end == wxString::npos)
    {
        // Or ends at end of string
        end = header.length();
    }
    return header.Mid(start, end - start);
}

// Constructor
SchoolApi::SchoolApi()
{
    // Whenever we request state changes, call OnState function
    Bind(wxEVT_WEBREQUEST_STATE, &SchoolApi::OnState, this);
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
            
            // Save the cookie header so later steps can read it
            // Set-Cookie contains our JSESSIONID
            wxString cookieHeader = evt.GetResponse().GetHeader("Set-Cookie");
            if(!cookieHeader.empty())
            {
                m_setCookie = cookieHeader;
            }
            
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
        // Dont need an action for Active
    }
}

void SchoolApi::FetchClasses(const wxString& term, const wxString& courseNumber, ClassesCallback done)
{
    // Old one wasn't working?
    // This one works? idk
    // idk why this works
    wxString sessionID = wxString::Format("%s%lld",
            wxString::FromUTF8("ab12c"),   // any short random-ish prefix
            (long long)wxGetUTCTimeMillis().GetValue());
    
    // Every failure reports the same way
    // Defined once so I dont have to repeat for each step
    auto fail = [done](bool, const wxString& errorText)
    {
        done(false, SearchResult(), errorText);
    };
    
    // [=] in each lambda essentially means "copy the variables I use into this piece of code so it can use them later"
    
    // Step 1: GET to receive the session cookie
    Send(kBase + "term/search",
         
         // Runs if step 1 was successful
         // We ignore everything but the cookie, can change that later if need be
         [=](bool, const wxString&)
         {
        
            // Step 2: POST the term
            // Will probably change this so it mirrors what worked in Postman
            Send(kBase + "term/search?mode=search",
                 
                 // Runs if step 2 was successful
                 [=](bool, const wxString&)
                 {
                
                    // TEMPORARILY COMMENTED OUT
                    //wxString sessionID = ExtractCookieValue(m_setCookie, "JSESSIONID");
                    
                    
                    // Step 3: GET the class data
                    // Gotta add the session ID
                    wxString url = kBase + "searchResults/searchResults"
                                "?uniqueSessionId=" + sessionID +
                                "&pageMaxSize=500"
                                "&txt_term=" + term +
                                "&txt_courseNumber=" + courseNumber +
                                "&startDatepicker="
                                "&endDatepicker="
                                "&pageOffset=0"
                                "&sortColumn=subjectDescription"
                                "&sortDirection=asc";
                
                  
                    Send(url,

                        
                         
                        // Runs if step 3 was success
                        // Parse the body
                        [=](bool, const wxString& responseBody)
                        {
                            // wxString -> UTF-8
                            // JSON library works in UTF-*
                            std::string jsonText = std::string(responseBody.utf8_str());
                            
                            SearchResult result;
                            std::string errorMessage;
                            
                            // Parse failures sent to GUI
                            if (!ParseSearchResult(jsonText, result, errorMessage))
                            {
                                done(false, SearchResult(), wxString::FromUTF8(errorMessage.c_str()));
                                return;
                            }
                            done(true, result, "");
                        },
                        
                         // If step 3 fails, tell the GUI
                    fail);
                },
                 // If step 2 fails, tell the GUI
                 fail,
                 // The POST body (non-empty, so it's a POST)
                 "term=" + term + "&uniqueSessionId=" + sessionID);
    },
         // If step 1 fails, tell the GUI
         fail);
}
