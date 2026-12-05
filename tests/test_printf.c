#include <yupiter.h>

int main(void)
{
	yp_printf("Hello %s %d %u %x %X %c %%\n", "yupiter", -42, 7u, 255u, 255u, '!');
	return 0;
}
