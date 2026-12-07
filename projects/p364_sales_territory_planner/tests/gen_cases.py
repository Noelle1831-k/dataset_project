#!/usr/bin/env python3
"""Generate deterministic semantic-preservation cases for the planner."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
RNG = random.Random(2026)
CASES = []


def add_case(name, tag, body, description):
    if not body.endswith("\n"):
        body += "\n"
    CASES.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 3000 if tag == "stress" else 2000,
        "description": description,
        "_body": body,
    })


add_case("01_smoke_basic", "smoke",
"""ADD aa North SMB Core 1000
ASSIGN aa riley
RECORD aa 250 3
LIST ALL
STATS
""", "Minimal create, assign, record, list and stats workflow.")

add_case("02_smoke_workflow", "smoke",
"""ADD west West ENT Pro 500
ADD east East SMB Lite 800
ASSIGN east morgan
RECORD east 600 4
RECORD west 100 1
RANK 2
UNDO
STATS
""", "Two territories, ranking, and an undo of the latest recording.")

add_case("03_func_crud_undo", "functional",
"""ADD alpha North SMB Core 1000
ASSIGN alpha dana
RECORD alpha 400 3
UPDATE alpha 1200
LIST ALL
DELETE alpha
LIST ALL
UNDO
LIST ALL
UNDO
STATS
""", "Full CRUD sequence with delete and quota undo operations.")

add_case("04_func_attainment_ties", "functional",
"""ADD t1 East SMB Basic 300
ADD t2 East ENT Pro 700
ASSIGN t1 kim
RECORD t1 299 2
RECORD t2 700 4
RECORD t1 1 1
RANK 4
STATS
""", "Equal attainment scores resolved by revenue ordering.")

add_case("05_func_region_filter", "functional",
"""ADD zeta West SMB Core 900
ADD alpha West ENT Plus 700
ADD beta East SMB Core 600
ADD gamma East ENT Lite 300
ADD delta North SMB Plus 1100
LIST ALL
LIST West
LIST South
LIST East
""", "Region filtering and secondary id ordering in LIST.")

add_case("06_func_rank_tiebreak", "functional",
"""ADD r1 North SMB Core 100
ADD r2 South SMB Core 200
ADD r3 East ENT Pro 400
ADD r4 West ENT Pro 300
ADD r5 North ENT Lite 1000
RECORD r1 50 1
RECORD r2 100 2
RECORD r5 1000 7
RANK 10
RANK 2
RANK 0
""", "Ranking exercises attainment, revenue, and id tie-breaks.")

add_case("07_func_stats_aggregate", "functional",
"""ADD n1 North SMB Core 500
ADD n2 North ENT Pro 500
ADD s1 South SMB Lite 400
ADD e1 East ENT Core 300
ASSIGN n1 taylor
ASSIGN s1 jordan
ASSIGN e1 casey
RECORD n1 100 3
RECORD n2 200 1
RECORD s1 200 8
RECORD e1 100 2
STATS
""", "Mean, lower median, region totals and assignment counts.")

add_case("08_func_undo_chain", "functional",
"""ADD a North SMB Core 200
ADD b South ENT Pro 400
ASSIGN b lee
RECORD b 120 2
UPDATE b 800
DELETE b
UNDO
UNDO
UNDO
UNDO
UNDO
STATS
LIST ALL
""", "Five inverse operations unwind delete, update, record, assign, and add.")

add_case("09_func_cross_command", "functional",
"""ADD core North SMB Core 1000
ADD aux South ENT Pro 500
RECORD core 500 4
RECORD aux 100 1
DELETE core
RANK 5
UNDO
RECORD core 50 1
RANK 5
STATS
""", "Deleted entities affect ranking until rollback, then accept new data.")

add_case("10_func_delete_readd", "functional",
"""ADD seed North SMB Core 300
ASSIGN seed oldrep
RECORD seed 150 2
DELETE seed
ADD seed South ENT Pro 900
RECORD seed 450 5
LIST ALL
UNDO
LIST ALL
UNDO
LIST ALL
""", "Recreating an id and undoing both the add and prior delete snapshot.")

add_case("11_edge_empty", "boundary", "", "Empty stdin must produce empty output.")

add_case("12_edge_thresholds", "boundary",
"""ADD zero North SMB Core 0
RECORD zero 0 0
LIST ALL
ADD tiny South SMB Lite 1
RECORD tiny 1 1
ADD huge East ENT Pro 1000000000
RECORD huge 1000000000 1000000000
RECORD huge 1 0
ASSIGN huge maxrep
RANK 5
STATS
ADD five West SMB Core 0000000005
""", "Exact zero, one, billion boundaries and leading-zero parsing.")

add_case("13_edge_zero_neg_extremes", "boundary",
"""ADD neg North SMB Core -1
ADD ok North SMB Core 0
RECORD ok -5 1
RECORD ok 0 0
UPDATE ok -2
ASSIGN ok
ASSIGN ok zed
RECORD ok 1000000001 0
RECORD ok 1000000000 1000000000
RECORD ok 1 1
RANK 1000000001
STATS
""", "Negative and oversized values fail without corrupting valid state.")

add_case("14_edge_single_and_ties", "boundary",
"""ADD only North SMB Core 50
RECORD only 25 1
RANK 1
RANK 7
STATS
ADD aa South ENT Pro 100
ADD bb South ENT Pro 100
RECORD aa 25 1
RECORD bb 25 1
LIST South
RANK 2
""", "Single-record rankings plus identical records resolved by id.")

add_case("15_edge_token_limits", "boundary",
"""ADD abcdefghijklmnopqrstuvwx North SMB Core 10
LIST ALL
ADD abcdefghijklmnopqrstuvwxy South SMB Lite 10
ADD bad!id North SMB Core 10
ADD short North S M B 10
ASSIGN abcdefghijklmnopqrstuvwx r
RECORD abcdefghijklmnopqrstuvwx 10 10
LIST ALL
""", "Twenty-four character ids succeed; longer and punctuated tokens fail.")

add_case("16_cf_early_exits", "control_flow",
"""UNKNOWN payload
ADD survive North SMB Core 100
QUIT
STATS
ADD ignored South ENT Pro 500
""", "QUIT terminates before later commands while errors continue.")

add_case("17_cf_loop_continue_break", "control_flow",
"""ADD
ADD only
ASSIGN ghost rep
RECORD ghost 1 1
UPDATE ghost 2
DELETE ghost
STATS
ADD good North SMB Core 1000
RECORD good 100 1
UNDO
RECORD good 250 4
UNDO
UNDO
RANK 3
STATS
""", "Malformed lines are skipped individually and valid processing resumes.")

add_case("18_cf_alternating", "control_flow",
"""ADD swing North SMB Core 200
ASSIGN swing one
RECORD swing 50 1
UPDATE swing 500
RECORD swing 100 2
RANK 1
UNDO
RANK 1
UPDATE swing 0
RANK 1
RECORD swing 1 0
UNDO
STATS
LIST North
LIST ALL
""", "Alternating update, undo, rank, and stats branches.")

add_case("19_err_syntax_args", "error_handling",
"""BOGUS value
ADD
ADD x North SMB
ADD x North SMB Core 10 extra
LIST
LIST ALL extra
RANK
RANK -1
UNDO extra
ADD y North SMB Core 1x
STATS
""", "Malformed command arity, numeric tokens, and unknown commands.")

add_case("20_err_domain_recovery", "error_handling",
"""ADD dup North SMB Core 100
ADD dup South ENT Pro 200
ASSIGN missing rep
RECORD dup 20 2
RECORD dup 1000000001 0
UPDATE dup 1000000001
DELETE missing
ADD survivor East SMB Lite 400
ASSIGN survivor alex
RECORD survivor 300 3
LIST ALL
STATS
""", "Domain errors are followed by valid recovery operations.")

commands = []
for index in range(80):
    commands.append("ADD s%03d %s %s %s %d" % (
        index, RNG.choice(["North", "South", "East", "West"]),
        RNG.choice(["SMB", "ENT"]), RNG.choice(["Core", "Pro", "Lite"]),
        RNG.randint(50, 8000)))
live = ["s%03d" % index for index in range(80)]
for index in range(80):
    commands.append("ASSIGN %s rep%d" % (RNG.choice(live), index % 17))
for index in range(100):
    commands.append("RECORD %s %d %d" % (
        RNG.choice(live), RNG.randint(0, 3000), RNG.randint(0, 30)))
for index in range(60):
    commands.append("UPDATE %s %d" % (RNG.choice(live), RNG.randint(0, 9000)))
deleted = []
for index in range(40):
    victim = RNG.choice(live)
    live.remove(victim)
    deleted.append(victim)
    commands.append("DELETE " + victim)
for index in range(40):
    commands.append("UNDO")
for index in range(100):
    if index % 5 == 0:
        commands.append("LIST ALL")
    elif index % 5 == 1:
        commands.append("RANK %d" % RNG.randint(0, 25))
    elif index % 5 == 2:
        commands.append("LIST %s" % RNG.choice(["North", "South", "East", "West"]))
    elif index % 5 == 3:
        commands.append("RANK %d" % RNG.randint(40, 100))
    else:
        commands.append("STATS")
for index in range(20):
    commands.append("STATS")
commands.append("STATS")
add_case("21_stress_scale", "stress", "\n".join(commands) + "\n",
         "Six hundred deterministic mutations, queries, and final aggregates.")

commands = []
for index in range(30):
    commands.append("ADD base%02d %s SMB Core %d" % (
        index, RNG.choice(["North", "South", "East", "West"]),
        RNG.randint(100, 3000)))
live = ["base%02d" % index for index in range(30)]
for cycle in range(50):
    victim = RNG.choice(live)
    other = RNG.choice([item for item in live if item != victim])
    commands.append("DELETE " + victim)
    commands.append("RECORD %s %d %d" % (other, RNG.randint(1, 500), RNG.randint(0, 7)))
    commands.append("UNDO")
    commands.append("UPDATE %s %d" % (victim, RNG.randint(0, 6000)))
    commands.append("ASSIGN %s churn%d" % (victim, cycle % 9))
    commands.append("ADD fresh%02d %s ENT Pro %d" % (
        cycle, RNG.choice(["North", "South", "East", "West"]),
        RNG.randint(0, 4000)))
    commands.append("LIST ALL")
    commands.append("RANK 5")
    commands.append("UNDO")
    commands.append("STATS")
commands.append("STATS")
add_case("22_stress_adversarial_churn", "stress", "\n".join(commands) + "\n",
         "Interleaved delete/record/undo/update/assign/add/list/rank cycles.")

CASE_DIR.mkdir(parents=True, exist_ok=True)
for case in CASES:
    body = case.pop("_body")
    (CASE_DIR / (case["id"] + ".in")).write_text(body, encoding="utf-8")
manifest = {
    "schema_version": "2.0",
    "task_id": "p364_sales_territory_planner",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(CASES))
