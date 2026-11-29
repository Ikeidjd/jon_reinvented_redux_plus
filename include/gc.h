#pragma once

#include "typedef_utils.h"
#include "value.h"

typedef struct VM VM;

#define GC_DEFAULT_INITIAL_CAPACITY 4096

typedef struct {
    Object* top; // Linked list
    size_t allocated;
    size_t capacity;
} GC;

void gc_init(GC* self, size_t initial_capacity);
void gc_destroy(GC* self);

void vm_gc_trigger(VM* self);

// Important: do NOT do designated initialization on an object after allocating
// This is because it will zero initialize header.next if you do, making all the other objects unreachable
// external_allocation_bytes is used to account for things like the length of a string's data and such
Object* vm_gc_alloc(VM* self, Object* unallocated, size_t size_in_bytes, size_t external_allocation_bytes);

StringObject* vm_gc_string_alloc(VM* self, size_t length);
StringObject* vm_gc_string_alloc_take_ownership(VM* self, char* data, size_t length);
