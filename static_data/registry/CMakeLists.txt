project("${PROJECT_NAME}_registry" LANGUAGES CXX)

add_subdirectory(include)

if(${CALENDAR_BUILD_TESTS_AND_EXAMPLES})

  add_subdirectory(test)

endif()
