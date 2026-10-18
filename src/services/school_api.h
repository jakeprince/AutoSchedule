// school_api.h
// Declares a class that talks to Banner and reports back to the GUI

#pragma once
#include <wx/wx.h>
#include <wx/webrequest.h>

//std::function, which lets us store code to run later
#include <functional>

#include "parsing.h"


// Use wxEvtHandler because wxWebRequest delivers its results as events
class SchoolApi : public wxEvtHandler
{
public:
    // Use internally between the request steps (Send/OnState)
    // ok   - true if everything worked, false if something failed
    // text -  JSON class data on success, or error message on failure
    using Callback = std::function<void(bool ok, const wxString& text)>;
    
    
    // Use when reporting back to GUI
    // ok     - true if the data was fetched and parsed
    // result - the parsed classes (empty if ok is false)
    // error  - message to show user if ok is false
    using ClassesCallback = std::function<void(bool ok, const SearchResult& result, const wxString& error)>;
    
    // Sets up event handler
    SchoolApi();
    
    // What the GUI calls
    // Returns immediately, done is called later when API steps finish
    void FetchClasses(const wxString& term, const wxString& courseNumber, ClassesCallback done);
    
private:
    // Sends ONE request (GET, or POST if postBody is non-empty)
    // url      - where to send
    // onOk     - code to run if request successfull
    // onFail   - code to run if request failed
    // postBody - "input" info for a POST. Leave empty for a GET
    void Send(const wxString& url, Callback onOk, Callback onFail, const wxString& postBody = "");
    
    // wxWidgets calls this automatically whenever the request changes state
    // (started, completed, failed, ... etc.)
    void OnState(wxWebRequestEvent& evt);
    
    //Hold cookies
    wxWebSession m_session = wxWebSession::New();
    
    //Keeps current request alive
    wxWebRequest m_req;
    
    wxString m_setCookie; 
    
    // Code ro run wen current request finishes
    Callback m_onOk;
    Callback m_onFail;
};
