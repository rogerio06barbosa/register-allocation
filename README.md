# DA2026 — Project 2 (T07_G01): Register Allocation via Graph Colouring

C++17 program that allocates hardware registers to program variables by
colouring an **interference graph**: variables (webs) whose live ranges overlap
interfere and must receive different registers.

Team T07_G01 — Algorithms / Data Structures course (DA), 2026.

## Problem & approach

1. Parse each variable's live ranges from the ranges file.
2. Merge connected/overlapping ranges of the same variable into **webs**
   (one graph node per web).
3. Build the interference graph: an (undirected) edge between webs whose live
   ranges overlap.
4. Colour the graph with the available registers. If colouring fails, apply
   the strategy selected in the configuration: spill webs to memory, split
   webs into smaller pieces, or fall back to a custom cost heuristic.

## Algorithms

Selected by the `algorithm:` line of the registers file:

| Algorithm | Behaviour |
|-----------|-----------|
| `basic` | Chaitin-style greedy colouring: repeatedly remove vertices of degree < N onto a stack (spilling the highest-degree vertex if none exists), then colour in reverse order with the lowest available register. Fails if `N` registers are insufficient. |
| `spilling` | As `basic`, but up to `K` webs (highest active degree) may be spilled to memory and retried on the reduced graph. |
| `splitting` | As `basic`, but up to `K` webs may be split into two sequential half-webs (highest interference degree first) to reduce interference, then retried. |
| `free` | Custom strategy: DSatur vertex selection with spilling heuristic; spill-vs-split/neighbour decisions use the cost `live-range size / (degree + 1)`. |

## Project structure

```
code/
├── CMakeLists.txt
├── Makefile                        # build + `make batch` test target
├── include/
│   ├── data_structures/Graph.h     # generic Graph / Vertex / Edge (header-only)
│   ├── algorithms/GraphColoring.h  # greedy + spilling colouring (templates)
│   ├── InterferenceGraph.h         # webs → interference graph
│   ├── RegisterAllocator.h         # Variable / LiveRange / Web / CompilerConfig + allocator
│   ├── Parser.h                    # ranges/registers parsing
│   └── Menu.h                      # interactive + batch interface
├── source/
│   ├── main.cpp                    # -b → batch mode, otherwise interactive menu
│   ├── Menu.cpp  Parser.cpp  RegisterAllocator.cpp  InterferenceGraph.cpp
│   └── algorithms/GraphColoring.cpp
├── basic/                          # datasets per algorithm variant:
├── spilling/                       #   ranges/    ranges1..6.txt (+ custom/DSatur cases)
├── splitting/                      #   registers/ registers1..3.txt (1, 2 or 3 registers)
└── free/                           #   output/    expected allocations
Documentation/                      # Doxygen HTML/LaTeX (generated, see below)
Doxyfile
```

## Prerequisites

- A C++17 compiler (`g++`)
- `make` (optional) or CMake ≥ 3.10 (optional)

## Build

```bash
cd code
make            # produces ./myProg
# or: cmake -B build && cmake --build build
```

## Run

Batch mode — run from `code/`; the output argument is a **file name** that is
written into `<algorithm>/output/`:

```bash
cd code
./myProg -b basic/ranges/ranges1.txt basic/registers/registers2.txt allocation1.txt
# -> writes basic/output/allocation1.txt
make batch      # quick smoke test with the same invocation
```

Interactive mode (menu: load files → display data/configuration → run
allocation → set output file):

```bash
./myProg
```

## Input format

Ranges file — one variable per line, `name: point, point, …`; `+`/`-` mark
(live) range starts/ends; `#` lines are comments:

```
# this line is just a comment to be ignored
sum: 7+,8,9,10-
i: 1+,2,3,4,5,6-
i: 9+,10,11,12-
i: 12+,13,14-
```

Registers file — number of registers and algorithm (with optional `, K`
parameter for `spilling`/`splitting`):

```
registers: 2
algorithm: basic
# variants: spilling, 1   |   splitting, 2   |   free
```

## Output format

Webs (sorted program points), registers used, and the web → register mapping
(`-2` = spilled in the DSatur/free strategy):

```
# Total number of webs followed by the listing of the program points of each one
# program points in each web are sorted in ascending order
webs: 3
web0: 1+, 2, 3, 4, 5, 6-
web1: 9, 10, 11, 12-, 13, 14, 20+
web2: 7+, 8, 9, 10-
# Total number of registers used, followed by assignment to webs
registers: 2
r0: web0
r1: web1
r0: web2
```

Web names and the specific register assigned to each web may differ between
valid implementations — multiple correct allocations can exist.

## Complexity (summary)

| Operation | Complexity |
|---|---|
| Parsing | `O(L)`, L = input lines |
| Greedy colouring | `O(V² + V·E)` worst case |
| Spilling / splitting | `O(K·V²)` (up to K retries) |

## Documentation

```bash
doxygen Doxyfile   # HTML in Documentation/html, LaTeX in Documentation/latex
```

See `code/basic/README.md` for the dataset → expected-allocation table of the
basic variant.
