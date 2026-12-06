#!/usr/bin/env python3
"""
SRDD + Multi-Source Dataset Preprocessor for 500-Project Batch Code Production.

Features:
  - Supports 1 or more input CSV/JSONL prompt datasets (e.g., SRDD 1,200 CSV + optional ProjDevBench JSONL).
  - 2-Tier Headless/ACM Filtering so scaling to 500 distinct projects NEVER stalls:
      * Tier 1: High-fit pure algorithmic / state-engine / CLI-natural tasks (prioritized first).
      * Tier 2: Adaptable visual/app tasks cleanly convertible to symbolic/grid/metadata CLI engines
                (only drawn if Tier 1 < --limit).
      * Hard-excluded: Impossible hardware/multimedia-only tasks (webcam, microphone, GPU 3D, etc.).
  - Strict deduplication by normalized slug AND description fingerprint.
  - Stratified category sampling + round-robin 4-way worker sharding.

Zero external dependencies (Python 3.10+ stdlib only).
"""

from __future__ import annotations

import argparse
import csv
import hashlib
import json
import random
import re
import sys
from collections import defaultdict
from pathlib import Path
from typing import Any

# Tier-0 Hard Exclude: purely physical hardware / raw A/V stream / OS-driver tasks
HARD_EXCLUDE_KEYWORDS = [
    "webcam", "microphone", "audio recording", "voice recognition",
    "speech-to-text", "text-to-speech", "video editor", "video player",
    "mp3 player", "bluetooth", "wifi scanner", "gps tracker", "usb driver",
    "screen capture", "screenshot tool", "live wallpaper", "opengl",
    "virtual reality", "augmented reality", "live streaming", "torrent client",
    "vpn client", "antivirus", "face recognition", "fingerprint scanner",
    "photo filter", "camera app", "music synthesizer",
]

# Tier-2 Soft-Adaptable: mentions GUI/media/web words, still cleanly adaptable into symbolic/grid/CLI engines
SOFT_ADAPT_KEYWORDS = [
    "gui", "canvas", "drawing", "paint", "image", "browser", "weather",
    "chat", "email", "news", "social", "music", "video", "map", "chart",
    "dashboard", "plot", "animation", "color", "theme", "wallpaper",
]

# Tier-1 High-Fit: naturally algorithmic, stateful, multi-command ACM/CLI engines
HIGH_FIT_KEYWORDS = [
    "calculator", "converter", "tracker", "manager", "scheduler", "planner",
    "inventory", "budget", "expense", "ledger", "grade", "quiz", "flashcard",
    "dictionary", "parser", "formatter", "markdown", "csv", "json", "sort",
    "search", "index", "calendar", "todo", "task", "note", "library", "book",
    "contact", "recipe", "habit", "workout", "calorie", "timer", "pomodoro",
    "encrypt", "cipher", "password", "hash", "compress", "chess", "gomoku",
    "sudoku", "2048", "minesweeper", "tic-tac-toe", "blackjack", "poker",
    "wordle", "hangman", "maze", "rpg", "dungeon", "simulator", "bank",
    "voting", "poll", "ticket", "booking", "reservation", "queue", "graph",
    "matrix", "statistics", "unit", "currency", "invoice", "billing",
    "interpreter", "compiler", "database", "storage", "cache", "router",
    "auction", "stock", "portfolio", "schedule", "timetable", "log", "diff",
    "query", "engine", "rule", "workflow", "pipeline", "allocator", "metric",
]

CATEGORY_PRIORITY = {
    "work": 1,
    "education": 2,
    "life": 3,
    "game": 4,
    "creation": 5,
    "systems": 1,
    "algorithms": 1,
}

DEMO_TASKS = [
    {
        "category": "Life",
        "subcategory": "Finance",
        "name": "ExpenseLedger",
        "description": "Personal expense and monthly budget ledger with category caps, recurring entries, tag filtering, top-K spenders, over-budget alerts, rolling stats, and undo history.",
    },
    {
        "category": "Work",
        "subcategory": "Productivity",
        "name": "TaskSchedulerDAG",
        "description": "Dependency-aware priority task scheduler supporting DAG cycle checks, priority aging, topological ready-queue dispatch, overdue audits, and rollback.",
    },
    {
        "category": "Education",
        "subcategory": "Study",
        "name": "FlashcardSRS",
        "description": "Spaced-repetition flashcard deck engine with SM-2-style deterministic interval updates, mastery buckets, tag filters, streak analytics, and due-card queues.",
    },
    {
        "category": "Game",
        "subcategory": "Board",
        "name": "GomokuEngine",
        "description": "Deterministic NxN Gomoku board state engine with legal-move validation, 4-direction win/threat detection, undo stack, move-history replay, and score evaluation.",
    },
    {
        "category": "Work",
        "subcategory": "Inventory",
        "name": "WarehouseFIFO",
        "description": "Multi-SKU warehouse stock & order fulfillment engine supporting lot-level FIFO cost accounting, backorder queues, reorder alerts, and batch reservation rollback.",
    },
    {
        "category": "Education",
        "subcategory": "Assessment",
        "name": "GradebookAnalytics",
        "description": "Weighted student gradebook supporting category weights, drop-lowest policies, curve scaling, deterministic percentile ranks, and GPA distribution reports.",
    },
    {
        "category": "Game",
        "subcategory": "Puzzle",
        "name": "Grid2048Engine",
        "description": "Deterministic 4x4 2048 engine with explicit tile spawns, directional slide/merge rules, combo scoring, undo snapshots, and game-over legality checks.",
    },
    {
        "category": "Creation",
        "subcategory": "Text",
        "name": "MarkdownOutlineEngine",
        "description": "Deterministic Markdown parser and outline analyzer extracting nested heading trees, fenced code spans, link tables, word-frequency rankings, and TOC numbering.",
    },
]


def slugify(text: str, max_len: int = 30) -> str:
    s = re.sub(r"[^a-zA-Z0-9]+", "_", text.strip().lower()).strip("_")
    return (s[:max_len].rstrip("_")) or "project"


def desc_fingerprint(text: str) -> str:
    norm = re.sub(r"\s+", " ", re.sub(r"[^a-z0-9\s]+", " ", text.lower())).strip()
    return hashlib.sha1(norm.encode("utf-8")).hexdigest()[:16]


def detect_column(fieldnames: list[str], candidates: list[str]) -> str | None:
    lower_map = {f.strip().lower(): f for f in fieldnames}
    for cand in candidates:
        if cand in lower_map:
            return lower_map[cand]
    for cand in candidates:
        for lf, orig in lower_map.items():
            if cand in lf:
                return orig
    return None


def classify_task(name: str, desc: str, category: str) -> tuple[int, int, list[str]]:
    """Return (tier, fit_score, matched_keywords). tier=0 means hard-excluded, 1=high-fit, 2=soft-adaptable."""
    blob = f"{name} {desc}".lower()
    hard_hits = [kw for kw in HARD_EXCLUDE_KEYWORDS if kw in blob]
    if hard_hits:
        return 0, -100, hard_hits

    fit_hits = [kw for kw in HIGH_FIT_KEYWORDS if kw in blob]
    soft_hits = [kw for kw in SOFT_ADAPT_KEYWORDS if kw in blob]
    cat_bonus = max(0, 6 - CATEGORY_PRIORITY.get(category.strip().lower(), 5)) * 2
    score = cat_bonus + len(fit_hits) * 3 - len(soft_hits) * 2
    tier = 2 if (soft_hits and len(fit_hits) == 0) else 1
    return tier, score, fit_hits


def load_input_records(input_path: Path, source_label: str) -> list[dict[str, str]]:
    suffix = input_path.suffix.lower()
    records: list[dict[str, str]] = []
    if suffix == ".jsonl":
        with input_path.open("r", encoding="utf-8") as f:
            for idx, line in enumerate(f, 1):
                line = line.strip()
                if not line:
                    continue
                obj = json.loads(line)
                records.append({
                    "source": str(obj.get("source") or source_label),
                    "category": str(obj.get("category") or obj.get("Category") or "General"),
                    "subcategory": str(obj.get("subcategory") or obj.get("Subcategory") or "General"),
                    "name": str(obj.get("name") or obj.get("Name") or f"task_{idx}"),
                    "description": str(
                        obj.get("description")
                        or obj.get("Description")
                        or obj.get("prompt")
                        or obj.get("Prompt")
                        or ""
                    ),
                })
        return records

    with input_path.open("r", encoding="utf-8-sig", newline="") as f:
        reader = csv.DictReader(f)
        if not reader.fieldnames:
            raise ValueError(f"Empty CSV header in {input_path}")
        col_name = detect_column(reader.fieldnames, ["name", "software", "title", "app", "task"])
        col_desc = detect_column(reader.fieldnames, ["description", "prompt", "requirement", "detail", "content"])
        col_cat = detect_column(reader.fieldnames, ["category", "domain", "type", "group"])
        col_sub = detect_column(reader.fieldnames, ["subcategory", "sub_category", "sub-category", "topic"])

        if not col_desc:
            raise ValueError(
                f"Cannot identify description/prompt column in {input_path}. Columns: {reader.fieldnames}"
            )
        for idx, row in enumerate(reader, 1):
            desc = (row.get(col_desc) or "").strip()
            if not desc:
                continue
            records.append({
                "source": source_label,
                "category": (row.get(col_cat) or "General").strip() if col_cat else "General",
                "subcategory": (row.get(col_sub) or "General").strip() if col_sub else "General",
                "name": (row.get(col_name) or f"task_{idx}").strip() if col_name else f"task_{idx}",
                "description": desc,
            })
    return records


def build_cli_adaptation_hint(category: str, tier: int) -> str:
    cat = category.strip().lower()
    if tier == 2:
        return (
            "Adapt this app concept into a deterministic symbolic/grid/metadata headless CLI engine "
            "(6-10 rich commands covering CRUD, algorithmic queries/scoring, filtering, multi-key sorting, "
            "and undo/state snapshots; zero GUI/network/media dependencies)."
        )
    if cat == "game":
        return (
            "Distill into a deterministic turn-based board/state simulation CLI engine "
            "(6-10 commands: INIT, MOVE/ACT, UNDO, VALIDATE, SCORE/EVAL, STATE, STATS, QUIT; "
            "deterministic rules, rich edge/win/draw checks, no interactive screen loops or unseeded RNG)."
        )
    if cat == "creation":
        return (
            "Distill into a deterministic text/grid/document processing & analysis CLI engine "
            "(6-10 commands: parsing, transforms, pattern queries, summary stats, diff/undo; "
            "pure stdin->stdout, zero GUI canvas or binary media)."
        )
    return (
        "Distill into a substantive headless line-protocol CLI engine with 6-10 commands "
        "(stateful CRUD, non-trivial algorithmic compute/ranking/scheduling/filtering, undo/rollback or batch ops, "
        "deterministic tie-breaking, fixed numeric formatting, and graceful ERR codes)."
    )


def stratified_select(items: list[dict[str, Any]], limit: int | None, seed: int) -> list[dict[str, Any]]:
    if limit is None or limit <= 0 or limit >= len(items):
        return items
    rng = random.Random(seed)
    by_cat: dict[str, list[dict[str, Any]]] = defaultdict(list)
    for item in items:
        by_cat[item["category"]].append(item)
    for cat_items in by_cat.values():
        cat_items.sort(key=lambda x: (x["tier"], -x["fit_score"], rng.random()))

    cats = sorted(by_cat.keys(), key=lambda c: (CATEGORY_PRIORITY.get(c.lower(), 99), c))
    cursor = {c: 0 for c in cats}
    selected: list[dict[str, Any]] = []
    while len(selected) < limit:
        progressed = False
        for c in cats:
            idx = cursor[c]
            if idx < len(by_cat[c]):
                selected.append(by_cat[c][idx])
                cursor[c] += 1
                progressed = True
                if len(selected) >= limit:
                    break
        if not progressed:
            break
    return selected


def main() -> int:
    parser = argparse.ArgumentParser(description="Preprocess SRDD/prompt CSV/JSONL into 500-project ACM-CLI queue.")
    parser.add_argument(
        "--input",
        type=Path,
        nargs="+",
        help="One or more SRDD/project prompt CSV or JSONL files",
    )
    parser.add_argument("--demo", action="store_true", help="Generate built-in 8-task SRDD-style demo queue")
    parser.add_argument("--out", type=Path, default=Path("tasks/tasks_queue.jsonl"), help="Output queue JSONL path")
    parser.add_argument("--shards", type=int, default=4, help="Number of worker shard files to emit (0 to disable)")
    parser.add_argument("--limit", type=int, default=500, help="Target number of distinct projects (default: 500)")
    parser.add_argument("--categories", type=str, default="", help="Optional comma-separated category allowlist")
    parser.add_argument("--strict-tier1-only", action="store_true", help="Exclude Tier-2 soft-adaptable tasks")
    parser.add_argument("--seed", type=int, default=42, help="Deterministic sampling seed")
    parser.add_argument("--source", type=str, default="SRDD", help="Default source label")
    args = parser.parse_args()

    if not args.demo and not args.input:
        parser.error("Provide either --input <file...> or --demo")

    raw_records: list[dict[str, str]] = []
    if args.demo:
        for d in DEMO_TASKS:
            raw_records.append({"source": "SRDD_DEMO", **d})
    else:
        for inp in args.input:
            raw_records.extend(load_input_records(inp, args.source))

    allow_cats = {c.strip().lower() for c in args.categories.split(",") if c.strip()}
    tier1: list[dict[str, Any]] = []
    tier2: list[dict[str, Any]] = []
    excluded_count = 0
    dedup_count = 0
    seen_desc: set[str] = set()
    seen_slugs: set[str] = set()

    for idx, rec in enumerate(raw_records, 1):
        if allow_cats and rec["category"].strip().lower() not in allow_cats:
            continue
        fp = desc_fingerprint(rec["description"])
        if fp in seen_desc:
            dedup_count += 1
            continue
        seen_desc.add(fp)

        tier, score, hits = classify_task(rec["name"], rec["description"], rec["category"])
        if tier == 0:
            excluded_count += 1
            continue

        base_slug = slugify(rec["name"])
        slug = base_slug
        suffix = 2
        while slug in seen_slugs:
            slug = f"{base_slug}_{suffix}"
            suffix += 1
        seen_slugs.add(slug)

        entry = {
            "raw_index": idx,
            "source": rec["source"],
            "category": rec["category"],
            "subcategory": rec["subcategory"],
            "name": rec["name"],
            "slug": slug,
            "raw_description": rec["description"],
            "cli_adaptation_hint": build_cli_adaptation_hint(rec["category"], tier),
            "tier": tier,
            "fit_score": score,
            "fit_keywords": hits[:6],
        }
        if tier == 1:
            tier1.append(entry)
        else:
            tier2.append(entry)

    # Prefer Tier-1 first; top up from Tier-2 if needed to reach --limit (e.g. 500)
    if args.strict_tier1_only:
        selected = stratified_select(tier1, args.limit, args.seed)
    elif len(tier1) >= args.limit:
        selected = stratified_select(tier1, args.limit, args.seed)
    else:
        need = args.limit - len(tier1)
        selected = stratified_select(tier1, len(tier1), args.seed) + stratified_select(tier2, need, args.seed + 1)

    queue: list[dict[str, Any]] = []
    for seq, item in enumerate(selected, 1):
        prefix = slugify(item["source"], 12)
        task_id = f"{prefix}_{seq:04d}_{item['slug']}"
        queue.append({
            "task_id": task_id,
            "source": item["source"],
            "category": item["category"],
            "subcategory": item["subcategory"],
            "name": item["name"],
            "raw_description": item["raw_description"],
            "cli_adaptation_hint": item["cli_adaptation_hint"],
            "tier": item["tier"],
            "fit_score": item["fit_score"],
        })

    args.out.parent.mkdir(parents=True, exist_ok=True)
    with args.out.open("w", encoding="utf-8") as f:
        for row in queue:
            f.write(json.dumps(row, ensure_ascii=False) + "\n")

    if args.shards > 0:
        shard_dir = args.out.parent / "shards"
        shard_dir.mkdir(parents=True, exist_ok=True)
        buckets: list[list[dict[str, Any]]] = [[] for _ in range(args.shards)]
        for i, row in enumerate(queue):
            buckets[i % args.shards].append(row)
        for s_idx, rows in enumerate(buckets):
            shard_path = shard_dir / f"shard_{s_idx}.jsonl"
            with shard_path.open("w", encoding="utf-8") as sf:
                for row in rows:
                    sf.write(json.dumps(row, ensure_ascii=False) + "\n")

    cat_dist: dict[str, int] = defaultdict(int)
    tier_dist: dict[str, int] = defaultdict(int)
    for row in queue:
        cat_dist[row["category"]] += 1
        tier_dist[f"tier_{row['tier']}"] += 1

    summary = {
        "input_total": len(raw_records),
        "deduplicated": dedup_count,
        "hard_excluded": excluded_count,
        "tier1_available": len(tier1),
        "tier2_available": len(tier2),
        "selected_total": len(queue),
        "target_limit": args.limit,
        "shortfall": max(0, args.limit - len(queue)) if not args.demo else 0,
        "tier_distribution": dict(sorted(tier_dist.items())),
        "category_distribution": dict(sorted(cat_dist.items())),
        "shards": args.shards,
        "output_queue": str(args.out),
    }
    print(json.dumps(summary, ensure_ascii=False, indent=2))
    return 0


if __name__ == "__main__":
    sys.exit(main())
