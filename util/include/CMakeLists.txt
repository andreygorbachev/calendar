# project "calendar_util"

add_library(${PROJECT_NAME} INTERFACE
  period.h
  iota.h
  time_series.h
  intersect_flat_sets.h
  sys_days_like.h
)

target_include_directories(${PROJECT_NAME} INTERFACE .)

#export(TARGETS calendar_util NAMESPACE Calendar::Util:: FILE CalendarUtilConfig.cmake)
