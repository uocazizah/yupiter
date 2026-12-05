# yupiter build (GNU make)
# Silent by default; use V=1 for verbose.

CC = gcc
AR = ar
CFLAGS = -std=c17 -ffreestanding -Iinclude -Wall -Wextra -fPIC
ARFLAGS = rcs
LDFLAGS =
PREFIX ?= /usr/local

Q := $(if $(V),,@)

BUILD_DIR := build
DIST_DIR := dist

OBJS := $(BUILD_DIR)/io/io.o $(BUILD_DIR)/platform/aarch64_linux.o

all: $(DIST_DIR)/libyupiter.a $(DIST_DIR)/libyupiter.so

$(DIST_DIR)/libyupiter.a: $(OBJS) | $(DIST_DIR)
	$(Q)$(AR) $(ARFLAGS) $@ $^
	$(Q)echo "AR $@"

$(DIST_DIR)/libyupiter.so: $(OBJS) | $(DIST_DIR)
	$(Q)$(CC) -shared $(LDFLAGS) -o $@ $^
	$(Q)echo "LD $@"

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(Q)mkdir -p $(dir $@)
	$(Q)$(CC) $(CFLAGS) -c $< -o $@
	$(Q)echo "CC $<"

$(BUILD_DIR) $(DIST_DIR):
	$(Q)mkdir -p $@

install: all
	$(Q)install -d $(DESTDIR)$(PREFIX)/lib $(DESTDIR)$(PREFIX)/include
	$(Q)install $(DIST_DIR)/libyupiter.a $(DIST_DIR)/libyupiter.so $(DESTDIR)$(PREFIX)/lib
	$(Q)install include/yupiter.h $(DESTDIR)$(PREFIX)/include
	$(Q)echo "INSTALLED"

clean:
	$(Q)rm -rf $(BUILD_DIR) $(DIST_DIR)

.PHONY: all install clean
