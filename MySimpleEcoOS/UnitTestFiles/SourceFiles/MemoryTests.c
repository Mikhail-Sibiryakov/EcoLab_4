/*
 * <character encoding> Cyrillic (UTF-8 with signature) - Codepage 65001 </character encoding>
 * <summary> Public-interface memory tests. </summary>
 * <description> Laboratory 4, Binary Buddy System on Raspberry Pi 3B. </description>
 * <author> Copyright (c) 2026 Mikhail Sibiryakov. All rights reserved. </author>
 */

#include "MemoryTests.h"
#include "IdEcoMemoryManager1Lab.h"

/* Read by the headless runner; the same counters are printed on the screen. */
volatile uint32_t g_Lab4Results[3] = {0, 0, 0};
static IEcoVBIOS1Video* g_Video = 0;
static uint16_t g_Line = 0;
static struct {
    char_t* label;
    uint8_t passed;
} g_Checks[14];

/* <summary> Print one screen line using the Eco video interface. </summary>
 * <description> No hosted I/O is used. </description> */
static void Print(char_t* text, byte_t color) {
    uint32_t length = 0;
    while (text[length] != 0) {
        length++;
    }
    g_Video->pVTbl->WriteString(g_Video, 0, 0, 0, g_Line++, color, text, length);
}

/* <summary> Record one expected behavior. </summary>
 * <description> Both the display and the headless runner observe these counters. </description> */
static void Check(uint8_t ok, char_t* label) {
    uint32_t index = g_Lab4Results[0] + g_Lab4Results[1];
    g_Checks[index].label = label;
    g_Checks[index].passed = ok;
    if (ok) {
        g_Lab4Results[0]++;
    }
    else {
        g_Lab4Results[1]++;
    }
}

/* <summary> Test the real allocator through its public interfaces. </summary>
 * <description> Requests and expected block sizes are hand-calculated for this arena. </description> */
int16_t Lab4RunTests(IEcoMemoryManager1* manager, IEcoComponentFactory* factory) {
    IEcoMemoryAllocator1* memory = 0;
    ECOMEMORYMANAGER1STATUS stats;
    ECOMEMORYMANAGER1BLOCK blocks[3];
    voidptr_t a = 0;
    voidptr_t b = 0;
    voidptr_t c = 0;
    voidptr_t d = 0;
    voidptr_t resized = 0;
    uint8_t expected[16];
    uint32_t count = 3;
    uint32_t i = 0;
    uint8_t ready = 0;
    uint8_t ok = 0;
    voidptr_t output = manager;
    g_Lab4Results[0] = 0;
    g_Lab4Results[1] = 0;
    g_Lab4Results[2] = 0;
    ok = (uint8_t)(factory->pVTbl->QueryInterface(factory, 0, &output) == ERR_ECO_POINTER && output == 0);
    ok = (uint8_t)(factory->pVTbl->QueryInterface(factory, &IID_IEcoUnknown, 0) == ERR_ECO_POINTER && ok);
    output = manager;
    ok = (uint8_t)(factory->pVTbl->Alloc(factory, 0, 0, 0, &output) == ERR_ECO_POINTER && output == 0 && ok);
    ok = (uint8_t)(factory->pVTbl->Alloc(factory, 0, 0, &IID_IEcoUnknown, 0) == ERR_ECO_POINTER && ok);
    output = manager;
    ok = (uint8_t)(factory->pVTbl->Alloc(factory, 0, (IEcoUnknown*)manager, &IID_IEcoUnknown,
        &output) == ERR_ECO_NOAGGREGATION && output == 0 && ok);
    Check(ok, "Factory rejects null IID / output and aggregation");
    ready = (uint8_t)(manager->pVTbl->get_Status(manager, &stats) &&
        stats.totalSize == 524288 && stats.freeSize == 524288 && stats.usedBlocks == 0);
    if (ready) {
        ready = (uint8_t)(manager->pVTbl->QueryInterface(manager, &IID_IEcoMemoryAllocator1,
            (voidptr_t*)&memory) == 0 && memory != 0);
    }
    Check(ready, "Initial arena is completely free; allocator is available");
    if (!ready) {
        goto Finish;
    }

    a = memory->pVTbl->Alloc(memory, 1);
    b = memory->pVTbl->Alloc(memory, 33);
    c = memory->pVTbl->Alloc(memory, 100);
    manager->pVTbl->get_Status(manager, &stats);
    Check(a != 0 && b != 0 && c != 0 &&
        ((uint64_t)a & 15) == 0 && ((uint64_t)b & 15) == 0 && ((uint64_t)c & 15) == 0 &&
        memory->pVTbl->RetrieveSize(memory, a) == 1 && memory->pVTbl->RetrieveSize(memory, b) == 33 &&
        memory->pVTbl->RetrieveSize(memory, c) == 100 && stats.freeSize == 523840 && stats.usedBlocks == 3,
        "Requests 1 / 33 / 100 B reserve 64 / 128 / 256 B");
    Check(manager->pVTbl->get_UsedBlocks(manager, blocks, &count) && count == 3 &&
        blocks[0].size == 1 && blocks[1].size == 33 && blocks[2].size == 100 &&
        (((uint64_t)blocks[0].highAddr << 32) | blocks[0].lowAddr) == (uint64_t)a,
        "Used-block list reports payload addresses and sizes");
    memory->pVTbl->Free(memory, b);
    memory->pVTbl->Free(memory, a);
    memory->pVTbl->Free(memory, c);
    manager->pVTbl->get_Status(manager, &stats);
    Check(stats.freeSize == 524288 && stats.usedBlocks == 0, "Free restores the entire arena");

    /* Middle neighbours at offsets 64 and 128 belong to different buddy pairs. */
    a = memory->pVTbl->Alloc(memory, 1);
    b = memory->pVTbl->Alloc(memory, 1);
    c = memory->pVTbl->Alloc(memory, 1);
    d = memory->pVTbl->Alloc(memory, 1);
    if (a != 0 && d != 0) {
        *(uint8_t*)a = 17;
        *(uint8_t*)d = 34;
    }
    memory->pVTbl->Free(memory, b);
    memory->pVTbl->Free(memory, c);
    b = memory->pVTbl->Alloc(memory, 65);
    ok = (uint8_t)(a != 0 && b != 0 && d != 0 &&
        (uint64_t)b >= (uint64_t)a + 256 && *(uint8_t*)a == 17 && *(uint8_t*)d == 34);
    Check(ok, "Adjacent non-buddies do not merge or overlap live blocks");
    memory->pVTbl->Free(memory, b);
    memory->pVTbl->Free(memory, d);
    memory->pVTbl->Free(memory, a);

    a = memory->pVTbl->Alloc(memory, 262112);
    b = memory->pVTbl->Alloc(memory, 262112);
    c = memory->pVTbl->Alloc(memory, 1);
    manager->pVTbl->get_Status(manager, &stats);
    Check(a != 0 && b != 0 && c == 0 && stats.freeSize == 0 && stats.usedBlocks == 2,
        "Two half-arena blocks exhaust memory; next Alloc fails");
    for (i = 0; i < 16; i++) {
        expected[i] = 90;
    }
    if (a != 0) {
        memory->pVTbl->Fill(memory, a, 90, 16);
    }
    resized = memory->pVTbl->Realloc(memory, a, 262113);
    Check(a != 0 && resized == 0 && memory->pVTbl->RetrieveSize(memory, a) == 262112 &&
        memory->pVTbl->Compare(memory, a, expected, 16) == 0,
        "Failed Realloc preserves the original block and data");
    memory->pVTbl->Free(memory, a);
    memory->pVTbl->Free(memory, b);
    a = memory->pVTbl->Alloc(memory, 524256);
    Check(a != 0, "Recursive buddy merge allows one whole-arena block");
    memory->pVTbl->Free(memory, a);

    a = memory->pVTbl->Realloc(memory, 0, 16);
    if (a != 0) {
        memory->pVTbl->Copy(memory, a, expected, 16);
    }
    b = memory->pVTbl->Realloc(memory, a, 24);
    Check(a != 0 && b == a && memory->pVTbl->RetrieveSize(memory, b) == 24,
        "Realloc within block capacity keeps its address");
    c = memory->pVTbl->Realloc(memory, b, 100);
    Check(c != 0 && c != b && memory->pVTbl->RetrieveSize(memory, c) == 100 &&
        memory->pVTbl->Compare(memory, c, expected, 16) == 0,
        "Growing Realloc moves the block and preserves its data");
    ok = 0;
    if (c != 0) {
        /* Ordinary payload may contain bytes resembling allocator metadata. */
        uint32_t* data = (uint32_t*)((char_t*)c + 32);
        data[4] = 6;
        data[5] = 1;
        data[6] = 0xBADD1E01U;
        data[7] = 0;
        memory->pVTbl->Free(memory, (char_t*)c + 64);
        memory->pVTbl->Free(memory, (char_t*)c + 1);
        manager->pVTbl->get_Status(manager, &stats);
        ok = (uint8_t)(stats.usedBlocks == 1 && stats.freeSize == 524032);
    }
    resized = memory->pVTbl->Realloc(memory, c, 0);
    memory->pVTbl->Free(memory, c);
    memory->pVTbl->Free(memory, 0);
    Check(ok && resized == 0 && memory->pVTbl->Alloc(memory, 0) == 0 &&
        memory->pVTbl->Alloc(memory, 0xFFFFFFFFU) == 0,
        "Zero / overflow requests and invalid / repeated Free are safe");
    manager->pVTbl->get_Status(manager, &stats);
    Check(stats.freeSize == 524288 && stats.usedBlocks == 0,
        "All scenarios finish without lost allocations");
    memory->pVTbl->Release(memory);
Finish:
    return g_Lab4Results[1] == 0 ? 0 : ERR_ECO_FAIL;
}

/* <summary> Verify the manager selected by the bus owns the working heap. </summary>
 * <description> Allocation changes this same manager's statistics and Free restores them. </description> */
void Lab4CheckSystemHeap(IEcoInterfaceBus1* bus, IEcoInterfaceBus1MemExt* extension, IEcoMemoryManager1* manager) {
    const UGUID* cid = extension->pVTbl->get_Manager(extension);
    IEcoMemoryAllocator1* active = 0;
    IEcoUnknown* activeObject = 0;
    IEcoUnknown* expectedObject = 0;
    ECOMEMORYMANAGER1STATUS before;
    ECOMEMORYMANAGER1STATUS during;
    ECOMEMORYMANAGER1STATUS after;
    voidptr_t allocation = 0;
    uint8_t ok = 0;
    if (cid != 0 && IsEqualUGUID(cid, &CID_EcoMemoryManager1Lab) &&
        bus->pVTbl->QueryComponent(bus, cid, 0, &IID_IEcoMemoryAllocator1, (voidptr_t*)&active) == 0) {
        ok = (uint8_t)(active->pVTbl->QueryInterface(active, &IID_IEcoUnknown, (voidptr_t*)&activeObject) == 0 &&
            manager->pVTbl->QueryInterface(manager, &IID_IEcoUnknown, (voidptr_t*)&expectedObject) == 0 &&
            activeObject == expectedObject && manager->pVTbl->get_Status(manager, &before));
        if (ok) {
            allocation = active->pVTbl->Alloc(active, 1024);
            ok = (uint8_t)(allocation != 0 && manager->pVTbl->get_Status(manager, &during) &&
                during.usedBlocks == before.usedBlocks + 1 && during.freeSize + 2048 == before.freeSize);
            active->pVTbl->Free(active, allocation);
            ok = (uint8_t)(manager->pVTbl->get_Status(manager, &after) &&
                after.usedBlocks == before.usedBlocks && after.freeSize == before.freeSize && ok);
        }
    }
    if (expectedObject != 0) {
        expectedObject->pVTbl->Release(expectedObject);
    }
    if (activeObject != 0) {
        activeObject->pVTbl->Release(activeObject);
    }
    if (active != 0) {
        active->pVTbl->Release(active);
    }
    Check(ok, "System heap: Eco bus uses the buddy manager");
}

/* <summary> Display stored checks after VFB is created using the working heap. </summary>
 * <description> The completion marker is written only after all checks and screen output. </description> */
void Lab4ShowResults(IEcoVBIOS1Video* video) {
    uint32_t i;
    char_t summary[] = "RESULT: 00 PASS, 00 FAIL";
    g_Video = video;
    g_Line = 0;
    Print("LAB 4 / TASK 14 / BINARY BUDDY SYSTEM", CHARACTER_ATTRIBUTE_FORE_COLOR_YELLOW);
    Print("Raspberry Pi 3B / AArch64 / Eco bare metal", CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE);
    Print("Test arena / system heap: 512 KiB each | block: 64 B", CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE);
    for (i = 0; i < g_Lab4Results[0] + g_Lab4Results[1]; i++) {
        Print(g_Checks[i].label, g_Checks[i].passed ?
            CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN : CHARACTER_ATTRIBUTE_FORE_COLOR_RED);
    }
    summary[8] = (char_t)('0' + g_Lab4Results[0] / 10);
    summary[9] = (char_t)('0' + g_Lab4Results[0] % 10);
    summary[17] = (char_t)('0' + g_Lab4Results[1] / 10);
    summary[18] = (char_t)('0' + g_Lab4Results[1] % 10);
    Print(summary, g_Lab4Results[1] == 0 ?
        CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN : CHARACTER_ATTRIBUTE_FORE_COLOR_RED);
    g_Lab4Results[2] = 0x14C0DE;
}
