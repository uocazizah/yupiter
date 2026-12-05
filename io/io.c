/*
 * yupiter - I/O implementation (freestanding)
 *
 * Licensed under one of: GPL-2.0, LGPL-2.1, Apache-2.0, or MIT.
 * See LICENSE and licensed/ for full terms.
 */

#include "yupiter.h"
#include "io.h"

#include <stdarg.h>
#include <stddef.h>

static int yp_write_char(char c)
{
	return yp_write(&c, 1);
}

static void yp_put_uint(unsigned long v, int base, int upper)
{
	char buf[32];
	int i = 0;
	const char *digits = upper ? "0123456789ABCDEF" : "0123456789abcdef";

	if (v == 0) {
		buf[i++] = '0';
	} else {
		while (v > 0) {
			buf[i++] = digits[v % base];
			v /= base;
		}
	}
	while (i > 0) {
		yp_write_char(buf[--i]);
	}
}

int yp_putc(int c)
{
	char ch = (char)c;
	return yp_write(&ch, 1);
}

int yp_puts(const char *s)
{
	size_t len = 0;
	const char *p = s;

	if (s == 0)
		return -1;
	while (p[len] != '\0')
		len++;
	return yp_write(s, len);
}

int yp_printf(const char *fmt, ...)
{
	va_list ap;
	int count = 0;

	if (fmt == 0)
		return -1;

	va_start(ap, fmt);
	for (const char *p = fmt; *p != '\0'; p++) {
		if (*p != '%') {
			yp_write_char(*p);
			count++;
			continue;
		}
		p++;
		if (*p == '\0')
			break;
		switch (*p) {
		case '%':
			yp_write_char('%');
			count++;
			break;
		case 'c': {
			int c = va_arg(ap, int);
			yp_write_char((char)c);
			count++;
			break;
		}
		case 's': {
			const char *s = va_arg(ap, const char *);
			if (s == 0)
				s = "(null)";
			count += yp_puts(s);
			break;
		}
		case 'd': {
			int v = va_arg(ap, int);
			if (v < 0) {
				yp_write_char('-');
				count++;
				v = -v;
			}
			yp_put_uint((unsigned long)v, 10, 0);
			count++;
			break;
		}
		case 'u': {
			unsigned int v = va_arg(ap, unsigned int);
			yp_put_uint(v, 10, 0);
			count++;
			break;
		}
		case 'x':
			yp_put_uint(va_arg(ap, unsigned int), 16, 0);
			count++;
			break;
		case 'X':
			yp_put_uint(va_arg(ap, unsigned int), 16, 1);
			count++;
			break;
		default:
			yp_write_char('%');
			yp_write_char(*p);
			count += 2;
			break;
		}
	}
	va_end(ap);
	return count;
}
