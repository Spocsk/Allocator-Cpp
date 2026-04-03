# C++ Memory Allocator

An educational project to learn how memory allocation works in C++ by implementing a custom `malloc`/`free` from scratch.

## Purpose

This project demystifies what happens under the hood when you call `malloc` and `free`. By building a simplified allocator, the goal is to understand:

- How the heap is managed at a low level
- How metadata is stored alongside allocated blocks
- How freed blocks can be reused to avoid unnecessary heap growth
- How pointer arithmetic is used to navigate between metadata and user data

## How it works

### Memory layout

Each allocation stores a small `Metadata` header immediately before the user data in memory:

```
[ Metadata (occupied, size, *next) ][ user data ... ]
                                     ^
                                     pointer returned to the caller
```

### `my_malloc(size)`

1. Walk the linked list of known blocks looking for a free block that is large enough.
2. If one is found, mark it as occupied and return a pointer past its metadata.
3. If none is found, call `sbrk` to extend the heap, place a new `Metadata` header at the start of the new region, append it to the list, and return a pointer past the header.

### `my_free(ptr)`

Subtract `sizeof(Metadata)` from the pointer to reach the header, then mark the block as free so it can be reused by a future `my_malloc` call.

## Project structure

| File | Description |
|------|-------------|
| `metadata.h` | `Metadata` struct — header stored before each allocation |
| `allocator.h` | `Allocator` class declaration |
| `allocator.cpp` | `my_malloc` and `my_free` implementation |
| `main.cpp` | Usage examples: allocation, write/read, and block reuse after free |

## Build & run

```bash
g++ -o allocator main.cpp allocator.cpp
./allocator
```

## Note on `sbrk`

`sbrk` is deprecated on modern systems and should not be used in production code. It is used here intentionally for educational purposes — it is the simplest way to request raw memory from the OS and makes the heap-growth mechanism easy to observe and reason about.
