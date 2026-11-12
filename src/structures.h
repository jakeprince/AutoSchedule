#pragma once

#include <wx/string.h>
#include <wx/datetime.h>
#include <wx/arrstr.h>
#include <vector>

struct Meeting {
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
	wxString crn = "";
	wxString modality = ""; // In-Person, Hybrid, Online
	wxString instructor = "";
	wxString campus = "";

	wxString section = "";

	int credits = -1;
	int maxEnrollment = -1;
	int enrollment = -1;
	int seatsAvailable = -1;
	bool open = false;

	std::vector<Meeting> meetings = {};

	Course() {}

	Course(const wxString& title, const wxString& number, const wxString& subject, std::vector<Meeting> meetings = {}) :
		title(title), number(number), subject(subject), meetings(std::move(meetings)) {}

	Course(
		const wxString& title, const wxString& number, const wxString& subject, const wxString& crn,
		const wxString& modality, const wxString& instructor, const wxString& campus, const wxString& section,
		int credits, int maxEnrollment, int enrollment, int seatsAvailable, bool open, std::vector<Meeting> meetings) :
		title(title), number(number), subject(subject), crn(crn), modality(modality), instructor(instructor), campus(campus),
		section(section), credits(credits), maxEnrollment(maxEnrollment), enrollment(enrollment),
		seatsAvailable(seatsAvailable), open(open), meetings(std::move(meetings)) {}
};

struct Prefs {
	wxDateTime startTime;
	wxDateTime endTime;
	wxArrayString bannedProfs;
	wxString campus; // Either Boone, Hickory, or Online
	bool modalities[3]; // 0: In-Person, 1: Hybrid, 2: Online
	bool days[5]; // 0: Monday, 1: Tuesday, 2: Wednesday, 3: Thursday, 4: Friday
	int numClasses;
	int minCredits;
	int maxCredits;
	std::vector<Course> classes; // Already registered classes
};