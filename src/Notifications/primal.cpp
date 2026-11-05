//  primal.cpp
//

#include "primal.h"
#include <wx/config.h>
#include <nlohmann/json.hpp>

// Needed for reading from .env
#include <wx/filename.h>
#include <wx/stdpaths.h>
#include <wx/textfile.h>

namespace
{
    // Returns the local config file
    wxConfigBase& Config()
    {
        return *wxConfigBase::Get();
    }

    // Looks up a value from .env based on key
    // Empty string if key is missing
    wxString ReadEnvValue(const wxString& key)
    {
        
        wxFileName envFile(wxStandardPaths::Get().GetResourcesDir(), ".env");
        
        wxTextFile file;
        if (!file.Open(envFile.GetFullPath()))
        {
            return wxString();
        }
        
        const wxString prefix = key + "=";
        
        for (size_t i = 0; i < file.GetLineCount(); i++)
        {
            wxString line = file.GetLine(i).Trim(false).Trim(true);
            
            if (line.StartsWith(prefix))
            {
                return line.Mid(prefix.length()).Trim(false).Trim(true);
            }
        }
        
        return wxString();
    }
}

void PrimalConnect::Send(const wxString& to, const wxString& text)
{
    nlohmann::json json =
    {
            {"from", from.utf8_string()},
            {"to",   to.utf8_string()},
            {"text", text.utf8_string()}
    };

    const std::string body = json.dump();
    
    wxWebRequest req = wxWebSession::GetDefault().CreateRequest(this, "https://app.primalconnect.com/api/sms");
    
    req.SetMethod("POST");
    
    req.SetHeader("token", token);
    
    req.SetData(wxString::FromUTF8(body), "application/json", wxConvUTF8);

    req.Start();
}
 
// Reads api token from .env
wxString PrimalConnect::LoadToken()
{
    return ReadEnvValue("PRIMAL_TOKEN");
}

// Reads from number from .env
wxString PrimalConnect::LoadFromNumber()
{
    return FormatNumber(ReadEnvValue("PRIMAL_FROM"));
}

// Writes the user number into config
void PrimalConnect::SaveUserPhone(const wxString& input)
{
    const wxString number = FormatNumber(input);
    
    Config().Write("/Primal/UserPhone", number);
    
    Config().Flush();
}

// Reading user phone number from config file
wxString PrimalConnect::LoadUserPhone()
{
    return Config().Read("/Primal/UserPhone", wxString());
}

// format input to 10 digit phone number like:
// +1(012)345-6789 -> 0123456789
wxString PrimalConnect::FormatNumber(const wxString& input)
{
    wxString out;
    
    // Removing extra chars
    for (wxUniChar c : input)
    {
        if (c >= '0' && c <= '9')
        {
            out << c;
        }
    }
    
    if (out.length() == 11 && out[0] == '1')
    {
        // Keeps digits after the first
        out = out.Mid(1);
    }
    
    if (out.length() == 10)
    {
        return out;
    }
    else
    {
        return wxString();
    }
}
