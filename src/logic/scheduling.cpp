#include "scheduling.h"

std::vector<std::vector<std::vector<Course>>> generateSchedules(std::unordered_map<Class, std::vector<Course>> sections, std::vector<std::pair<int, std::vector<Class>>> priorities, Prefs preferences, int numSchedules, int maxArrangements, std::unordered_map<Class, Class> linked) {
	sections = filterPreferences(sections, preferences);

	std::vector<std::vector<std::vector<Course>>> schedules;

	int minSum = 0, maxSum = 0;
	for (std::pair<int, std::vector<Class>> group : priorities) {
		int num = group.first;
		minSum += (num * (num + 1)) / 2;
		int end = group.second.size();
		int start = (end - (num - 1));
		maxSum += ((end - start) + 1) * (start + end) / 2;
	}

	for (int i = minSum; i <= maxSum; i++) {
		std::vector<std::vector<Class>> generated;
		search(0, priorities.size(), 0, i, 1, 0, priorities, {}, generated);
		
		for (const std::vector<Class>& sched : generated) {
			std::vector<Class> temp = sched;

			for (const Class& cls : sched) {
				auto link = linked.find(cls);
				if (link != linked.end()) {
					temp.push_back(link->second);
				}
			}

			std::vector<std::vector<Course>> arrangements;
			sectionArrangements(0, temp.size(), sections, temp, {}, arrangements, maxArrangements);
			if (!arrangements.empty()) schedules.push_back(arrangements);
		}
		if (schedules.size() >= numSchedules) return schedules;
	}

	return schedules;
}


void search(int groupInd, const int& numGroups, int sum, const int& targetSum, int slot, int index, const std::vector<std::pair<int, 
			std::vector<Class>>>& priorities, std::vector<Class> chosen, std::vector<std::vector<Class>>& generated) {
	if (groupInd == numGroups) {
		if (sum == targetSum) generated.push_back(chosen);
		return;
	}

	if (slot > priorities[groupInd].first) { 
		search(groupInd + 1, numGroups, sum, targetSum, 1, 0, priorities, chosen, generated);
		return;
	}

	if (sum >= targetSum) return;

	for (int i = index; i < priorities[groupInd].second.size(); i++) {
		chosen.push_back(priorities[groupInd].second[i]);
		search(groupInd, numGroups, sum + i + 1, targetSum, slot + 1, i + 1, priorities, chosen, generated);
		chosen.pop_back();
	}
}


void sectionArrangements(int classInd, const int& numClasses, const std::unordered_map<Class, std::vector<Course>>& sections, 
						 const std::vector<Class>& classes, std::vector<Course> chosen, std::vector<std::vector<Course>>& schedules, const int& max) {
	if (classInd == numClasses) {
		schedules.push_back(chosen);
		return;
	}
	if (schedules.size() >= max) return;


	std::unordered_map<Class, std::vector<Course>>::const_iterator found = sections.find(classes[classInd]);
	if (found == sections.end()) return;
	for (Course section : found->second) {
		if (noConflict(chosen, section)) {
			chosen.push_back(section);
			sectionArrangements(classInd + 1, numClasses, sections, classes, chosen, schedules, max);
			chosen.pop_back();
		}
	}
}

bool noConflict(const std::vector<Course>& chosen, const Course& section) {
	for (Course other : chosen) {
		for (Meeting otherMeeting : other.meetings) {
			for (Meeting meeting : section.meetings) {
				if (meeting.day == otherMeeting.day && ((meeting.start < otherMeeting.end) && (otherMeeting.start < meeting.end))) {
					return false;
				}
			}
		}
	}
	return true;
}

std::unordered_map<Class, std::vector<Course>> filterPreferences(std::unordered_map<Class, std::vector<Course>> sections, Prefs preferences) {
	return sections;
}
