#
# Copyright (c) 2025 SICK AG, Waldkirch
#

cmake_minimum_required(VERSION 3.25...3.31)
project(VisionaryGevBase)

add_library(GenIStreamC::GenIStreamC SHARED IMPORTED GLOBAL)

if (WIN32)
  set(TARGET_MACHINE_SUBFOLDER "windows_x64")
  set_target_properties(GenIStreamC::GenIStreamC PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/${TARGET_MACHINE_SUBFOLDER}/include"
    IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/${TARGET_MACHINE_SUBFOLDER}/bin/GenIStreamC.dll"
    IMPORTED_IMPLIB "${CMAKE_CURRENT_SOURCE_DIR}/${TARGET_MACHINE_SUBFOLDER}/lib/GenIStreamC.lib" 
    TARGET_MACHINE_SUBFOLDER "${TARGET_MACHINE_SUBFOLDER}"
  )
else()
  EXECUTE_PROCESS(
    COMMAND "${CMAKE_CXX_COMPILER}" -dumpmachine
    OUTPUT_STRIP_TRAILING_WHITESPACE
    OUTPUT_VARIABLE TARGET_MACHINE
  )
  if((${TARGET_MACHINE} MATCHES "x86_64.*linux") OR (${TARGET_MACHINE} MATCHES "linux.*x86_64"))
    set(TARGET_MACHINE_SUBFOLDER "linux_x64")
  elseif((${TARGET_MACHINE} MATCHES "aarch64.*linux") OR (${TARGET_MACHINE} MATCHES "linux.*aarch64"))
    set(TARGET_MACHINE_SUBFOLDER "linux_aarch64")
  else()
    message(FATAL_ERROR "TARGET_MACHINE: ${TARGET_MACHINE} not supported")
  endif()
  set_target_properties(GenIStreamC::GenIStreamC PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/${TARGET_MACHINE_SUBFOLDER}/include"
    IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/${TARGET_MACHINE_SUBFOLDER}/lib/libGenIStreamC.so"
    TARGET_MACHINE_SUBFOLDER "${TARGET_MACHINE_SUBFOLDER}"
  )
endif()

function(SICK_copy_runtime_files OUTPUT_DIR)
  get_target_property(TARGET_MACHINE_SUBFOLDER GenIStreamC::GenIStreamC TARGET_MACHINE_SUBFOLDER)

  if (WIN32)
    set(SICK_RUNTIME_FILES_PATH "${sick_visionary_gev_base_SOURCE_DIR}/${TARGET_MACHINE_SUBFOLDER}/bin/")
  else()
    set(SICK_RUNTIME_FILES_PATH "${sick_visionary_gev_base_SOURCE_DIR}/${TARGET_MACHINE_SUBFOLDER}/lib/")
  endif()

  if (CMAKE_CONFIGURATION_TYPES)
    execute_process(COMMAND ${CMAKE_COMMAND} -E copy_directory ${SICK_RUNTIME_FILES_PATH} ${OUTPUT_DIR}/Debug)
    execute_process(COMMAND ${CMAKE_COMMAND} -E copy_directory ${SICK_RUNTIME_FILES_PATH} ${OUTPUT_DIR}/Release)
  else()
    execute_process(COMMAND ${CMAKE_COMMAND} -E copy_directory ${SICK_RUNTIME_FILES_PATH} ${OUTPUT_DIR})
  endif()
endfunction()
