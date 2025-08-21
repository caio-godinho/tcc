cmake_minimum_required(VERSION 3.30)

project(WREye VERSION 1.0.0)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Compiler and linker flags config
add_library(COMPILER_FLAGS INTERFACE)
target_compile_features(COMPILER_FLAGS INTERFACE cxx_std_23)

set(gcc_like_cxx "$<COMPILE_LANG_AND_ID:CXX,ARMClang,AppleClang,Clang,GNU,LCC>")
set(msvc_cxx "$<COMPILE_LANG_AND_ID:CXX,MSVC>")

# Add warning and compile flags
target_compile_options(COMPILER_FLAGS INTERFACE
    $<${gcc_like_cxx}:-Wall;-Wextra;-Wshadow;-Wformat=2;-Wunused>
    $<${msvc_cxx}:/W4>
    $<$<CONFIG:Debug>:-g>
    $<$<CONFIG:Release>:-O3;-march=native;-DNDEBUG>
    $<$<CONFIG:RelWithDebInfo>:-O2;-g>
)

# Add linker-specific flags in their own command
target_link_options(COMPILER_FLAGS INTERFACE
    $<${gcc_like_cxx}:-Wl,-rpath,/usr/local/lib>
)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_CXX_FLAGS "-g -O2")
endif()

# if(CMAKE_BUILD_TYPE)
#   string(TOLOWER ${CMAKE_BUILD_TYPE} build_type)
# else()
#   set(default build_type)
# endif()
#
# if(build_type STREQUAL release)
#     set (CMAKE_CXX_FLAGS_RELEASE "-DNDEBUG -O3 -march=native -Wl,--no-as-needed")
# elseif(build_type STREQUAL debug)
#     set (CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wl,--no-as-needed")
# else()
#     set (CMAKE_CXX_FLAGS "-O2 -g -Wl,--no-as-needed")
# endif()
#

# Executable config
set(EXECUTABLE "WREye")
add_executable(${EXECUTABLE} src/main.cc)
set(EXECUTABLE_OUTPUT_PATH "${PROJECT_SOURCE_DIR}/bin")
target_link_libraries(${EXECUTABLE} PRIVATE COMPILER_FLAGS)

# Source and header files configs
set(SOURCES "${PROJECT_SOURCE_DIR}/src")
target_include_directories(${EXECUTABLE} PUBLIC "${PROJECT_SOURCE_DIR}/include")

# Third-party libraries
find_package(Qt6 REQUIRED COMPONENTS Core)
target_link_libraries(${EXECUTABLE} PRIVATE Qt6::Core omniORB4 GEARSystem omnithread)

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
  message(STATUS "Build Type: ${COL_YELLOW}Not Set (using default)${COL_RESET}")
endif()
