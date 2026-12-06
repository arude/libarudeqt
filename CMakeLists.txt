cmake_minimum_required(VERSION 4.2)

# ---- Project ----

project(
  libarudeqt
  VERSION 0.1
  LANGUAGES CXX
)

# ---- Include guards ----

if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
  message(
    FATAL_ERROR
      "In-source builds not allowed. Please make a new directory (called a build directory) and run CMake from there."
  )
endif()

# ---- Static analysis ----

# clang-tidy needs a compilation database. Always generated: it costs nothing
# and editors and language servers use it too.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---- Language standard ----

# The same cache variable libarude reads, set up the same way, rather than one
# of libarudeqt's own: the two are one library to their users and have to be
# built at one standard. Whichever of the two configures first creates it, and
# the other finds it already set, so a consumer that names a standard for
# libarude gets it here too.
#
# Prefer 26, fall back to 23 where the compiler cannot do it. CMake populates
# CMAKE_CXX_COMPILE_FEATURES from the actual compiler, so this asks the
# toolchain rather than guessing from its version.
if("cxx_std_26" IN_LIST CMAKE_CXX_COMPILE_FEATURES)
  set(arude_default_standard 26)
else()
  set(arude_default_standard 23)
endif()

set(ARUDE_CXX_STANDARD ${arude_default_standard} CACHE STRING "C++ standard to build with")
set_property(CACHE ARUDE_CXX_STANDARD PROPERTY STRINGS 23 26)
message(STATUS "libarudeqt: building as C++${ARUDE_CXX_STANDARD}")

# ---- Coverage ----

# Named apart from libarude's ARUDE_ENABLE_COVERAGE, so that measuring this
# library does not instrument libarude as well, which its own repository
# measures.
option(ARUDE_QT_ENABLE_COVERAGE "Build with coverage instrumentation" OFF)

# ---- Tests ----

# Included before libarude is fetched, so that BUILD_TESTING is this project's
# option and not one libarude's include(CTest) creates; see below.
include(CTest)

# ---- Qt ----

# Qt 6.8, the LTS release, is the floor; amps, the first consumer, asks for the
# same. Only the modules the library uses are asked for, so a build needs no
# more of Qt installed than that.
find_package(Qt6 6.8 REQUIRED COMPONENTS Core)

# ---- Add dependencies via CPM ----
# see https://github.com/TheLartians/CPM.cmake for more info

include(cmake/CPM.cmake)

# libarude has no releases yet, so this follows its master. CPM reuses a cached
# copy rather than fetching the branch again, so "master" means master when the
# cache was filled; clear the cache entry to move it on. A consumer that adds
# libarude itself, before this, keeps its own copy and its own options.
#
# libarude's tests are kept out of this build by a normal variable rather than
# through OPTIONS: OPTIONS sets a cache variable, which would switch this
# project's own tests off with them. The normal variable shadows the cache only
# until it is unset again below, and libarude's include(CTest) honours it, as
# policy CMP0077 makes option() do. Its benchmarks are off for the same reason
# its tests are: they test libarude, which its own repository does.
set(BUILD_TESTING OFF)
CPMAddPackage(
  NAME libarude
  GITHUB_REPOSITORY arude/libarude
  GIT_TAG master
  OPTIONS "ARUDE_BUILD_BENCHMARKS OFF")
unset(BUILD_TESTING)

# ---- Add source files ----

# Note: globbing sources is considered bad practice as CMake's generators may not detect new files
# automatically. Keep that in mind when changing files, or explicitly mention them here.
file(GLOB_RECURSE headers CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp")
file(GLOB_RECURSE sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

# ---- Create library ----

add_library(${PROJECT_NAME} ${headers} ${sources})
set_target_properties(${PROJECT_NAME} PROPERTIES CXX_STANDARD ${ARUDE_CXX_STANDARD}
                                                 CXX_STANDARD_REQUIRED ON
                                                 CXX_EXTENSIONS OFF)

# being a cross-platform target, we enforce standards conformance on MSVC
target_compile_options(${PROJECT_NAME} PUBLIC "$<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/permissive->")

# --coverage is understood by both GCC and Clang and emits gcov-format data.
# PUBLIC so the test executable is instrumented and linked the same way.
#
# -fprofile-update=atomic as in libarude: should a test run threads through the
# same code, plain counters race, a lost update can leave a line's count
# negative, and gcovr then refuses the whole report.
if(ARUDE_QT_ENABLE_COVERAGE)
  target_compile_options(${PROJECT_NAME} PUBLIC --coverage -fprofile-update=atomic -O0 -g)
  target_link_options(${PROJECT_NAME} PUBLIC --coverage)
endif()

# PUBLIC: the headers include Qt's, and libarudeqt and libarude are one API to
# their users, so a consumer of this library gets both on its include path.
target_link_libraries(${PROJECT_NAME} PUBLIC Qt6::Core libarude)

target_include_directories(
  ${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
                         $<INSTALL_INTERFACE:include/${PROJECT_NAME}-${PROJECT_VERSION}>
)

# ---- Tests ----

# Catch2 is a test-only dependency: the library itself must not link it.
if(BUILD_TESTING)
  CPMAddPackage("gh:catchorg/Catch2@3.15.3")

  # Catch2 asks only for cxx_std_14, so it would compile at a lower standard
  # than the tests that link it, and declare StringMaker<std::string_view>
  # without ever defining it. Building it at our standard keeps the two halves
  # in step, as in libarude.
  foreach(catch_target IN ITEMS Catch2 Catch2WithMain)
    if(TARGET ${catch_target})
      set_target_properties(${catch_target} PROPERTIES CXX_STANDARD ${ARUDE_CXX_STANDARD}
                                                       CXX_STANDARD_REQUIRED ON
                                                       CXX_EXTENSIONS OFF)
    endif()
  endforeach()

  file(GLOB_RECURSE test_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/test/*.cpp")

  add_executable(${PROJECT_NAME}_test ${test_sources})
  set_target_properties(${PROJECT_NAME}_test PROPERTIES CXX_STANDARD ${ARUDE_CXX_STANDARD}
                                                        CXX_STANDARD_REQUIRED ON
                                                        CXX_EXTENSIONS OFF)
  target_link_libraries(${PROJECT_NAME}_test PRIVATE ${PROJECT_NAME} Catch2::Catch2WithMain)

  # catch_discover_tests registers each test case with CTest individually. It
  # runs the test binary to list them, so on Windows Qt's DLLs have to be on
  # PATH at build time, not only when the tests run.
  list(APPEND CMAKE_MODULE_PATH "${Catch2_SOURCE_DIR}/extras")
  include(Catch)
  catch_discover_tests(${PROJECT_NAME}_test)
endif()
