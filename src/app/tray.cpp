#include "tray.h"
#include "gui/dashboard.h"
#include <wx/artprov.h>
#include <wx/menu.h>

Tray::Tray(Dashboard* frame) : window(frame)
{
	SetIcon(wxArtProvider::GetIcon(wxART_INFORMATION, wxART_OTHER, wxSize(16, 16)), "AutoSchedule");

	Bind(wxEVT_MENU, &Tray::OnRestore, this, ID_Restore);
	Bind(wxEVT_MENU, &Tray::OnExit, this, ID_ExitTray);
}

wxMenu* Tray::CreatePopupMenu()
{
	wxMenu* menu = new wxMenu;
	menu->Append(ID_Restore, "Open Dashboard");
	menu->AppendSeparator();
	menu->Append(ID_ExitTray, "Exit");
	return menu;
}

void Tray::OnRestore(wxCommandEvent&) 
{
	window->Show();
	window->Restore();
	window->Raise();
}

void Tray::OnExit(wxCommandEvent&)
{
	window->Close(true);
}