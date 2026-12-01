# con_boot

`con_boot` is the M52-side boot and download driver for the SRW1500 WLAN and
Bluetooth subsystems. Include `include/con_boot.h` and link the `con_boot`
library with the application.

## CMake integration

Add the driver directory to an existing CMake project and link the resulting
`con_boot` library:

```cmake
add_subdirectory(path/to/con_boot)
target_include_directories(app PRIVATE path/to/con_boot/include)
target_link_libraries(app PRIVATE con_boot)
```

Subsystem sources are included according to the platform options below.

Enable secure boot independently for each selected subsystem using
`CONFIG_WLAN_SECURE_BOOT` or `CONFIG_BT_SECURE_BOOT`: `1` enables secure boot;
`0` or undefined disables it. Supply these as CMake options, numeric compiler
definitions, or through the firmware configuration header before adding the driver:

```cmake
add_compile_definitions(CONFIG_WLAN_SECURE_BOOT=1)  # or CONFIG_BT_SECURE_BOOT=1
```

### Zephyr

Add to the application's or parent module's Kconfig, using a relative path:

```kconfig
rsource "path/to/con_boot/Kconfig"
```

Enable the required subsystem and options:

| Setting | Purpose |
| --- | --- |
| `CONFIG_WIFI_SRW1500=y` | WLAN support |
| `CONFIG_IPC_SERVICE_BACKEND_SYNA_BTSS=y` | Bluetooth IPC backend |
| `CONFIG_WLAN_SECURE_BOOT=y` / `CONFIG_BT_SECURE_BOOT=y` | Secure boot |
| `CONFIG_CON_BOOT_TRACE_LOG=y/n` | Trace output; default `y` |

### FreeRTOS

For a FreeRTOS build, select the adapter and provide the platform SDK include
directories before adding the driver:

```cmake
set(CON_BOOT_PLATFORM freertos)
set(CON_BOOT_PLATFORM_INCLUDE_DIRS path/to/freertos-and-srw1500-sdk/includes)
add_subdirectory(path/to/con_boot)
```

Enable `CONFIG_WIFI_ENABLED` for WLAN and `CONFIG_BLUETOOTH_ENABLED` or
`CONFIG_BT_IPC_INCLUDE` for Bluetooth in the consumer's CMake configuration.

### Tracing

Tracing follows `CON_BOOT_TRACE_LOG` when explicitly set, then
`CONFIG_CON_BOOT_TRACE_LOG` when defined; otherwise it follows
`CONFIG_BUILD_TYPE_DEBUG`, `CONFIG_BT_IPC_DEBUG`, or `CONFIG_WIFI_LOG_LEVEL_DBG`.
Enabling `CONFIG_CON_BOOT_SECURE_DEBUG_WLAN` or `CONFIG_CON_BOOT_SECURE_DEBUG_BT`
forces tracing on so secure-debug challenges and prompts are visible.
Console log capture requires libc `malloc/free`.

## Thread safety

The initial WLAN and Bluetooth bring-up calls are expected to be made sequentially.
Short interrupt-disabled critical sections protect read-modify-write operations on
registers shared by the two subsystems. Payload downloads do not hold a driver lock.
These APIs must not be called from an ISR.

## API usage

```c
#include "con_boot.h"

con_boot_file_info file = {
    .source = image_buffer,
    .source_size = image_size,
    .source_type = CON_BOOT_SOURCE_BUFFER,
    .dest_addr = mapped_m52_destination,
};

int32_t ret = con_boot_wlan_init();
if (ret == 0)
    ret = con_boot_wlan_download(&file, 1U, timeout_ms);
```

For Bluetooth, use `con_boot_bt_init()` and `con_boot_bt_download()`.
After `con_boot_bt_init()` succeeds, the MCU SDK fixed-flash integration can
call `con_boot_bt_fixed_flash_download()` to read BT image metadata from the
configured flash partition, download its files, and perform the bootloader
console handoff. It returns -ENOTSUP when no fixed BT flash partition is
configured. Both download APIs require successful initialization.
Pass an ordered array of descriptors for multiple files. `source_type` selects
`CON_BOOT_SOURCE_BUFFER`, `CON_BOOT_SOURCE_FLASH`, or `CON_BOOT_SOURCE_FILESYSTEM`.

`dest_addr` must be the M52-visible mapped address, not the native subsystem
address. For flash sources, `source` is the flash offset. For filesystem
sources, `source` is a NUL-terminated path. `con_boot_flash_read()` reads from
the platform flash device using a device-relative offset.

Check every return value and reinitialize the subsystem before retrying a failed boot.

## Zephyr devicetree regions

```c
uint32_t addr, size;
int32_t ret = con_boot_get_dt_region("sram_heap0", &addr, &size);
```

This exported Zephyr-only function currently supports `"sram_heap0"` only.
It fills the outputs using `DT_REG_ADDR(DT_NODELABEL(sram_heap0))` and
`DT_REG_SIZE(DT_NODELABEL(sram_heap0))`. It returns `0`, `-EINVAL` for NULL
or identical output pointers, or `-ENOTSUP` for other node labels. Outputs
are unchanged on failure. No address translation or window programming is
performed.

## Return codes

All functions return 0 on success or a negative `errno` value on failure:

- `-EINVAL`: invalid arguments, empty payloads, invalid source types, address
  overflow, or a zero timeout.
- `-EACCES`: download requested before the corresponding subsystem granted
  access.
- `-EALREADY`: download already completed for the corresponding subsystem.
- `-ETIMEDOUT`: subsystem access was not granted or the transfer exceeded its
  timeout.
- `-EIO`: window configuration failed, a transfer failed, or completion
  readback was invalid.
- `-ENODEV`: the platform flash device is unavailable.

Source readers may return platform-specific negative errors such as `-ENOENT`,
`-ENODATA`, or `-EIO`.
