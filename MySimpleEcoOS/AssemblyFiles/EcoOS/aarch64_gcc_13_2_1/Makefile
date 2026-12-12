ROOT := $(abspath ../../../..)
OUT := $(ROOT)/BuildFiles/EcoOS/arm64-v8a/StaticRelease
SDK_PARTS := Eco.Core1 Eco.InterfaceBus1 Eco.MemoryManager1 Eco.IPCC.Mailbox1 Eco.VFB1
INCLUDES := $(foreach p,$(SDK_PARTS),-I$(ECO_FRAMEWORK)/$(p)/SharedFiles)
FLAGS := -std=gnu89 -Wall -Wextra -Werror -Wno-unused-parameter -Wno-unused-const-variable -Wno-unused-variable -O2 -ffreestanding -fno-builtin -fno-tree-loop-distribute-patterns -fno-strict-aliasing -mno-outline-atomics -march=armv8-a -mtune=cortex-a53 -mstrict-align -DECO_LIB -DECO_OS -DECO_AARCH64 -DECO_BCM283X -DUGUID_UTILITY

INCLUDES += -I../../../UnitTestFiles/HeaderFiles -I../../../../Eco.MemoryManager1Lab/SharedFiles
OBJECTS := $(OUT)/MySimpleEcoOS.o $(OUT)/MemoryTests.o $(OUT)/entry.o
SDK_LIBDIRS := $(foreach p,$(SDK_PARTS),-L$(ECO_FRAMEWORK)/$(p)/BuildFiles/EcoOS/arm64-v8a/StaticRelease)
LIBS := -l81589BFED0B84B1194524BEE623E1838 -l00000000000000000000000042757331 -lF10BC39A4F2143CF8A1E104650A2C302 -l939B1DCDB6404F7D9C072291AF252188
.PHONY: all clean
all: $(OUT)/kernel8.img
$(OUT)/MySimpleEcoOS.o: ../../../SourceFiles/MySimpleEcoOS.c Makefile
	@mkdir -p $(@D)
	$(CC) $(FLAGS) $(INCLUDES) -MMD -MP -c $< -o $@
$(OUT)/MemoryTests.o: ../../../UnitTestFiles/SourceFiles/MemoryTests.c Makefile
	@mkdir -p $(@D)
	$(CC) $(FLAGS) $(INCLUDES) -MMD -MP -c $< -o $@
$(OUT)/entry.o: ../../../SourceFiles/entry.S Makefile
	@mkdir -p $(@D)
	$(CC) $(FLAGS) $(INCLUDES) -c $< -o $@
$(OUT)/kernel.elf: $(OBJECTS) $(OUT)/lib81589BFED0B84B1194524BEE623E1838.a startup.ld
	$(CC) -nostdlib -static -Wl,-T,startup.ld,-Map,$(OUT)/kernel.map -o $@ $(OBJECTS) -L$(OUT) $(SDK_LIBDIRS) -Wl,--start-group $(LIBS) -lgcc -Wl,--end-group
$(OUT)/kernel8.img: $(OUT)/kernel.elf
	$(OBJCOPY) -O binary $< $@
clean:
	rm -f $(OBJECTS) $(OBJECTS:.o=.d) $(OUT)/kernel.elf $(OUT)/kernel8.img $(OUT)/kernel.map
-include $(OBJECTS:.o=.d)
