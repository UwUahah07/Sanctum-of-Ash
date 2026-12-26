ifeq ($(strip $(DEVKITPRO)),)
$(error "Please set DEVKITPRO in your environment.")
endif

include $(DEVKITPRO)/libnx/switch_rules

APP_TITLE       := Sanctum of Ash
APP_AUTHOR      := UwUahah07
APP_VERSION     := 0.1.0

TARGET          := $(notdir $(CURDIR))
BUILD           := build
SOURCES         := source
INCLUDES        := source

export VPATH    := $(foreach dir,$(SOURCES),$(CURDIR)/$(dir))
export DEPSDIR  := $(CURDIR)/$(BUILD)

CFILES          := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
CPPFILES        := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.cpp)))
SFILES          := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.s)))

export OFILES_BIN := $(addsuffix .o,$(BINFILES))
export OFILES_SRC := $(CPPFILES:.cpp=.o) $(CFILES:.c=.o) $(SFILES:.s=.o)
export OFILES     := $(OFILES_SRC) $(OFILES_BIN)
export _GFILES    := $(addprefix $(CURDIR)/$(BUILD)/,$(OFILES))

export INCLUDE    := $(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir)) -I$(DEVKITPRO)/libnx/include -I$(DEVKITPRO)/portlibs/switch/include
export ARCH       := -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE
export CFLAGS     := -g -Wall -O2 -ffunction-sections $(ARCH) $(INCLUDE) -D__SWITCH__
export CXXFLAGS   := $(CFLAGS) -fno-rtti -fno-exceptions -std=gnu++17
export ASFLAGS    := -g $(ARCH) $(INCLUDE)

export eboot      := $(CURDIR)/$(TARGET).elf
export nro_target := $(CURDIR)/$(TARGET).nro
export nacp_target := $(CURDIR)/$(TARGET).nacp

CROSS_CXX       := $(DEVKITPRO)/devkitA64/bin/aarch64-none-elf-g++
LINK_SPECS      := -specs=$(DEVKITPRO)/libnx/switch.specs
LINK_FLAGS      := $(LINK_SPECS) -g $(ARCH) -Wl,-Map,$(CURDIR)/$(BUILD)/$(TARGET).map
LINK_LIBS       := -L$(DEVKITPRO)/libnx/lib -L$(DEVKITPRO)/portlibs/switch/lib -lnx

.PHONY: all clean

all: $(nro_target)

$(nro_target): $(eboot) $(nacp_target)

$(eboot): $(OFILES)
	@mkdir -p $(BUILD)
	@echo "linking $(notdir $@)"
	@$(CROSS_CXX) $(LINK_FLAGS) $(_GFILES) $(LINK_LIBS) -o $@

-include $(DEPSDIR)/*.d

clean:
	@echo "clean ... "
	@rm -rf $(BUILD) $(eboot) $(nro_target) $(nacp_target)
