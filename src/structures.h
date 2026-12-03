#pragma once

#include <wx/string.h>
#include <wx/datetime.h>
#include <wx/arrstr.h>
#include <vector>
#include <wx/hashmap.h>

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

	bool operator==(const Course& other) const {
		if (crn != "" && other.crn != "") return crn == other.crn;
		else return (subject == other.subject) && (number == other.number) && (title == other.title);
	}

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

struct Class {
	wxString title;
	wxString number;
	wxString subject;

	bool operator==(const Class& other) const {
		return (subject == other.subject) && (number == other.number) && (title == other.title);
	}
};

namespace std {
	template <>
	struct hash<Class> {
		size_t operator()(const Class& c) const {
			size_t seed = wxStringHash{}(c.subject);
			// Boost hash combine
			seed ^= wxStringHash{}(c.number) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
			seed ^= wxStringHash{}(c.title) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
			return seed;
		}
	};
}

struct Prefs
{
	int startTime;
	int endTime;
	wxArrayString bannedProfs;
	wxString campus; // MC - Boone, ONL - Online, HKY - Hickory
    
    /* Modalities:
     01 - Face to Face
     05 - Online Asynchronous
     06 - Online Synchronous
     09 - Hybrid Primarily Online
     10 - Hybrid Primarily Face to Face */
    bool modalities[11];
    
	bool days[5]; // 0: Monday, 1: Tuesday, 2: Wednesday, 3: Thursday, 4: Friday
	int numClasses;
	int minCredits;
	int maxCredits;
	std::vector<Course> classes; // Already registered classes
};


struct Settings {
	bool ntfyEnabled;
	wxString ntfyTopic;
	size_t maxArrangements;
	size_t maxSchedules;
};
