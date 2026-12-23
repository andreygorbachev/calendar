# project "calendar_astronomy"

add_library(${PROJECT_NAME} INTERFACE
  julian_day.h
  angles.h
  equinoxes_solstices.h
  moon_phases.h
)

target_include_directories(${PROJECT_NAME} INTERFACE .)

#export(TARGETS calendar_astronomy NAMESPACE Calendar::Astronomy:: FILE CalendarAstronomyConfig.cmake)
