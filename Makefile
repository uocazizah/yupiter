# yupiter build (GNU make)
# Silent by default; use V=1 for verbose.

CC = aarch64-linux-gnu-gcc
AR = aarch64-linux-gnu-gcc-ar
CFLAGS = -std=c17 -ffreestanding -Iinclude -Wall -Wextra -fPIC
ARFLAGS = rcs
LDFLAGS =
PREFIX ?= /usr/local

Q := $(if $(V),,@)

OBJS := io/io.o platform/aarch64_linux.o

all: libyupiter.a libyupiter.so

libyupiter.a: $(OBJS)
	$(Q)$(AR) $(ARFLAGS) $@ $(OBJS)
	$(Q)echo "AR $@"

libyupiter.so: $(OBJS)
	$(Q)$(CC) -shared $(LDFLAGS) -o $@ $(OBJS)
	$(Q)echo "LD $@"

%.o: %.c
	$(Q)$(CC) $(CFLAGS) -c $< -o $@
	$(Q)echo "CC $<"

install: all
	$(Q)install -d $(DESTDIR)$(PREFIX)/lib $(DESTDIR)$(PREFIX)/include
	$(Q)install libyupiter.a libyupiter.so $(DESTDIR)$(PREFIX)/lib
	$(Q)install include/yupiter.h $(DESTDIR)$(PREFIX)/include
	$(Q)echo "INSTALLED"

clean:
	$(Q)rm -f $(OBJS) libyupiter.a libyupiter.so

.PHONY: all install clean
