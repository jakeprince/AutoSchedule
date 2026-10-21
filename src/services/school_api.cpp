// school_api.cpp
// Implementation of three-step Banner fetch

#include "school_api.h"
#include "../gui/dashboard.h"

// The start of every Banner url
static const wxString kBase = "https://bannerxe.appstate.edu/StudentRegistrationSsb/ssb/";

// Removed ExtractCookieValue() since we no longer need the cookie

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
            
            // removed the saving of the cookie since not necessary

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

void SchoolApi::FetchClasses(const wxString& term, const wxString& courseNumber, ClassesCallback done)
{
    // sessionID only needs to be the same input for the POST and the GET
    // doesn't actually need to be anything specific
    // getting the UTC pretty much makes sure that it wont be the same as any other
    // since identical timestamps down to the millisecond is very unlikely
    
    // This eleminates the need for the first GET we were using
    wxString sessionID = wxString::Format("%s%lld", wxString::FromUTF8("ab12c"),
            (long long)wxGetUTCTimeMillis().GetValue());
    
    // Every failure reports the same way
    // Defined once so I dont have to repeat for each step
    auto fail = [done](bool, const wxString& errorText)
    {
        done(false, SearchResult(), errorText);
    };
    
    // [=] in each lambda essentially means "copy the variables I use into this piece of code so it can use them later"
        
    // Step 1: POST the term
    Send(kBase + "term/search?mode=search",
                 
    // Runs if step 2 was successful
        [=](bool, const wxString&)
        {
                    
            // Step 2: GET the class data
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
                         
                // Runs if step 2 was success
                // Parse the body
                [=](bool, const wxString& responseBody)
                {
                    // wxString -> UTF-8
                    // JSON library works in UTF-8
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
                 
            // If step 2 fails, tell the GUI
            fail);
        },
         
    // If step 1 fails, tell the GUI
    fail,
    // The POST body (non-empty, so it's a POST)
    "term=" + term + "&uniqueSessionId=" + sessionID);
}
