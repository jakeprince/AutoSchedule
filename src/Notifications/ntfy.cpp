//  ntfy.cpp
//

#include "ntfy.h"
#include "../app/app.h"
#include <random>
#include <string_view>
#include <string>

Ntfy::Ntfy(Settings& s, const wxString& baseUrl) : settings(s), serverUrl(baseUrl)
{
}


// Generating topic name, 8 char long, random from alphabet
wxString Ntfy::GenerateTopic()
{
    size_t length = 8;
    const std::string_view alphabet = "abcdefghijklmnopqrstuvwxyz0123456789";
    
    std::random_device rando;
    std::uniform_int_distribution<size_t> pick(0, alphabet.size() - 1);
    
    wxString topic;
    for(size_t i = 0; i < length; ++i)
    {
        topic += alphabet[pick(rando)];
    }
    return topic;
}

void Ntfy::Send(const wxString& message)
{
    NtfyMessage msg;
    msg.message = message;
    Send(msg);
}

void Ntfy::Send(const NtfyMessage& msg)
{
    wxWebRequest req = wxWebSession::GetDefault().CreateRequest(this, serverUrl + settings.ntfyTopic);
    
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
