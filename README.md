# c-json

A minimal JSON parser written in C using a dynamic vector implementation (`c-vector`).

This project focuses on simplicity, readability, and low-level C parsing techniques without external dependencies beyond a small vector library.

---

## ✨ Features

- Parses JSON objects `{}`  
- Parses JSON arrays `[]`  
- Supports strings and numbers  
- Nested structures (objects inside arrays, etc.)  
- Lightweight AST representation  
- Dynamic memory handled via `c-vector`

---

## 🧠 Design

The parser is split into:

- **Lexer (implicit)** → pointer-based scanning  
- **Parser** → recursive descent style  
- **AST** → tree structure using `json_value`  
- **Vector layer** → dynamic arrays for objects and arrays  

No fixed-size buffers. Everything grows dynamically.

---

## 📦 Example

```c
#include <stdio.h>
#include "json.h"

int main()
{
    const char* text =
        "{\"name\":\"c-json\",\"version\":1,\"tags\":[\"c\",\"parser\"]}";

    const char* p = text;

    json_value* root = json_parse(&p);

    printf("Parsed JSON successfully\n\n");

    json_print_root(root);

    return 0;
}
