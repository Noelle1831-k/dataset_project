#!/usr/bin/env python3
"""Generate deterministic Model-B scale CLI cases and their manifest."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)
RECORDS = []

PATTERNS = [
    "2,2,1,2,2,2,1",
    "2,1,2,2,1,2,2",
    "2,2,3,2,3",
    "2,2,2,2,2,2",
    "1,1,1,1,1,1,1,1,1,1,1,1",
    "12,12,12,12",
    "4,4,4",
    "3,2,1,1,3,2",
    "4,3,5,2",
    "3,1,4,2,5,1",
    "2,3,1,4,2,3,1,4,2",
    "5,7,9,11",
]


def record(number, slug, tag, description, lines):
    """Write one input file and append its manifest descriptor."""
    case_id = "{0:02d}_{1}".format(number, slug)
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    RECORDS.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def random_pattern(upper_steps=10):
    """Create a deterministic, bounded interval vector."""
    count = RNG.randint(3, upper_steps)
    steps = [RNG.randint(1, 5) for _ in range(count)]
    return ",".join(str(step) for step in steps)


def define(scale_id, name, root, pattern, rating):
    """Render a canonical DEFINE line."""
    return "DEFINE id={0} name={1} root={2} pattern={3} rating={4}".format(
        scale_id, name, root, pattern, rating
    )


def build_smoke_and_functional():
    record(
        1, "smoke_basic", "smoke",
        "Define, inspect, report, and exit cleanly.",
        [
            define("major", "major", 0, PATTERNS[0], 800),
            "INSPECT id=major",
            "REPORT",
            "EXIT",
        ],
    )
    record(
        2, "smoke_workflow", "smoke",
        "Workflow with update, sorted filter, and rollback.",
        [
            define("major", "major", 0, PATTERNS[0], 800),
            define("minor", "minor", 0, PATTERNS[1], 650),
            "FILTER root=0 sort=rating desc=1",
            "UPDATE id=minor rating=900",
            "REPORT",
            "ROLLBACK steps=1",
            "INSPECT id=minor",
            "EXIT",
        ],
    )
    record(
        3, "func_define_inspect", "functional",
        "Define three scales and inspect interval walk variants.",
        [
            define("major", "major", 0, PATTERNS[0], 700),
            define("penta", "pentatonic", 7, PATTERNS[2], 640),
            define("wide", "wide", 11, PATTERNS[11], 420),
            "INSPECT id=major",
            "INSPECT id=penta",
            "INSPECT id=wide",
            "FILTER sort=span desc=1",
            "EXIT",
        ],
    )
    record(
        4, "func_update_remove", "functional",
        "Update every mutable field, then remove and verify absence.",
        [
            define("hex", "hex", 0, PATTERNS[9], 500),
            "UPDATE id=hex name=hexa root=5 rating=900 pattern=2,2,2,2,2,2",
            "INSPECT id=hex",
            "REMOVE id=hex",
            "INSPECT id=hex",
            "REPORT",
            "EXIT",
        ],
    )
    record(
        5, "func_filter_sort", "functional",
        "Exercise every filter sort key and the result limit.",
        [
            define("alpha", "alpha", 0, PATTERNS[0], 500),
            define("beta", "beta", 1, PATTERNS[1], 900),
            define("chroma", "chromatic", 2, PATTERNS[4], 300),
            define("delta", "delta", 3, PATTERNS[8], 900),
            define("echo", "echo", 4, PATTERNS[6], 700),
            "FILTER sort=name limit=3",
            "FILTER sort=rating desc=1",
            "FILTER sort=span limit=2",
            "FILTER sort=degrees desc=1 limit=4",
            "FILTER sort=unique desc=1 limit=1",
            "EXIT",
        ],
    )
    record(
        6, "func_filter_ranges", "functional",
        "Inclusive ranges, root predicates, and empty intersections.",
        [
            define("a", "alpha", 0, PATTERNS[6], 0),
            define("b", "beta", 1, PATTERNS[0], 500),
            define("c", "chroma", 2, PATTERNS[4], 1000),
            define("d", "delta", 3, PATTERNS[9], 800),
            define("e", "echo", 0, PATTERNS[2], 200),
            "FILTER min_deg=5 max_deg=7",
            "FILTER root=0 min_rating=100 max_rating=600",
            "FILTER min_rating=900 max_rating=1000 sort=rating",
            "FILTER max_deg=2",
            "FILTER min_rating=0 max_rating=0",
            "EXIT",
        ],
    )
    record(
        7, "func_report_metrics", "functional",
        "Exact average, median, p90, and top-id tie behavior.",
        [
            define("a0", "zero", 0, PATTERNS[6], 0),
            define("b1", "third", 1, PATTERNS[5], 333),
            define("c2", "two", 2, PATTERNS[0], 667),
            define("d3", "max", 11, PATTERNS[4], 1000),
            "REPORT",
            "UPDATE id=d3 rating=667",
            "REPORT",
            "ROLLBACK steps=1",
            "REPORT",
            "EXIT",
        ],
    )
    record(
        8, "func_rollback_chain", "functional",
        "Rollback one, then several mutations, then mutate again.",
        [
            define("a", "alpha", 0, PATTERNS[0], 500),
            define("b", "beta", 1, PATTERNS[1], 500),
            define("c", "gamma", 2, PATTERNS[2], 500),
            "UPDATE id=a rating=950",
            "REMOVE id=b",
            "ROLLBACK steps=1",
            "FILTER sort=id",
            "ROLLBACK steps=2",
            "REPORT",
            "DEFINE id=d name=delta root=3 pattern=4,4,4 rating=700",
            "ROLLBACK steps=4",
            "REPORT",
            "EXIT",
        ],
    )
    record(
        9, "func_cross_state", "functional",
        "Updates and removals alter later filters and reports.",
        [
            define("a", "alpha", 0, PATTERNS[6], 100),
            define("b", "beta", 1, PATTERNS[0], 400),
            define("c", "gamma", 2, PATTERNS[4], 800),
            define("d", "delta", 3, PATTERNS[8], 600),
            "FILTER min_rating=400 sort=rating desc=1",
            "UPDATE id=a rating=999",
            "REMOVE id=c",
            "FILTER min_rating=400 sort=rating desc=1",
            "REPORT",
            "ROLLBACK steps=2",
            "FILTER sort=id",
            "REPORT",
            "EXIT",
        ],
    )
    record(
        10, "func_leaderboard_ties", "functional",
        "Rating ties, name ties, and unique-class ordering.",
        [
            define("k1", "zeta", 0, PATTERNS[6], 700),
            define("k2", "alpha", 1, PATTERNS[0], 700),
            define("k3", "beta", 2, PATTERNS[4], 700),
            define("k4", "beta", 3, PATTERNS[9], 700),
            define("k5", "omega", 4, PATTERNS[11], 700),
            "FILTER sort=rating desc=1 limit=3",
            "FILTER sort=name desc=1",
            "FILTER sort=unique desc=1",
            "REPORT",
            "EXIT",
        ],
    )


def build_boundary_and_control():
    record(
        11, "edge_empty", "boundary",
        "Empty registry queries, empty rollback, and blanks.",
        [
            "",
            "REPORT",
            "FILTER min_deg=0 max_deg=12 sort=name",
            "ROLLBACK",
            "ROLLBACK steps=4",
            "INSPECT id=none",
            "",
            "EXIT",
        ],
    )
    record(
        12, "edge_thresholds", "boundary",
        "Exact degree and rating boundaries plus range rejection.",
        [
            define("tri", "triad", 0, PATTERNS[6], 0),
            define("maj", "major", 1, PATTERNS[0], 500),
            define("chr", "chromatic", 2, PATTERNS[4], 1000),
            "FILTER min_deg=3 max_deg=3",
            "FILTER min_deg=4 max_deg=11",
            "FILTER min_rating=50 max_rating=50",
            "FILTER min_rating=500 max_rating=500",
            "FILTER min_rating=1000 max_rating=1000",
            "FILTER min_rating=1001",
            "FILTER max_deg=13",
            "FILTER min_rating=900 max_rating=100",
            "EXIT",
        ],
    )
    record(
        13, "edge_zero_neg_extremes", "boundary",
        "Zero ratings, wraparound root, maximum span, bad negatives.",
        [
            define("wide", "wide", 11, PATTERNS[5], 0),
            define("peak", "peak", 0, PATTERNS[6], 1000),
            "DEFINE id=neg name=neg root=-1 pattern=2,2,2",
            "DEFINE id=up name=up root=12 pattern=2,2,2",
            "DEFINE id=zero name=zero root=0 pattern=0,2,2",
            "DEFINE id=huge name=huge root=0 pattern=2,2,2 rating=999999999999999999999",
            "UPDATE id=wide rating=-5",
            "FILTER min_rating=0 max_rating=0",
            "FILTER root=11",
            "INSPECT id=wide",
            "INSPECT id=peak",
            "REPORT",
            "EXIT",
        ],
    )
    record(
        14, "edge_single_and_ties", "boundary",
        "One row through every sort mode and removal recovery.",
        [
            define("only", "only", 5, PATTERNS[0], 500),
            "INSPECT id=only",
            "REPORT",
            "FILTER sort=id",
            "FILTER sort=name",
            "FILTER sort=rating",
            "FILTER sort=span",
            "FILTER sort=degrees",
            "FILTER sort=unique",
            "ROLLBACK steps=1",
            "REPORT",
            "REMOVE id=only",
            "INSPECT id=only",
            "EXIT",
        ],
    )
    record(
        15, "cf_early_exits", "control_flow",
        "Stop commands reject arguments, then QUIT terminates.",
        [
            define("a", "alpha", 0, PATTERNS[0], 700),
            "INSPECT id=a",
            "EXIT extra",
            define("b", "beta", 1, PATTERNS[1], 600),
            "QUIT now",
            "REPORT",
            "QUIT",
        ],
    )
    record(
        16, "cf_loop_continue_break", "control_flow",
        "Repeated guards, no-match scans, limits, and rollback branches.",
        [
            define("a", "alpha", 0, PATTERNS[0], 100),
            define("b", "beta", 1, PATTERNS[1], 200),
            define("c", "chroma", 2, PATTERNS[4], 300),
            define("d", "delta", 3, PATTERNS[8], 400),
            "FILTER root=9",
            "FILTER min_deg=12 max_deg=12 sort=rating desc=1",
            "FILTER max_deg=4 limit=1",
            "FILTER min_rating=150 max_rating=350 sort=id desc=1",
            "UPDATE id=b rating=900",
            "ROLLBACK",
            "FILTER min_rating=800",
            "ROLLBACK",
            "FILTER min_rating=800",
            "ROLLBACK",
            "REPORT",
            "FILTER limit=2 sort=name",
            "EXIT",
        ],
    )


def build_errors():
    record(
        17, "err_syntax_args", "error_handling",
        "Malformed syntax, types, duplicates, and valid recovery.",
        [
            "NOPE",
            "DEFINE",
            "DEFINE id=a name=a root=0",
            "DEFINE id=a name=a root=0 pattern=1,2",
            "DEFINE id=a name=a root=x pattern=2,2,2",
            "DEFINE id=a name=a root=0 pattern=0,2,2 rating=5",
            "DEFINE id=a name=a root=0 pattern=2,2,2 rating=1001",
            "DEFINE id= name=a root=0 pattern=2,2,2",
            "DEFINE id=1a name=a root=0 pattern=2,2,2",
            "DEFINE id=a name=a root=0 pattern=2,2,2 extra=1",
            "DEFINE id=a name=a root=0 pattern=2,2,2 rating=500 rating=600",
            "INSPECT",
            "FILTER min_deg=4 max_deg=3",
            "FILTER sort=bad",
            "REPORT now",
            "INSPECT id=a b",
            define("ok", "ok", 0, PATTERNS[6], 500),
            "REPORT",
            "EXIT",
        ],
    )
    record(
        18, "err_domain_recovery", "error_handling",
        "Duplicate, missing, empty rollback, capacity, then recovery.",
        [
            define("dup", "dup", 0, PATTERNS[0], 500),
            "DEFINE id=dup name=dup2 root=1 pattern=2,2,2",
            "UPDATE id=missing rating=500",
            "REMOVE id=missing",
            "ROLLBACK",
            "UPDATE id=dup name=dup2 rating=600",
            "INSPECT id=dup",
            "ROLLBACK steps=2",
            "INSPECT id=dup",
        ]
        + [
            define("c{0:02d}".format(i), "c{0:02d}".format(i), i % 12,
                   "2,2,2", i * 10)
            for i in range(66)
        ]
        + [
            "ROLLBACK steps=200",
            "ROLLBACK steps=1",
            "REPORT",
            "DEFINE id=dup name=dup root=0 pattern=2,2,2 rating=1",
            "REPORT",
            "EXIT",
        ],
    )


def build_stress():
    pool = ["s{0:02d}".format(i) for i in range(40)]
    active = set(pool[:30])
    lines = [
        define(scale_id, "base" + scale_id, i % 12, PATTERNS[i % len(PATTERNS)],
               300 + i * 7)
        for i, scale_id in enumerate(pool[:30])
    ]
    for _ in range(600):
        roll = RNG.randint(1, 100)
        if roll <= 42 and active:
            scale_id = RNG.choice(sorted(active))
            kind = RNG.randint(0, 3)
            if kind == 0:
                lines.append("UPDATE id={0} rating={1}".format(
                    scale_id, RNG.randint(0, 1000)))
            elif kind == 1:
                lines.append("UPDATE id={0} root={1}".format(
                    scale_id, RNG.randint(0, 11)))
            elif kind == 2:
                lines.append("UPDATE id={0} name=n{1}".format(
                    scale_id, RNG.randint(0, 99)))
            else:
                lines.append("UPDATE id={0} pattern={1}".format(
                    scale_id, random_pattern(8)))
        elif roll <= 60:
            lines.append("FILTER sort={0} limit={1}{2}".format(
                RNG.choice(("id", "name", "rating", "span", "degrees", "unique")),
                RNG.randint(0, 6),
                " desc=1" if RNG.randint(0, 1) else ""))
        elif roll <= 69 and active:
            lines.append("INSPECT id=" + RNG.choice(sorted(active)))
        elif roll <= 74:
            lines.append("REPORT")
        elif roll <= 81:
            lines.append("ROLLBACK steps={0}".format(RNG.randint(1, 4)))
        elif roll <= 90 and active:
            scale_id = RNG.choice(sorted(active))
            active.remove(scale_id)
            lines.append("REMOVE id=" + scale_id)
        else:
            available = [x for x in pool if x not in active]
            if available:
                scale_id = RNG.choice(available)
                active.add(scale_id)
                lines.append(define(
                    scale_id, "fresh" + scale_id, RNG.randint(0, 11),
                    random_pattern(6), RNG.randint(0, 1000)))
            else:
                lines.append("REPORT")
    lines.extend([
        "REPORT",
        "FILTER sort=rating desc=1 limit=10",
        "FILTER sort=unique desc=1 limit=8",
        "EXIT",
    ])
    record(19, "stress_scale", "stress",
           "Six hundred randomized mutations and queries over 40 ids.", lines)


def build_churn():
    pool = ["x{0:02d}".format(i) for i in range(36)]
    active = set(pool[:12])
    lines = [
        define(scale_id, "seed" + scale_id, i % 12, random_pattern(7),
               RNG.randint(0, 1000))
        for i, scale_id in enumerate(pool[:12])
    ]
    for _ in range(580):
        roll = RNG.randint(1, 100)
        if roll <= 27:
            available = [x for x in pool if x not in active]
            if available:
                scale_id = RNG.choice(available)
                active.add(scale_id)
                lines.append(define(scale_id, "churn" + scale_id,
                                    RNG.randint(0, 11), random_pattern(7),
                                    RNG.randint(0, 1000)))
            else:
                lines.append("REPORT")
        elif roll <= 55 and active:
            scale_id = RNG.choice(sorted(active))
            records = [
                "UPDATE id={0} rating={1}".format(scale_id, RNG.randint(0, 1000)),
                "UPDATE id={0} root={1}".format(scale_id, RNG.randint(0, 11)),
                "UPDATE id={0} pattern={1}".format(scale_id, random_pattern(7)),
                "UPDATE id={0} name=z{1}".format(scale_id, RNG.randint(0, 99)),
            ]
            lines.append(records[RNG.randint(0, 3)])
        elif roll <= 65 and active:
            scale_id = RNG.choice(sorted(active))
            active.remove(scale_id)
            lines.append("REMOVE id=" + scale_id)
        elif roll <= 75:
            lines.append("ROLLBACK steps={0}".format(RNG.randint(1, 5)))
        elif roll <= 88:
            lines.append("FILTER min_rating={0} max_rating={1} sort={2} limit={3}".format(
                RNG.randint(0, 400), RNG.randint(600, 1000),
                RNG.choice(("rating", "span", "degrees", "name", "id")),
                RNG.randint(1, 8)))
        elif roll <= 95 and active:
            lines.append("INSPECT id=" + RNG.choice(sorted(active)))
        else:
            lines.append("REPORT")
    if active:
        lines.append("INSPECT id=" + sorted(active)[0])
    lines.extend([
        "REPORT",
        "FILTER sort=rating desc=1 limit=5",
        "ROLLBACK steps=3",
        "REPORT",
        "EXIT",
    ])
    record(20, "stress_adversarial_churn", "stress",
           "Interleaved create/update/remove/rollback/query churn.", lines)


def main():
    """Build all cases and the adjacent JSON manifest."""
    build_smoke_and_functional()
    build_boundary_and_control()
    build_errors()
    build_stress()
    build_churn()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p055_music_scale_explorer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": RECORDS,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated {0} cases".format(len(RECORDS)))


if __name__ == "__main__":
    main()
