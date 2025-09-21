# TP3
## Bison para reconocimiento de estructuras sintácticas

### Ficha técnica
- **Estándar de C utilizado**: C99
- **Compilador de C utilizado**: gcc
- **Versión mínima del compilador de C utilizada**: 13.3.0
- **Versión mínima de *flex* necesaria**: 2.6.4
- **Versión mínima de *bison* necesaria**: 3.8.2
- **Secuencia de comandos utilizados para compilar y ejecutar el programa**:
```bash
make all
./bin/tp3 archivo.i
```

### Descripción
El programa implementa un analizador sintáctico para reconocer estructuras sintácticas ANSI C (C89/C90) usando Bison en conjunto con Flex. Se analiza archivos fuente .i (archivos .c preprocesados) y genera un reporte con las categorías sintácticas encontradas.

### Categorías sintácticas reconocidas

#### Expresiones
- **Primarias**: `<identificador>`, `<constante>`, `<literal cadena>` y `(<expresión>)`
- **Post-fijas**: invocaciones de funciones, operadores `++` y `--` postfijos
- **Unarias**: operadores `++` y `--` prefijos
- **Multiplicativas**: operadores `*` y `/`
- **Aditivas**: operadores `+` y `-`
- **Relacionales**: operadores `<`, `>`, `<=` y `>=`
- **De igualdad**: operadores `==` y `!=`
- **Lógicas AND**: operador `&&`
- **Lógicas OR**: operador `||`
- **De asignación**: operadores `=`, `+=`, `-=`, `*=` y `/=`

#### Declaraciones
- Variables (simples)
- Prototipos de funciones (simples)

#### Sentencias
- De expresión
- Compuestas
- De selección: `if`, `if/else` y `switch`
- De iteración: `while`, `do/while` y `for`
- Etiquetadas: `case` y `default`
- De salto: `continue`, `break` y `return`

#### Definiciones externas (globales)
- Definiciones de funciones (simples)
- Declaraciones (globales)

### Salida del programa
El reporte se genera con los siguientes listados:
1. Variables declaradas (tipo de dato y número de línea)
2. Funciones declaradas/definidas (parámetros y tipo de retorno)
3. Sentencias (tipo, número de línea y columna)
4. Estructuras sintácticas no reconocidas (errores sintácticos)
5. Cadenas no reconocidas (errores léxicos)