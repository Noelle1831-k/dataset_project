"""Deterministic case generator for the Warzone Sniper CLI."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
SEED = 7777
rng = random.Random(SEED)
CASES = []


def add(case_id, tag, description, lines):
    """Register one case, preserving intentional blank lines."""
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "description": description,
            "lines": lines,
        }
    )


def target(ident, distance, threat, priority, armor=1):
    """Build a canonical TARGET command."""
    return (
        f"TARGET id={ident} distance={distance} threat={threat} "
        f"priority={priority} armor={armor}"
    )


add(
    "01_smoke_basic",
    "smoke",
    "Initialise, register one target, fire a lethal headshot, report.",
    [
        "INIT difficulty=2 wind=3 visibility=85 ammo=8 seed=100",
        target("A1", 150, 60, 4, 0),
        "ENGAGE id=A1 aim=100",
        "REPORT",
        "EXIT",
    ],
)

add(
    "02_smoke_workflow",
    "smoke",
    "Short mission workflow with filtering and rollback.",
    [
        "INIT seed=42 ammo=9 wind=5 visibility=80",
        target("T1", 100, 50, 2, 0),
        target("T2", 1100, 80, 4, 3),
        "ENGAGE id=T1 aim=100",
        "FILTER sort=threat order=desc",
        "UNDO",
        "REPORT",
        "QUIT",
    ],
)

add(
    "03_func_registry",
    "functional",
    "Populate the indexed registry, sort rows, then undo a creation.",
    [
        "INIT ammo=5 seed=11",
        target("B2", 900, 30, 2, 1),
        target("A1", 400, 70, 5, 2),
        target("C3", 1800, 20, 1, 0),
        target("D4", 600, 90, 3, 4),
        "FILTER sort=id order=asc",
        "UNDO",
        "FILTER sort=distance order=desc limit=2",
        "REPORT",
        "EXIT",
    ],
)

add(
    "04_func_engage_hit",
    "functional",
    "Exercise a hit, a second hit-kill, completion bonus, and report.",
    [
        "INIT seed=42 ammo=6 wind=0 visibility=80",
        target("V1", 100, 55, 2, 0),
        "ENGAGE id=V1 aim=100",
        "ENGAGE id=V1 aim=100",
        "REPORT",
        "FILTER status=eliminated",
        "STATS",
        "EXIT",
    ],
)

add(
    "05_func_headshot",
    "functional",
    "Multi-shot armored target covers headshot bonus and best-shot tracking.",
    [
        "INIT seed=100 ammo=8 wind=0 visibility=80",
        target("T1", 100, 95, 5, 20),
        "ENGAGE id=T1 aim=100",
        "ENGAGE id=T1 aim=100",
        "ENGAGE id=T1 aim=100",
        "ENGAGE id=T1 aim=100",
        "FILTER sort=score order=desc",
        "REPORT",
        "EXIT",
    ],
)

add(
    "06_func_filter_sort",
    "functional",
    "All sort keys, orders, predicates, limits and identifier tie-breaks.",
    [
        "INIT ammo=3 seed=5",
        target("Z1", 1000, 20, 4, 1),
        target("A2", 500, 90, 2, 0),
        target("M3", 1800, 50, 5, 2),
        target("B4", 500, 90, 2, 3),
        "FILTER sort=distance order=asc",
        "FILTER sort=threat order=desc limit=3",
        "FILTER sort=priority order=asc",
        "FILTER status=active min_threat=90 max_distance=800",
        "FILTER sort=score order=desc",
        "EXIT",
    ],
)

add(
    "07_func_undo_chain",
    "functional",
    "Rollback a shot, then creations, down to an exhausted journal.",
    [
        "INIT seed=100 ammo=5",
        target("U1", 100, 60, 2, 0),
        target("U2", 700, 40, 3, 1),
        "ENGAGE id=U1 aim=100",
        "UNDO",
        "UNDO",
        "FILTER status=active",
        "UNDO",
        "REPORT",
        "UNDO",
        "EXIT",
    ],
)

add(
    "08_func_stats",
    "functional",
    "Distance rollups with five spread values and a single-value reset.",
    [
        "INIT ammo=2 seed=3",
        target("S1", 100, 10, 1, 0),
        target("S2", 300, 20, 2, 0),
        target("S3", 700, 50, 3, 1),
        target("S4", 1200, 80, 4, 2),
        target("S5", 2500, 100, 5, 3),
        "STATS",
        "FILTER sort=distance order=desc limit=2",
        "INIT ammo=4",
        target("ONE", 450, 60, 2, 0),
        "STATS",
        "EXIT",
    ],
)

add(
    "09_func_report",
    "functional",
    "Counter accounting through misses, exposure, a hit and REPORT accuracy.",
    [
        "INIT seed=42 ammo=5 wind=0 visibility=80",
        target("K1", 2500, 100, 5, 10),
        "ENGAGE id=K1 aim=0",
        "ENGAGE id=K1 aim=100",
        "ENGAGE id=K1 aim=100",
        "REPORT",
        "FILTER sort=score order=desc",
        "UNDO",
        "REPORT",
        "EXIT",
    ],
)

add(
    "10_func_cross_state",
    "functional",
    "Completion state blocks further target registration and mutating shots.",
    [
        "INIT seed=100 ammo=4 wind=0 visibility=80",
        target("C1", 100, 70, 4, 0),
        "ENGAGE id=C1 aim=100",
        "REPORT",
        "FILTER status=active",
        "TARGET id=C2 distance=500 threat=50 priority=2 armor=1",
        "ENGAGE id=C2 aim=50",
        "INIT seed=7 ammo=3",
        "ENGAGE id=C2 aim=50",
        "REPORT",
        "EXIT",
    ],
)

add(
    "11_edge_empty",
    "boundary",
    "Empty mission, empty filters and default INIT values.",
    [
        "INIT",
        "STATS",
        "FILTER",
        "REPORT",
        "FILTER sort=distance order=asc limit=1",
        "FILTER status=eliminated",
        "EXIT",
    ],
)

add(
    "12_edge_thresholds",
    "boundary",
    "Minimum and maximum accepted values plus exact filter inclusivity.",
    [
        "INIT difficulty=5 wind=50 visibility=1 ammo=1 seed=999999",
        target("LO", 100, 0, 1, 0),
        target("HI", 2500, 100, 5, 20),
        "FILTER max_distance=100",
        "FILTER min_threat=100",
        "ENGAGE id=LO aim=0",
        "ENGAGE id=LO aim=100",
        "INIT difficulty=1 wind=-50 visibility=100 ammo=100 seed=0",
        target("Z1", 300, 50, 3, 0),
        "ENGAGE id=Z1 aim=100",
        "FILTER min_threat=50 max_distance=300",
        "STATS",
        "EXIT",
    ],
)

add(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Zero aim/threat/seed, negative wind and rejected out-of-range INIT values.",
    [
        "INIT difficulty=1 wind=-50 visibility=100 ammo=100 seed=0",
        target("NEG", 2500, 0, 1, 20),
        "ENGAGE id=NEG aim=0",
        "ENGAGE id=NEG aim=100",
        "INIT wind=-51",
        "INIT visibility=0",
        "INIT difficulty=6",
        "INIT ammo=0",
        "INIT seed=0 ammo=5 visibility=100",
        target("Z0", 300, 0, 1, 0),
        "ENGAGE id=Z0 aim=100",
        "REPORT",
        "EXIT",
    ],
)

add(
    "14_edge_single_and_ties",
    "boundary",
    "Identifier tie-breaks in both orders, one-row limits and single stats.",
    [
        "INIT ammo=1 seed=1",
        target("TIE_B", 500, 40, 3, 1),
        target("TIE_A", 500, 40, 3, 1),
        target("TIE_C", 500, 40, 3, 1),
        "FILTER sort=distance order=desc limit=1",
        "FILTER sort=threat order=asc limit=2",
        "FILTER sort=priority order=desc",
        "FILTER sort=id order=desc",
        "INIT ammo=5",
        target("SOLO", 500, 0, 1, 0),
        "STATS",
        "EXIT",
    ],
)

add(
    "15_cf_early_exits",
    "control_flow",
    "EXIT short-circuits the loop and all trailing commands are ignored.",
    [
        "INIT ammo=4",
        target("E1", 600, 50, 2, 0),
        "ENGAGE id=E1 aim=75",
        "FILTER sort=threat",
        "EXIT",
        "TARGET id=GHOST distance=100 threat=1 priority=1",
        "UNKNOWN command=value",
        "REPORT",
    ],
)

add(
    "16_cf_loop_continue_break",
    "control_flow",
    "Blank lines, malformed guards and recovery keep the loop alive to EOF.",
    [
        "",
        "INIT ammo=3",
        "",
        target("L1", 400, 30, 2, 0),
        "ENGAGE id=L1 aim=100",
        "",
        "TARGET id=L1 distance=400 threat=30 priority=2",
        "FILTER sort=id limit=1",
        "",
        "REPORT",
        "STATS",
        "",
    ],
)

add(
    "17_err_syntax_args",
    "error_handling",
    "Syntax, type, duplicate-key and unknown-command errors recover afterwards.",
    [
        "INIT extra=1",
        "TARGET id",
        "TARGET id=T1 distance=abc threat=1 priority=1",
        "TARGET id=T1 id=T1 distance=100 threat=1 priority=1",
        "TARGET id=T1 distance=100 threat=1 priority=1 extra=2",
        "FOO bar=1",
        "ENGAGE id=T1 aim=1",
        "EXIT arg=1",
        "INIT ammo=5",
        target("T1", 100, 30, 2, 0),
        "REPORT",
        "EXIT",
    ],
)

add(
    "18_err_domain_recovery",
    "error_handling",
    "Missing mission, duplicate, missing ID, no ammo and downed target recover.",
    [
        "ENGAGE id=X aim=1",
        "FILTER sort=id",
        "REPORT",
        "UNDO",
        "INIT seed=100 ammo=1",
        target("T1", 100, 50, 2, 0),
        target("T2", 800, 60, 3, 0),
        "TARGET id=T1 distance=100 threat=50 priority=2",
        "ENGAGE id=NONE aim=1",
        "ENGAGE id=T1 aim=100",
        "ENGAGE id=T2 aim=100",
        "UNDO",
        "ENGAGE id=T1 aim=100",
        "ENGAGE id=T1 aim=100",
        "UNDO",
        "REPORT",
        "STATS",
        "EXIT",
    ],
)

scale_lines = []
scale_cycle = 0
while len(scale_lines) < 560:
    scale_lines.append(
        f"INIT difficulty={rng.randint(1, 5)} wind={rng.randint(-50, 50)} "
        f"visibility={rng.randint(20, 100)} ammo=100 seed={rng.randint(0, 999999)}"
    )
    count = rng.randint(5, 8)
    for index in range(count):
        scale_lines.append(
            target(
                f"S{scale_cycle}_{index}",
                rng.randint(100, 2500),
                rng.randint(0, 100),
                rng.randint(1, 5),
                rng.randint(0, 20),
            )
        )
    for index in range(count):
        for shot in range(rng.randint(2, 4)):
            scale_lines.append(
                f"ENGAGE id=S{scale_cycle}_{index} aim={rng.randint(0, 100)}"
            )
    scale_lines.append(f"FILTER sort=threat order=desc limit={rng.randint(1, 8)}")
    scale_lines.append(f"FILTER sort=distance order=asc min_threat={rng.randint(0, 60)}")
    scale_lines.append("STATS")
    scale_lines.append("REPORT")
    scale_lines.append("UNDO")
    scale_cycle += 1
scale_lines.append("EXIT")
assert 500 <= len(scale_lines) <= 800, len(scale_lines)
add(
    "19_stress_scale",
    "stress",
    "Hundreds of mixed INIT/TARGET/ENGAGE/FILTER/STATS/REPORT/UNDO operations.",
    scale_lines,
)

churn_lines = ["INIT seed=321 ammo=20"]
churn_cycle = 0
for churn_cycle in range(8):
    churn_lines.append(f"INIT seed={churn_cycle * 37} ammo=12")
    for index in range(4):
        churn_lines.append(
            target(
                f"C{churn_cycle}_{index}",
                rng.randint(100, 2400),
                rng.randint(0, 100),
                rng.randint(1, 5),
                rng.randint(0, 8),
            )
        )
    for step in range(9):
        churn_lines.append(
            f"ENGAGE id=C{churn_cycle}_{step % 4} aim={rng.randint(0, 100)}"
        )
        if step % 3 == 0:
            churn_lines.append("UNDO")
        churn_lines.append(f"FILTER sort=id order={'asc' if step % 2 else 'desc'} limit=3")
        churn_lines.append("REPORT")
        if step % 4 == 1:
            churn_lines.append("STATS")
churn_lines.append("EXIT")
add(
    "20_stress_adversarial_churn",
    "stress",
    "Interleaved creations, shots, removals, rollbacks and queries churn state.",
    churn_lines,
)

CASE_DIR.mkdir(parents=True, exist_ok=True)
for old in CASE_DIR.glob("*.in"):
    old.unlink()
manifest_cases = []
for case in CASES:
    case_id = case["id"]
    in_name = f"{case_id}.in"
    out_name = f"{case_id}.out"
    (CASE_DIR / in_name).write_text("\n".join(case["lines"]) + "\n", encoding="utf-8")
    manifest_cases.append(
        {
            "id": case_id,
            "tag": case["tag"],
            "in_file": f"cases/{in_name}",
            "out_file": f"cases/{out_name}",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        }
    )
manifest = {
    "schema_version": "2.0",
    "task_id": "p397_warzone_sniper",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(CASES)} cases")
