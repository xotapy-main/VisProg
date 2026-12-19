# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles/ChildSchedule_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/ChildSchedule_autogen.dir/ParseCache.txt"
  "ChildSchedule_autogen"
  )
endif()
