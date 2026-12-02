#include "structures.h"
#include <unordered_map>
#include <utility>

std::vector<std::vector<std::vector<Course>>> generateSchedules(std::unordered_map<Class, std::vector<Course>> sections, std::vector<std::pair<int, std::vector<Class>>> priorities, Prefs preferences, int numSchedules, int maxArrangements, std::unordered_map<Class, Class> linked);
std::unordered_map<Class, std::vector<Course>> filterPreferences(std::unordered_map<Class, std::vector<Course>> sections, Prefs preferences);
void search(int groupInd, const int& numGroups, int sum, const int& targetSum, int slot, int index, const std::vector<std::pair<int, std::vector<Class>>>& priorities, std::vector<Class> chosen, std::vector<std::vector<Class>>& generated);
void sectionArrangements(int classInd, const int& numClasses, const std::unordered_map<Class, std::vector<Course>>& sections, const std::vector<Class>& classes, std::vector<Course> chosen, std::vector<std::vector<Course>>& schedules, const int& max);
bool noConflict(const std::vector<Course>& chosen, const Course& section);