project("${PROJECT_NAME}_test" LANGUAGES CXX)

add_executable(${PROJECT_NAME}
  julian_day.cpp
  angles.cpp
  equinoxes_solstices.cpp
  moon_phases.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE
  calendar_astronomy
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(${PROJECT_NAME})
