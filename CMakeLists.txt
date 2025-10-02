cmake_minimum_required(VERSION 3.30)

project(
    WREye 
    VERSION 1.0.0
    LANGUAGES CXX
    DESCRIPTION "Warthog Robotics' vision tracker"
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Setting general use variables
set(EXECUTABLE "WREye")
set(SRC_DIR "${PROJECT_SOURCE_DIR}/src")
set(EXECUTABLE_OUTPUT_PATH "${PROJECT_SOURCE_DIR}/bin")

# Setting Qt-specific configs
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Compiler and linker flags config
add_library(COMPILER_FLAGS INTERFACE)
target_compile_features(COMPILER_FLAGS INTERFACE cxx_std_23)

set(gcc_like_cxx "$<COMPILE_LANG_AND_ID:CXX,ARMClang,AppleClang,Clang,GNU,LCC>")
set(msvc_cxx "$<COMPILE_LANG_AND_ID:CXX,MSVC>")

target_compile_options(COMPILER_FLAGS INTERFACE
    $<${gcc_like_cxx}:-Wall;-Wextra;-Wshadow;-Wformat=2;-Wunused>
    $<${msvc_cxx}:/W4>
    $<$<CONFIG:Debug>:-g>
    $<$<CONFIG:Release>:-O3;-march=native;-DNDEBUG;-DQT_NO_DEBUG_OUTPUT>
    $<$<CONFIG:RelWithDebInfo>:-O2;-g>
)

target_link_options(COMPILER_FLAGS INTERFACE
    $<${gcc_like_cxx}:-Wl,-rpath,/usr/local/lib>
)

if(NOT CMAKE_BUILD_TYPE) # Set compile flags if none are specified
    set(CMAKE_CXX_FLAGS "-g -O2 -DQT_NO_DEBUG_OUTPUT")
endif()


# TODO: declare the source files explicitly and put them in a library. Maybe create different libraries for each folder (3rdparty, src, test, etc)
# Executable config
file(GLOB_RECURSE PROJECT_SOURCES
    CONFIGURE_DEPENDS # Re-runs cmake when files are added/deleted.
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
    "${PROJECT_SOURCE_DIR}/3rdparty/*.cpp"
    "${PROJECT_SOURCE_DIR}/config/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/*.cc"
    "${PROJECT_SOURCE_DIR}/3rdparty/*.cc"
    "${PROJECT_SOURCE_DIR}/config/*.cc"
)

set(MOC_HEADERS
    ${PROJECT_SOURCE_DIR}/include/gui/maingui.h
    ${PROJECT_SOURCE_DIR}/include/gui/eyeconfiggui.h
    ${PROJECT_SOURCE_DIR}/include/gui/eyeviewgui.h
    ${PROJECT_SOURCE_DIR}/include/gui/soccerview/soccerview.h
)

# Executable Target
add_executable(${EXECUTABLE} 
    ${PROJECT_SOURCES}
    ${MOC_HEADERS}
)

# Setup Include Directories
target_include_directories(${EXECUTABLE} PUBLIC
    "${PROJECT_SOURCE_DIR}"
    "${PROJECT_SOURCE_DIR}/3rdparty/proto"
)

# Setup libraries
target_link_libraries(
    ${EXECUTABLE} PRIVATE 
    COMPILER_FLAGS 
    Qt6::Core 
    Qt6::Gui
    Qt6::OpenGLWidgets
    OpenGL 
    GLU 
    omniORB4 
    GEARSystem 
    omnithread
    protobuf::libprotobuf    
)

# Third-party libraries config
find_package(Qt6 REQUIRED COMPONENTS Core Gui OpenGLWidgets OpenGL)
find_package(Protobuf REQUIRED)

target_compile_definitions(${EXECUTABLE}
    PUBLIC DEFAULT_CONFIG_FILEPATH="${PROJECT_SOURCE_DIR}/config/constants.toml"
)

# Generating protobuf files
execute_process(COMMAND sh protoc.sh WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/3rdparty/proto)

# Add "make run" command
add_custom_target(run
    COMMAND ${EXECUTABLE} 
    DEPENDS ${EXECUTABLE}
    WORKING_DIRECTORY "${CMAKE_PROJECT_DIR}/bin"  # Set the working directory (optional)
    COMMENT "Running the program"
)

# Print the build type
string(ASCII 27 ESC)
set(COL_GREEN   "${ESC}[32m")
set(COL_YELLOW  "${ESC}[33m")
set(COL_RESET   "${ESC}[0m")
if(CMAKE_BUILD_TYPE)
  message(STATUS "Build Type: ${COL_GREEN}${CMAKE_BUILD_TYPE}${COL_RESET}")
else()
    message(STATUS "Build Type: ${COL_YELLOW}Not Set, using default flags: ${CMAKE_CXX_FLAGS} ${COL_RESET}")
endif()

# Option to enable/disable building tests
option(BUILD_TESTING "Build the tests for this project" true)
if(BUILD_TESTING)
  message(STATUS "${COL_GREEN}Testing activated${COL_RESET}")
  add_subdirectory(tests)
endif()

