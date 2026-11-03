#pragma once

#include <vector>

struct Meet {
	int day;
	int start;
	int end;
	wxString building;
	wxString room;
};

struct Course {
	wxString title;
	wxString number;
	wxString subject;
	std::vector<Meet> meetings;
};