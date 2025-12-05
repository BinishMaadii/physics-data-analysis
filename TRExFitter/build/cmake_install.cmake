# Install script for directory: /data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter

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

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libTRExFitter.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libTRExFitter.so")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libTRExFitter.so"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/lib/libTRExFitter.so")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libTRExFitter.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libTRExFitter.so")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libTRExFitter.so"
         OLD_RPATH "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/lib:/cvmfs/atlas.cern.ch/repo/sw/software/0.4/StatAnalysis/0.4.2/InstallArea/x86_64-el9-gcc13-opt/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/cvmfs/sft.cern.ch/lcg/releases/binutils/2.40-acaab/x86_64-el9/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libTRExFitter.so")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/TRExFitter" TYPE FILE FILES
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/Common.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/ConfigParser.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/ConfigReader.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/ConfigReaderMulti.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/CorrelationMatrix.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/EFTProcessor.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/FitResults.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/FittingTool.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/FitToys.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/FitUtils.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/HistoReader.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/HistoTools.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/LikelihoodScanManager.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/LimitEvent.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/LimitToys.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/Morphing.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/MultiFit.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/NormFactor.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/NtupleReader.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/NuisParameter.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/PruningUtil.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/RankingManager.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/Region.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/Sample.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/SampleHist.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/SignificanceToys.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/ShapeFactor.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/StatusLogbook.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/Systematic.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/SystematicHist.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/TemplateMorpher.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/TRExFit.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/TRExPlot.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/TruthSample.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/UncertaintyPlotter.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/Unfolding.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/UnfoldingSample.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/UnfoldingSystematic.h"
    "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/TRExFitter/YamlConverter.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libCommonSystSmoothingTool.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libCommonSystSmoothingTool.so")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libCommonSystSmoothingTool.so"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/lib/libCommonSystSmoothingTool.so")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libCommonSystSmoothingTool.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libCommonSystSmoothingTool.so")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libCommonSystSmoothingTool.so"
         OLD_RPATH "/cvmfs/atlas.cern.ch/repo/sw/software/0.4/StatAnalysis/0.4.2/InstallArea/x86_64-el9-gcc13-opt/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/cvmfs/sft.cern.ch/lcg/releases/binutils/2.40-acaab/x86_64-el9/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libCommonSystSmoothingTool.so")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libTRExUtils.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libTRExUtils.so")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libTRExUtils.so"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/lib/libTRExUtils.so")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libTRExUtils.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libTRExUtils.so")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libTRExUtils.so"
         OLD_RPATH "/cvmfs/atlas.cern.ch/repo/sw/software/0.4/StatAnalysis/0.4.2/InstallArea/x86_64-el9-gcc13-opt/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/cvmfs/sft.cern.ch/lcg/releases/binutils/2.40-acaab/x86_64-el9/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libTRExUtils.so")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/trex-fitter" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/trex-fitter")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/trex-fitter"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/bin" TYPE EXECUTABLE FILES "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/bin/trex-fitter")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/trex-fitter" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/trex-fitter")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/trex-fitter"
         OLD_RPATH "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/lib:/cvmfs/atlas.cern.ch/repo/sw/software/0.4/StatAnalysis/0.4.2/InstallArea/x86_64-el9-gcc13-opt/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/cvmfs/sft.cern.ch/lcg/releases/binutils/2.40-acaab/x86_64-el9/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/trex-fitter")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/hupdate.exe" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/hupdate.exe")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/hupdate.exe"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/bin" TYPE EXECUTABLE FILES "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/bin/hupdate.exe")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/hupdate.exe" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/hupdate.exe")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/hupdate.exe"
         OLD_RPATH "/cvmfs/atlas.cern.ch/repo/sw/software/0.4/StatAnalysis/0.4.2/InstallArea/x86_64-el9-gcc13-opt/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/cvmfs/sft.cern.ch/lcg/releases/binutils/2.40-acaab/x86_64-el9/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/hupdate.exe")
    endif()
  endif()
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for each subdirectory.
  include("/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/yaml-cpp/cmake_install.cmake")
  include("/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/UnfoldingCode/cmake_install.cmake")
  include("/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/xroofit/cmake_install.cmake")
  include("/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/Blinder/cmake_install.cmake")

endif()

if(CMAKE_INSTALL_COMPONENT)
  set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INSTALL_COMPONENT}.txt")
else()
  set(CMAKE_INSTALL_MANIFEST "install_manifest.txt")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
file(WRITE "/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/${CMAKE_INSTALL_MANIFEST}"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
