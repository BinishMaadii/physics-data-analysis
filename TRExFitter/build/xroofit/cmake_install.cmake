# Install script for directory: /data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/xroofit

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/usr/local")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "0")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set default install directory permissions.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/cvmfs/sft.cern.ch/lcg/releases/binutils/2.40-acaab/x86_64-el9/bin/objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libraries" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/lib/libxRooFit_rdict.pcm;/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/lib/libxRooFit.rootmap")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  file(INSTALL DESTINATION "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/lib" TYPE FILE FILES
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/lib/libxRooFit_rdict.pcm"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/lib/libxRooFit.rootmap"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "headers" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include" TYPE DIRECTORY FILES "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/xroofit/xRooFit" FILES_MATCHING REGEX "/[^/]*\\.h$")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libraries" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE FILE FILES
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/xroofit/libxRooFit.rootmap"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/xroofit/libxRooFit_rdict.pcm"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libraries" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libxRooFit.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libxRooFit.so")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libxRooFit.so"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/lib/libxRooFit.so")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libxRooFit.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libxRooFit.so")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libxRooFit.so"
         OLD_RPATH "/cvmfs/atlas.cern.ch/repo/sw/software/0.4/StatAnalysis/0.4.2/InstallArea/x86_64-el9-gcc13-opt/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/cvmfs/sft.cern.ch/lcg/releases/binutils/2.40-acaab/x86_64-el9/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libxRooFit.so")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libraries" OR NOT CMAKE_INSTALL_COMPONENT)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xroofit/xroofit-targets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xroofit/xroofit-targets.cmake"
         "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/xroofit/CMakeFiles/Export/653eeb86fac52840b1f33b895d12a676/xroofit-targets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xroofit/xroofit-targets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/xroofit/xroofit-targets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/xroofit" TYPE FILE FILES "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/xroofit/CMakeFiles/Export/653eeb86fac52840b1f33b895d12a676/xroofit-targets.cmake")
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^()$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/xroofit" TYPE FILE FILES "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/xroofit/CMakeFiles/Export/653eeb86fac52840b1f33b895d12a676/xroofit-targets-noconfig.cmake")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/xroofit" TYPE FILE FILES
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/xroofit/pkg/xroofit-config.cmake"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/xroofit/xroofit-config-version.cmake"
    )
endif()

