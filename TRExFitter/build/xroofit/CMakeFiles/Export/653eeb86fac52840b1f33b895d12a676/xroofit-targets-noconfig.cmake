#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "xRooFit" for configuration ""
set_property(TARGET xRooFit APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(xRooFit PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/libxRooFit.so"
  IMPORTED_SONAME_NOCONFIG "libxRooFit.so"
  )

list(APPEND _cmake_import_check_targets xRooFit )
list(APPEND _cmake_import_check_files_for_xRooFit "${_IMPORT_PREFIX}/lib/libxRooFit.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
