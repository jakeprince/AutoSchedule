//  ntfy.h

/* Notes:
Only needs a simple POST to a "topic" over HTTP
Errors are invisible right now, add <functional> and callbacks in order to show errors
Can add tags, priority, and more later
 */

#pragma once

#include <wx/wx.h>
#include <wx/webrequest.h>
#include "../structures.h"

struct NtfyMessage
{
    wxString message;
    wxString title;
};

// wxEventHandler because wxWebRequest returns an event
class Ntfy : public wxEvtHandler
{
public:
    
    explicit Ntfy(Settings& settings, const wxString& baseUrl = "https://ntfy.sh/");
    
    static wxString GenerateTopic();
    
    void Send(const NtfyMessage& msg);
    void Send(const wxString& message);
    
private:
    Settings& settings;
    wxString serverUrl;
};
