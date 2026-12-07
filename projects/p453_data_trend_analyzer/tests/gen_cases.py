"""Generate the deterministic 20-case semantic suite and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
RNG = random.Random(2026)
CASES = []


def add(cid, tag, description, text):
    CASES.append({"id": cid, "tag": tag, "description": description,
                  "text": text.rstrip("\n") + "\n"})


def trend_sweep():
    vals = [0]
    for step in range(101):
        vals.append(1 if step % 2 == 0 else 0)
    return ",".join(str(v) for v in vals)


add("01_smoke_basic", "smoke", "Create, trend and stats",
    """CREATE 1 alpha 1,2,3,4
TREND 1
STATS
QUIT""")
add("02_smoke_workflow", "smoke", "Append/update/rank/undo workflow",
    """CREATE 10 sales 5,7,9
CREATE 20 churn 9,7,5
SET 10 3 11
RANK 3 ALL
STATS
UNDO
STATS
QUIT""")
add("03_func_create_set", "functional", "Create validation and in-place/append set",
    """CREATE 3 alpha 1,2,3
CREATE 3 dup 4,5
SET 3 1 20
SET 3 3 30
SET 3 4 40
SET 3 5 50
TREND 3
UNDO
TREND 3
QUIT""")
add("04_func_trend_windows", "functional", "Every trend window branch",
    """CREATE 4 wave 1,5,2,8,3,9
TREND 4
TREND 4 3
TREND 4 2
TREND 4 1
TREND 4 99
TREND 404
TREND 4 2 extra
QUIT""")
add("05_func_delete_undo", "functional", "Delete, missing lookup and restoration",
    """CREATE 5 alpha 2,4,6,8
CREATE 6 beta 8,6,4,2
DELETE 5
TREND 5
STATS
UNDO
TREND 5
DELETE 6
RANK 2 DOWN
UNDO
RANK 2 DOWN
QUIT""")
add("06_func_rank_ties", "functional", "Multi-key ties and top-k cut",
    """CREATE 2 same 0,10
CREATE 1 same 0,10
CREATE 3 smooth 0,2,4,6
CREATE 4 choppy 0,4,0,4,6
RANK 8 ALL
RANK 2 UP
RANK 2 DOWN
QUIT""")
add("07_func_stats_median", "functional", "Aggregate medians and best-series selection",
    """CREATE 11 a 1,3,5
CREATE 12 b 2,4,6
CREATE 13 c 9,7,5
CREATE 14 d 0,0,0
STATS
DELETE 13
STATS
SET 12 2 100
STATS
QUIT""")
add("08_func_history_lifo", "functional", "LIFO inverse replay for all mutations",
    """CREATE 21 base 1,2
SET 21 1 9
SET 21 2 8
DELETE 21
UNDO
UNDO
TREND 21
UNDO
TREND 21
SET 21 0 7
UNDO
TREND 21
QUIT""")
add("09_func_cross_command", "functional", "Cross-command state consistency",
    """CREATE 31 a 3,6,9,12
CREATE 32 b 12,9,6,3
CREATE 33 c 5,5,5
SET 31 0 30
DELETE 33
UNDO
RANK 4 ALL
STATS
SET 32 4 0
TREND 32
RANK 3 DOWN
QUIT""")
add("10_func_rank_filter", "functional", "Direction filters across all modes",
    """CREATE 41 up 0,4,8,12
CREATE 42 down 12,8,4,0
CREATE 43 flat 5,9,5,9
CREATE 44 soft 0,1,0,1
RANK 9 UP
RANK 9 DOWN
RANK 9 FLAT
RANK 9 ALL
RANK 1 UP
QUIT""")
add("11_edge_empty", "boundary", "Empty and whitespace-only input", "   \n\t\n\nQUIT")
add("12_edge_thresholds", "boundary", "Range, threshold and boundary sweeps",
    """CREATE 7 edge 0,0,0,0
TREND 7
SET 7 4 1
SET 7 5 1
TREND 7
CREATE 1000000 maxid 1,2
TREND 1000000 2
CREATE 1000001 over 1,2
SET 7 6 5
SET 7 7 6
TREND 7
RANK 3 UP
QUIT""")
add("13_edge_zero_neg_extremes", "boundary", "Zero movement and signed integer extremes",
    """CREATE 1000000 maxid 0,0,0
TREND 1000000
CREATE 8 neg 1000000,-1000000
TREND 8
SET 8 1 1000000
TREND 8
CREATE 9 low -1000000,-1000000,-1000000
TREND 9
STATS
QUIT""")
add("14_edge_single_and_ties", "boundary", "Single series, exact ties, oversized k",
    """CREATE 2 b 0,10
CREATE 1 a 0,10
RANK 50 ALL
RANK 50 UP
TREND 1 2
TREND 2 2
DELETE 1
DELETE 2
RANK 5 ALL
STATS
UNDO
STATS
QUIT""")
add("15_cf_early_exits", "control_flow", "Guard clauses and early validation returns",
    """CREATE 1 alpha 1,2,3
CREATE 1 alpha 1,2,3
SET 1 x 4
SET 1 99 4
SET 404 0 1
TREND 1 1
TREND 1 99
RANK 0 ALL
RANK 2 BAD
DELETE 404
DELETE 1 2
UNDO
TREND 1 3
STATS
QUIT""")
add("16_cf_loop_continue_break", "control_flow", "Flat runs, alternation and window scanning",
    """CREATE 1 scan 0,0,1,1,0,0,2,2,2,1,0
TREND 1
TREND 1 5
TREND 1 2
CREATE 2 scan2 -5,-5,-5,5,-5,5,-5
TREND 2
RANK 2 FLAT
CREATE 3 scan3 0,2,0,2,0,2,0,2
TREND 3
RANK 3 FLAT
STATS
QUIT""")
add("17_err_syntax_args", "error_handling", "Syntax, arity, names, csv and domain errors",
    """BOGUS
CREATE 1
CREATE 0 alpha 1,2
CREATE 1 bad!name 1,2
CREATE 2 alpha 1
CREATE 3 alpha 1,2,
CREATE 4 alpha 1,2,x
SET 4 0 1000001
RANK 2 NOPE
TREND 4 0
UNDO extra
QUIT""")
add("18_err_domain_recovery", "error_handling", "Errors followed by valid recovery commands",
    """CREATE 5 alpha 1,2,3
CREATE 5 dup 4,5
SET 5 9 7
TREND 5 9
UNDO
UNDO
SET 5 3 6
TREND 5
DELETE 5
DELETE 5
UNDO
RANK 3 ALL
STATS
QUIT""")

# Boundary case 12 needs a near-threshold score built from 101 unit moves.
threshold_text = ("CREATE 7 edge 0,1\nTREND 7\n" + "CREATE 99 near " + trend_sweep() + "\n"
                  "TREND 99\nTREND 99 2\nRANK 4 ALL\nSTATS\nQUIT")
CASES = [c for c in CASES if c["id"] != "12_edge_thresholds"]
add("12_edge_thresholds", "boundary", "Score 99 versus threshold 100 and id/position edges", threshold_text)
CASES.sort(key=lambda c: c["id"])

# Stress case: deterministic scale with hundreds of valid transitions.
lines = []
for ident in range(1, 81):
    v = RNG.randint(-500, 500)
    lines.append("CREATE %d s%d %d,%d,%d,%d" % (ident, ident, v, v + 1, v + 2, v + 3))
for step in range(180):
    ident = (step % 80) + 1
    pos = step % 4
    lines.append("SET %d %d %d" % (ident, pos, RNG.randint(-1000, 1000)))
for step in range(80):
    lines.append("TREND %d %d" % ((step % 80) + 1, 2 + (step % 3)))
for step in range(40):
    lines.append("RANK 5 %s" % ("ALL", "UP", "DOWN", "FLAT")[step % 4])
for step in range(40):
    lines.append("STATS")
for step in range(40):
    lines.append("UNDO")
for step in range(100):
    ident = (step % 80) + 1
    lines.append("SET %d 4 %d" % (ident, RNG.randint(-1000, 1000)))
for step in range(20):
    lines.append("DELETE %d" % ((step * 4) + 1))
lines.append("STATS")
lines.append("RANK 10 ALL")
add("19_stress_scale", "stress", "600-command deterministic scale workload", "\n".join(lines))

# Adversarial churn: every command interleaved, including invalid probes.
churn = []
for ident in range(1, 41):
    churn.append("CREATE %d ch%d %d,%d,%d" % (ident, ident, RNG.randint(-9, 9),
                                                RNG.randint(-9, 9), RNG.randint(-9, 9)))
for step in range(660):
    choice = RNG.randrange(10)
    ident = RNG.randint(1, 60)
    if choice == 0:
        fresh = 1000 + step
        churn.append("CREATE %d n%d %d,%d" % (fresh, step, RNG.randint(-20, 20),
                                              RNG.randint(-20, 20)))
    elif choice in (1, 2, 3):
        churn.append("SET %d %d %d" % (ident, RNG.randint(0, 6), RNG.randint(-50, 50)))
    elif choice == 4:
        churn.append("SET %d %d %d" % (ident, RNG.randint(0, 6), RNG.randint(-50, 50)))
    elif choice == 5:
        churn.append("DELETE %d" % ident)
    elif choice == 6:
        churn.append("UNDO")
    elif choice == 7:
        churn.append("TREND %d %d" % (ident, RNG.randint(2, 6)))
    elif choice == 8:
        churn.append("RANK %d %s" % (RNG.randint(1, 6), RNG.choice(["ALL", "UP", "DOWN", "FLAT"])))
    else:
        churn.append("STATS")
churn.append("STATS")
churn.append("RANK 20 ALL")
churn.append("QUIT")
add("20_stress_adversarial_churn", "stress", "700-command interleaved CRUD/undo query churn",
    "\n".join(churn))

assert 20 <= len(CASES) <= 24
out_dir = ROOT / "cases"
out_dir.mkdir(parents=True, exist_ok=True)
manifest_cases = []
for case in CASES:
    (out_dir / (case["id"] + ".in")).write_text(case["text"], encoding="utf-8")
    manifest_cases.append({
        "id": case["id"], "tag": case["tag"],
        "in_file": "cases/" + case["id"] + ".in",
        "out_file": "cases/" + case["id"] + ".out",
        "expected_exit_code": 0, "timeout_ms": 3000,
        "description": case["description"],
    })
manifest = {"schema_version": "2.0", "task_id": "p453_data_trend_analyzer",
            "default_timeout_ms": 3000, "float_tol": None,
            "cases": manifest_cases}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(manifest_cases), "cases")
