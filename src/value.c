#include "value.h"

#include <string.h>
#include <assert.h>

#include "string_view.h"
#include "string_builder.h"
#include "vm.h"

#define MAKE_VALUE_BIN_OP_INT_AND_FLOAT(op_name, op_symbol) \
Value value_ ## op_name(Value a, Value b) { \
    assert(a.type == b.type && "Values must be the same type to"#op_name); \
\
    switch (a.type) { \
        case VALUE_INT: \
            return (Value) { \
                .type = a.type, \
                .as.integer = a.as.integer op_symbol b.as.integer, \
            }; \
        case VALUE_FLOAT: \
            return (Value) { \
                .type = a.type, \
                .as.floating = a.as.floating op_symbol b.as.floating, \
            }; \
        case VALUE_BOOL: \
            assert(false && "Can't "#op_name" bool"); \
        case VALUE_CHAR: \
            assert(false && "Can't "#op_name" char"); \
        case VALUE_MONOSTATE: \
            assert(false && "Can't "#op_name" monostate"); \
        case VALUE_OBJECT: \
            assert(false && "Can't "#op_name" object"); \
    } \
\
    assert(false && "Unreachable"); \
}

#define MAKE_VALUE_BIN_OP_INT(op_name, op_symbol) \
Value value_ ## op_name(Value a, Value b) { \
    assert(a.type == b.type && "Values must be the same type to"#op_name); \
\
    switch (a.type) { \
        case VALUE_INT: \
            return (Value) { \
                .type = a.type, \
                .as.integer = a.as.integer op_symbol b.as.integer, \
            }; \
        case VALUE_FLOAT: \
            assert(false && "Can't "#op_name" float"); \
        case VALUE_BOOL: \
            assert(false && "Can't "#op_name" bool"); \
        case VALUE_CHAR: \
            assert(false && "Can't "#op_name" char"); \
        case VALUE_MONOSTATE: \
            assert(false && "Can't "#op_name" monostate"); \
        case VALUE_OBJECT: \
            assert(false && "Can't "#op_name" object"); \
    } \
\
    assert(false && "Unreachable"); \
}

MAKE_VALUE_BIN_OP_INT_AND_FLOAT(sub, -)
MAKE_VALUE_BIN_OP_INT_AND_FLOAT(mul, *)
MAKE_VALUE_BIN_OP_INT_AND_FLOAT(div, /)
MAKE_VALUE_BIN_OP_INT(mod, %)

MAKE_VALUE_BIN_OP_INT(bit_and, &)
MAKE_VALUE_BIN_OP_INT(bit_xor, ^)
MAKE_VALUE_BIN_OP_INT(bit_or, |)
MAKE_VALUE_BIN_OP_INT(bit_lshift, <<)
MAKE_VALUE_BIN_OP_INT(bit_rshift, >>)

Value value_add(VM* vm, Value a, Value b) {
    assert(a.type == b.type && "Values must be the same type to add");

    switch (a.type) {
        case VALUE_INT:
            return (Value) {
                .type = a.type,
                .as.integer = a.as.integer + b.as.integer,
            };
        case VALUE_FLOAT:
            return (Value) {
                .type = a.type,
                .as.floating = a.as.floating + b.as.floating,
            };
        case VALUE_BOOL:
            assert(false && "Can't add bool");
        case VALUE_CHAR:
            assert(false && "Can't add char");
        case VALUE_MONOSTATE:
            assert(false && "Can't add monostate");
        case VALUE_OBJECT:
            return (Value) {
                .type = VALUE_OBJECT,
                .as.object = object_add(vm, a.as.object, b.as.object),
            };
    }

    assert(false && "Unreachable");
}

Object* object_add(VM* vm, Object* a, Object* b) {
    assert(a->type == b->type && "Objects must be the same type to add");

    switch (a->type) {
        case OBJECT_STRING: {
            StringObject* astr = (StringObject*) a;
            StringObject* bstr = (StringObject*) b;

            size_t length = astr->length + bstr->length;
            char* data = malloc(length);
            memcpy(data, astr->data, astr->length);
            memcpy(data + astr->length, bstr->data, bstr->length);

            // IMPORTANT: allocating here might free astr and bstr, so it is important to call it only after they have been used
            return (Object*) vm_gc_string_alloc_take_ownership(vm, data, length);
        }
    }

    assert(false && "Unreachable");
}

bool value_eq(Value a, Value b) {
    assert(a.type == b.type && "Values must be the same type to eq");

    switch (a.type) {
        case VALUE_INT:
            return a.as.integer == b.as.integer;
        case VALUE_FLOAT:
            return a.as.floating == b.as.floating;
        case VALUE_BOOL:
            return a.as.boolean == b.as.boolean;
        case VALUE_CHAR:
            return a.as.character == b.as.character;
        case VALUE_MONOSTATE:
            return true;
        case VALUE_OBJECT:
            assert(false && "todo");
    }

    assert(false && "Unreachable");
}

bool value_ne(Value a, Value b) {
    assert(a.type == b.type && "Values must be the same type to eq");

    switch (a.type) {
        case VALUE_INT:
            return a.as.integer != b.as.integer;
        case VALUE_FLOAT:
            return a.as.floating != b.as.floating;
        case VALUE_BOOL:
            return a.as.boolean != b.as.boolean;
        case VALUE_CHAR:
            return a.as.character != b.as.character;
        case VALUE_MONOSTATE:
            return false;
        case VALUE_OBJECT:
            return !value_eq(a, b);
    }

    assert(false && "Unreachable");
}

#define MAKE_VALUE_COMP(op_name, op_symbol) \
bool value_ ## op_name(Value a, Value b) { \
    assert(a.type == b.type && "Values must be the same type to"#op_name); \
\
    switch (a.type) { \
        case VALUE_INT: \
            return a.as.integer op_symbol b.as.integer; \
        case VALUE_FLOAT: \
            return a.as.floating op_symbol b.as.floating; \
        case VALUE_BOOL: \
            assert(false && "Can't "#op_name" bool"); \
        case VALUE_CHAR: \
            return a.as.character op_symbol b.as.character; \
        case VALUE_MONOSTATE: \
            assert(false && "Can't "#op_name" monostate"); \
        case VALUE_OBJECT: \
            assert(false && "Can't "#op_name" object"); \
    } \
\
    assert(false && "Unreachable"); \
}

MAKE_VALUE_COMP(lt, <);
MAKE_VALUE_COMP(le, <=);
MAKE_VALUE_COMP(gt, >);
MAKE_VALUE_COMP(ge, >=);

#define MAKE_VALUE_UNARY_OP_INT_AND_FLOAT(op_name, op_symbol) \
Value value_ ## op_name(Value value) { \
    switch (value.type) { \
        case VALUE_INT: \
            return (Value) { \
                .type = value.type, \
                .as.integer = op_symbol value.as.integer, \
            }; \
        case VALUE_FLOAT: \
            return (Value) { \
                .type = value.type, \
                .as.floating = op_symbol value.as.floating, \
            }; \
        case VALUE_BOOL: \
            assert(false && "Can't "#op_name" bool"); \
        case VALUE_CHAR: \
            assert(false && "Can't "#op_name" char"); \
        case VALUE_MONOSTATE: \
            assert(false && "Can't "#op_name" monostate"); \
        case VALUE_OBJECT: \
            assert(false && "Can't "#op_name" object"); \
    } \
\
    assert(false && "Unreachable"); \
}

#define MAKE_VALUE_UNARY_OP_INT(op_name, op_symbol) \
Value value_ ## op_name(Value value) { \
    switch (value.type) { \
        case VALUE_INT: \
            return (Value) { \
                .type = value.type, \
                .as.integer = op_symbol value.as.integer, \
            }; \
        case VALUE_FLOAT: \
            assert(false && "Can't "#op_name" float"); \
        case VALUE_BOOL: \
            assert(false && "Can't "#op_name" bool"); \
        case VALUE_CHAR: \
            assert(false && "Can't "#op_name" char"); \
        case VALUE_MONOSTATE: \
            assert(false && "Can't "#op_name" monostate"); \
        case VALUE_OBJECT: \
            assert(false && "Can't "#op_name" object"); \
    } \
\
    assert(false && "Unreachable"); \
}

#define MAKE_VALUE_UNARY_OP_BOOL(op_name, op_symbol) \
Value value_ ## op_name(Value value) { \
    switch (value.type) { \
        case VALUE_INT: \
            assert(false && "Can't "#op_name" int"); \
        case VALUE_FLOAT: \
            assert(false && "Can't "#op_name" float"); \
        case VALUE_BOOL: \
            return (Value) { \
                .type = value.type, \
                .as.boolean = op_symbol value.as.boolean, \
            }; \
        case VALUE_CHAR: \
            assert(false && "Can't "#op_name" char"); \
        case VALUE_MONOSTATE: \
            assert(false && "Can't "#op_name" monostate"); \
        case VALUE_OBJECT: \
            assert(false && "Can't "#op_name" object"); \
    } \
\
    assert(false && "Unreachable"); \
}

MAKE_VALUE_UNARY_OP_INT_AND_FLOAT(negate, -)
MAKE_VALUE_UNARY_OP_INT(bit_not, ~)
MAKE_VALUE_UNARY_OP_BOOL(not, !)

Value value_cast_int(Value value) {
    switch (value.type) {
        case VALUE_INT:
            return value;
        case VALUE_FLOAT:
            return (Value) {
                .type = VALUE_INT,
                .as.integer = value.as.floating > (f64) INT64_MAX ? INT64_MAX : value.as.floating < (f64) INT64_MIN ? INT64_MIN : (i64) value.as.floating,
            };
        case VALUE_BOOL:
            return (Value) {
                .type = VALUE_INT,
                .as.integer = (i64) value.as.boolean,
            };
        case VALUE_CHAR:
            return (Value) {
                .type = VALUE_INT,
                .as.integer = (i64) value.as.character,
            };
        case VALUE_MONOSTATE:
            assert(false && "Can't cast monostate to int");
        case VALUE_OBJECT:
            assert(false && "Can't cast object to int");
    }

    assert(false && "Unreachable");
}

Value value_cast_float(Value value) {
    switch (value.type) {
        case VALUE_INT:
            return (Value) {
                .type = VALUE_FLOAT,
                .as.floating = (f64) value.as.integer,
            };
        case VALUE_FLOAT:
            return value;
        case VALUE_BOOL:
            assert(false && "Can't cast bool to float");
        case VALUE_CHAR:
            assert(false && "Can't cast char to float");
        case VALUE_MONOSTATE:
            assert(false && "Can't cast monostate to float");
        case VALUE_OBJECT:
            assert(false && "Can't cast object to float");
    }

    assert(false && "Unreachable");
}

Value value_cast_bool(Value value) {
    switch (value.type) {
        case VALUE_INT:
            return (Value) {
                .type = VALUE_BOOL,
                .as.boolean = (bool) value.as.integer,
            };
        case VALUE_FLOAT:
            assert(false && "Can't cast float to bool");
        case VALUE_BOOL:
            return value;
        case VALUE_CHAR:
            assert(false && "Can't cast char to bool");
        case VALUE_MONOSTATE:
            assert(false && "Can't cast monostate to bool");
        case VALUE_OBJECT:
            assert(false && "Can't cast object to bool");
    }

    assert(false && "Unreachable");
}

Value value_cast_char(Value value) {
    switch (value.type) {
        case VALUE_INT:
            return (Value) {
                .type = VALUE_CHAR,
                .as.character = (char) value.as.integer,
            };
        case VALUE_FLOAT:
            assert(false && "Can't cast float to char");
        case VALUE_BOOL:
            assert(false && "Can't cast bool to char");
        case VALUE_CHAR:
            return value;
        case VALUE_MONOSTATE:
            assert(false && "Can't cast monostate to char");
        case VALUE_OBJECT:
            assert(false && "Can't cast object to char");
    }

    assert(false && "Unreachable");
}

Value value_cast_string(VM* vm, Value value) {
    // IMPORTANT: do not destroy sb, as the created string object takes ownership of its memory
    StringBuilder sb;
    dyna_init(&sb);

    switch (value.type) {
        case VALUE_INT: {
            sb_appendf(&sb, I64_FMT, value.as.integer);
        } break;
        case VALUE_FLOAT: {
            sb_appendf(&sb, "%f", value.as.floating);
        } break;
        case VALUE_BOOL: {
            sb_appendf(&sb, value.as.boolean ? "true" : "false");
        } break;
        case VALUE_CHAR: {
            sb_appendf(&sb, "%c", value.as.character);
        } break;
        case VALUE_MONOSTATE: {
            sb_appendf(&sb, "{}");
        } break;
        case VALUE_OBJECT: {
            assert(false && "todo");
        } break;
    }

    return (Value) {
        .type = VALUE_OBJECT,
        .as.object = (Object*) vm_gc_string_alloc_take_ownership(vm, sb.data, sb.length),
    };
}

void value_mark_and_trace(Value value) {
    if (value.type != VALUE_OBJECT) return;

    Object* object = value.as.object;
    if (object->marked) return;

    switch (object->type) {
        case OBJECT_STRING: {
            object->marked = true;
        } break;
    }
}

size_t object_free(Object* object) {
    size_t size = 0;

    switch (object->type) {
        case OBJECT_STRING: {
            StringObject* string = (StringObject*) object;
            free(string->data); // TODO: when I start interning strings, make sure they get deleted from the hash table and such
            size = sizeof(*string) + string->length;
        } break;
    }

    free(object);
    return size;
}

void value_fprint(FILE* file, Value value) {
    switch (value.type) {
        case VALUE_INT: {
            fprintf(file, I64_FMT, value.as.integer);
        } break;
        case VALUE_FLOAT: {
            fprintf(file, "%f", value.as.floating);
        } break;
        case VALUE_BOOL: {
            fprintf(file, "%s", value.as.boolean ? "true" : "false");
        } break;
        case VALUE_CHAR: {
            fprintf(file, "%c", value.as.character);
        } break;
        case VALUE_MONOSTATE: {
            fprintf(file, "{}");
        } break;
        case VALUE_OBJECT: {
            object_fprint(file, value.as.object);
        } break;
    }
}

void value_repr_fprint(FILE* file, Value value) {
    switch (value.type) {
        case VALUE_INT: {
            fprintf(file, I64_FMT, value.as.integer);
        } break;
        case VALUE_FLOAT: {
            fprintf(file, "%f", value.as.floating);
        } break;
        case VALUE_BOOL: {
            fprintf(file, "%s", value.as.boolean ? "true" : "false");
        } break;
        case VALUE_CHAR: {
            char_repr_quoted_fprint(file, value.as.character);
        } break;
        case VALUE_MONOSTATE: {
            fprintf(file, "{}");
        } break;
        case VALUE_OBJECT: {
            object_repr_fprint(file, value.as.object);
        } break;
    }
}

void object_fprint(FILE* file, const Object* object) {
    switch (object->type) {
        case OBJECT_STRING: {
            StringObject* string = (StringObject*) object;
            fprintf(file, SV_FMT, SV_ARG(*string));
        } break;
    }
}

void object_repr_fprint(FILE* file, const Object* object) {
    switch (object->type) {
        case OBJECT_STRING: {
            StringObject* string = (StringObject*) object;
            fputc('\"', file);

            for (size_t i = 0; i < string->length; i++) {
                char_repr_fprint(file, string->data[i]);
            }

            fputc('\"', file);
        } break;
    }
}

void constant_pool_destroy(Dyna_Value* constant_pool) {
    for (size_t i = 0; i < constant_pool->length; i++) {
        if (constant_pool->data[i].type == VALUE_OBJECT) {
            // Note: there is no need to free string.data because it wasn't allocated; it just points to the array of string literals
            // Maybe, when I introduce different types of objects, more frees will be needed
            // This is only true for the constant pool; for dynamic objects, the garbage collector will handle that
            free(constant_pool->data[i].as.object);
        }
    }

    dyna_destroy(constant_pool);
}
