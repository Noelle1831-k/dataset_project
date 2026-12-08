"""Deterministic case generator for p156_fantasy_dungeon_delve (seed 7777)."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
OUT_PATH = os.path.join(HERE, "manifest.json")
TASK_ID = "p156_fantasy_dungeon_delve"
KINDS = ["TRAP", "PUZZLE", "MONSTER"]

rng = random.Random(7777)
CASES = []


def add(cid, tag, lines, description):
    """Write one input file and register its manifest row."""
    os.makedirs(CASES_DIR, exist_ok=True)
    with open(os.path.join(CASES_DIR, cid + ".in"), "w", encoding="utf-8") as fh:
        fh.write("\n".join(lines) + "\n")
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


add(
    "01_smoke_basic",
    "smoke",
    [
        "INIT pit 5 300",
        "PLACE pit 1 TRAP 20 30",
        "PLACE pit 2 MONSTER 40 55",
        "DELVE pit 500",
        "QUERY pit state",
        "STATS",
        "EXIT",
    ],
    "Single dungeon build, one clearing delve and state readback",
)

add(
    "02_smoke_workflow",
    "smoke",
    [
        "INIT vault 6 400",
        "INIT crypt 3 120",
        "PLACE vault 1 PUZZLE 10 25",
        "PLACE vault 2 TRAP 45 70",
        "PLACE crypt 1 MONSTER 60 90",
        "DELVE vault 240",
        "DELVE crypt 60",
        "QUERY vault rooms",
        "EVAL vault",
        "UNDO vault",
        "QUERY vault journal",
        "STATS",
        "QUIT",
    ],
    "Two dungeons, mixed outcomes, rollback and journal inspection",
)

add(
    "03_func_init_place",
    "functional",
    [
        "INIT d-1 3 50",
        "INIT d_2 2 700",
        "INIT ID7 1 0",
        "PLACE ID7 1 trap 0 0",
        "PLACE d-1 1 Trap 100 100",
        "PLACE d-1 2 PUZZLE 0 12",
        "PLACE d-1 3 monster 55 5",
        "PLACE d_2 1 Puzzle 6 100",
        "PLACE d_2 2 TRAP 99 1",
        "QUERY d-1 rooms",
        "QUERY d_2 rooms",
    ],
    "All three kinds, case-insensitive words, identifier alphabet variants",
)

add(
    "04_func_overwrite",
    "functional",
    [
        "INIT forge 4 250",
        "PLACE forge 2 TRAP 10 10",
        "PLACE forge 2 PUZZLE 90 90",
        "QUERY forge rooms",
        "QUERY forge journal",
        "UNDO forge",
        "QUERY forge rooms",
        "UNDO forge",
        "QUERY forge rooms",
        "UNDO forge",
        "STATS",
    ],
    "Overwrite replaces a slot and each undo restores the previous layer",
)

add(
    "05_func_delve_kinds",
    "functional",
    [
        "INIT t1 2 0",
        "PLACE t1 1 TRAP 30 10",
        "PLACE t1 2 MONSTER 30 10",
        "DELVE t1 40",
        "DELVE t1 39",
        "INIT p1 2 0",
        "PLACE p1 1 PUZZLE 3 20",
        "PLACE p1 2 PUZZLE 40 20",
        "DELVE p1 0",
        "DELVE p1 9",
        "INIT m1 1 1000",
        "PLACE m1 1 MONSTER 0 100",
        "DELVE m1 1000",
        "STATS",
    ],
    "TRAP +10, PUZZLE floor, MONSTER +5 hazard formulas and budget decay",
)

add(
    "06_func_delve_defeat",
    "functional",
    [
        "INIT fall 5 900",
        "PLACE fall 1 TRAP 5 40",
        "PLACE fall 2 PUZZLE 20 60",
        "PLACE fall 3 MONSTER 90 100",
        "PLACE fall 4 TRAP 10 10",
        "DELVE fall 120",
        "QUERY fall state",
        "DELVE fall 400",
        "QUERY fall state",
        "UNDO fall",
        "QUERY fall state",
        "EVAL fall",
    ],
    "Defeat stops mid-run, score halves loot, undo rewinds the run counters",
)

add(
    "07_func_undo_chain",
    "functional",
    [
        "INIT chain 3 100",
        "PLACE chain 1 TRAP 1 1",
        "PLACE chain 2 TRAP 2 2",
        "PLACE chain 3 TRAP 3 3",
        "DELVE chain 300",
        "QUERY chain journal",
        "UNDO chain",
        "UNDO chain",
        "UNDO chain",
        "QUERY chain rooms",
        "QUERY chain journal",
        "UNDO chain",
        "UNDO chain",
        "QUERY chain state",
    ],
    "Four-deep rollback chain then history exhaustion recovery",
)

add(
    "08_func_eval",
    "functional",
    [
        "INIT light 2 0",
        "PLACE light 1 TRAP 1 1",
        "PLACE light 2 TRAP 1 1",
        "INIT rich 4 0",
        "PLACE rich 1 TRAP 1 2",
        "PLACE rich 2 MONSTER 1 2",
        "INIT hot 4 0",
        "PLACE hot 1 TRAP 100 1",
        "PLACE hot 2 TRAP 100 1",
        "INIT bare 3 0",
        "EVAL light",
        "EVAL rich",
        "EVAL hot",
        "EVAL bare",
        "STATS",
    ],
    "Balance basis points across reward-heavy, danger-heavy and empty designs",
)

add(
    "09_func_query",
    "functional",
    [
        "INIT q 5 40",
        "PLACE q 1 TRAP 12 8",
        "PLACE q 3 PUZZLE 33 22",
        "PLACE q 5 MONSTER 70 90",
        "QUERY q state",
        "QUERY q rooms",
        "QUERY q journal",
        "QUERY q TOP 3",
        "DELVE q 100",
        "QUERY q state",
        "EVAL q",
    ],
    "Every query mode plus delve-driven state transitions",
)

add(
    "10_func_top",
    "functional",
    [
        "INIT rank 6 10",
        "PLACE rank 1 TRAP 90 50",
        "PLACE rank 2 MONSTER 10 50",
        "PLACE rank 3 PUZZLE 50 50",
        "PLACE rank 4 TRAP 40 80",
        "PLACE rank 5 MONSTER 20 80",
        "QUERY rank top 1",
        "QUERY rank top 3",
        "QUERY rank top 6",
        "QUERY rank top 12",
    ],
    "Reward-desc, threat-asc, slot-asc leaderboard truncation",
)

add(
    "11_edge_empty",
    "boundary",
    [
        "",
        "   ",
        "INIT hollow 1 0",
        "EVAL hollow",
        "QUERY hollow rooms",
        "QUERY hollow state",
        "DELVE hollow 0",
        "QUERY hollow journal",
        "UNDO hollow",
        "STATS",
        "EXIT",
    ],
    "Blank lines, an empty room table, zero power and empty journal",
)

add(
    "12_edge_thresholds",
    "boundary",
    [
        "INIT sweep 8 0",
        "PLACE sweep 1 TRAP 30 13",
        "PLACE sweep 2 TRAP 7 13",
        "PLACE sweep 3 TRAP 65 35",
        "PLACE sweep 4 TRAP 3 5",
        "PLACE sweep 5 TRAP 2 1",
        "PLACE sweep 6 TRAP 1 2",
        "PLACE sweep 7 PUZZLE 5 0",
        "PLACE sweep 8 PUZZLE 6 0",
        "EVAL sweep",
        "DELVE sweep 39",
        "DELVE sweep 40",
        "DELVE sweep 200",
        "INIT edge 2 0",
        "PLACE edge 1 TRAP 100 100",
        "PLACE edge 2 MONSTER 0 0",
        "EVAL edge",
        "DELVE edge 110",
        "DELVE edge 109",
    ],
    "Exact < versus <= sweeps on power and balance basis points",
)

add(
    "13_edge_extremes",
    "boundary",
    [
        "INIT big 12 1000",
        "PLACE big 1 TRAP 0 0",
        "PLACE big 12 MONSTER 100 100",
        "PLACE big 6 PUZZLE 100 0",
        "DELVE big 0",
        "DELVE big 1000",
        "INIT tiny 1 0",
        "PLACE tiny 1 PUZZLE 0 0",
        "DELVE tiny 0",
        "INIT neg 2 5",
        "PLACE neg 1 TRAP -1 5",
        "PLACE neg 2 TRAP 5 -1",
        "PLACE neg 0 TRAP 5 5",
        "INIT deep0 0 0",
        "INIT deep13 13 0",
        "INIT rich0 -1 0",
        "INIT plus +2 +300",
        "QUERY plus state",
        "DELVE plus -1",
        "STATS",
    ],
    "Zero, negative, out-of-bounds and signed-token extremes",
)

add(
    "14_edge_ties",
    "boundary",
    [
        "INIT alpha 1 0",
        "PLACE alpha 1 MONSTER 10 40",
        "DELVE alpha 10",
        "INIT zeta 2 0",
        "PLACE zeta 1 TRAP 10 40",
        "DELVE zeta 10",
        "STATS",
        "INIT tie 4 0",
        "PLACE tie 1 TRAP 10 70",
        "PLACE tie 2 MONSTER 10 70",
        "PLACE tie 3 PUZZLE 10 70",
        "PLACE tie 4 TRAP 10 70",
        "QUERY tie top 2",
        "PLACE tie 2 TRAP 10 70",
        "DELVE tie 10",
        "PLACE tie 2 TRAP 10 70",
        "QUERY tie top 4",
    ],
    "Leaderboard and best-dungeon ties resolved by canonical tie-breakers",
)

add(
    "15_cf_early_exits",
    "control_flow",
    [
        "bogus one two",
        "INIT gate 3 10",
        "PLACE gate 1 TRAP 1 1",
        "query gate rooms",
        "DELVE gate 10",
        "EXIT",
        "INIT after 2 2",
        "STATS",
        "QUIT",
    ],
    "Lower-case command, unknown verb, then EXIT short-circuits later lines",
)

add(
    "16_cf_loop_continue",
    "control_flow",
    [
        "INIT skip 8 0",
        "PLACE skip 1 TRAP 5 5",
        "PLACE skip 3 MONSTER 5 5",
        "PLACE skip 5 PUZZLE 90 15",
        "PLACE skip 7 TRAP 5 5",
        "QUERY skip rooms",
        "DELVE skip 100",
        "QUERY skip state",
        "DELVE skip 30",
        "QUERY skip state",
        "DELVE skip 700",
        "QUERY skip state",
    ],
    "Empty-slot continue, mid-run break on defeat and recovery on more power",
)

add(
    "17_cf_alternating",
    "control_flow",
    [
        "INIT flip 2 0",
        "PLACE flip 1 TRAP 20 10",
        "PLACE flip 2 MONSTER 60 30",
        "DELVE flip 100",
        "DELVE flip 20",
        "DELVE flip 70",
        "DELVE flip 0",
        "DELVE flip 400",
        "QUERY flip journal",
        "EVAL flip",
        "STATS",
    ],
    "Alternating clear/defeat branches sharing one dungeon state",
)

add(
    "18_err_syntax",
    "error_handling",
    [
        "INIT",
        "INIT onlyid",
        "INIT onlyid 3",
        "INIT ok 3 10 20",
        "PLACE ok 1 TRAP 1",
        "PLACE ok 1 SPIDER 1 1",
        "DELVE ok",
        "DELVE ok 1 2",
        "UNDO",
        "EVAL",
        "QUERY ok",
        "QUERY ok state extra",
        "WIBBLE",
        "PLACE ok abc TRAP 1 1",
        "DELVE ok xyz",
        "INIT good 2 4",
        "PLACE good 1 TRAP 2 3",
        "STATS",
        "EXIT",
    ],
    "Arity, verb and type faults each answered with one ERR line",
)

add(
    "19_err_domain_recovery",
    "error_handling",
    [
        "INIT dup 2 10",
        "INIT dup 2 10",
        "PLACE ghost 1 TRAP 1 1",
        "PLACE dup 3 TRAP 1 1",
        "PLACE dup 1 OGRE 1 1",
        "PLACE dup 1 TRAP 101 1",
        "PLACE dup 1 TRAP 1 101",
        "UNDO dup",
        "EVAL dup",
        "PLACE dup 1 TRAP 40 60",
        "DELVE dup 5",
        "PLACE dup 2 MONSTER 20 30",
        "DELVE dup 500",
        "QUERY dup state",
        "BADID? 1",
    ],
    "Domain faults followed by valid recovery commands in the same session",
)

add(
    "20_err_query",
    "error_handling",
    [
        "INIT look 3 0",
        "PLACE look 2 TRAP 10 10",
        "QUERY look bogus",
        "QUERY look",
        "QUERY look top",
        "QUERY look top x",
        "QUERY look top 0",
        "QUERY look top 13",
        "QUERY look state",
        "QUERY nope state",
        "QUERY look rooms",
        "QUERY * state",
    ],
    "Query-mode, top-K bound and unknown-dungeon error surfaces",
)

stress_scale = []
for index in range(6):
    stress_scale.append(
        "INIT d%02d %d %d"
        % (index, rng.randint(4, 10), rng.randint(0, 800))
    )
for _step in range(600):
    bucket = rng.randint(0, 99)
    rid = "d%02d" % rng.randrange(6)
    if bucket < 40:
        stress_scale.append(
            "PLACE %s %d %s %d %d"
            % (
                rid,
                rng.randint(1, 12),
                rng.choice(KINDS),
                rng.randint(0, 100),
                rng.randint(0, 100),
            )
        )
    elif bucket < 65:
        stress_scale.append("DELVE %s %d" % (rid, rng.randint(0, 500)))
    elif bucket < 75:
        stress_scale.append("UNDO %s" % rid)
    elif bucket < 85:
        stress_scale.append("EVAL %s" % rid)
    elif bucket < 93:
        stress_scale.append("QUERY %s %s" % (rid, rng.choice(["state", "rooms", "journal"])))
    else:
        stress_scale.append("STATS")
stress_scale.append("STATS")
add(
    "21_stress_scale",
    "stress",
    stress_scale,
    "Six dungeons and 600 deterministic mixed commands",
)

churn = []
for index in range(4):
    churn.append("INIT c%d %d %d" % (index, rng.randint(5, 12), rng.randint(0, 500)))
for step in range(96):
    rid = "c%d" % (step % 4)
    churn.append(
        "PLACE %s %d %s %d %d"
        % (
            rid,
            rng.randint(1, 12),
            rng.choice(KINDS),
            rng.randint(0, 100),
            rng.randint(0, 100),
        )
    )
    if step % 3 == 0:
        churn.append("DELVE %s %d" % (rid, rng.randint(0, 400)))
    if step % 5 == 0:
        churn.append("UNDO %s" % rid)
    if step % 7 == 0:
        churn.append("QUERY %s %s" % (rid, rng.choice(["state", "top 4", "journal"])))
    if step % 11 == 0:
        churn.append("EVAL %s" % rid)
    if step % 13 == 0:
        churn.append("UNDO %s" % rid)
        churn.append("UNDO %s" % rid)
churn.append("STATS")
add(
    "22_stress_churn",
    "stress",
    churn,
    "Interleaved create, overwrite, delve, rollback and query churn",
)

with open(OUT_PATH, "w", encoding="utf-8") as fh:
    json.dump(
        {
            "schema_version": "2.0",
            "task_id": TASK_ID,
            "default_timeout_ms": 2000,
            "float_tol": None,
            "cases": CASES,
        },
        fh,
        indent=2,
    )
    fh.write("\n")

print("generated %d cases" % len(CASES))
