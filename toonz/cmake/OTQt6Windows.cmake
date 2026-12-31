# Windows build requirements from https://vfxplatform.com/#reference-platform
# v143 covers several compiler releases. 14.44 corresponds to _MSC_VER 1944.
if(NOT MSVC_VERSION GREATER_EQUAL 1944)
    message(FATAL_ERROR "OTQt6 CY2027 requires MSVC Build Tools 14.44 or later (found _MSC_VER=${MSVC_VERSION}).")
endif()

# Check the SDK selected by the generator, not the host OS version.
if(CMAKE_GENERATOR MATCHES "^Visual Studio")
    set(_ot_sdk "${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}")
else()
    # Developer Command Prompt, e.g. WindowsSDKVersion=10.0.26100.0\
    string(REGEX MATCH "^[0-9.]+" _ot_sdk "$ENV{WindowsSDKVersion}")
endif()
if(NOT _ot_sdk OR _ot_sdk VERSION_LESS 10.0.22621)
    message(FATAL_ERROR "OTQt6 CY2027 requires Windows SDK 10.0.22621 or later (selected '${_ot_sdk}'). Select a Windows SDK or use a VS Developer Command Prompt.")
endif()
message(STATUS "OTQt6 CY2027: _MSC_VER=${MSVC_VERSION}, Windows SDK ${_ot_sdk}")
unset(_ot_sdk)

# The official source archive contains headers without BoostConfig.cmake.
if(POLICY CMP0167)
    cmake_policy(SET CMP0167 OLD)
endif()
set(Boost_NO_BOOST_CMAKE ON)
if(NOT BOOST_ROOT AND NOT DEFINED ENV{BOOST_ROOT})
    set(BOOST_ROOT "${SDKROOT}/boost/boost_1_91_0")
endif()
find_package(Boost 1.91 EXACT MODULE REQUIRED)
