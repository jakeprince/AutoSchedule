// school_api.h
// Declares a class that talks to Banner and reports back to the GUI

#pragma once
#include <wx/wx.h>
#include <wx/webrequest.h>
#include <functional>
#include "parsing.h"
#include "structures.h"
#include <vector>
#include <set>


// Events used cause now any part of app can listen with a bind
// Event for when a FetchSections event completes
class SectionEvent;
wxDECLARE_EVENT(EVT_SECTION_LOADED, SectionEvent);

class SectionEvent : public wxEvent
{
public:

    SectionEvent(bool ok, const SearchResult& result) : wxEvent(0, EVT_SECTION_LOADED), isOk(ok), searchResult(result){}
    
    // This gets called when wx needs a copy of the event
    // override makes the compiler check we matched the base class's signature
    wxEvent* Clone() const override { return new SectionEvent(*this);}
    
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
    
    using ClassSections = std::unordered_map<Class, std::vector<Course>>;
    using ClassSectionsCallback = std::function<void(bool ok, const ClassSections& sections)>;
    
    void FetchSectionsForClasses(const wxString& term, const std::vector<Class>& wanted, ClassSectionsCallback done, bool openOnly = false, const wxString& campus = "");
    
    // Sets up event handler
    SchoolApi();
    
    // Fetches sections for classes already registered for
    void FetchSections(const wxString& term, const wxString& subject, const wxString& courseNumber, const wxString& campus = "", const wxString& instrMethod = "", bool openSections = false);
    void SearchClass(const wxString& term, const wxString& subject, const wxString& courseNumber, std::function<void(bool ok, const Class& srch)> done, std::unordered_map<Class, Class>& linked);
    
private:
    
    // Called when search finishes
    using SearchCallback = std::function<void(bool ok, const SearchResult& result)>;
    
    // The shared two-step flow
    // Post, Get, the parse
    // Pass empty subject to search by course number alone
    void RunSearch(const wxString& term, const wxString& subject, const wxString& courseNumber, SearchCallback done, const wxString& campus = "", const wxString& instrMethod = "" , bool openSections = false);
    
    // Sends ONE request (GET, or POST if postBody is non-empty)
    // url      - where to send
    // onOk     - code to run if request successfull
    // onFail   - code to run if request failed
    // postBody - "input" info for a POST. Leave empty for a GET
    void Send(const wxString& url, Callback onOk, Callback onFail, const wxString& postBody = "");
    
    // wxWidgets calls this automatically whenever the request changes state
    // (started, completed, failed, ... etc.)
    void OnState(wxWebRequestEvent& evt);
    

    void FetchPage(const wxString& url, int offset, const SearchResult& soFar, SearchCallback done, Callback fail);

    //Hold cookies
    wxWebSession m_session = wxWebSession::New();
    
    //Keeps current request alive
    wxWebRequest m_req;
    
    // Code ro run wen current request finishes
    Callback m_onOk;
    Callback m_onFail;
};
