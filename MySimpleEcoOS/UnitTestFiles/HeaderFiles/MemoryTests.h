/*
 * <character encoding> Cyrillic (UTF-8 with signature) - Codepage 65001 </character encoding>
 * <summary> Bare-metal allocator scenarios. </summary>
 * <description> Laboratory 4, Binary Buddy System on Raspberry Pi 3B. </description>
 * <author> Copyright (c) 2026 Mikhail Sibiryakov. All rights reserved. </author>
 */

#ifndef LAB4_MEMORY_TESTS_H
#define LAB4_MEMORY_TESTS_H
#include "IEcoMemoryManager1.h"
#include "IEcoVBIOS1Video.h"
#include "IEcoInterfaceBus1.h"
#include "IEcoInterfaceBus1MemExt.h"
int16_t Lab4RunTests(IEcoMemoryManager1* manager, IEcoComponentFactory* factory);
void Lab4CheckSystemHeap(IEcoInterfaceBus1* bus, IEcoInterfaceBus1MemExt* extension, IEcoMemoryManager1* manager);
void Lab4ShowResults(IEcoVBIOS1Video* video);
#endif
