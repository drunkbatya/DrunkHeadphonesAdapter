#pragma once

#include <stdbool.h>

#include <furi.h>

#ifdef __cplusplus
extern "C" {
#endif

#define USBC_LOG_E(tag, format, ...) usbc_log_defer(FuriLogLevelError, tag, format, ##__VA_ARGS__)
#define USBC_LOG_W(tag, format, ...) usbc_log_defer(FuriLogLevelWarn, tag, format, ##__VA_ARGS__)
#define USBC_LOG_I(tag, format, ...) usbc_log_defer(FuriLogLevelInfo, tag, format, ##__VA_ARGS__)
#define USBC_LOG_D(tag, format, ...) usbc_log_defer(FuriLogLevelDebug, tag, format, ##__VA_ARGS__)

void usbc_log_defer(FuriLogLevel level, const char* tag, const char* format, ...)
    _ATTRIBUTE((__format__(__printf__, 3, 4)));

bool usbc_log_flush_line(void);

#ifdef __cplusplus
}
#endif
