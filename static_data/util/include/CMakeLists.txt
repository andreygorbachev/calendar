# project "calendar_static-data_util"

# the mechanics of a registry of calendars (how it is kept and used), but not the calendars in it
# (for calendar_static-data and fin-calendar_static-data, not for their users - so they should link it as PRIVATE)

add_library(${PROJECT_NAME} INTERFACE
  calendar_versions.h
)

target_include_directories(${PROJECT_NAME} INTERFACE .)

target_link_libraries(${PROJECT_NAME} INTERFACE
  calendar
)
