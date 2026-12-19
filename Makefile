TARGET          := 3ds-web-hub
BUILD           := build
SOURCES         := source
INCLUDES        := include

ARCH            := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CFLAGS          := -g -Wall -O2 $(ARCH) -ffunction-sections -fdata-sections
CFLAGS          += $(INCLUDES) -D__3DS__
CXXFLAGS        := $(CFLAGS) -fno-rtti -fno-exceptions
LDFLAGS         := -g $(ARCH) -specs=3dsx.specs -Wl,-Map,$(notdir $*.map) -Wl,--gc-sections
LIBS            := -lctru -lm

ifneq ($(BUILD),$(notdir $(CURDIR)))
export PROJECTDIR := $(CURDIR)
include $(DEVKITPRO)/libctru/3ds_rules
else
$(error This Makefile must be called from the project directory)
endif
