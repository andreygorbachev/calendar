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
  Sweden.cpp
  Norway.cpp
  South_Africa.cpp
  India.cpp
  Australia.cpp
  New_Zealand.cpp
  makers.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
  ../include
)

# to make IDE to show this file as part of the project
target_sources(${PROJECT_NAME} PRIVATE
  ../include/static_data.h # should target_include_directories take care of a path here?
  ../include/adjust.h
  ../include/cyclical_holiday.h
  ../include/employment_situation_publication_day_holiday.h
  ../include/matariki_holiday.h
  ../include/citizens_holiday.h
  makers.h
)

# to show it in IDE with the .cpp files, and not with the public headers
source_group("Source Files" FILES makers.h)

target_link_libraries(${PROJECT_NAME}
  PUBLIC
    calendar
  PRIVATE
    calendar_static-data_util
)

#export(TARGETS calendar_static-data NAMESPACE Calendar::StaticData:: FILE CalendarStaticDataConfig.cmake)
