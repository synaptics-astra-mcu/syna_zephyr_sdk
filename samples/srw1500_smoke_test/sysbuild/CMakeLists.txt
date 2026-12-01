# SPDX-License-Identifier: Apache-2.0

# Select the bootloader before Sysbuild runs Kconfig and creates child images.
# The board's sysbuild.cmake runs too late to change that selection.
if(BOARD STREQUAL "srw1500_rdk/srw1500/ns" AND
   NOT DEFINED SB_CONF_FILE AND NOT DEFINED ENV{SB_CONF_FILE})
  set(app_extra_conf ${EXTRA_CONF_FILE})
  if(DEFINED srw1500_smoke_test_EXTRA_CONF_FILE)
    set(app_extra_conf ${srw1500_smoke_test_EXTRA_CONF_FILE})
  endif()
  set(app_xip FALSE)
  foreach(conf_file IN LISTS app_extra_conf)
    cmake_path(ABSOLUTE_PATH conf_file BASE_DIRECTORY "${APP_DIR}")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${conf_file}")
    file(STRINGS "${conf_file}" xip_settings
         REGEX "^(CONFIG_XIP=[yn]|# CONFIG_XIP is not set)$")
    foreach(setting IN LISTS xip_settings)
      if(setting STREQUAL "CONFIG_XIP=y")
        set(app_xip TRUE)
      else()
        set(app_xip FALSE)
      endif()
    endforeach()
  endforeach()
  if(app_xip)
    set(SB_CONF_FILE
        "${CMAKE_CURRENT_LIST_DIR}/../../../boards/syna/astra_sr/srw1500/sysbuild_xip.conf")
  endif()
endif()

find_package(Sysbuild REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(sysbuild LANGUAGES)
