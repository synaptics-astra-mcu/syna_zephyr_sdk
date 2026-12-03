# Copyright (c) 2026 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0
# MHD public interface, shared by source and archive consumers.
cmake_minimum_required(VERSION 3.22)
set(MHD_PACKAGE_DIR "${CMAKE_CURRENT_LIST_DIR}")
include("${MHD_PACKAGE_DIR}/mhd_public_features.cmake")

add_library(mhd_lib STATIC IMPORTED GLOBAL)
set_target_properties(mhd_lib PROPERTIES
    IMPORTED_LOCATION "${MHD_PACKAGE_DIR}/lib/libmhd_lib.a"
    IMPORTED_NO_SYSTEM ON)
target_include_directories(mhd_lib INTERFACE "${MHD_PACKAGE_DIR}/include")
target_compile_definitions(mhd_lib INTERFACE ${MHD_PUBLIC_FEATURE_DEFINITIONS})

if(TARGET con_boot)
    target_link_libraries(mhd_lib INTERFACE con_boot)
endif()

if(MHD_PACKAGE_HAS_APPS)
    target_include_directories(mhd_lib INTERFACE "${MHD_PACKAGE_DIR}/APPS/include")
    target_link_libraries(mhd_lib INTERFACE m)
endif()
