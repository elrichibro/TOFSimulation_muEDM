cmake_minimum_required(VERSION 3.16...3.31)
project(Tutorial LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

find_package(Geant4 REQUIRED ui_all vis_all)

include(FetchContent)
FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)
FetchContent_MakeAvailable(json)

file(GLOB sources CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/src/*.cc)
add_executable(sim sim.cc ${sources})
target_include_directories(sim PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(sim PRIVATE ${Geant4_LIBRARIES} nlohmann_json::nlohmann_json)

file(GLOB macros CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/macros/*.mac)
foreach(m ${macros})
  get_filename_component(name ${m} NAME)
  configure_file(${m} ${PROJECT_BINARY_DIR}/${name} COPYONLY)
endforeach()