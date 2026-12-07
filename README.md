# `dataset_project` — 500 Multi-Language (C / C++ / Python / JS) ACM-Style Projects for Code Watermarking

A large-scale, execution-verified project-level code dataset designed for **semantic-preservation evaluation of AST-based code watermarking** (aligned with [`CLLMark-legacy`](https://github.com/Noelle1831-k/CLLMark-legacy) and extensible for future transformation rules).

## Dataset Highlights

- **Scale**: 500 distinct SRDD-derived software concepts spanning 40 domains × 4 languages (**2,000 compilable multi-file project units**, each language with **≥ 8 substantive primary implementation files** `.py`/`.js`/`.cpp`/`.c` verified mechanically for real functional code and active wiring).
- **Languages & Toolchains** (zero UI, zero network, zero third-party packages):
  - **Python** (`py/src/`): Python 3.10+ stdlib only
  - **JavaScript** (`js/src/`): Node.js 18+ CommonJS, zero npm dependencies
  - **C++** (`cpp/src/`): C++17 STL only (`g++ -std=c++17 -O2 -Wall -Wextra`)
  - **C** (`c/src/`): C11 stdlib + `-lm` only (`gcc -std=c11 -O2 -Wall -Wextra`)
- **Direct `CLLMark` Compatibility**: All source/header files live flat inside `projects/<task_id>/<lang>/src/` (with `Makefile`, `package.json`, and `build/` one level up), allowing direct `cllmark embed projects/<task_id>/<lang>/src -l <lang> ...` execution.
- **High-Difficulty Semantic-Preservation Tests**: Every project includes a deterministic `tests/gen_cases.py` generator + **20–24 golden test cases** across 6 tags (`smoke`, `functional`, `boundary`, `control_flow`, `error_handling`, `stress`), shared identically across all 4 languages.

## Repository Layout

```text
dataset_project/
├── SPEC_CONTRACT.md           # Canonical project, coding & smoke-test specification
├── infra/
│   ├── preprocess_srdd.py     # Multi-source 2-tier SRDD queue builder
│   ├── smoke_runner.py        # Unified 4-language build, smoke-test & retention metrics engine
│   ├── watermark_audit.py     # AST construct richness + optional exact CLLMark capacity auditor
│   ├── compare_runs.py        # Multi-experiment leaderboard & regression comparator
│   └── dsh_batch_driver.py    # 4-worker DeepSeek Harness (dsh) sliding-window batch driver
├── prompts/                   # DeepSeek Harness orchestrator, worker & workflow templates
├── tasks/
│   └── tasks_queue_500.jsonl  # Stratified 500-project SRDD task queue
├── projects/                  # Model-A cohort: 500 verified 4-language projects (procedural 8-module style)
├── projects_model_b/          # Model-B cohort: 500 independent 4-language projects (distinct domain-ADT/OOP/factory style)
└── reports/
    ├── generation_status.jsonl
    ├── live_progress.json
    ├── baseline_eval/         # Model-A global smoke-test & watermarkability baseline report
    ├── model_b_status.jsonl
    ├── model_b_live_progress.json
    └── model_b_baseline_eval/ # Model-B global smoke-test & watermarkability baseline report
```

## Quick Evaluation Commands

```bash
# 1. Run full unified batch smoke test + watermarkability audit across all projects
python3 infra/smoke_runner.py \
  --root projects --all-langs --audit-wm --workers 8 \
  --out reports/baseline_eval

# 2. Evaluate watermarked / transformed projects against baseline (computes utility_retention & regressions)
python3 infra/smoke_runner.py \
  --root /path/to/watermarked_projects --all-langs --workers 8 \
  --baseline reports/baseline_eval \
  --out reports/exp_run

# 3. Fast smoke-only sanity check (--tags smoke)
python3 infra/smoke_runner.py --root /path/to/watermarked_projects --all-langs --smoke-only --out reports/exp_smoke

# 4. Compare multiple experiments side by side
python3 infra/compare_runs.py \
  --runs baseline=reports/baseline_eval exp1=reports/exp_run \
  --out reports/leaderboard.md

# 5. Exact CLLMark tree-sitter capacity audit (inside CLLMark-legacy .venv-benchmark)
.venv-benchmark/bin/python infra/watermark_audit.py \
  --root projects --cllmark-path /path/to/CLLMark-legacy \
  --out reports/exact_cllmark_capacity.json
```
