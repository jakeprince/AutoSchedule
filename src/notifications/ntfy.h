//  ntfy.h

#pragma once

#include <wx/wx.h>
#include <wx/webrequest.h>
#include "../structures.h"

struct NtfyMessage
{
    wxString message;
    wxString title;
};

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
