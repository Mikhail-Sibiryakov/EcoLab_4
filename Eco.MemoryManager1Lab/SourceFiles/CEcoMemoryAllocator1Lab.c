/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   IEcoMemoryAllocator1
 * </сводка>
 *
 * <описание>
 *   Данный исходный код описывает реализацию интерфейсов IEcoMemoryAllocator1
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2016 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "CEcoMemoryManager1Lab.h"
#include "CEcoMemoryAllocator1Lab.h"

/* <summary> Recover the owner from its second interface. </summary>
 * <description> The manager and allocator share one reference counter. </description> */
static CEcoMemoryManager1Lab_623E1838* Owner(IEcoMemoryAllocator1* me) {
    if (me == 0) {
        return 0;
    }
    return (CEcoMemoryManager1Lab_623E1838*)((char_t*)me - sizeof(voidptr_t));
}

/* <summary> Link a free block into its order list. </summary> */
static void Insert(CEcoMemoryManager1Lab_623E1838* self, EcoBuddyBlock* block) {
    block->previous = 0;
    block->next = self->m_free[block->order];
    if (block->next != 0) {
        block->next->previous = block;
    }
    self->m_free[block->order] = block;
    block->requested = 0;
    block->state = ECO_BUDDY_FREE;
    block->reserved = 0;
}

/* <summary> Unlink a known free block in constant time. </summary> */
static void Remove(CEcoMemoryManager1Lab_623E1838* self, EcoBuddyBlock* block) {
    if (block->previous != 0) {
        block->previous->next = block->next;
    }
    else {
        self->m_free[block->order] = block->next;
    }
    if (block->next != 0) {
        block->next->previous = block->previous;
    }
    block->next = 0;
    block->previous = 0;
}

/* <summary> Validate a payload before reading its header. </summary>
 * <description> Range and relative alignment are checked before any dereference. </description> */
static EcoBuddyBlock* AllocatedBlock(CEcoMemoryManager1Lab_623E1838* self, voidptr_t payload) {
    uint64_t address = (uint64_t)payload;
    uint64_t base;
    uint32_t offset;
    uint32_t position = 0;
    uint32_t order;
    EcoBuddyBlock* block;
    if (self == 0 || payload == 0 || self->m_iHeapSize == 0) {
        return 0;
    }
    base = (uint64_t)self->m_pHeapStart;
    if (address < base + sizeof(EcoBuddyBlock) || address >= base + self->m_iHeapSize) {
        return 0;
    }
    offset = (uint32_t)(address - base - sizeof(EcoBuddyBlock));
    if ((offset & 63U) != 0) {
        return 0;
    }
    /* Follow the implicit split tree; payload bytes cannot establish a leaf boundary. */
    order = self->m_maxOrder;
    block = (EcoBuddyBlock*)self->m_pHeapStart;
    while (block->order < order) {
        order--;
        if (offset >= position + (1U << order)) {
            position += 1U << order;
        }
        block = (EcoBuddyBlock*)(self->m_pHeapStart + position);
    }
    if (position != offset) {
        return 0;
    }
    if (block->state != ECO_BUDDY_USED || block->order < ECO_BUDDY_MIN_ORDER ||
        block->order > self->m_maxOrder || (offset & ((1U << block->order) - 1)) != 0) {
        return 0;
    }
    return block;
}

/* <summary> Route interface queries through the canonical manager. </summary> */
int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_QueryInterface(IEcoMemoryAllocator1Ptr_t me, const UGUID* riid, voidptr_t* ppv) {
    CEcoMemoryManager1Lab_623E1838* self = Owner(me);
    if (self == 0) {
        return ERR_ECO_POINTER;
    }
    return self->m_pVTblIMgr->QueryInterface((IEcoMemoryManager1*)self, riid, ppv);
}

/* <summary> Retain the common component. </summary> */
uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_AddRef(IEcoMemoryAllocator1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* self = Owner(me);
    if (self == 0) {
        return (uint32_t)-1;
    }
    return self->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)self);
}

/* <summary> Release the common component. </summary> */
uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Release(IEcoMemoryAllocator1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* self = Owner(me);
    if (self == 0) {
        return (uint32_t)-1;
    }
    return self->m_pVTblIMgr->Release((IEcoMemoryManager1*)self);
}

/* <summary> Split the smallest available sufficient block. </summary>
 * <description> The arena supplies all headers and free-list links. </description> */
voidptr_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Alloc(IEcoMemoryAllocator1Ptr_t me, uint32_t size) {
    CEcoMemoryManager1Lab_623E1838* self = Owner(me);
    EcoBuddyBlock* block;
    EcoBuddyBlock* buddy;
    uint32_t order = ECO_BUDDY_MIN_ORDER;
    uint32_t found;
    if (self == 0 || self->m_iHeapSize < 64 || size == 0 ||
        size > self->m_iHeapSize - sizeof(EcoBuddyBlock)) {
        return 0;
    }
    while ((1U << order) < size + sizeof(EcoBuddyBlock)) {
        order++;
    }
    found = order;
    while (found <= self->m_maxOrder && self->m_free[found] == 0) {
        found++;
    }
    if (found > self->m_maxOrder) {
        return 0;
    }
    block = self->m_free[found];
    Remove(self, block);
    while (found > order) {
        found--;
        block->order = found;
        buddy = (EcoBuddyBlock*)((char_t*)block + (1U << found));
        buddy->order = found;
        Insert(self, buddy);
    }
    block->requested = size;
    block->state = ECO_BUDDY_USED;
    self->m_iAllocSize += 1U << order;
    self->m_iBlockNum++;
    return block + 1;
}

/* <summary> Merge only a free buddy of the same order. </summary>
 * <description> XOR is applied to an arena-relative offset, not an absolute address. </description> */
void ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Free(IEcoMemoryAllocator1Ptr_t me, voidptr_t pv) {
    CEcoMemoryManager1Lab_623E1838* self = Owner(me);
    EcoBuddyBlock* block = AllocatedBlock(self, pv);
    EcoBuddyBlock* buddy;
    uint32_t offset;
    uint32_t other;
    if (block == 0) {
        return;
    }
    self->m_iAllocSize -= 1U << block->order;
    self->m_iBlockNum--;
    offset = (uint32_t)((char_t*)block - self->m_pHeapStart);
    block->state = ECO_BUDDY_FREE;
    while (block->order < self->m_maxOrder) {
        other = offset ^ (1U << block->order);
        buddy = (EcoBuddyBlock*)(self->m_pHeapStart + other);
        if (buddy->state != ECO_BUDDY_FREE || buddy->order != block->order) {
            break;
        }
        Remove(self, buddy);
        if (other < offset) {
            block->state = 0;
            block = buddy;
            offset = other;
        }
        else {
            buddy->state = 0;
        }
        block->order++;
    }
    Insert(self, block);
}

/* <summary> Resize without destroying the original allocation on failure. </summary>
 * <description> Shrinking keeps capacity; growing beyond capacity allocates before freeing. </description> */
voidptr_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Realloc(IEcoMemoryAllocator1Ptr_t me, voidptr_t pv, uint32_t size) {
    CEcoMemoryManager1Lab_623E1838* self = Owner(me);
    EcoBuddyBlock* block;
    voidptr_t replacement;
    if (pv == 0) {
        return CEcoMemoryAllocator1Lab_623E1838_Alloc(me, size);
    }
    block = AllocatedBlock(self, pv);
    if (block == 0) {
        return 0;
    }
    if (size == 0) {
        CEcoMemoryAllocator1Lab_623E1838_Free(me, pv);
        return 0;
    }
    if (size <= (1U << block->order) - sizeof(EcoBuddyBlock)) {
        block->requested = size;
        return pv;
    }
    replacement = CEcoMemoryAllocator1Lab_623E1838_Alloc(me, size);
    if (replacement != 0) {
        CEcoMemoryAllocator1Lab_623E1838_Copy(me, replacement, pv, block->requested);
        CEcoMemoryAllocator1Lab_623E1838_Free(me, pv);
    }
    return replacement;
}

/* <summary> Copy bytes, including overlapping ranges, without libc. </summary> */
voidptr_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Copy(IEcoMemoryAllocator1Ptr_t me, voidptr_t pvDst, voidptr_t pvSrc, uint32_t size) {
    uint8_t* dst = (uint8_t*)pvDst;
    uint8_t* src = (uint8_t*)pvSrc;
    uint32_t i;
    if (me == 0 || dst == 0 || src == 0) {
        return 0;
    }
    if ((uint64_t)dst > (uint64_t)src && (uint64_t)dst - (uint64_t)src < size) {
        for (i = size; i > 0; i--) {
            dst[i - 1] = src[i - 1];
        }
    }
    else {
        for (i = 0; i < size; i++) {
            dst[i] = src[i];
        }
    }
    return pvDst;
}

/* <summary> Fill a range with one byte. </summary> */
voidptr_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Fill(IEcoMemoryAllocator1Ptr_t me, voidptr_t pvDst, char_t value, uint32_t size) {
    uint8_t* dst = (uint8_t*)pvDst;
    uint32_t i;
    if (me == 0 || dst == 0) {
        return 0;
    }
    for (i = 0; i < size; i++) {
        dst[i] = (uint8_t)value;
    }
    return pvDst;
}

/* <summary> Return the sign of the first differing unsigned byte. </summary> */
int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Compare(IEcoMemoryAllocator1Ptr_t me, voidptr_t pv1, voidptr_t pv2, uint32_t size) {
    uint8_t* a = (uint8_t*)pv1;
    uint8_t* b = (uint8_t*)pv2;
    uint32_t i;
    if (me == 0 || a == 0 || b == 0) {
        return -1;
    }
    for (i = 0; i < size; i++) {
        if (a[i] != b[i]) {
            return a[i] < b[i] ? -1 : 1;
        }
    }
    return 0;
}

/* <summary> Return the requested payload size of a live allocation. </summary> */
uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_RetrieveSize(IEcoMemoryAllocator1Ptr_t me, voidptr_t pv) {
    EcoBuddyBlock* block = AllocatedBlock(Owner(me), pv);
    return block != 0 ? block->requested : 0;
}
