# project "calendar_static-data"

add_library(${PROJECT_NAME}
  UK.cpp
  EU.cpp
  USA.cpp
  Japan.cpp
  Switzerland.cpp
  Canada.cpp
  Brazil.cpp
  Mexico.cpp
  Israel.cpp
  Poland.cpp
  SouthAfrica.cpp # or should it be South_Africa.cpp?
  India.cpp
  Australia.cpp
  NewZealand.cpp # or should it be New_Zealand.cpp?
  makers.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
  ../include
)

# to make IDE to show this file as part of the project
target_sources(${PROJECT_NAME} PRIVATE
  ../include/static_data.h # should target_include_directories take care of a path here?
  ../include/makers.h
  ../include/cyclical_holiday.h
  ../include/victoria_day_holiday.h
  ../include/employment_situation_publication_day_holiday.h
  ../include/matariki_holiday.h
  ../include/anniversary_day_holiday.h
)

target_link_libraries(${PROJECT_NAME} PUBLIC
  calendar
)

#export(TARGETS calendar_static-data NAMESPACE Calendar::StaticData:: FILE CalendarStaticDataConfig.cmake)
