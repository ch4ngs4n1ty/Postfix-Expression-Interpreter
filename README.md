# Postfix Expression Interpreter
**C · Parsing · Expression trees · Symbol tables**

A terminal interpreter that parses space-separated postfix expressions, builds expression trees, evaluates them, and prints an infix representation. An optional symbol-table file initializes named values.

## Build and use

The supplied Makefile targets a POSIX C99 environment. Linux is the original build environment.

```bash
make -B
./interp
```

At the prompt, try:

```text
2 3 +
```

Use **Ctrl+D** to finish. To initialize symbols:

```bash
./interp sym.1
```

Lines may contain `#` comments. Keep tokens separated by spaces. Input is read through a fixed 256-byte buffer.

## Source map

| Files | Responsibility |
| --- | --- |
| [interp.c](interp.c) | Read/evaluate/print loop and process entry |
| [parser.c](parser.c), [parser.h](parser.h) | Token parsing, operator handling, evaluation |
| [stack.c](stack.c), [stack.h](stack.h) | Stack used during parsing |
| [tree_node.c](tree_node.c), [tree_node.h](tree_node.h) | Expression-tree nodes |
| [symtab.c](symtab.c), [symtab.h](symtab.h) | Symbol storage and lookup |
| [sym.1](sym.1) | Example symbol-table input |

The parser includes arithmetic, assignment, and conditional operator handling. Consult [parser.h](parser.h) for exact token definitions.

## Portability and scope

A macOS build currently fails because the project's `stack_t` typedef conflicts with a system type. The original coursework implementation is preserved; use its intended Linux toolchain or address that naming conflict in a separate portability change.

Committed binaries and object files are machine-specific; rebuild with `make -B`. There is no configured automated test suite. This is a compact educational interpreter, not a general-purpose language runtime.
