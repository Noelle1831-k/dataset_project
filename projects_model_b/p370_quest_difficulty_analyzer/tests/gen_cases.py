"""Generate deterministic Model-B quest analyzer cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
MANIFEST = []

def emit(case_id, tag, body, description):
    """Write one .in file and register its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = body.strip("\n") + "\n"
    path = CASES / f"{case_id}.in"
    path.write_text(text, encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })

emit("01_smoke_basic", "smoke", """
REGISTER id=ember tier=2 enemy=300 skills=3 time=60
FILTER id=ember
LEADERBOARD k=3
EXIT
""", "Register, inspect, and rank a single quest.")

emit("02_smoke_workflow", "smoke", """
REGISTER id=alpha tier=1 enemy=100 skills=1 time=10
REGISTER id=beta tier=4 enemy=700 skills=8 time=240
UPDATE id=alpha enemy=500
FILTER sort=score order=desc top=2
REMOVE id=beta
ROLLBACK n=2
LEADERBOARD k=2
""", "Full mutation workflow with update, removal, and rollback.")

emit("03_func_register_update", "functional", """
REGISTER id=q01 tier=1 enemy=0 skills=0 time=0
REGISTER id=q02 tier=2 enemy=200 skills=2 time=40
REGISTER id=q01 tier=1 enemy=0 skills=0 time=0
UPDATE id=q01 enemy=250
UPDATE id=q01 skills=4 time=50
FILTER sort=id order=asc
""", "Registration, duplicate rejection, and cumulative update.")

emit("04_func_remove_lookup", "functional", """
REGISTER id=stone tier=2 enemy=400 skills=2 time=80
REGISTER id=flame tier=3 enemy=600 skills=4 time=120
FILTER id=stone
REMOVE id=stone
REMOVE id=stone
FILTER id=stone
FILTER
""", "Exact lookup and missing-id recovery after removal.")

emit("05_func_filter_ranges", "functional", """
REGISTER id=a tier=1 enemy=100 skills=1 time=20
REGISTER id=b tier=2 enemy=400 skills=3 time=100
REGISTER id=c tier=4 enemy=800 skills=8 time=300
FILTER tier=2
FILTER min=3000 max=6500 sort=score order=asc
FILTER max=3500 sort=enemy order=desc
FILTER min=9000
""", "Tier and score range composition across several quests.")

emit("06_func_sort_ties", "functional", """
REGISTER id=tb tier=1 enemy=625 skills=0 time=0
REGISTER id=ta tier=1 enemy=625 skills=0 time=0
REGISTER id=tc tier=1 enemy=625 skills=0 time=0
FILTER sort=score order=asc top=10
FILTER sort=score order=desc top=2
FILTER sort=id order=desc
""", "Stable multi-key sorting, especially equal-score ties.")

emit("07_func_leaderboard_topk", "functional", """
REGISTER id=low tier=1 enemy=10 skills=0 time=0
REGISTER id=mid tier=2 enemy=500 skills=4 time=100
REGISTER id=high tier=5 enemy=900 skills=15 time=400
REGISTER id=cap tier=5 enemy=1000 skills=20 time=600
LEADERBOARD k=1
LEADERBOARD k=3
LEADERBOARD k=100
""", "Top-K leaderboard boundaries and integer statistics.")

emit("08_func_rollback_chain", "functional", """
REGISTER id=r1 tier=1 enemy=100 skills=0 time=0
REGISTER id=r2 tier=2 enemy=200 skills=0 time=0
UPDATE id=r1 tier=3 enemy=700
REMOVE id=r2
REGISTER id=r3 tier=4 enemy=900 skills=9 time=400
ROLLBACK n=1
FILTER sort=id
ROLLBACK n=2
FILTER sort=id
""", "Rollback chains across register, update, and remove.")

emit("09_func_update_validation", "functional", """
REGISTER id=u1 tier=2 enemy=200 skills=2 time=20
UPDATE id=u1 enemy=201
UPDATE id=u1
UPDATE id=u1 tier=2 extra=1
UPDATE id=u1 enemy=1000 skills=20 time=600
FILTER id=u1
""", "Valid incremental update followed by argument validation.")

emit("10_func_multi_state", "functional", """
REGISTER id=m1 tier=1 enemy=50 skills=0 time=10
REGISTER id=m2 tier=2 enemy=300 skills=1 time=30
REGISTER id=m3 tier=3 enemy=500 skills=2 time=60
UPDATE id=m2 skills=5
FILTER min=2000 sort=score order=desc
LEADERBOARD k=2
REMOVE id=m3
ROLLBACK n=2
FILTER tier=3
""", "Cross-command state with query, ranking, and replay.")

emit("11_func_empty_filter", "functional", """
FILTER
LEADERBOARD k=2
FILTER id=absent
ROLLBACK n=1
""", "Queries against an empty registry remain deterministic.")

emit("12_edge_thresholds", "boundary", """
REGISTER id=b3496 tier=1 enemy=624 skills=0 time=0
REGISTER id=b3500 tier=1 enemy=625 skills=0 time=0
REGISTER id=b5496 tier=2 enemy=974 skills=0 time=0
REGISTER id=b5500 tier=2 enemy=975 skills=0 time=0
REGISTER id=b7496 tier=3 enemy=999 skills=5 time=0
REGISTER id=b7500 tier=3 enemy=1000 skills=5 time=0
REGISTER id=b7996 tier=3 enemy=999 skills=5 time=100
REGISTER id=b8000 tier=3 enemy=1000 skills=5 time=100
FILTER min=3500 max=3500
FILTER max=3496 sort=id
FILTER min=5500 sort=id
FILTER min=8000 max=9999 sort=id
LEADERBOARD k=8
""", "Exact band and alert thresholds with equality sweeps.")

emit("13_edge_zero_extremes", "boundary", """
REGISTER id=zero tier=1 enemy=0 skills=0 time=0
REGISTER id=peak tier=5 enemy=1000 skills=20 time=600
FILTER min=0 max=0
FILTER min=10000 max=10000
UPDATE id=zero enemy=1001
UPDATE id=zero tier=0
UPDATE id=zero enemy=-5
FILTER top=0
ROLLBACK n=0
""", "Zero values, maximum caps, negatives, and bounds.")

emit("14_edge_ties_single", "boundary", """
REGISTER id=qa tier=1 enemy=625 skills=0 time=0
REGISTER id=qb tier=1 enemy=625 skills=0 time=0
REGISTER id=qc tier=1 enemy=625 skills=0 time=0
FILTER sort=score order=desc
LEADERBOARD k=2
REMOVE id=qa
REMOVE id=qb
FILTER
LEADERBOARD k=5
""", "Equal-score ties and a one-record remainder.")

emit("15_edge_empty_ops", "boundary", """
REMOVE id=missing
UPDATE id=missing enemy=1
FILTER id=missing
LEADERBOARD k=5
ROLLBACK n=10
REGISTER id=only tier=1 enemy=1 skills=0 time=0
REMOVE id=only
FILTER
""", "Operations on empty and near-empty registries.")

emit("16_cf_early_exits", "control_flow", """
REGISTER id=first tier=1 enemy=100 skills=1 time=20
FILTER id=first
EXIT
REGISTER id=never tier=5 enemy=1000 skills=20 time=600
""", "EXIT short-circuits the input loop immediately.")

emit("17_cf_guards_and_loops", "control_flow", """
REGISTER id=g1 tier=2 enemy=250 skills=1 time=10
FROBNICATE id=g1
UPDATE id=g1 enemy=abc
FILTER id=g1
UPDATE id=g1 enemy=300
REGISTER id=g2 tier=1 enemy=0 skills=0 time=0
FILTER min=0 sort=enemy order=asc
QUIT
FILTER id=after_quit
""", "Guard clauses, blank-free recovery, and QUIT break.")

emit("18_err_syntax_args", "error_handling", """
register id=x tier=1 enemy=1 skills=1 time=1
REGISTER id=x tier
REGISTER id=x tier=one enemy=2 skills=3 time=4
REGISTER id=x tier=1 enemy=2 skills=3 time=4 extra=5
UPDATE id=none enemy=1
BOGUS id=x
REGISTER id=x tier=1 enemy=2 skills=3 time=4
UPDATE id=x enemy=5
FILTER id=x
""", "Syntax, type, unknown-key, and missing-id errors then recovery.")

emit("19_err_domain_recovery", "error_handling", """
REGISTER id=d1 tier=1 enemy=100 skills=1 time=10
REGISTER id=d1 tier=2 enemy=200 skills=2 time=20
UPDATE id=d1 tier=6
UPDATE id=d1 enemy=1001
UPDATE id=d1 skills=21
UPDATE id=d1 time=601
REGISTER id=Bad tier=1 enemy=1 skills=1 time=1
ROLLBACK n=99
REGISTER id=d2 tier=3 enemy=500 skills=5 time=100
FILTER tier=3
""", "Domain range and duplicate errors followed by valid recovery.")

def scale_case():
    """Build a 600-command deterministic scale workload."""
    lines, live = [], []
    for i in range(140):
        qid = f"q{i:03d}"
        live.append(qid)
        lines.append(f"REGISTER id={qid} tier={1 + RNG.randrange(5)} "
                     f"enemy={RNG.randrange(0, 1001)} skills={RNG.randrange(0, 21)} "
                     f"time={RNG.randrange(0, 601)}")
    for _ in range(160):
        qid = RNG.choice(live)
        field = RNG.choice(["tier", "enemy", "skills", "time"])
        value = {"tier": RNG.randrange(1, 6), "enemy": RNG.randrange(0, 1001),
                 "skills": RNG.randrange(0, 21), "time": RNG.randrange(0, 601)}[field]
        lines.append(f"UPDATE id={qid} {field}={value}")
    for _ in range(100):
        tier = RNG.randrange(1, 6)
        low = RNG.randrange(0, 7000)
        high = low + RNG.randrange(0, 3001)
        sort = RNG.choice(["id", "score", "enemy"])
        order = RNG.choice(["asc", "desc"])
        lines.append(f"FILTER tier={tier} min={low} max={high} sort={sort} order={order} top=5")
    for _ in range(40):
        lines.append(f"LEADERBOARD k={RNG.randrange(1, 11)}")
    for _ in range(60):
        lines.append(f"ROLLBACK n={RNG.randrange(1, 4)}")
    for i in range(10):
        lines.append(f"REMOVE id={live[i]}")
    while len(lines) < 600:
        lines.append(f"FILTER sort=score order=desc top={RNG.randrange(1, 21)}")
    return "\n".join(lines)

emit("20_stress_scale", "stress", scale_case(),
     "Six hundred deterministic registration, update, query, and rollback commands.")

def churn_case():
    """Build interleaved create/update/remove/rollback/query cycles."""
    lines = []
    for cycle in range(70):
        qid = f"c{cycle:03d}"
        tier = 1 + RNG.randrange(5)
        enemy = RNG.randrange(0, 1001)
        lines.append(f"REGISTER id={qid} tier={tier} enemy={enemy} "
                     f"skills={RNG.randrange(0, 21)} time={RNG.randrange(0, 601)}")
        lines.append(f"UPDATE id={qid} enemy={RNG.randrange(0, 1001)}")
        low = RNG.randrange(0, 5000)
        lines.append(f"FILTER min={low} max={low + 4000} sort=score order=desc top=3")
        lines.append(f"LEADERBOARD k={RNG.randrange(1, 8)}")
        lines.append(f"ROLLBACK n={RNG.randrange(1, 4)}")
        old = max(0, cycle - RNG.randrange(1, 12))
        lines.append(f"REMOVE id=c{old:03d}")
        lines.append(f"UPDATE id=c{old:03d} skills={RNG.randrange(0, 21)}")
    return "\n".join(lines)

emit("21_stress_churn", "stress", churn_case(),
     "Interleaved adversarial create, update, remove, rollback, and query cycles.")

payload = {
    "schema_version": "2.0",
    "task_id": "p370_quest_difficulty_analyzer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(ROOT / "manifest.json").write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(MANIFEST)} cases")
