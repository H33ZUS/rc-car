if (UNIX)
    # Retrieve library information for SDL deps
    # should switch over to target_include_directories eventually
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GLIB REQUIRED glib-2.0)
    include_directories(${GLIB_INCLUDE_DIRS})
endif()

add_subdirectory(SDL EXCLUDE_FROM_ALL)

# Add the required imgui files and the sdl backend
set(IMGUI_DIR imgui)
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdlrenderer3.cpp
)

# Add necessary include directories
include_directories(SDL/include/)

# This creates a library for imgui which we can link against in our exe
add_library(ImguiLib ${IMGUI_SOURCES})
# The sdl imgui backend depends on SDL3
target_link_libraries(ImguiLib PRIVATE SDL3::SDL3)

target_include_directories(ImguiLib PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)
