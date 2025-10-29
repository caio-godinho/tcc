# tests/CMakeLists.txt

set(TEST_EXECUTABLE "test")

# TODO: declare the source files explicitly and put them in a library. Maybe create different libraries for each folder (3rdparty, src, test, etc)
file(GLOB_RECURSE TEST_PROJECT_SOURCES
    CONFIGURE_DEPENDS # Re-runs cmake when files are added/deleted.
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
    "${PROJECT_SOURCE_DIR}/3rdparty/*.cpp"
    "${PROJECT_SOURCE_DIR}/config/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/*.cc"
    "${PROJECT_SOURCE_DIR}/3rdparty/*.cc"
    "${PROJECT_SOURCE_DIR}/config/*.cc"
)

# Remove the main.cpp file to avoid multiple main function definitions
list(REMOVE_ITEM TEST_PROJECT_SOURCES "${PROJECT_SOURCE_DIR}/src/main.cpp")

# Define the test executable
add_executable(${TEST_EXECUTABLE} 
    # test_eyeclient.cpp
    # test_eyeupdater.cpp
    test_gui.cpp
    ${TEST_PROJECT_SOURCES}
)

# Setup Include Directories
target_include_directories(${TEST_EXECUTABLE} PUBLIC
    "${PROJECT_SOURCE_DIR}"
    "${PROJECT_SOURCE_DIR}/3rdparty/proto"
)

message(STATUS "${COL_GREEN}${PROJECT_SOURCE_DIR}${COL_RESET}")

# Setup libraries
target_link_libraries(
    ${TEST_EXECUTABLE} PRIVATE 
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
    Eigen3::Eigen
)

target_compile_definitions(${TEST_EXECUTABLE} 
    PUBLIC 
    WREYE_CONFIG_FILEPATH="${PROJECT_SOURCE_DIR}/config/constants.toml"
    WREYE_LOGS_DIRPATH="${PROJECT_SOURCE_DIR}/logs/"
)

# Add "make run-test" command
add_custom_target(run-test
    COMMAND ${TEST_EXECUTABLE} 
    DEPENDS ${TEST_EXECUTABLE}
    WORKING_DIRECTORY "${CMAKE_PROJECT_DIR}/bin"  # Set the working directory (optional)
    COMMENT "Running the test program"
)
