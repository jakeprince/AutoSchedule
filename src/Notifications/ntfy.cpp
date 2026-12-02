//  ntfy.cpp
//

#include "ntfy.h"
#include "../app/app.h"

Ntfy::Ntfy(const wxString& baseUrl) : serverUrl(baseUrl)
{
}

void Ntfy::Send(const wxString& message)
{
    NtfyMessage msg;
    msg.message = message;
    Send(msg);
}

void Ntfy::Send(const NtfyMessage& msg)
{
    wxWebRequest req = wxWebSession::GetDefault().CreateRequest(this, serverUrl + wxGetApp().ntfyTopic);
    
    if(!req.IsOk())
    {
        return;
    }
    
    req.SetMethod("POST");
    
    if (!msg.title.empty())
    {
        req.SetHeader("Title", msg.title);
    }
    
    req.SetData(msg.message, "text/plain", wxConvUTF8);
    
    req.Start();
}
