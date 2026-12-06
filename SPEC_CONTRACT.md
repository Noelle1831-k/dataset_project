# Unified 4-Language ACM-Style Project & Watermark-Ready Smoke-Test Contract (`SPEC_CONTRACT v2`)

> Designed for **500 distinct multi-language (C, C++, Python, JavaScript) projects** with high-difficulty semantic-preservation test suites, aligned with **CLLMark** (`CLLMark-legacy` + future extensible AST transformation rules).

## 1. Directory Layout per Task (CLLMark Flat-`src/` Compatible!)

> **Why `src/` is flat**: `CLLMark-legacy` (`cllmark/directories.py::load_project`) reads all top-level non-JSON files of a target directory. Placing ONLY source/header files flat inside `<lang>/src/` (with `Makefile`, `package.json`, `build/` one level up) lets `cllmark embed projects/<task_id>/<lang>/src -l <lang> ...` run directly without file pollution.

```text
projects/<task_id>/
├── meta.json                  # Task metadata, SRDD taxonomy, commands, algorithm tags
├── spec.md                    # Concise language-agnostic CLI protocol & algorithm specification
├── tests/
│   ├── gen_cases.py           # Deterministic generator producing manifest.json + 20-24 hard `.in` files
│   ├── manifest.json          # Test registry (6 tags, timeouts, expected exit codes, float tol)
│   └── cases/                 # 20-24 `.in` / `.out` pairs (generated via gen_cases.py + Python Oracle)
├── py/
│   └── src/                   # Flat `.py` modules (3-5 files: main.py, models.py, core.py, algo.py, ...)
├── js/
│   ├── package.json           # Minimal: {"name":"<task_id>","private":true} (ZERO dependencies)
│   └── src/                   # Flat `.js` CommonJS modules (3-5 files: main.js, core.js, algo.js, parser.js)
├── cpp/
│   ├── Makefile               # `make` -> `./build/app`, `make clean` -> removes `build/`
│   └── src/                   # Flat `.cpp`/`.hpp` files (3-5 files: main.cpp, core.hpp, core.cpp, algo.hpp/cpp)
└── c/
    ├── Makefile               # `make` -> `./build/app`, `make clean` -> removes `build/`
    └── src/                   # Flat `.c`/`.h` files (4-6 files: main.c, types.h, core.h, core.c, algo.h, algo.c)
```

## 2. Hard ACM-Style & Zero-Dependency Constraints

1. **Zero UI / Zero Network / Zero External Packages**:
   - **C**: Pure C11 (`gcc -std=c11 -O2 -Wall -Wextra`), standard C library headers + `-lm` only.
   - **C++**: Pure C++17 (`g++ -std=c++17 -O2 -Wall -Wextra`), standard STL + `<cstdio>`/`<cmath>` only.
   - **Python**: Python 3.10+ standard library only (NO `numpy`, `pandas`, `tkinter`, `pygame`, `requests`, `sqlite3`).
   - **JavaScript**: Node.js 18+ CommonJS (`require("./...")`), ZERO npm packages (`fs` ONLY for `fs.readFileSync(0, "utf8")`).
2. **Strict Determinism & No Reflection Hazards**:
   - Pure `stdin` -> `stdout` line-protocol CLI engine (`EOF` or `QUIT` exits `0`).
   - No wall-clock time, no unseeded RNG, no external file I/O, no `fn.toString()` source-text introspection in JS.
   - Fixed numeric formatting (normalize `-0.00` -> `0.00`) and deterministic sorting / tie-breaking.
   - Domain errors & malformed commands print `ERR <CODE>` to `stdout` and keep processing (exit code `0`, NEVER crash).
3. **Substantive Multi-File Project Complexity (>= 8 Real Primary Code Files per Language!)**:
   - **MANDATORY**: Each language implementation under `<lang>/src/` MUST contain **>= 8 substantive primary implementation files** counting ONLY `.py` / `.js` / `.cpp` / `.c` (headers `.h`/`.hpp` and empty `__init__.py` do **NOT** count toward the 8!).
   - Every counted primary file MUST contain **>= 20 non-empty LOC**, **>= 1 real functional definition** (no trivial stubs/re-exports), and MUST be **actively imported/called** by the application (enforced mechanically by `smoke_runner.py`).
   - Clean 8-module decomposition (~40–85 LOC per module -> **360–680 total LOC per language**):
     * `main`, `parser`, `store`, `mutations`, `history`, `query`, `ranking`, `analytics` (plus 1 shared header `src/app.h` for C / `src/app.hpp` for C++ so all 8 `.c`/`.cpp` translation units link cleanly without header bloat!).
   - Canonical spacing & braces (`int *p`, braced `if (...) { ... } else { ... }`, braced `for`/`while` loops, standard indentation) so AST tools parse and rewrite cleanly without non-canonical layout rejection.

## 3. Soft Watermark-Friendly Natural Coding Guidelines (Non-Over-Constrained!)

> **Core Principle**: NEVER insert dead code, unused variables, or artificial "watermark bait". Instead, achieve naturally high AST transformable-node density (both for `CLLMark-legacy`'s 110 legacy+extended rule pairs AND future extensible rules) by designing **genuinely rich imperative ACM logic** (multi-step state machines, scoring/aggregation, filtering, sorting, search/DP/graph/interval/undo operations):

- **All 4 Languages (Shared Natural Idioms)**:
  - Include real multi-branch logic (`if / else if / else`), compound guard conditions (`if (a && b)`), early-return validation guards (`if (...) return ...;`), and conditional/ternary expressions (`c ? a : b` / `a if c else b`).
  - Include both `for` loops (counted index loops) and `while` loops (pointer/queue/parsing/binary-search/convergence loops), including non-trivial loop exits (`break`/`continue`) where natural.
  - Perform real numeric accumulation/updates (`+=`, `-=`, `*=`), arithmetic/bitwise computations (`x = a + b`, `n * 2`, bitmasks/flags when natural), relational & equality comparisons (`==`, `!=`, `<`, `<=`, `>`, `>=`), and both value-returning and `void` helper functions.
  - Use clean adjacent local variable declarations and straightforward imperative helper decompositions.
- **Python Natural Idioms**:
  - Use standard `print(...)` for CLI output (enables `print_flush`/`print_end` naturally alongside clean formatting).
  - Use idiomatic `range(n)` / `range(a, b)`, `[]`/`{}` literals, slice indexing (`arr[:-1]` when trimming/popping), `not in` / `is not None`, `sum(...)`, plain strings and f-strings, and initialize numeric accumulators cleanly (e.g. `total = 0; ... total += x`).
- **JavaScript Natural Idioms** *(key for solving JS low-capacity bottleneck!)*:
  - Prefer normal safe integers (`Number`, safe up to $9 \times 10^{15}$) rather than `BigInt` unless 64-bit overflow is truly unavoidable (avoids disabling JS `power` rules).
  - Mix idiomatic `const` (read-only bindings) and `let` (mutated counters/accumulators), dot property access (`item.score`), object literals (`{ id: id, val: val }` or `{ id, val }`), empty `[]`/`{}`, `parseInt(...)`/`parseFloat(...)`, `undefined` checks, array callbacks (`filter`/`map`/`sort` with arrow functions), `for` & `while` loops, and `Math.pow` / `**` when formulas naturally need powers (e.g., decay/scoring/distance/backoff).
- **C Natural Idioms**:
  - Use clean `int main(void)` (without unused `argc`/`argv`), typed helper functions taking array/pointer parameters (`int *arr, int n`), struct pointer access (`p->field`), local work arrays (`buf[i]`), canonical `int *p` spacing, and clean dynamic/bounded buffers.
- **C++ Natural Idioms**:
  - Use classic ACM C++17 style (`using namespace std;` in `.cpp` implementation files, `cin`/`cout` for simple primitive I/O where natural, `using ll = long long;` or `typedef`, range-for & classic indexed `for`/`while`, explicit single-word numeric casts like `(double)x` or `double(x)` when computing averages/ratios, `void` & value-returning helpers, and helper functions taking pointer/array or vector params).

## 4. High-Difficulty Semantic-Preservation Test Suite (`20–24` Cases via `tests/gen_cases.py`)

Watermarking experiments validate **semantic preservation**; trivial happy-path tests hide subtle AST rewrite bugs (precedence errors, double evaluation, off-by-one loops, `continue` skips, scope shadowing, in-place mutation bugs). Therefore EVERY project MUST generate **20–24 deterministic cases** covering all 6 tags:

| Tag | Required Count | Semantic-Preservation Coverage Target |
| :--- | :---: | :--- |
| `smoke` | **2** | Fast end-to-end basic workflows (for `--smoke-only` rapid checks) |
| `functional` | **8–10** | Deep multi-step stateful workflows covering every command, algorithm branch, composite query, undo/rollback, and tie-breaking |
| `boundary` | **4–5** | Empty stdin, 0/1/N loop bounds, exact `<` vs `<=` vs `==` thresholds, zero/negative/extreme numeric bounds, exact tie-breaking |
| `control_flow` | **2–3** | Tricky control-flow paths: `break`/`continue` in loops, `&&`/`||` short-circuit conditions, early-exit guards, alternating `if/else` paths |
| `error_handling` | **2–3** | Malformed commands, bad arg counts/types, missing/duplicate IDs, invalid state transitions + valid recovery commands verifying state integrity |
| `stress` | **2** | 1 medium-large deterministic workload (500–1,000 cmds) + 1 adversarial churn workload (interleaved add/update/delete/undo/query cycles) |

## 5. Build, Execution & Evaluation Metrics Contract

| Lang | Build / Syntax Command | Run Command | CLLMark Target Dir |
| :--- | :--- | :--- | :--- |
| `c` | `make clean && make` | `./build/app` | `c/src` |
| `cpp` | `make clean && make` | `./build/app` | `cpp/src` |
| `py` | `python3 -m py_compile src/*.py` | `python3 src/main.py` | `py/src` |
| `js` | `node --check src/*.js` | `node src/main.js` | `js/src` |

### Standardized Verdicts & Metrics
- **Verdicts**: `AC`, `CE`, `WA`, `RE`, `TLE`, `MLE`, `DEP_VIOLATION`.
- **Core Experiment Metrics** (`smoke_runner.py`):
  - Micro Case Pass Rate ($\sum \text{passed} / \sum \text{total}$), Macro Case Pass Rate, Project Full-Pass Rate, 4-Language Parity Rate.
  - Per-Tag Pass Rate (`smoke`, `functional`, `boundary`, `control_flow`, `error_handling`, `stress`).
  - Build / Syntax Pass Rate, Zero-Warning Rate, Static Compliance Rate.
  - **Watermark Experiment Retention Metrics** (with `--baseline`):
    - `utility_retention` (`after_pass / before_pass` on paired projects — matches `CLLMark-legacy` `benchmarks/metrics.py`!)
    - `case_retention` (`PASS->PASS / (PASS->PASS + PASS->FAIL)`)
    - `build_retention` & `syntax_retention`
    - Exact case & project regression lists (`PASS->FAIL`) and fix lists (`FAIL->PASS`)
  - **Watermarkability / AST Construct Richness Metrics** (`watermark_audit.py` / `smoke_runner.py --audit-wm`):
    - Estimated (or exact live `CLLMark` when `--cllmark-path` is provided) transformable construct families, total candidate sites, and projected Hamming(7,4) capacity eligibility!
