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

# Compiler and linker flags config
add_library(COMPILER_FLAGS INTERFACE)
target_compile_features(COMPILER_FLAGS INTERFACE cxx_std_23)

set(gcc_like_cxx "$<COMPILE_LANG_AND_ID:CXX,ARMClang,AppleClang,Clang,GNU,LCC>")
set(msvc_cxx "$<COMPILE_LANG_AND_ID:CXX,MSVC>")

target_compile_options(COMPILER_FLAGS INTERFACE
    $<${gcc_like_cxx}:-Wall;-Wextra;-Wshadow;-Wformat=2;-Wunused>
    $<${msvc_cxx}:/W4>
    $<$<CONFIG:Debug>:-g>
    $<$<CONFIG:Release>:-O3;-march=native;-DNDEBUG>
    $<$<CONFIG:RelWithDebInfo>:-O2;-g>
)

target_link_options(COMPILER_FLAGS INTERFACE
    $<${gcc_like_cxx}:-Wl,-rpath,/usr/local/lib>
)

if(NOT CMAKE_BUILD_TYPE) # Set compile flags if none are specified
    set(CMAKE_CXX_FLAGS "-g -O2")
endif()


# Executable config
file(GLOB_RECURSE PROJECT_SOURCES
    CONFIGURE_DEPENDS # This is the key! Re-runs cmake when files are added/deleted.
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
    "${PROJECT_SOURCE_DIR}/3rdparty/toml/*.cpp"
    "${PROJECT_SOURCE_DIR}/3rdparty/proto/*.cpp"
    "${PROJECT_SOURCE_DIR}/config/*.cpp"
    "${PROJECT_SOURCE_DIR}/config/parser/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/*.cc"
    "${PROJECT_SOURCE_DIR}/3rdparty/toml/*.cc"
    "${PROJECT_SOURCE_DIR}/3rdparty/proto/*.cc"
    "${PROJECT_SOURCE_DIR}/config/*.cc"
    "${PROJECT_SOURCE_DIR}/config/parser/*.cc"
)

# --- Executable Target ---
# Create the executable and add ALL sources to it at once.
add_executable(${EXECUTABLE} 
    ${PROJECT_SOURCES}
)

# --- Setup Include Directories ---
# Tell the compiler where to find #include files.
target_include_directories(${EXECUTABLE} PUBLIC
    "${PROJECT_SOURCE_DIR}"
)

# add_executable(${EXECUTABLE} src/main.cpp)
target_link_libraries(
    ${EXECUTABLE} PRIVATE 
    COMPILER_FLAGS 
    Qt6::Core 
    omniORB4 
    GEARSystem 
    omnithread
)

target_compile_definitions(${EXECUTABLE}
    PUBLIC DEFAULT_CONFIG_FILEPATH="${PROJECT_SOURCE_DIR}/config/constants.toml"
)

# Third-party libraries config
find_package(Qt6 REQUIRED COMPONENTS Core)

# Add "make run" command
add_custom_target(run
    COMMAND ${EXECUTABLE} 
    DEPENDS ${EXECUTABLE}
    WORKING_DIRECTORY "${CMAKE_PROJECT_DIR}/bin"  # Set the working directory (optional)
    COMMENT "Running the program"
)

# Generating protobuf files
execute_process(COMMAND sh protoc.sh WORKING_DIRECTORY ${SRC_DIR}/3rdparty/proto)

# Print the build type
string(ASCII 27 ESC)
set(COL_GREEN   "${ESC}[32m")
set(COL_YELLOW  "${ESC}[33m")
set(COL_RESET   "${ESC}[0m")
if(CMAKE_BUILD_TYPE)
  message(STATUS "Build Type: ${COL_GREEN}${CMAKE_BUILD_TYPE}${COL_RESET}")
else()
  message(STATUS "Build Type: ${COL_YELLOW}Not Set (using default)${COL_RESET}")
endif()
