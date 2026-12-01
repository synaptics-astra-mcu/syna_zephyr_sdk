# SPDX-License-Identifier: Apache-2.0

add_subdirectory(nvm)
add_subdirectory(fw_update)
add_subdirectory(flash_aux)
add_subdirectory(host_api)
add_subdirectory(synaprot_services)

add_subdirectory_ifdef(CONFIG_SYNA_UART_CMUX uart_cmux)
