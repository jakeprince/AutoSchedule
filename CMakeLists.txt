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
	src/services/school_api.cpp
    src/services/parsing.cpp
    src/Notifications/ntfy.cpp
    src/Notifications/primal.cpp
)
target_include_directories(AutoSchedule PRIVATE src)

target_link_libraries(AutoSchedule PRIVATE wx::net wx::core wx::base nlohmann_json::nlohmann_json)



# had to copy and paste this shit in, don't really understand it, will come back

if(APPLE)
    set(ENV_DEST $<TARGET_BUNDLE_CONTENT_DIR:AutoSchedule>/Resources)
else()
    set(ENV_DEST $<TARGET_FILE_DIR:AutoSchedule>)
endif()

add_custom_command(TARGET AutoSchedule POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory ${ENV_DEST}
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/.env ${ENV_DEST}/.env
)
