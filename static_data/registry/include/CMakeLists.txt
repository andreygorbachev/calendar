# project "calendar_static-data_registry"

# what is needed to make calendars with versions and to keep them in a registry, but not the calendars themselves
# (for calendar_static-data and other libraries of calendars, not for their users - so they should link it as PRIVATE)

add_library(${PROJECT_NAME} INTERFACE
  calendar_versions.h
  known_schedule.h
)

target_include_directories(${PROJECT_NAME} INTERFACE .)

target_link_libraries(${PROJECT_NAME} INTERFACE
  calendar
)
