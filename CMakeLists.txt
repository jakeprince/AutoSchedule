cmake_minimum_required(VERSION 3.24)
project(AutoSchedule VERSION 0.0.1)

set(wxBUILD_SHARED OFF)

add_subdirectory(wxWidgets)

add_executable(AutoSchedule WIN32 MACOSX_BUNDLE
	src/app/app.cpp
	src/gui/dashboard.cpp
	src/gui/fetch.cpp
	src/gui/courses.cpp
	src/gui/preferences.cpp
	src/services/school_api.cpp
)
target_include_directories(AutoSchedule PRIVATE src)

target_link_libraries(AutoSchedule PRIVATE wx::net wx::core wx::base)