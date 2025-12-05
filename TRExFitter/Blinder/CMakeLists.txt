# Set the minimum CMake version required to build the project.
cmake_minimum_required( VERSION 3.6 )

# Silence some warnings on macOS with new CMake versions.
if( NOT ${CMAKE_VERSION} VERSION_LESS 3.9 )
   cmake_policy( SET CMP0068 NEW )
endif()

# Set the project's name and version.
project( Blinder )

# Set up the "C++ version" to use.
set( CMAKE_CXX_STANDARD_REQUIRED 14 CACHE STRING
   "Minimum C++ standard required for the build" )
set( CMAKE_CXX_STANDARD 17 CACHE STRING
   "C++ standard to use for the build" )
set( CMAKE_CXX_EXTENSIONS FALSE CACHE BOOL
   "(Dis)allow using compiler extensions" )

# Specify the install locations for libraries and binaries.
set( CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin )
set( CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib )
set( CMAKE_INSTALL_LIBDIR ${CMAKE_BINARY_DIR}/lib )  # Needed by ROOT_GENERATE_DICTIONARY()

# Set the warning flag(s) to use.
set( CMAKE_CXX_FLAGS "-Wall -Wextra -Wshadow -pedantic -O3 -g" )

# Add ROOT system directory and require ROOT.
find_package( ROOT 6.10.06 REQUIRED COMPONENTS Core MathCore Graf Hist RIO Tree Gpad )

set( _blinder_headers Blinder/Blinder.h )
set( _blinder_sources Root/Blinder.cc )
add_library( Blinder SHARED ${_blinder_headers} ${_blinder_sources} )
target_include_directories( Blinder
   PUBLIC ${ROOT_INCLUDE_DIRS}
   $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}> $<INSTALL_INTERFACE:> )
target_link_libraries( Blinder )


# Public header files for the shared/static library.
set( plotter_headers
	   Blinder/BlinderPlotter.h )

set( plotter_sources
	   Root/BlinderPlotter.cc )

# Build the shared library.
add_library( BlinderPlotter SHARED ${plotter_headers} ${plotter_sources} )
target_include_directories( BlinderPlotter
   PUBLIC ${ROOT_INCLUDE_DIRS}
   $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}> $<INSTALL_INTERFACE:> )
target_link_libraries( BlinderPlotter ${ROOT_LIBRARIES} Blinder )
set_property( TARGET BlinderPlotter
   PROPERTY PUBLIC_HEADER ${plotter_headers} )
target_include_directories(BlinderPlotter PUBLIC ${CMAKE_CURRENT_LIST_DIR} )

install(TARGETS Blinder BlinderPlotter
        LIBRARY DESTINATION lib
	PUBLIC_HEADER DESTINATION include/Blinder )

# Helper macro for building the project's executables.
macro( Blinder_add_executable name )
  add_executable( ${name} ${ARGN} )
  target_include_directories( ${name} PUBLIC ${ROOT_INCLUDE_DIRS} )
  target_link_libraries( ${name} Blinder BlinderPlotter ${ROOT_LIBRARIES} )
  install( TARGETS ${name}
	  EXPORT Blinder
    RUNTIME DESTINATION bin )
endmacro( Blinder_add_executable )

Blinder_add_executable( example util/example.cc )

