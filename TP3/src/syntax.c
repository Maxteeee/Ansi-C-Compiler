#include "../include/syntax.h"
#include <string.h>

StringView make_string_ref(const char *str, size_t len) {
    StringView sv = { str, len };
    return sv;
}

StringView make_string_from_cstr(const char *str) {
    StringView sv = { str, str ? strlen(str) : 0 };
    return sv;
}
