# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "ATTENDANCE_autogen"
  "CMakeFiles\\ATTENDANCE_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\ATTENDANCE_autogen.dir\\ParseCache.txt"
  )
endif()
