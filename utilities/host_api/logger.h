#ifndef __LOGGER

#include <zephyr/logging/log.h>
#define LOG_ERROR(x,...) printk(__VA_ARGS__)
#define LOG_WARN(x,...)  printk(__VA_ARGS__)
#define LOG_INFO(x,...)  printk(__VA_ARGS__)


#if defined(CONFIG_SYNA_LOG_DEBUG)
#define LOG_DEBUG(mod, fmt, ...)   SYNA_LOG_PRINT("D", mod, fmt, ##__VA_ARGS__)
#else
#define LOG_DEBUG(mod, fmt, ...)   ((void)0)
#endif

#if defined(CONFIG_SYNA_LOG_VERBOSE)
#define LOG_VERBOSE(mod, fmt, ...) SYNA_LOG_PRINT("V", mod, fmt, ##__VA_ARGS__)
#else
#define LOG_VERBOSE(mod, fmt, ...) ((void)0)
#endif

#endif
