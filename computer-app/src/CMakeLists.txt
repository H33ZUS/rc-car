Set(SHARED_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../shared)

Set(SOURCES
  main.cpp
  window.cpp
  networking.cpp
  input-handler.cpp
  image-loader.cpp
  user-interface.cpp
  data-bridge.cpp
  heartbeat.cpp
  rader-logic.cpp
  network-initialization.cpp
  stability-check.cpp
  ${SHARED_DIR}/network/network-utils.cpp
  ${SHARED_DIR}/network/custom-protocol.cpp
)

Set(HEADERS
)

add_executable(carui ${SOURCES} ${HEADERS})
include_directories(${SHARED_DIR})

target_link_libraries(carui PRIVATE SDL3::SDL3)
target_link_libraries(carui PRIVATE ImguiLib)

# Library for experimental c++23 support (GCC)
if (CMAKE_CXX_COMPILER_ID MATCHES "GNU")
  target_link_libraries(carui PRIVATE stdc++exp)
endif()

if(WIN32)
  # Windows socket library
  target_link_libraries(carui PRIVATE ws2_32)
endif()

# Due to our application expecting certain files to be in the same directory -
# as itself we copy them into the output directory
set(FONTS_SOURCE_DIR "${CMAKE_SOURCE_DIR}/fonts")
set(IMAGES_SOURCE_DIR "${CMAKE_SOURCE_DIR}/images")

# Make the above paths relative to the output dir of our built binary
set(FONTS_DESTINATION_DIR "$<TARGET_FILE_DIR:carui>/fonts")
set(IMAGES_DESTINATION_DIR "$<TARGET_FILE_DIR:carui>/images")

# Copy the directories to the same dir as the built executable
# Copies the font dir
add_custom_command(
  TARGET carui POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${FONTS_SOURCE_DIR}"
    "${FONTS_DESTINATION_DIR}"
  COMMENT "Copying fonts directory to the executable output path"
)

# Copies the image dir
add_custom_command(
  TARGET carui POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${IMAGES_SOURCE_DIR}"
    "${IMAGES_DESTINATION_DIR}"
  COMMENT "Copying images directory to the executable output path"
)
