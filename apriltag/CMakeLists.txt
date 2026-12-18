include(AddTest)

if(WPILIB_USE_SYSTEM_APRILTAG)
    find_package(Threads REQUIRED)
    find_package(apriltag 3.4 CONFIG REQUIRED)
else()
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/main/native/thirdparty/apriltag/CMakeLists.txt")
        message(FATAL_ERROR
            "AprilTag submodule not found. Run git submodule update --init --recursive "
            "or configure with WPILIB_USE_SYSTEM_APRILTAG=ON."
        )
    endif()

    set(BUILD_EXAMPLES OFF)
    set(BUILD_TESTING OFF)
    set(BUILD_PYTHON_WRAPPER OFF)

    add_subdirectory(src/main/native/thirdparty/apriltag thirdparty/apriltag)

    if(NOT TARGET apriltag::apriltag)
        add_library(apriltag::apriltag ALIAS apriltag)
    endif()
endif()

file(GLOB apriltag_native_src src/main/native/cpp/*.cpp)

target_sources(wpimath PRIVATE ${apriltag_native_src})

target_include_directories(
    wpimath
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/main/native/include>
)

target_link_libraries(wpimath apriltag::apriltag)

install(
    DIRECTORY src/main/native/include/
    DESTINATION "${include_dest}/wpimath"
)

if(WPILIB_WITH_TESTS)
    wpilib_add_test(apriltag src/test/native/cpp)
    target_include_directories(apriltag_test PRIVATE src/test/native/include)
    target_link_libraries(apriltag_test wpimath)
endif()
