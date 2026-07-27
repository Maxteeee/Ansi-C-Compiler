# ANSI C (89/90) Compiler Frontend 

A comprehensive, step-by-step implementation of a lexical, syntactic, and semantic analyzer for the ANSI C standard. This repository showcases the evolution of a compiler's frontend, from a basic Deterministic Finite Automaton (DFA) to a full parser using Flex and Bison.

## Project Architecture & Evolution

The project is structured into four incremental stages (directories), each building upon the concepts of the previous one:

*   **[TP1] DFA for Integer Constants:** A manual implementation of a Deterministic Finite Automaton in C to recognize, validate, and classify integer constants according to the C standard.
*   **[TP2] Lexical Analyzer:** Tokenization of ANSI C code using **Flex**. Defines regular expressions for language keywords, identifiers, literals, and operators.
*   **[TP3] Syntactic Analyzer:** Integration of **Bison** to define Context-Free Grammars (CFG). Validates the syntax structure of the source code and detects structural errors.
*   **[TP4] Semantic Analyzer:** The final and most complex iteration. Adds semantic rules, scope validation, type checking, and symbol table management to ensure the logical correctness of the parsed code.

## Tech Stack

*   **Core Language:** C
*   **Lexer Generator:** Flex
*   **Parser Generator:** Bison
*   **Environment & Build:** Linux (POSIX), GCC, Make

## Getting Started

Each stage is self-contained with its own source code, test cases, and compilation instructions. 

To run a specific phase of the compiler, navigate to its directory and read the local instructions:

1. Navigate to the desired module (e.g., `cd TP4`)
2. Follow the instructions in the local `README.md` to compile and execute the analyzer against the provided test files.

---

*Developed as part of the Syntax and Semantics of Languages coursework.*