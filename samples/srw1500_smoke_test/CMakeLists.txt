# Copyright (c) 2026 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)

add_compile_definitions(
  PINCTRL_STATE_ACTIVE=PINCTRL_STATE_PRIV_START
  PINCTRL_STATE_ACTIVE_NAME=active
)

list(APPEND EXTRA_ZEPHYR_MODULES
	${CMAKE_CURRENT_SOURCE_DIR}/../../../modules/fs/fatfs
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../optional/modules/lib/tflite-micro
)

list(PREPEND DTC_OVERLAY_FILE ${CMAKE_CURRENT_SOURCE_DIR}/app.overlay)

# MCUboot's non-builtin verification path matches the public-key hash TLV.
set(TFM_PUBLIC_KEY_FORMAT hash)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(srw1500_smoke_test)

if(CONFIG_BUILD_WITH_TFM AND ZEPHYR_MBEDTLS_3_6_MODULE_DIR)
    set_property(TARGET zephyr_property_target PROPERTY TFM_MBEDCRYPTO_PATH
        ${ZEPHYR_MBEDTLS_3_6_MODULE_DIR})
endif()

target_sources(app PRIVATE src/main.c src/cache/cache_benchmark.c)
target_sources_ifdef(CONFIG_PSA_CRYPTO app PRIVATE src/crypto/crypto_test.c)

if(CONFIG_TENSORFLOW_LITE_MICRO AND CONFIG_ETHOS_U)
	target_include_directories(app PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}/src/npu
		${CMAKE_CURRENT_SOURCE_DIR}/src/npu/models/keyword_spotting_cnn_small_int8
	)
	target_sources(app PRIVATE
		src/npu_test.cpp
		src/npu/inference_process.cpp
	)
endif()
target_include_directories(app PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/../../../modules/fs/fatfs/include
)

if(CONFIG_BUILD_WITH_TFM)
    message(STATUS "SRW1500: CONFIG_BUILD_WITH_TFM=${CONFIG_BUILD_WITH_TFM}")
    message(STATUS "SRW1500: TFM module dir=${ZEPHYR_TRUSTED_FIRMWARE_M_MODULE_DIR}")
    message(STATUS "SRW1500: TFM CMake dir=${ZEPHYR_TRUSTED_FIRMWARE_M_CMAKE_DIR}")
    if(TARGET tfm)
        message(STATUS "SRW1500: TF-M target EXISTS")
    else()
        message(STATUS "SRW1500: TF-M target DOES NOT EXIST")
    endif()
endif()

