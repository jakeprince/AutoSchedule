//  primal.h
//  

#pragma once

#include <wx/wx.h>
#include <wx/webrequest.h>

class PrimalConnect : public wxEvtHandler
{
public:
    
    PrimalConnect(const wxString& apiToken, const wxString& fromNumber) : token(apiToken), from(fromNumber)
    {
    }
        
    void Send(const wxString& to, const wxString& content);
    
    // Reads API token from .env
    static wxString LoadToken();
    
    // Reads from number from .env
    static wxString LoadFromNumber();
    
    // Storing users number
    static void SaveUserPhone(const wxString& input);
    
    // Retrieving users number
    static wxString LoadUserPhone();
    
    // Format users number
    static wxString FormatNumber(const wxString& input);
    
private:
    
    const wxString token;
    const wxString from;
};

