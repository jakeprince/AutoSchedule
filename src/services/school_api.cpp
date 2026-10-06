// school_api.cpp
// Implementation of three-step Banner fetch

#include "school_api.h"

// The start of every Banner url
static const wxString kBase =     "https://bannerxe.appstate.edu/StudentRegistrationSsb/ssb/";

// Constructor
school_api::school_api()
{
    // Whenever we request state changes, call OnState function
    Bind(wxEVT_WEBREQUEST_STATE, &school_api::OnState, this);
}

// Sends one request and remembers what to do when it finishes
void school_api::Send(const wxString& url, Callback onOk, Callback onFail, const wxString& postBody)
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
        // Tells the server the body is form data like key=valie&key2=value2
        m_req.SetData(postBody, "application/x-www-form-urlencoded");
    }
    
    // This returns immediately
    // OnState gets called when something changes
    m_rer.Start();
}

// wxWidgets calls this as the request progresses
void school_api::OnState(wxWebRequestEvent& evt)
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
        case wxWebRequest::State_Authorized:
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

void school_api::FetchClasses(const wxString& term, Callback done)
{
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
                
                // Step 3: GET the class data
                wxString url = kBase + "searchResults/searchResults?pageMaxSize=500&txt_term=" + term + "&stateDatepicker=&endDatepicker=&pageOFFset=0&sortColumn=subjectDescription&sortDirection=asc";
                
                // Success and failure both go straight to done
                // The ok flag tells the GUI which one happened
                Send(url, done, done);
            },
                 // If step 2 fails, tell the GUI
                 done,
                 // The POST body (non-empty, so it's a POST)
                 "term=" + term);
    },
         // If step 1 fails, tell the GUI
         done);
}
