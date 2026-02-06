# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\appFrontend_rulliera_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\appFrontend_rulliera_autogen.dir\\ParseCache.txt"
  "appFrontend_rulliera_autogen"
  )
endif()
