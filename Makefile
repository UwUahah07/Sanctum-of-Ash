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
export LDFLAGS    := -specs=$(DEVKITPRO)/libnx/switch.specs -g $(ARCH) -L$(DEVKITPRO)/libnx/lib -L$(DEVKITPRO)/portlibs/switch/lib -Wl,-Map,$(CURDIR)/$(BUILD)/$(TARGET).map
export LIBS       := -lnx

export eboot      := $(CURDIR)/$(TARGET).elf
export nro_target := $(CURDIR)/$(TARGET).nro
export nacp_target := $(CURDIR)/$(TARGET).nacp

.PHONY: all clean

all: $(nro_target)

$(nro_target): $(eboot) $(nacp_target)

$(eboot): $(OFILES)

-include $(DEPSDIR)/*.d

clean:
	@echo "clean ... "
	@rm -rf $(BUILD) $(eboot) $(nro_target) $(nacp_target)
