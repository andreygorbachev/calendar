project("${PROJECT_NAME}_test" LANGUAGES CXX)

add_executable(${PROJECT_NAME}
  locate_calendar_test.cpp
  victoria_day_holiday_test.cpp
  cyclical_holiday_test.cpp
  employment_situation_publication_day_holiday_test.cpp
  UK_test.cpp
  USA_test.cpp
  Brazil_test.cpp
  Mexico_test.cpp
  Australia_test.cpp
  New_Zealand_test.cpp
  matariki_holiday_test.cpp
  citizens_holiday_test.cpp
  anniversary_day_holiday_test.cpp
  makers_test.cpp
  environment.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE
  calendar_static-data
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(${PROJECT_NAME})
