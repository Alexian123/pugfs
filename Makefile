CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude

BUILD_DIR = build
APPS_DIR = apps

SOURCES_C = $(shell find src -type f -name "*.c")
OBJECTS_C = $(patsubst %.c,$(BUILD_DIR)/obj/%.o,$(SOURCES_C))
HEADERS_C = $(shell find include src -type f -name "*.h" 2>/dev/null)
DEPS = $(OBJECTS_C:.o=.d)

.PHONY: all clean

all: $(BUILD_DIR)/pugfs_shell $(BUILD_DIR)/pugfs_formatter $(BUILD_DIR)/pugfs_importer

$(BUILD_DIR)/pugfs_shell: $(APPS_DIR)/pugfs_shell.c $(OBJECTS_C)
	@mkdir -p $(@D)
	$(CC) -o $@ $^ $(CFLAGS)
	@echo "--> Built executable: $@"

$(BUILD_DIR)/pugfs_formatter: $(APPS_DIR)/pugfs_formatter.c $(OBJECTS_C)
	@mkdir -p $(@D)
	$(CC) -o $@ $^ $(CFLAGS)
	@echo "--> Built executable: $@"

$(BUILD_DIR)/pugfs_importer: $(APPS_DIR)/pugfs_importer.c $(OBJECTS_C)
	@mkdir -p $(@D)
	$(CC) -o $@ $^ $(CFLAGS)
	@echo "--> Built executable: $@"

$(BUILD_DIR)/obj/%.o: %.c $(HEADERS_C)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -MMD -MP -c -o $@ $<
	@echo "--> Compiled: $<"

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPS)