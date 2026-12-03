cmake_minimum_required(VERSION 3.24)
project(AutoSchedule VERSION 0.0.1 LANGUAGES CXX)

set(wxBUILD_SHARED OFF)

add_subdirectory(wxWidgets)

include(FetchContent)
FetchContent_Declare(json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(json)

add_executable(AutoSchedule WIN32 MACOSX_BUNDLE
	src/app/app.cpp
	src/app/tray.cpp
	src/gui/dashboard.cpp
	src/gui/fetch.cpp
	src/gui/courses.cpp
	src/gui/group.cpp
	src/gui/preferences.cpp
    src/gui/course_card.cpp
	src/gui/calendar.cpp
    src/gui/notificationMenu.cpp
	src/services/school_api.cpp
    src/services/parsing.cpp
	src/services/poller.cpp
	src/logic/scheduling.cpp
    src/notifications/ntfy.cpp
)
target_compile_features(AutoSchedule PRIVATE cxx_std_17)
target_include_directories(AutoSchedule PRIVATE src)


target_link_libraries(AutoSchedule PRIVATE wx::net wx::core wx::base nlohmann_json::nlohmann_json)
