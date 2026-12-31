project("${PROJECT_NAME}_test" LANGUAGES CXX)

add_executable(${PROJECT_NAME}
  locate_calendar_test.cpp
  cyclical_holiday_test.cpp
  UK_test.cpp
  matariki_holiday_test.cpp
  citizens_holiday_test.cpp
  sunday_to_saturday_holiday_test.cpp
  environment.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE
  calendar_static-data
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(${PROJECT_NAME})
