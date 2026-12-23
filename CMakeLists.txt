cmake_minimum_required(VERSION 3.28)

project("calendar" VERSION 0.1.3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED On)
set(CMAKE_CXX_EXTENSIONS Off)

option(CALENDAR_BUILD_TESTS_AND_EXAMPLES "Build all of calendar's own tests and examples." On)

if(${CALENDAR_BUILD_TESTS_AND_EXAMPLES})

  include(FetchContent)

  set(BUILD_GMOCK Off) # I am not sure if this meant to be used outside of googletest

  FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.18.0
  )

  FetchContent_MakeAvailable(googletest)

  enable_testing()

  # to be reviewed later - naming of the tests (in test, util/test and static_data/test):
  # numbered tests use 2 styles, name1 (e.g. constructor1, about 68 tests) and name_1 (e.g. constructor_1, about 35 tests),
  # sometimes in the same suite (calendar, period, schedule, time_series, time_series_bool);
  # if one style is chosen, name1 is the smaller change (5 files) and googletest advises against underscores in test names
  # (https://google.github.io/googletest/faq.html), although many names already have them

endif()

add_subdirectory(util)

add_subdirectory(astronomy)

add_subdirectory(include)

add_subdirectory(static_data)

if(${CALENDAR_BUILD_TESTS_AND_EXAMPLES})

  add_subdirectory(test)
  add_subdirectory(performance)
  add_subdirectory(example)

endif()

#set(CMAKE_EXPORT_PACKAGE_REGISTRY ON)
#export(PACKAGE Calendar)
