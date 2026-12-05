/*
 * yupiter - core I/O library (freestanding)
 *
 * Licensed under one of: GPL-2.0, LGPL-2.1, Apache-2.0, or MIT.
 * See LICENSE and licensed/ for full terms.
 */

#ifndef YUPITER_H
#define YUPITER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdarg.h>

int yp_write(const char *buf, size_t len);
int yp_putc(int c);
int yp_puts(const char *s);
int yp_printf(const char *fmt, ...);

#ifdef __cplusplus
}
#endif

#endif /* YUPITER_H */
