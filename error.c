#include "error.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static char ERRBUF[512];
static int HAS_ERR = 0;

void err_set(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(ERRBUF, sizeof(ERRBUF), fmt, ap);
    va_end(ap);
    ERRBUF[sizeof(ERRBUF) - 1] = '\0';
    HAS_ERR = 1;
}

const char *err_last(void) {
    return HAS_ERR ? ERRBUF : NULL;
}

void err_clear(void) {
    ERRBUF[0] = '\0';
    HAS_ERR = 0;
}
