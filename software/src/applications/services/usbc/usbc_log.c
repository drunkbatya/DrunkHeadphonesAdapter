#include <applications/services/usbc/usbc_log.h>

#include <stdarg.h>
#include <stdio.h>

#define USBC_LOG_LINE_COUNT 24
#define USBC_LOG_LINE_SIZE  112

typedef struct {
    FuriLogLevel level;
    const char* tag;
    uint32_t tick;
    char text[USBC_LOG_LINE_SIZE];
} UsbcLogLine;

typedef struct {
    UsbcLogLine lines[USBC_LOG_LINE_COUNT];
    uint8_t head;
    uint8_t count;
    uint32_t dropped_count;
    const char* dropped_tag;
} UsbcLog;

static UsbcLog usbc_log = {0};

void usbc_log_defer(FuriLogLevel level, const char* tag, const char* format, ...) {
    furi_check(!FURI_IS_ISR());
    if(level > furi_log_get_level()) {
        return;
    }
    if(usbc_log.count == USBC_LOG_LINE_COUNT) {
        usbc_log.dropped_count++;
        usbc_log.dropped_tag = tag;
        return;
    }
    UsbcLogLine* line = &usbc_log.lines[(usbc_log.head + usbc_log.count) % USBC_LOG_LINE_COUNT];
    line->level = level;
    line->tag = tag;
    line->tick = furi_get_tick();
    va_list args;
    va_start(args, format);
    vsnprintf(line->text, sizeof(line->text), format, args);
    va_end(args);
    usbc_log.count++;
}

bool usbc_log_flush_line(void) {
    furi_check(!FURI_IS_ISR());
    if(usbc_log.count > 0) {
        const UsbcLogLine* line = &usbc_log.lines[usbc_log.head];
        furi_log_print_format(line->level, line->tag, "@%lu %s", line->tick, line->text);
        usbc_log.head = (usbc_log.head + 1) % USBC_LOG_LINE_COUNT;
        usbc_log.count--;
        return true;
    }
    if(usbc_log.dropped_count > 0) {
        furi_log_print_format(
            FuriLogLevelWarn,
            usbc_log.dropped_tag,
            "%lu log lines dropped",
            usbc_log.dropped_count);
        usbc_log.dropped_count = 0;
        return true;
    }
    return false;
}
