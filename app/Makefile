SRC_DIR        = src
INC_DIR        = inc
CORE_SRC_DIR   = ../core/src
CORE_INC_DIR   = ../core/inc
OPENCM3_DIR    = ../libopencm3
ROOT_DIR       = ../
BINARY = firmware

#######################################################################
# Basic Device Setup
LIBNAME = opencm3_stm32f4
DEFS    += -DSTM32F4
FP_FLAGS = -mfloat-abi=hard -mfpu=fpv4-sp-d16
ARCH_FLAGS = -mcpu=cortex-m4 -mthumb $(FP_FLAGS)

########################################################################
# Linkerscript
LDSCRIPT = linkerscript.ld
LDLIBS += -l$(LIBNAME)
LDFLAGS += -L$(OPENCM3_DIR)/lib


#######################################################################
# Includes
DEFS += -I$(INC_DIR)
DEFS += -I$(OPENCM3_DIR)/include
DEFS += -I$(CORE_INC_DIR)
DEFS += -I$(ROOT_DIR)
TGT_CPPFLAGS += $(DEFS)

########################################################################
# Executable

PREFIX ?= arm-none-eabi-

CC		:= $(PREFIX)gcc
CXX		:= $(PREFIX)g++
LD		:= $(PREFIX)g++
AR		:= $(PREFIX)ar
AS		:= $(PREFIX)as
OBJCOPY		:= $(PREFIX)objcopy
OBJDUMP		:= $(PREFIX)objdump
GDB		:= $(PREFIX)gdb
STFLASH		?= st-flash
OPT		:= -Os
DEBUG		:= -ggdb3
CSTD		?= -std=c99


#########################################################################
# Source Files
OBJS += $(SRC_DIR)/${BINARY}.o
OBJS += $(CORE_SRC_DIR)/system.o
OBJS += $(ROOT_DIR)/display_driver/ks0108.o
OBJS += $(ROOT_DIR)/display_driver/fonts/font_5x8.o
OBJS += $(ROOT_DIR)/display_driver/glcd.o

OBJS += $(SRC_DIR)/frame_buffer.o
OBJS += $(SRC_DIR)/dino.o
OBJS += $(SRC_DIR)/keypad.o



##########################################################################
# C Flags
TGT_CFLAGS	+= $(OPT) $(CSTD) $(DEBUG)
TGT_CFLAGS	+= $(ARCH_FLAGS)
TGT_CFLAGS	+= -Wextra -Wshadow -Wimplicit-function-declaration
TGT_CFLAGS	+= -Wredundant-decls -Wmissing-prototypes -Wstrict-prototypes
TGT_CFLAGS	+= -fno-common -ffunction-sections -fdata-sections

##########################################################################
# C++ Flags
TGT_CXXFLAGS	+= $(OPT) -std=c++17 $(DEBUG)
TGT_CXXFLAGS	+= $(ARCH_FLAGS)
TGT_CXXFLAGS	+= -Wall -Wextra -fno-common -ffunction-sections -fdata-sections
TGT_CXXFLAGS	+= -fno-exceptions -fno-rtti -MMD -MP

###############################################################################
# Linker flags

TGT_LDFLAGS		+= --static -nostartfiles
TGT_LDFLAGS		+= -T$(LDSCRIPT)
TGT_LDFLAGS		+= $(ARCH_FLAGS) $(DEBUG)
TGT_LDFLAGS		+= -Wl,-Map=$(*).map -Wl,--cref
TGT_LDFLAGS		+= -Wl,--gc-sections
ifeq ($(V),99)
TGT_LDFLAGS		+= -Wl,--print-gc-sections
endif


###############################################################################
# Used libraries

LDLIBS		+= -Wl,--start-group -lc -lgcc -lnosys -Wl,--end-group

###############################################################################
###############################################################################
###############################################################################

.SUFFIXES: .elf .bin .hex .srec .list .map .images
.SECONDEXPANSION:
.SECONDARY:

all: elf bin

elf: $(BINARY).elf
bin: $(BINARY).bin
hex: $(BINARY).hex
srec: $(BINARY).srec
list: $(BINARY).list
GENERATED_BINARIES=$(BINARY).elf $(BINARY).bin $(BINARY).hex $(BINARY).srec $(BINARY).list $(BINARY).map

images: $(BINARY).images
flash: $(BINARY).bin
	$(STFLASH) write $(BINARY).bin 0x08000000

$(OPENCM3_DIR)/lib/lib$(LIBNAME).a:
ifeq (,$(wildcard $@))
	$(warning $(LIBNAME).a not found, attempting to rebuild in $(OPENCM3_DIR))
	$(MAKE) -C $(OPENCM3_DIR) TARGETS=stm32/f4
endif

# Define a helper macro for debugging make errors online
# you can type "make print-OPENCM3_DIR" and it will show you
# how that ended up being resolved by all of the included
# makefiles.
print-%:
	@echo $*=$($*)

%.images: %.bin %.hex %.srec %.list %.map

%.bin: %.elf
	$(Q)$(OBJCOPY) -Obinary $(*).elf $(*).bin

%.hex: %.elf
	$(Q)$(OBJCOPY) -Oihex $(*).elf $(*).hex

%.srec: %.elf
	$(Q)$(OBJCOPY) -Osrec $(*).elf $(*).srec

%.list: %.elf
	$(Q)$(OBJDUMP) -S $(*).elf > $(*).list

%.elf %.map: $(OBJS) $(LDSCRIPT) $(OPENCM3_DIR)/lib/lib$(LIBNAME).a Makefile
	$(Q)$(LD) $(TGT_LDFLAGS) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $(*).elf

%.o: %.c
	$(Q)$(CC) $(TGT_CFLAGS) $(CFLAGS) $(TGT_CPPFLAGS) $(CPPFLAGS) -o $(*).o -c $(*).c

%.o: %.S
	$(Q)$(CC) $(TGT_CFLAGS) $(CFLAGS) -o $(*).o -c $(*).S

%.o: %.cxx
	$(Q)$(CXX) $(TGT_CXXFLAGS) $(CXXFLAGS) $(TGT_CPPFLAGS) $(CPPFLAGS) -o $(*).o -c $(*).cxx

%.o: %.cpp
	$(Q)$(CXX) $(TGT_CXXFLAGS) $(CXXFLAGS) $(TGT_CPPFLAGS) $(CPPFLAGS) -o $(*).o -c $(*).cpp

clean:
	$(Q)$(RM) $(GENERATED_BINARIES) generated.* $(OBJS) $(OBJS:%.o=%.d)


.PHONY: images clean elf bin hex srec list flash

-include $(OBJS:.o=.d)