//  ntfy.cpp
//

#include "ntfy.h"
#include <wx/config.h>
#include <random>
#include <string_view>

namespace
{
    // Key under which topic name is stored in config
    const char* const topicConfigKey = "ntfyTopic";

    // Generating topic name, 8 char long, random from alphabet
    wxString GenerateTopic(size_t length = 8)
    {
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

    // Returning the saved topic, or creating and saving one on first run
    wxString LoadOrCreateTopic()
    {
        // returns applications default config object, creating it on first use
        wxConfigBase* config = wxConfig::Get();
        
        // Reads string at topicConfigKey
        wxString saved = config->Read(topicConfigKey, "");
        // if topic name already saved, return saved
        if(!saved.empty())
        {
            return saved;
        }
        
        // No topic saved: generate new one and write it to config
        wxString freshTopic = GenerateTopic();
        config->Write(topicConfigKey, freshTopic);
        
        return freshTopic;
    }
}

Ntfy::Ntfy(const wxString& baseUrl) : topic(LoadOrCreateTopic()), serverUrl(baseUrl)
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
    wxWebRequest req = wxWebSession::GetDefault().CreateRequest(this, serverUrl + topic);
    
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
