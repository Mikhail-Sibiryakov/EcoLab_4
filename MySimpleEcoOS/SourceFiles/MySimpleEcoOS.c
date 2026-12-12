/*
 * <character encoding> Cyrillic (UTF-8 with signature) - Codepage 65001 </character encoding>
 * <summary> Eco kernel initialization and allocator UnitTest. </summary>
 * <description> Laboratory 4, Binary Buddy System on Raspberry Pi 3B. </description>
 * <author> Copyright (c) 2026 Mikhail Sibiryakov. All rights reserved. </author>
 */

#include "IEcoSystem1.h"
#include "IdEcoInterfaceBus1.h"
#include "IdEcoMemoryManager1Lab.h"
#include "IdEcoIPCCMailbox1.h"
#include "IdEcoVFB1.h"
#include "MemoryTests.h"

extern char_t __heap_start__;
extern char_t __buddy_start__;

/* <summary> Run tests and select the buddy manager before creating video services. </summary>
 * <description> Tests release their arena; the same component then owns the working Eco heap. </description> */
int16_t EcoMain(IEcoUnknown* ignored) {
    IEcoInterfaceBus1* bus = 0;
    IEcoInterfaceBus1MemExt* extension = 0;
    IEcoMemoryManager1* memory = 0;
    IEcoVFB1* framebuffer = 0;
    IEcoVBIOS1Video* video = 0;
    ECO_VFB_1_SCREEN_MODE mode;
    int16_t status = ERR_ECO_FAIL;
    (void)ignored;
    status = GetIEcoComponentFactoryPtr_00000000000000000000000042757331->pVTbl->Alloc(
        GetIEcoComponentFactoryPtr_00000000000000000000000042757331, 0, 0,
        &IID_IEcoInterfaceBus1, (voidptr_t*)&bus);
    if (status != 0 || bus == 0) {
        goto Halt;
    }
    status = bus->pVTbl->RegisterComponent(bus, &CID_EcoMemoryManager1Lab,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_81589BFED0B84B1194524BEE623E1838);
    if (status == 0) {
        status = bus->pVTbl->RegisterComponent(bus, &CID_EcoIPCCMailbox1,
            (IEcoUnknown*)GetIEcoComponentFactoryPtr_F10BC39A4F2143CF8A1E104650A2C302);
    }
    if (status == 0) {
        status = bus->pVTbl->RegisterComponent(bus, &CID_EcoVFB1,
            (IEcoUnknown*)GetIEcoComponentFactoryPtr_939B1DCDB6404F7D9C072291AF252188);
    }
    if (status != 0) {
        goto Halt;
    }
    status = bus->pVTbl->QueryInterface(bus, &IID_IEcoInterfaceBus1MemExt, (voidptr_t*)&extension);
    if (status != 0 || extension == 0) {
        goto Halt;
    }
    status = bus->pVTbl->QueryComponent(bus, &CID_EcoMemoryManager1Lab, 0,
        &IID_IEcoMemoryManager1, (voidptr_t*)&memory);
    if (status != 0 || memory == 0) {
        goto Halt;
    }
    status = memory->pVTbl->Init(memory, &__buddy_start__, 524288);
    if (status != 0) {
        goto Halt;
    }
    /* Keep results until video exists. Init refuses to discard surviving test allocations. */
    (void)Lab4RunTests(memory, GetIEcoComponentFactoryPtr_81589BFED0B84B1194524BEE623E1838);
    status = memory->pVTbl->Init(memory, &__heap_start__, 524288);
    if (status == 0) {
        status = extension->pVTbl->set_Manager(extension, &CID_EcoMemoryManager1Lab);
    }
    if (status == 0) {
        status = extension->pVTbl->set_ExpandPool(extension, 1);
    }
    if (status != 0) {
        goto Halt;
    }
    status = bus->pVTbl->QueryComponent(bus, &CID_EcoVFB1, 0, &IID_IEcoVFB1, (voidptr_t*)&framebuffer);
    if (status != 0 || framebuffer == 0) {
        goto Halt;
    }
    status = framebuffer->pVTbl->get_Mode(framebuffer, &mode);
    if (status == 0) {
        status = framebuffer->pVTbl->Create(framebuffer, 0, 0, mode.Width, mode.Height);
    }
    if (status == 0) {
        status = framebuffer->pVTbl->QueryInterface(framebuffer, &IID_IEcoVBIOS1Video, (voidptr_t*)&video);
    }
    if (status != 0 || video == 0) {
        goto Halt;
    }
    Lab4CheckSystemHeap(bus, extension, memory);
    Lab4ShowResults(video);
    /* The kernel remains resident with its services and visible final screen. */
Halt:
    for (;;) {
    }
    return status;
}
