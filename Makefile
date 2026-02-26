CC := cc
CSTD := c11
WARNINGS := -Wall -Wextra -Werror

CPPFLAGS := -Iinclude
CFLAGS := $(WARNINGS) -std=$(CSTD)
LDFLAGS :=
LDLIBS :=
FORCED_INCLUDES := -include include/xmalloc.h -include include/assertions.h

BUILD_DIR := build
WORKSHOP_DIRS := $(sort $(dir $(wildcard workshops/*/main.c)))
WORKSHOPS := $(patsubst workshops/%/,%,$(WORKSHOP_DIRS))
BINARIES := $(addprefix $(BUILD_DIR)/,$(WORKSHOPS))

.PHONY: all clean list

all: $(BINARIES)

list:
	@printf "%s\n" $(WORKSHOPS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

define WORKSHOP_RULE
$(BUILD_DIR)/$(1): $$(wildcard workshops/$(1)/*.c) | $(BUILD_DIR)
	$$(CC) $$(CPPFLAGS) $$(CFLAGS) $$(FORCED_INCLUDES) -Iworkshops/$(1) $$^ $$(LDFLAGS) $$(LDLIBS) -o $$@
endef

$(foreach ws,$(WORKSHOPS),$(eval $(call WORKSHOP_RULE,$(ws))))

clean:
	rm -rf $(BUILD_DIR)
