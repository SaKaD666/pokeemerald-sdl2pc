MODERN      ?= 0
KEEP_TEMPS  ?= 0
PORTABLE    ?= 0
IS64BIT     ?= 1
TARGET_OS       ?= NONE
TILE_RENDERER   ?= RENDERER_LARGE_DRAW
PERF_LOG        ?= 0
LTO             ?= 0

# Executable base name
ifeq ($(PERF_LOG),1)
FILE_NAME := Botis-perf
else
FILE_NAME := Botis
endif
BUILD_DIR := build
SDL2_DIR ?= build/deps/SDL2
VULKAN_DIR ?= build/deps/Vulkan

# Default to the maintained Linux 64-bit portable build.
.DEFAULT_GOAL := linux
ifeq ($(strip $(MAKECMDGOALS)),)
  PORTABLE := 1
  TARGET_OS := LINUX
  IS64BIT := 1
endif
ifeq (winwsl,$(MAKECMDGOALS))
  PORTABLE := 1
  TARGET_OS := WINDOWS
endif
ifeq (linux,$(MAKECMDGOALS))
  PORTABLE := 1
  TARGET_OS := LINUX
endif
ifeq (switch,$(MAKECMDGOALS))
  PORTABLE := 1
  TARGET_OS := SWITCH
  IS64BIT := 1
endif

#Enable MODERN if compiling portable version
ifeq ($(PORTABLE), 1)
  MODERN := 1
endif

# `make all` is an alias for the default Linux build.
ifeq ($(MAKECMDGOALS),all)
  PORTABLE := 1
  TARGET_OS := LINUX
  IS64BIT := 1
endif

ifeq ($(PORTABLE),1)
  ifneq ($(TILE_RENDERER),RENDERER_LARGE_DRAW)
    $(error Unsupported TILE_RENDERER '$(TILE_RENDERER)'; only RENDERER_LARGE_DRAW is supported)
  endif
endif

SWITCH_DEPS_DIR ?= $(CURDIR)/build/deps/switch
SWITCH_VULKAN_DIR ?= $(CURDIR)/deps/switch-vulkan
DEVKITPRO_SWITCH ?= $(SWITCH_DEPS_DIR)/opt/devkitpro

# Toolchain selection
ifeq ($(TARGET_OS),SWITCH)
  export DEVKITPRO := $(DEVKITPRO_SWITCH)
  TOOLCHAIN := $(DEVKITPRO_SWITCH)/devkitA64
  ifneq ($(wildcard $(DEVKITPRO_SWITCH)/tools/bin),)
    export PATH := $(DEVKITPRO_SWITCH)/tools/bin:$(PATH)
  endif
else
  TOOLCHAIN := $(DEVKITARM)
endif
# don't use dkP's base_tools anymore
# because the redefinition of $(CC) conflicts
# with when we want to use $(CC) to preprocess files
# thus, manually create the variables for the bin
# files, or use arm-none-eabi binaries on the system
# if dkP is not installed on this system
ifneq (,$(TOOLCHAIN))
  ifneq ($(wildcard $(TOOLCHAIN)/bin),)
    export PATH := $(TOOLCHAIN)/bin:$(PATH)
  endif
endif

BIT_WIDTH := 32
OTHER_BIT_WIDTH := 64
ASFLAGS64 :=
CPPFLAGS64 :=

# 64 bit specific stuff goes here
ifeq ($(IS64BIT),1)
  BIT_WIDTH := 64
  OTHER_BIT_WIDTH := 32
  ASFLAGS64 :=
  CPPFLAGS64 := -D VER_64BIT
endif

ifeq ($(PORTABLE),1)
  ifeq ($(TARGET_OS),WINDOWS)
    ifeq ($(IS64BIT),1)
      PREFIX := x86_64-w64-mingw32-
    else
      PREFIX := i686-w64-mingw32-
    endif # IS64BIT
  else ifeq ($(TARGET_OS),SWITCH)
    PREFIX := aarch64-none-elf-
  else # LINUX
    PREFIX :=
  endif # TARGET_OS
else
  PREFIX := arm-none-eabi-
endif

OBJCOPY := $(PREFIX)objcopy
WINDRES := $(PREFIX)windres
AS := $(PREFIX)as

EXE :=
ifeq ($(OS),Windows_NT)
  EXE := .exe
endif

ifeq ($(PORTABLE),1)
  SDL_DIR :=
  ifeq ($(IS64BIT),1)
    ifeq ($(TARGET_OS),WINDOWS)
      SDL_DIR := $(SDL2_DIR)/x86_64-w64-mingw32
    endif
    ifeq ($(TARGET_OS),SWITCH)
      ASM_PSEUDO_OP_CONV := sed -e 's/\.4byte/\.int/g;s/\.2byte/\.short/g;s/\.section[[:space:]]\+\.rodata/.section .data.rel.ro,"aw",@progbits/g'
    else
      ASM_PSEUDO_OP_CONV := sed -e 's/\.4byte/\.int/g;s/\.2byte/\.short/g'
    endif
    FIX_UNDERSCORE := $(OBJCOPY)
    LEADING_UNDERSCORE_FLAG :=
  else
    ifeq ($(TARGET_OS),WINDOWS)
      SDL_DIR := $(SDL2_DIR)/i686-w64-mingw32
    endif
    ifeq ($(TARGET_OS),SWITCH)
      ASM_PSEUDO_OP_CONV := sed -e 's/\.4byte/\.int/g;s/\.2byte/\.short/g;s/\.section[[:space:]]\+\.rodata/.section .data.rel.ro,"aw",@progbits/g'
    else
      ASM_PSEUDO_OP_CONV := sed -e 's/\.4byte/\.int/g;s/\.2byte/\.short/g'
    endif
    #FIX_UNDERSCORE is required for 32 bit windows
    ifeq ($(TARGET_OS),WINDOWS)
      FIX_UNDERSCORE := $(OBJCOPY) --prefix-symbol _
      LEADING_UNDERSCORE_FLAG := -fleading-underscore
    else
      FIX_UNDERSCORE := $(OBJCOPY)
      LEADING_UNDERSCORE_FLAG :=
    endif
  endif

  PLATFORM_LFLAGS :=
  PLATFORM_INCLUDES :=
  VULKAN_MINGW_ARCH :=
  BUILD_FEXTENSION :=
  OS_LFLAGS :=

  LIBRASHADER_DIR ?= build/deps/librashader
  LIBRASHADER_ARCH :=
  LIBRASHADER_LFLAGS :=

  ifeq ($(TARGET_OS),WINDOWS)
    OS_LFLAGS := -lwinmm -lxinput
    BUILD_FEXTENSION := .exe
    ifeq ($(IS64BIT),1)
      VULKAN_MINGW_ARCH := x86_64-w64-mingw32
      LIBRASHADER_ARCH := win64
    else
      VULKAN_MINGW_ARCH := i686-w64-mingw32
      LIBRASHADER_ARCH := win32
    endif
    PLATFORM_INCLUDES += -D PLATFORM_VULKAN -I$(VULKAN_DIR)/include
    PLATFORM_LFLAGS += -L$(VULKAN_DIR)/$(VULKAN_MINGW_ARCH)/lib -lvulkan-1
    LIBRASHADER_LFLAGS := -Wl,-Bstatic -lstdc++ -Wl,-Bdynamic -lws2_32 -luserenv -lbcrypt -lntdll -lkernel32 -ladvapi32
  else ifeq ($(TARGET_OS),SWITCH)
    BUILD_FEXTENSION := .elf
    LIBRASHADER_ARCH := switch
    PLATFORM_INCLUDES += -D__SWITCH__ -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -ftls-model=local-exec -isystem $(DEVKITPRO_SWITCH)/libnx/include -I$(DEVKITPRO_SWITCH)/portlibs/switch/include -I$(DEVKITPRO_SWITCH)/portlibs/switch/include/SDL2 -I$(SWITCH_VULKAN_DIR)/include -D PLATFORM_VULKAN -D_REENTRANT
  else
    OS_LFLAGS := -no-pie
    ifeq ($(IS64BIT),1)
      LIBRASHADER_ARCH := linux64
    else
      LIBRASHADER_ARCH := linux32
    endif
    PLATFORM_INCLUDES += -D PLATFORM_VULKAN
    PLATFORM_LFLAGS += -lvulkan
    LIBRASHADER_LFLAGS := -lstdc++ -ldl -lpthread -lm
  endif

  LIBRASHADER_LIB := $(LIBRASHADER_DIR)/lib/$(LIBRASHADER_ARCH)/liblibrashader_capi.a
  LIBRASHADER_LINK_FLAGS :=
  # librashader replaced by native lcd_perfect Vulkan pipeline

  ifeq ($(TARGET_OS),SWITCH)
    PLATFORM_LFLAGS += -specs=$(DEVKITPRO_SWITCH)/libnx/switch.specs -L$(DEVKITPRO_SWITCH)/libnx/lib -L$(DEVKITPRO_SWITCH)/portlibs/switch/lib -L$(SWITCH_DEPS_DIR)/vulkan/lib -lSDL2 $(LIBRASHADER_LINK_FLAGS) -Wl,--start-group -lvulkan -lexpat -lzstd -lz -lnx -lstdc++ -lm -Wl,--end-group -Wl,-u,vk_icdGetInstanceProcAddr -Wl,-u,vk_icdNegotiateLoaderICDInterfaceVersion -pthread
  else
    PLATFORM_LFLAGS += $(LIBRASHADER_LINK_FLAGS)
  endif

  # Required by SDL2's MinGW entry point.
  ifeq ($(TARGET_OS),WINDOWS)
    PLATFORM_LFLAGS += -lmingw32
  endif

  ifeq ($(TARGET_OS),WINDOWS)
    PLATFORM_LFLAGS += -lSDL2main -Wl,-Bstatic -lSDL2 -Wl,-Bdynamic -lm \
      -ldinput8 -ldxguid -ldxerr8 -limm32 -lole32 -loleaut32 -lshell32 -lsetupapi -lversion -luuid \
      -lgdi32 -lopengl32
  else ifneq ($(TARGET_OS),SWITCH)
    PLATFORM_LFLAGS += -lSDL2main -lSDL2 -lm
  endif
  ifeq ($(IS64BIT),0)
    PLATFORM_INCLUDES += -DSDL_DISABLE_IMMINTRIN_H -DSDL_DISABLE_MMINTRIN_H -DSDL_DISABLE_XMMINTRIN_H -DSDL_DISABLE_EMMINTRIN_H -DSDL_DISABLE_PMMINTRIN_H
  endif
else
  ASM_PSEUDO_OP_CONV := cat
  FIX_UNDERSCORE := $(OBJCOPY)
endif

# use arm-none-eabi-cpp for macOS
# as macOS's default compiler is clang
# and clang's preprocessor will warn on \u
# when preprocessing asm files, expecting a unicode literal
# we can't unconditionally use arm-none-eabi-cpp
# as installations which install binutils-arm-none-eabi
# don't come with it
ifneq ($(MODERN),1)
  ifeq ($(shell uname -s),Darwin)
    CPP := $(PREFIX)cpp
  else
    CPP := $(CC) -E
  endif
else
  CPP := $(PREFIX)cpp
endif

OBJ_DIR_NAME := $(BUILD_DIR)/emerald
MODERN_OBJ_DIR_NAME := $(BUILD_DIR)/modern
PORTABLE_EXECUTABLE_NAME := $(FILE_NAME)$(BIT_WIDTH)$(BUILD_FEXTENSION)
PORTABLE_CACHE_VARIANT := $(TARGET_OS)/$(TILE_RENDERER)
ifeq ($(DINFO),1)
  PORTABLE_CACHE_VARIANT := $(PORTABLE_CACHE_VARIANT)/debug
else ifeq ($(PERF_LOG),1)
  PORTABLE_CACHE_VARIANT := $(PORTABLE_CACHE_VARIANT)/perf
else
  PORTABLE_CACHE_VARIANT := $(PORTABLE_CACHE_VARIANT)/release
endif
ifeq ($(TARGET_OS),SWITCH)
  PORTABLE_OBJ_DIR_NAME := $(BUILD_DIR)/switch$(BIT_WIDTH)/$(PORTABLE_CACHE_VARIANT)
else
  PORTABLE_OBJ_DIR_NAME := $(BUILD_DIR)/pc$(BIT_WIDTH)/$(PORTABLE_CACHE_VARIANT)
endif
PORTABLE_EXECUTABLE_NAME_OTHER := $(FILE_NAME)$(OTHER_BIT_WIDTH)$(BUILD_FEXTENSION)
ASSETS_DIR_NAME := $(BUILD_DIR)/assets
PORTABLE_EXECUTABLE := $(PORTABLE_EXECUTABLE_NAME)

# Pick the portable executable and object directory.
ifeq ($(MODERN),0)
  OBJ_DIR := $(OBJ_DIR_NAME)
else ifeq ($(PORTABLE),1)
  OBJ_DIR := $(PORTABLE_OBJ_DIR_NAME)
else
  OBJ_DIR := $(MODERN_OBJ_DIR_NAME)
endif

# Commonly used directories
C_SUBDIR = src
ASM_SUBDIR = asm
DATA_SRC_SUBDIR = src/data
DATA_ASM_SUBDIR = data
MID_SUBDIR = sound/songs/midi

C_BUILDDIR = $(OBJ_DIR)/$(C_SUBDIR)
ASM_BUILDDIR = $(OBJ_DIR)/$(ASM_SUBDIR)
DATA_ASM_BUILDDIR = $(OBJ_DIR)/$(DATA_ASM_SUBDIR)
MID_BUILDDIR = $(OBJ_DIR)/$(MID_SUBDIR)

SHELL := bash -o pipefail

# Set flags for tools
ifeq ($(PORTABLE),1)
  ifeq ($(TARGET_OS),SWITCH)
    ASFLAGS := --defsym VER_64BIT=$(IS64BIT) --defsym MODERN=$(MODERN) --defsym PORTABLE=1 --defsym UBFIX=1
  else
    ASFLAGS := --$(BIT_WIDTH) $(ASFLAGS64) --defsym VER_64BIT=$(IS64BIT) --defsym MODERN=$(MODERN) --defsym PORTABLE=1 --defsym UBFIX=1
  endif
else
  ASFLAGS := -mcpu=arm7tdmi --defsym MODERN=$(MODERN)
endif

INCLUDE_DIRS := include
INCLUDE_CPP_ARGS := $(INCLUDE_DIRS:%=-iquote %)
INCLUDE_SCANINC_ARGS := $(INCLUDE_DIRS:%=-I %)

O_LEVEL ?= 2
CPPFLAGS := $(INCLUDE_CPP_ARGS) -Wno-trigraphs -DMODERN=$(MODERN)
ifeq ($(MODERN),0)
  CPPFLAGS += -std=gnu99 -I tools/agbcc/include -I tools/agbcc -nostdinc -undef -std=gnu89
  CC1 := tools/agbcc/bin/agbcc$(EXE)
  override CFLAGS += -mthumb-interwork -Wimplicit -Wparentheses -Werror -O$(O_LEVEL) -fhex-asm -g
else ifeq ($(PORTABLE),1)
  CPPFLAGS += -std=gnu99 -D NONMATCHING -D PORTABLE -D PLATFORM_SDL2 -D $(TILE_RENDERER) -D UBFIX $(CPPFLAGS64) $(PLATFORM_INCLUDES) -I$(ASSETS_DIR_NAME)
  ifeq ($(PERF_LOG),1)
    CPPFLAGS += -DPERF_PROFILE_LOG
  endif
  ifneq ($(SDL_DIR),)
    CPPFLAGS += -I$(SDL_DIR)/include -L$(SDL_DIR)/lib
  endif
  MODERNCC := $(PREFIX)gcc
  PATH_MODERNCC := PATH="$(PATH)" $(MODERNCC)
  ifeq ($(TARGET_OS),SWITCH)
    CPP := $(PREFIX)cpp
    PORTABLE_ARCH_CFLAG := -fPIE -fsigned-char
  else
    CPP := $(PREFIX)cpp -m$(BIT_WIDTH)
    PORTABLE_ARCH_CFLAG := -m$(BIT_WIDTH)
  endif
  CC1 	:= $(shell $(PREFIX)gcc --print-prog-name=cc1) -quiet
  override CFLAGS += -Werror=implicit-function-declaration -Wno-error=incompatible-pointer-types -Wno-error=int-conversion -Wno-trigraphs -Wimplicit -Wparentheses -Wunused $(PORTABLE_ARCH_CFLAG) -std=gnu99 $(LEADING_UNDERSCORE_FLAG) -fno-dce -fno-builtin -Wno-unused-function -DPORTABLE -DNONMATCHING -D UBFIX -DMODERN=$(MODERN)
else
  # Note: The makefile must be set up to not call these if modern == 0
  MODERNCC := $(PREFIX)gcc
  PATH_MODERNCC := PATH="$(PATH)" $(MODERNCC)
  CC1 := $(shell $(PATH_MODERNCC) --print-prog-name=cc1) -quiet
  override CFLAGS += -mthumb -mthumb-interwork -O$(O_LEVEL) -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -fno-toplevel-reorder -Wno-pointer-to-int-cast
endif

# Enable debug info if set
ifeq ($(DINFO),1)
  override CFLAGS += -g
  CPPFLAGS += -DBOTIS_DEBUG_TOOLS=1
endif

ifeq ($(PORTABLE),1)
  ifeq ($(DINFO),1)
    override CFLAGS += -O0
  else
    override CFLAGS += -O3
    ifeq ($(LTO),1)
      override CFLAGS += -flto=auto
    endif
  endif
endif

# Variable filled out in other make files
AUTO_GEN_TARGETS :=
include make_tools.mk
# Tool executables
GFX       := $(TOOLS_DIR)/gbagfx/gbagfx$(EXE)
WAV2AGB   := $(TOOLS_DIR)/wav2agb/wav2agb$(EXE)
MID       := $(TOOLS_DIR)/mid2agb/mid2agb$(EXE)
SCANINC   := $(TOOLS_DIR)/scaninc/scaninc$(EXE)
PREPROC   := $(TOOLS_DIR)/preproc/preproc$(EXE)
MAPJSON   := $(TOOLS_DIR)/mapjson/mapjson$(EXE)
JSONPROC  := $(TOOLS_DIR)/jsonproc/jsonproc$(EXE)

MAKEFLAGS += --no-print-directory

# Clear the default suffixes
.SUFFIXES:
# Don't delete intermediate files
.SECONDARY:
# Delete files that weren't built properly
.DELETE_ON_ERROR:

RULES_NO_SCAN += clean clean-assets clean-sdl2 clean-vulkan tidy tidyportable clean-platform generated clean-generated
.PHONY: all winwsl linux switch
.PHONY: $(RULES_NO_SCAN)

infoshell = $(foreach line, $(shell $1 | sed "s/ /__SPACE__/g"), $(info $(subst __SPACE__, ,$(line))))

# Check if we need to scan dependencies based on the chosen rule OR user preference
NODEP ?= 0
# Check if we need to pre-build tools and generate assets based on the chosen rule.
SETUP_PREREQS ?= 1
# Disable dependency scanning for rules that don't need it.
ifneq (,$(MAKECMDGOALS))
  ifeq (,$(filter-out $(RULES_NO_SCAN),$(MAKECMDGOALS)))
    NODEP := 1
    SETUP_PREREQS := 0
  endif
endif

.SHELLSTATUS ?= 0

ifeq ($(SETUP_PREREQS),1)
  # If set on: Default target or a rule requiring a scan
  # Forcibly execute `make tools` since we need them for what we are doing.
  $(foreach line, $(shell $(MAKE) -f make_tools.mk PORTABLE=$(PORTABLE) | sed "s/ /__SPACE__/g"), $(info $(subst __SPACE__, ,$(line))))
  ifneq ($(.SHELLSTATUS),0)
    $(error Errors occurred while building tools. See error messages above for more details)
  endif
  # Oh and also generate mapjson sources before we use `SCANINC`.
  $(foreach line, $(shell $(MAKE) generated | sed "s/ /__SPACE__/g"), $(info $(subst __SPACE__, ,$(line))))
  ifneq ($(.SHELLSTATUS),0)
    $(error Errors occurred while generating map-related sources. See error messages above for more details)
  endif
endif

# Collect sources
C_SRCS_IN := $(wildcard $(C_SUBDIR)/*.c $(C_SUBDIR)/*/*.c $(C_SUBDIR)/*/*/*.c)
C_SRCS := $(foreach src,$(C_SRCS_IN),$(if $(findstring .inc.c,$(src)),,$(src)))
C_OBJS := $(patsubst $(C_SUBDIR)/%.c,$(C_BUILDDIR)/%.o,$(C_SRCS))

C_ASM_SRCS := $(wildcard $(C_SUBDIR)/*.s $(C_SUBDIR)/*/*.s $(C_SUBDIR)/*/*/*.s)
C_ASM_OBJS := $(patsubst $(C_SUBDIR)/%.s,$(C_BUILDDIR)/%.o,$(C_ASM_SRCS))

ASM_SRCS := $(wildcard $(ASM_SUBDIR)/*.s)
ASM_OBJS := $(patsubst $(ASM_SUBDIR)/%.s,$(ASM_BUILDDIR)/%.o,$(ASM_SRCS))

DATA_ASM_SRCS := $(wildcard $(DATA_ASM_SUBDIR)/*.s)
DATA_ASM_OBJS := $(patsubst $(DATA_ASM_SUBDIR)/%.s,$(DATA_ASM_BUILDDIR)/%.o,$(DATA_ASM_SRCS))

MID_SRCS := $(wildcard $(MID_SUBDIR)/*.mid)
MID_OBJS := $(patsubst $(MID_SUBDIR)/%.mid,$(MID_BUILDDIR)/%.o,$(MID_SRCS))

ifeq ($(PORTABLE),1)
  OBJS     := $(C_OBJS) $(ASM_OBJS) $(DATA_ASM_OBJS) $(MID_OBJS)
else
  OBJS     := $(C_OBJS) $(C_ASM_OBJS) $(ASM_OBJS) $(DATA_ASM_OBJS) $(MID_OBJS)
endif

ifeq ($(TARGET_OS),WINDOWS)
  OBJS += $(OBJ_DIR)/res.o
endif

OBJS_REL := $(patsubst $(OBJ_DIR)/%,%,$(OBJS))

SUBDIRS  := $(sort $(dir $(OBJS)))
$(shell mkdir -p $(SUBDIRS))

# Platform targets build their executable directly.
all: linux
winwsl: $(PORTABLE_EXECUTABLE)
linux: $(PORTABLE_EXECUTABLE)
switch: $(FILE_NAME).nro

# Other rules
clean: tidy clean-tools clean-generated clean-assets clean-sdl2 clean-vulkan

clean-sdl2:
	rm -rf $(SDL2_DIR)

clean-vulkan:
	rm -rf $(VULKAN_DIR)

clean-assets:
	rm -rf $(ASSETS_DIR_NAME)
	rm -f $(MID_SUBDIR)/*.s
	rm -f $(DATA_ASM_SUBDIR)/layouts/layouts.inc $(DATA_ASM_SUBDIR)/layouts/layouts_table.inc
	rm -f $(DATA_ASM_SUBDIR)/maps/connections.inc $(DATA_ASM_SUBDIR)/maps/events.inc $(DATA_ASM_SUBDIR)/maps/groups.inc $(DATA_ASM_SUBDIR)/maps/headers.inc
	find sound -iname '*.bin' -exec rm {} +
	find . \( -iname '*.1bpp' -o -iname '*.4bpp' -o -iname '*.8bpp' -o -iname '*.gbapal' -o -iname '*.lz' -o -iname '*.rl' -o -iname '*.latfont' -o -iname '*.hwjpnfont' -o -iname '*.fwjpnfont' \) -exec rm {} +
	find $(DATA_ASM_SUBDIR)/maps \( -iname 'connections.inc' -o -iname 'events.inc' -o -iname 'header.inc' \) -exec rm {} +

tidy: tidyportable

tidyportable:
	rm -f $(PORTABLE_EXECUTABLE_NAME)
	rm -f $(PORTABLE_EXECUTABLE_NAME).exe
	rm -f $(PORTABLE_EXECUTABLE_NAME_OTHER)
	rm -f $(PORTABLE_EXECUTABLE_NAME_OTHER).exe
	rm -f $(FILE_NAME)64.elf $(FILE_NAME).nacp $(FILE_NAME).nro
	rm -rf $(BUILD_DIR)/pc32 $(BUILD_DIR)/pc64 $(BUILD_DIR)/switch64

clean-platform:
	rm -f $(PORTABLE_EXECUTABLE_NAME)
	rm -rf $(PORTABLE_OBJ_DIR_NAME)/src/platform

# Other rules
include graphics_file_rules.mk
include map_data_rules.mk
include json_data_rules.mk
include audio_rules.mk

# NOTE: Tools must have been built prior (FIXME)
# so you can't really call this rule directly
generated: $(AUTO_GEN_TARGETS)
	@: # Silence the "Nothing to be done for `generated'" message, which some people were confusing for an error.


%.s:   ;
%.png: ;
%.pal: ;
%.wav: ;

%.1bpp:   %.png  ; $(GFX) $< $@
%.4bpp:   %.png  ; $(GFX) $< $@
%.8bpp:   %.png  ; $(GFX) $< $@
%.gbapal: %.pal  ; $(GFX) $< $@
%.gbapal: %.png  ; $(GFX) $< $@
%.lz:     %      ; $(GFX) $< $@
%.rl:     %      ; $(GFX) $< $@

clean-generated:
	@rm -f $(AUTO_GEN_TARGETS)
	@echo "rm -f <AUTO_GEN_TARGETS>"

ifeq ($(MODERN),0)
$(C_BUILDDIR)/libc.o: CC1 := $(TOOLS_DIR)/agbcc/bin/old_agbcc$(EXE)
$(C_BUILDDIR)/libc.o: CFLAGS := -O2
$(C_BUILDDIR)/siirtc.o: CFLAGS := -mthumb-interwork
$(C_BUILDDIR)/agb_flash.o: CFLAGS := -O -mthumb-interwork
$(C_BUILDDIR)/agb_flash_1m.o: CFLAGS := -O -mthumb-interwork
$(C_BUILDDIR)/agb_flash_mx.o: CFLAGS := -O -mthumb-interwork
$(C_BUILDDIR)/m4a.o: CC1 := tools/agbcc/bin/old_agbcc$(EXE)
$(C_BUILDDIR)/record_mixing.o: CFLAGS += -ffreestanding
$(C_BUILDDIR)/librfu_intr.o: CC1 := $(TOOLS_DIR)/agbcc/bin/agbcc_arm$(EXE)
$(C_BUILDDIR)/librfu_intr.o: CFLAGS := -O2 -mthumb-interwork -quiet
else ifneq ($(PORTABLE),1)
$(C_BUILDDIR)/librfu_intr.o: CFLAGS := -mthumb-interwork -O2 -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -fno-toplevel-reorder -Wno-pointer-to-int-cast
$(C_BUILDDIR)/berry_crush.o: override CFLAGS += -Wno-address-of-packed-member
endif

# Dependency rules (for the *.c & *.s sources to .o files)
# Have to be explicit or else missing files won't be reported.

# As a side effect, they're evaluated immediately instead of when the rule is invoked.
# It doesn't look like $(shell) can be deferred so there might not be a better way (Icedude_907: there is soon).

$(C_BUILDDIR)/%.o: $(C_SUBDIR)/%.c
ifneq ($(KEEP_TEMPS),1)
	@echo "$(CC1) <flags> -o $@ $<"
	@$(CPP) $(CPPFLAGS) $< | $(PREPROC) -i -g $(ASSETS_DIR_NAME) $< charmap.txt | $(CC1) $(CFLAGS) -o - - | cat - <(echo -e ".text\n\t.align\t2, 0") | $(AS) $(ASFLAGS) -o $@ -
else
	@$(CPP) $(CPPFLAGS) $< -o $(C_BUILDDIR)/$*.i
	@$(PREPROC) -g $(ASSETS_DIR_NAME) $(C_BUILDDIR)/$*.i charmap.txt | $(CC1) $(CFLAGS) -o $(C_BUILDDIR)/$*.s
	@echo -e ".text\n\t.align\t2, 0\n" >> $(C_BUILDDIR)/$*.s
	$(AS) $(ASFLAGS) -o $@ $(C_BUILDDIR)/$*.s
endif

$(C_BUILDDIR)/%.d: $(C_SUBDIR)/%.c
	$(SCANINC) -M $@ -g $(ASSETS_DIR_NAME) $(INCLUDE_SCANINC_ARGS) -I tools/agbcc/include $<

ifneq ($(NODEP),1)
-include $(addprefix $(OBJ_DIR)/,$(C_SRCS:.c=.d))
endif

$(ASM_BUILDDIR)/%.o: $(ASM_SUBDIR)/%.s
	$(AS) $(ASFLAGS) -o $@ $<
	$(FIX_UNDERSCORE) $@

$(ASM_BUILDDIR)/%.d: $(ASM_SUBDIR)/%.s
	$(SCANINC) -M $@ -g $(ASSETS_DIR_NAME) $(INCLUDE_SCANINC_ARGS) -I "" $<

ifneq ($(NODEP),1)
-include $(addprefix $(OBJ_DIR)/,$(ASM_SRCS:.s=.d))
endif

$(C_BUILDDIR)/%.o: $(C_SUBDIR)/%.s
	$(PREPROC) $< charmap.txt | $(CPP) $(INCLUDE_SCANINC_ARGS) - | $(PREPROC) -ie $< charmap.txt | $(AS) $(ASFLAGS) -o $@

$(C_BUILDDIR)/%.d: $(C_SUBDIR)/%.s
	$(SCANINC) -M $@ -g $(ASSETS_DIR_NAME) $(INCLUDE_SCANINC_ARGS) -I "" $<

ifneq ($(NODEP),1)
-include $(addprefix $(OBJ_DIR)/,$(C_ASM_SRCS:.s=.d))
endif

$(DATA_ASM_BUILDDIR)/%.o: $(DATA_ASM_SUBDIR)/%.s
	$(PREPROC) $< charmap.txt | $(CPP) $(INCLUDE_SCANINC_ARGS) - | $(PREPROC) -ie $< charmap.txt | $(ASM_PSEUDO_OP_CONV) | $(AS) $(ASFLAGS) -o $@
	$(FIX_UNDERSCORE) $@

$(DATA_ASM_BUILDDIR)/%.d: $(DATA_ASM_SUBDIR)/%.s
	$(SCANINC) -M $@ -g $(ASSETS_DIR_NAME) $(INCLUDE_SCANINC_ARGS) -I "" $<

ifneq ($(NODEP),1)
-include $(addprefix $(OBJ_DIR)/,$(DATA_ASM_SRCS:.s=.d))
endif

$(ASSETS_DIR_NAME)/embedded_shader.h: shader.slangp shader.slang
	@mkdir -p $(dir $@)
	xxd -i shader.slangp > $@
	xxd -i shader.slang >> $@

$(C_BUILDDIR)/platform/vulkan_shader.o: $(ASSETS_DIR_NAME)/embedded_shader.h
$(C_BUILDDIR)/platform/vulkan_shader.d: $(ASSETS_DIR_NAME)/embedded_shader.h

$(ASSETS_DIR_NAME)/embedded_icon.h: $(C_SUBDIR)/platform/win32res/icon.bmp
	@mkdir -p $(dir $@)
	(cd $(C_SUBDIR)/platform/win32res && xxd -i icon.bmp) > $(abspath $@)

$(C_BUILDDIR)/platform/sdl2.o: $(ASSETS_DIR_NAME)/embedded_icon.h

$(ASSETS_DIR_NAME)/embedded_gba_compute.h: $(C_SUBDIR)/platform/gba_render.comp
	@mkdir -p $(dir $@)
	glslangValidator -V $< -o $(ASSETS_DIR_NAME)/gba_render.spv
	(cd $(ASSETS_DIR_NAME) && xxd -i gba_render.spv) > $@

$(ASSETS_DIR_NAME)/embedded_lcd_perfect.h: $(C_SUBDIR)/platform/lcd_perfect.vert $(C_SUBDIR)/platform/lcd_perfect.frag
	@mkdir -p $(dir $@)
	glslangValidator -V $(C_SUBDIR)/platform/lcd_perfect.vert -o $(ASSETS_DIR_NAME)/lcd_perfect_vert.spv
	glslangValidator -V $(C_SUBDIR)/platform/lcd_perfect.frag -o $(ASSETS_DIR_NAME)/lcd_perfect_frag.spv
	(cd $(ASSETS_DIR_NAME) && xxd -i lcd_perfect_vert.spv && xxd -i lcd_perfect_frag.spv) > $@

$(C_BUILDDIR)/platform/vulkan_video.o: $(ASSETS_DIR_NAME)/embedded_gba_compute.h $(ASSETS_DIR_NAME)/embedded_lcd_perfect.h
$(C_BUILDDIR)/platform/vulkan_video.d: $(ASSETS_DIR_NAME)/embedded_gba_compute.h $(ASSETS_DIR_NAME)/embedded_lcd_perfect.h
$(C_BUILDDIR)/platform/sdl2.d: $(ASSETS_DIR_NAME)/embedded_icon.h

$(OBJ_DIR)/res.o: $(C_SUBDIR)/platform/win32res/res.rc $(C_SUBDIR)/platform/win32res/icon.ico
	$(WINDRES) $< -o $@

# Link the portable executable directly from the selected objects.
ifeq ($(TARGET_OS),SWITCH)
$(PORTABLE_EXECUTABLE): $(OBJS)
	$(MODERNCC) $(CFLAGS) -Wl,--demangle $^ $(PLATFORM_LFLAGS) $(OS_LFLAGS) -o $@

$(FILE_NAME).nacp: Makefile
	nacptool --create "Botis" "pret / pokeemerald / sdl2pc" "6.6.6" $@

$(FILE_NAME).nro: $(PORTABLE_EXECUTABLE) $(FILE_NAME).nacp icon.jpg
	elf2nro $< $@ --nacp=$(FILE_NAME).nacp --icon=icon.jpg
else
$(PORTABLE_EXECUTABLE): $(OBJS)
	$(MODERNCC) $(CFLAGS) -Wl,--demangle $^ -static-libgcc -L$(SDL_DIR)/lib $(PLATFORM_LFLAGS) $(OS_LFLAGS) -o $@
endif
