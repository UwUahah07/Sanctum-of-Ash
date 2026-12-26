ifeq ($(strip $(DEVKITPRO)),)
$(error "Please set DEVKITPRO in your environment. export DEVKITPRO=<path to>/devkitpro")
endif

include $(DEVKITPRO)/libnx/switch_rules

APP_TITLE       := Sanctum of Ash
APP_AUTHOR      := UwUahah07
APP_VERSION     := 0.1.0

TARGET          := $(notdir $(CURDIR))
BUILD           := build
SOURCES         := source
INCLUDES        := source

CFLAGS          := -g -Wall -O2 -ffunction-sections $(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir)) -D__SWITCH__
CFLAGS          += -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE

CXXFLAGS        := $(CFLAGS) -fno-rtti -fno-exceptions -std=gnu++17

ASFLAGS         := -g $(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir))
LDFLAGS         := -specs=$(DEVKITPRO)/libnx/switch.specs -g $(ARCH) -Wl,-Map,$(BUILD)/$(TARGET).map

LIBS            := -lnx

export OUTPUT    := $(CURDIR)/$(TARGET)
export TOPDIR    := $(CURDIR)

export VPATH     := $(foreach dir,$(SOURCES),$(CURDIR)/$(dir))
export DEPSDIR   := $(CURDIR)/$(BUILD)

CFILES          := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
CPPFILES        := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.cpp)))
SFILES          := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.s)))

export OFILES_BIN := $(addsuffix .o,$(BINFILES))
export OFILES_SRC := $(CPPFILES:.cpp=.o) $(CFILES:.c=.o) $(SFILES:.s=.o)
export OFILES     := $(OFILES_SRC) $(OFILES_BIN)
export _GFILES     := $(addprefix $(CURDIR)/$(BUILD)/,$(OFILES))

export eboot      := $(OUTPUT).elf
export nro_target := $(OUTPUT).nro

.PHONY: all clean

all: $(nro_target)

$(nro_target): $(eboot)

$(eboot): $(OFILES)

-include $(DEPSDIR)/*.d

clean:
	@echo "clean ... "
	@rm -rf $(BUILD) $(OUTPUT).elf $(OUTPUT).nro $(OUTPUT).nacp
