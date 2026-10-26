// school_api.cpp
// Implementation of two-step Banner fetch

#include "school_api.h"
#include "../gui/dashboard.h"

// The start of every Banner url
static const wxString kBase = "https://bannerxe.appstate.edu/StudentRegistrationSsb/ssb/";

// Creates the EVT_CLASSES_LOADED object that header declared
// Don't add this anywhere else
wxDEFINE_EVENT(EVT_CLASSES_LOADED, ClassesEvent);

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

void SchoolApi::FetchClasses(const wxString& term, const wxString& courseNumber)
{
    // sessionID only needs to be the same input for the POST and the GET
    // doesn't actually need to be anything specific
    // getting the UTC pretty much makes sure that it wont be the same as any other
    // since identical timestamps down to the millisecond is very unlikely
    wxString sessionID = wxString::Format("%s%lld", wxString::FromUTF8("ab12c"),
            (long long)wxGetUTCTimeMillis().GetValue());
    
    // Every failure reports the same way
    // Defined once so I dont have to repeat for each step
    // Error text no longer travels in the event, so have to log it
    auto fail = [](bool, const wxString& errorText)
    {
        wxLogDebug("Banner request failed: %s", errorText);
        
        // QueueEvent gives the event to wx to deliver later on main thread
        // wxTheApp comes from <wx/app.h> which is in <wx/wx.h>
        // wxTheApp is the app.cpp
        wxTheApp->QueueEvent(new ClassesEvent(false, SearchResult()));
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
                    "&pageMaxSize=500"
                    "&txt_term=" + term +
                    "&text_subject=" + "" + // "" is where subject will go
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
                            
                    // Parse failure, log the reason, tell listeners of fail
                    if (!ParseSearchResult(jsonText, result, errorMessage))
                    {
                        wxLogDebug("Could not parse classes: %s", wxString::FromUTF8(errorMessage.c_str()));
                        wxTheApp->QueueEvent(new ClassesEvent(false, SearchResult()));
                        return;
                    }
                    // Broadcast the success and the parsed classes
                    // Every listener bound to EVT_CLASSES_LOADED gets its own copy of this event, cause of clone
                    wxTheApp->QueueEvent(new ClassesEvent(true, result));
                },
                 
            // If step 2 fails, tell the GUI
            fail);
        },
         
    // If step 1 fails, tell the GUI
    fail,
    // The POST body (non-empty, so it's a POST)
    "term=" + term + "&uniqueSessionId=" + sessionID);
}
