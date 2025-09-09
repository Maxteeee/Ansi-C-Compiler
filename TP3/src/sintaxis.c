#include "../include/sintaxis.h"
#include <string.h>

StringView crear_referencia_cadena(const char *cadena, size_t longitud) {
    StringView sv = { cadena, longitud };
    return sv;
}

StringView crear_cadena_desde_cstr(const char *cadena) {
    StringView sv = { cadena, cadena ? strlen(cadena) : 0 };
    return sv;
}
