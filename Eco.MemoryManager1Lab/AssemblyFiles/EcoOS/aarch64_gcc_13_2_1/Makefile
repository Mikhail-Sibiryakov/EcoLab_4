ROOT := $(abspath ../../../..)
OUT := $(ROOT)/BuildFiles/EcoOS/arm64-v8a/StaticRelease
SDK_PARTS := Eco.Core1 Eco.InterfaceBus1 Eco.MemoryManager1 Eco.IPCC.Mailbox1 Eco.VFB1
INCLUDES := $(foreach p,$(SDK_PARTS),-I$(ECO_FRAMEWORK)/$(p)/SharedFiles)
FLAGS := -std=gnu89 -Wall -Wextra -Werror -Wno-unused-parameter -Wno-unused-const-variable -Wno-unused-variable -O2 -ffreestanding -fno-builtin -fno-tree-loop-distribute-patterns -fno-strict-aliasing -mno-outline-atomics -march=armv8-a -mtune=cortex-a53 -mstrict-align -DECO_LIB -DECO_OS -DECO_AARCH64 -DECO_BCM283X -DUGUID_UTILITY

SOURCES := CEcoMemoryManager1Lab CEcoMemoryAllocator1Lab CEcoMemoryManager1LabFactory
OBJECTS := $(addprefix $(OUT)/,$(addsuffix .o,$(SOURCES)))
.PHONY: all clean
all: $(OUT)/lib81589BFED0B84B1194524BEE623E1838.a
$(OUT)/%.o: ../../../SourceFiles/%.c Makefile
	@mkdir -p $(@D)
	$(CC) $(FLAGS) $(INCLUDES) -I../../../HeaderFiles -I../../../SharedFiles -MMD -MP -c $< -o $@
$(OUT)/lib81589BFED0B84B1194524BEE623E1838.a: $(OBJECTS)
	rm -f $@
	$(AR) rcs $@ $^
clean:
	rm -f $(OBJECTS) $(OBJECTS:.o=.d) $(OUT)/lib81589BFED0B84B1194524BEE623E1838.a
-include $(OBJECTS:.o=.d)
