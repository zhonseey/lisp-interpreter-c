#ifndef ERROR_H
#define ERROR_H

void err_set(const char *fmt, ...);

const char *err_last(void);

void err_clear(void);

#endif

