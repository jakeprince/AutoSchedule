#pragma once
#include <wx/taskbar.h>


// Forward declaration avoids include overhead
class Dashboard;

class Tray : public wxTaskBarIcon
{
public:
	Tray(Dashboard* frame);

protected:
	wxMenu* CreatePopupMenu() override;

private:
	void OnRestore(wxCommandEvent& event);
	void OnExit(wxCommandEvent& event);

	Dashboard* window;

	enum {
		ID_Restore = 50,
		ID_ExitTray = 51
	};
};