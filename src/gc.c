#include "gc.h"

#include <stdlib.h>
#include <string.h>

#include "debug.h"
#include "value.h"
#include "vm.h"

void gc_init(GC* self, size_t initial_capacity) {
    *self = (GC) {
        .top = NULL,
        .allocated = 0,
        .capacity = initial_capacity,
    };
}

void gc_destroy(GC* self) {
#ifdef DEBUG_LOG_GC
    printf("DELETING ALL\n");
#endif // DEBUG_LOG_GC

    while (self->top) {
#ifdef DEBUG_LOG_GC
        printf("DELETING: %p ", self->top);
        object_repr_println(self->top);
#endif // DEBUG_LOG_GC

        Object* next = self->top->next;
        object_free(self->top);
        self->top = next;
    }
}

void vm_gc_trigger(VM* self) {
#ifdef DEBUG_LOG_GC
    printf("GC START (allocated: %zu, capacity: %zu)\n", self->gc.allocated, self->gc.capacity);
#endif // DEBUG_LOG_GC

    for (u16 i = 0; i < self->sp; i++) {
        value_mark_and_trace(self->stack[i]);
    }

    Object* prev = NULL;
    Object* object = self->gc.top;

    while (object) {
        if (object->marked) {
#ifdef DEBUG_LOG_GC
            printf("REACHABLE: %p ", object);
            object_repr_println(object);
#endif // DEBUG_LOG_GC

            object->marked = false;
            prev = object;
            object = object->next;
            continue;
        }

#ifdef DEBUG_LOG_GC
        printf("UNREACHABLE: %p ", object);
        object_repr_println(object);
#endif // DEBUG_LOG_GC

        Object* next = object->next;

        if (prev) {
            prev->next = next;
        } else {
            self->gc.top = next;
        }

        self->gc.allocated -= object_free(object);
        object = next;
    }

    self->gc.capacity = self->gc.allocated * 2;

#ifdef DEBUG_LOG_GC
    printf("GC END (allocated: %zu, capacity: %zu)\n", self->gc.allocated, self->gc.capacity);
#endif // DEBUG_LOG_GC
}

Object* vm_gc_alloc(VM* self, Object* unallocated, size_t size_in_bytes, size_t external_allocation_bytes) {
    self->gc.allocated += size_in_bytes + external_allocation_bytes;

#ifdef DEBUG_ALWAYS_GC
    vm_gc_trigger(self);
#else // DEBUG_ALWAYS_GC
    if (self->gc.allocated >= self->gc.capacity) {
        vm_gc_trigger(self);
    }
#endif // DEBUG_ALWAYS_GC

    Object* object = malloc(size_in_bytes);
    memcpy(object, unallocated, size_in_bytes);

    object->next = self->gc.top;
    self->gc.top = object;

#ifdef DEBUG_LOG_GC
    printf("ALLOCATED: %p ", object);
    object_repr_println(object);
#endif

    return object;
}

StringObject* vm_gc_string_alloc(VM* self, size_t length) {
    return vm_gc_string_alloc_take_ownership(self, malloc(length), length);
}

StringObject* vm_gc_string_alloc_take_ownership(VM* self, char* data, size_t length) {
    (void) self;

    StringObject unallocated_string = {
        .header = {
            .type = OBJECT_STRING,
        },
        .data = data,
        .length = length,
    };

    StringObject* string = (StringObject*) vm_gc_alloc(self, (Object*) &unallocated_string, sizeof(*string), length);
    return string;
}
