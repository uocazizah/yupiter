/*
 * yupiter - AArch64 Linux platform output (freestanding)
 *
 * Licensed under one of: GPL-2.0, LGPL-2.1, Apache-2.0, or MIT.
 * See LICENSE and licensed/ for full terms.
 */

#include <stddef.h>

int yp_write(const char *buf, size_t len)
{
	long ret;

	__asm__ volatile (
		"mov x0, #1\n\t"       /* fd = stdout */
		"mov x1, %1\n\t"       /* buf */
		"mov x2, %2\n\t"       /* len */
		"mov x8, #64\n\t"      /* sys_write */
		"svc #0\n\t"
		"mov %0, x0\n\t"
		: "=r"(ret)
		: "r"(buf), "r"(len)
		: "x0", "x1", "x2", "x8", "memory"
	);

	if (ret < 0)
		return -1;
	return (int)ret;
}
