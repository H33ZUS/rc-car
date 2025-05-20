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
