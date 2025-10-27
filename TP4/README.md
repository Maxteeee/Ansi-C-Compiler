# TP4: Trabajo Práctico Integrador (TPI)
## Analizador léxico, sintáctico y semántico de C

### Ficha técnica
- **Estándar de C utilizado**: C99
- **Compilador de C utilizado**: gcc
- **Versión mínima del compilador de C utilizada**: 13.3.0
- **Versión mínima de *flex* necesaria**: 2.6.4
- **Versión mínima de *bison* necesaria**: 3.8.2
- **Secuencia de comandos utilizados para compilar y ejecutar el programa**:
```bash
make all
./bin/tp4 'archivo.i'
```

### Descripción
El programa implementa un analizador lexico, sintáctico y semantico de ANSI C(C89/C90). Se realizo utilizando Bison en conjunto con Flex para la generación del código C que implemente un analizador léxico (scanner), sintáctico (parser) y semántico (rutinas semánticas y TS) que cumpla con lo requerido.

### Estructuras sintácticas reconocidas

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


### Validaciones semánticas
- **Control de tipos de datos simple**
- **Control de declaración de símbolos**
- **Validación de invocación a funciones**
- **Validación de asignación simple**
- **Validación de sentencias de salto return simples** 

### Salida del programa
El reporte se genera con los siguientes listados:
1. Listado de variables declaradas
2. Listado de funciones declaradas y definidas
3. Listado de errores semánticos
4. Listado de errores sintácticos
5. Listado de errores léxicos