// school_api.h
// Declares a class that talks to Banner and reports back to the GUI

#pragma once
#include <wx/wx.h>
#include <wx/webrequest.h>

//std::function, which lets us store code to run later
#include <functional>
#include "parsing.h"


// Event for when a FetchClasses call finishes
// Any part of the app can listen with a bind
class ClassesEvent;
wxDECLARE_EVENT(EVT_CLASSES_LOADED, ClassesEvent);

class ClassesEvent : public wxEvent
{
public:
    // 0 is the event id, don't need one so 0
    ClassesEvent(bool ok, const SearchResult& result) : wxEvent(0, EVT_CLASSES_LOADED), isOk(ok), searchResult(result){}
    
    // This gets called when wx needs a copy of the event
    // override makes the compiler check we matched the base class's signature
    wxEvent* Clone() const override { return new ClassesEvent(*this);}
    
    // Getters so listeners can access and read the data
    bool Ok() const {return isOk;}
    const SearchResult& Result() const { return searchResult;}
private:
    bool isOk;
    SearchResult searchResult;
};


// Use wxEvtHandler because wxWebRequest delivers its results as events
class SchoolApi : public wxEvtHandler
{
public:
    // Use internally between the request steps (Send/OnState)
    // ok   - true if everything worked, false if something failed
    // text -  JSON class data on success, or error message on failure
    using Callback = std::function<void(bool ok, const wxString& text)>;
    
    // Sets up event handler
    SchoolApi();
    
    // What the GUI calls
    // Removed the callback
    // Returns immediately
    // When all steps finish, an EVT_CLASSES_LOADED event is posted
    void FetchClasses(const wxString& term, const wxString& courseNumber);
    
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
    
    // Code ro run wen current request finishes
    Callback m_onOk;
    Callback m_onFail;
};
