"""Generate deterministic semantic-preservation cases and the manifest."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = []


def add(case_id, tag, description, lines):
    CASES.append((case_id, tag, description, "\n".join(lines) + "\n"))


add("01_smoke_basic", "smoke", "Add two classes and inspect party/stats.",
    ["CLASS tank TANK 80 10 20", "CLASS heal HEAL 70 12 30", "PARTY 30 2", "STATS"])
add("02_smoke_workflow", "smoke", "Full add/rank/remove/undo/list workflow.",
    ["CLASS alpha DPS 90 20 40", "CLASS beta TANK 85 25 25", "CLASS gamma HEAL 75 15 30",
     "PARTY 60 3", "TOP 3", "REMOVE beta", "STATS", "UNDO", "LIST"])
add("03_func_class_upsert", "functional", "Upsert preserves one record and updates all fields.",
    ["CLASS rogue DPS 60 10 5", "CLASS rogue DPS 95 12 20", "CLASS cleric HEAL 70 14 35",
     "LIST", "STATS", "TOP 2"])
add("04_func_remove_undo", "functional", "Remove then restore via inverse history.",
    ["CLASS a TANK 70 20 10", "CLASS b DPS 80 30 20", "REMOVE a", "LIST", "UNDO",
     "LIST", "TOP 2"])
add("05_func_party_optimal", "functional", "Budgeted party optimization across sizes.",
    ["CLASS tank TANK 90 30 20", "CLASS heal HEAL 85 20 30", "CLASS dps DPS 100 25 15",
     "CLASS sup SUPPORT 60 10 40", "PARTY 55 2", "PARTY 55 3", "PARTY 100 4"])
add("06_func_party_tie", "functional", "Equal scores resolve by cost then ID.",
    ["CLASS aa DPS 50 10 10", "CLASS ab DPS 50 10 10", "CLASS ac TANK 50 10 10",
     "PARTY 20 1", "PARTY 20 2", "PARTY 20 3", "TOP 3"])
add("07_func_top_ranking", "functional", "Rating uses power, synergy and cost with ID ties.",
    ["CLASS low DPS 10 500 0", "CLASS high HEAL 90 20 120", "CLASS mid TANK 60 40 40",
     "CLASS tie1 SUPPORT 50 10 20", "CLASS tie2 SUPPORT 50 10 20", "TOP 3", "TOP 5"])
add("08_func_list_filters", "functional", "Role filter and stable lexicographic order.",
    ["CLASS zeta DPS 40 5 10", "CLASS alpha TANK 70 20 15", "CLASS mike HEAL 50 10 25",
     "CLASS beta SUPPORT 30 5 35", "LIST", "LIST DPS", "LIST HEAL", "LIST TANK", "LIST SUPPORT"])
add("09_func_stats", "functional", "Aggregate counts, totals, floor mean and top member.",
    ["CLASS a TANK 10 1 2", "CLASS b HEAL 20 2 4", "CLASS c DPS 31 3 6",
     "STATS", "CLASS d SUPPORT 40 4 8", "STATS"])
add("10_func_cross_state", "functional", "Updates and undo interact with party and stats.",
    ["CLASS p1 TANK 70 20 10", "CLASS p2 HEAL 60 15 15", "CLASS p3 DPS 80 25 20",
     "PARTY 60 2", "CLASS p3 DPS 100 25 20", "PARTY 60 2", "REMOVE p1", "PARTY 60 2",
     "UNDO", "STATS", "LIST"])
add("11_edge_empty", "boundary", "Whitespace-only input and ignored blank lines.",
    ["   ", "\t", "", "QUIT"])
add("12_edge_thresholds", "boundary", "Exact numeric and budget boundaries.",
    ["CLASS zero DPS 0 0 0", "CLASS max TANK 1000 1000 200", "PARTY 0 1", "PARTY 1000 1",
     "PARTY 1000 2", "TOP 1", "STATS"])
add("13_edge_zero_neg_extremes", "boundary", "Negative and oversized numbers are rejected.",
    ["CLASS n1 DPS -1 0 0", "CLASS n2 DPS 0 -1 0", "CLASS n3 DPS 0 0 -1",
     "CLASS n4 DPS 1001 0 0", "CLASS n5 DPS 0 1001 0", "CLASS n6 DPS 0 0 201",
     "TOP -1", "PARTY -1 1", "CLASS zero DPS 0 0 0", "TOP 1"])
add("14_edge_single_and_ties", "boundary", "Single-member roster, ties and repeated query.",
    ["CLASS solo DPS 50 10 10", "TOP 5", "PARTY 10 1", "PARTY 9 1", "STATS",
     "CLASS tie SUPPORT 50 10 10", "TOP 2", "PARTY 20 2"])
add("15_cf_early_exits", "control_flow", "Guard failures and QUIT short-circuit later input.",
    ["CLASS x DPS 10 10 10", "BOGUS command", "CLASS", "REMOVE", "QUIT", "LIST"])
add("16_cf_loop_continue_break", "control_flow", "Blank lines skipped between alternating failures and recovery.",
    ["", "TOP 0", "", "CLASS a TANK 20 5 5", "LIST", "PARTY 3 2", "TOP 9",
     "STATS", "REMOVE absent", "STATS extra", "UNDO", "LIST"])
add("17_err_syntax_args", "error_handling", "Malformed arguments never change state.",
    ["CLASS onlyid", "CLASS bad! DPS 10 10 10", "CLASS x WRONG 10 10 10",
     "CLASS x DPS -1 10 10", "CLASS x DPS 10 10 201", "TOP", "TOP x", "TOP 0",
     "PARTY 10", "PARTY 10 0", "PARTY 10 16", "LIST A B", "STATS extra", "NOPE",
     "CLASS ok DPS 10 10 10", "LIST"])
add("18_err_domain_recovery", "error_handling", "Domain errors followed by capacity and undo recovery.",
    ["UNDO", "REMOVE ghost", "CLASS a TANK 10 10 10", "CLASS a TANK 11 10 10",
     "REMOVE a", "UNDO", "UNDO", "LIST"]
    + ["CLASS r{:02d} TANK {} {} {}".format(i, 10 + i, i, i) for i in range(15)]
    + ["CLASS full DPS 1 1 1", "REMOVE r07", "UNDO", "TOP 2"])
add("19_stress_scale", "stress", "628 deterministic mixed commands at scale.", [])
add("20_stress_adversarial_churn", "stress", "550 interleaved add/update/delete/undo/query commands.", [])
add("21_func_role_balance", "functional", "Role diversity bonuses for two, three and four roles.",
    ["CLASS t TANK 50 10 0", "CLASS h HEAL 50 10 0", "CLASS d DPS 50 10 0",
     "CLASS s SUPPORT 50 10 0", "PARTY 20 2", "PARTY 30 3", "PARTY 40 4",
     "CLASS t TANK 50 30 0", "PARTY 60 4"])
add("22_boundary_party_no_fit", "boundary", "Impossible size and budget return PARTY NONE.",
    ["CLASS only DPS 10 5 10", "PARTY 4 1", "PARTY 10 2", "PARTY 5 1", "TOP 1"])


def stress_scale(rng):
    lines = []
    roles = ["TANK", "HEAL", "DPS", "SUPPORT"]
    ids = ["s{:02d}".format(i) for i in range(8)]
    for i, ident in enumerate(ids):
        lines.append("CLASS {} {} {} {} {}".format(ident, roles[i % 4], 30 + i * 7, 5 + i, 10 + i * 3))
    for _ in range(620):
        pick = rng.random()
        if pick < 0.24:
            ident = rng.choice(ids)
            lines.append("CLASS {} {} {} {} {}".format(ident, rng.choice(roles), rng.randrange(0, 120),
                                                       rng.randrange(0, 60), rng.randrange(0, 80)))
        elif pick < 0.39:
            lines.append("REMOVE " + rng.choice(ids))
        elif pick < 0.52:
            lines.append("UNDO")
        elif pick < 0.71:
            lines.append("PARTY {} {}".format(rng.randrange(0, 350), rng.randrange(1, 5)))
        elif pick < 0.84:
            lines.append("LIST " + rng.choice(roles))
        elif pick < 0.95:
            lines.append("TOP {}".format(rng.randrange(1, 6)))
        else:
            lines.append("STATS")
    return lines


def stress_churn(rng):
    lines = []
    roles = ["TANK", "HEAL", "DPS", "SUPPORT"]
    ids = ["c{:02d}".format(i) for i in range(7)]
    for _ in range(550):
        pick = rng.random()
        if pick < 0.28:
            lines.append("CLASS {} {} {} {} {}".format(rng.choice(ids), rng.choice(roles),
                                                       rng.randrange(0, 200), rng.randrange(0, 80), rng.randrange(0, 100)))
        elif pick < 0.43:
            lines.append("REMOVE " + rng.choice(ids))
        elif pick < 0.60:
            lines.append("UNDO")
        elif pick < 0.76:
            lines.append("PARTY {} {}".format(rng.randrange(0, 400), rng.randrange(1, 4)))
        elif pick < 0.88:
            lines.append("LIST " + rng.choice(roles))
        elif pick < 0.96:
            lines.append("TOP {}".format(rng.randrange(1, 8)))
        else:
            lines.append("STATS")
    return lines


rng = random.Random(2026)
for index, case in enumerate(CASES):
    if case[0] == "19_stress_scale":
        text = "\n".join(stress_scale(rng)) + "\n"
        CASES[index] = (case[0], case[1], case[2], text)
    if case[0] == "20_stress_adversarial_churn":
        text = "\n".join(stress_churn(rng)) + "\n"
        CASES[index] = (case[0], case[1], case[2], text)

cases_dir = BASE / "cases"
cases_dir.mkdir(parents=True, exist_ok=True)
manifest_cases = []
for case_id, tag, description, text in CASES:
    in_name = case_id + ".in"
    out_name = case_id + ".out"
    (cases_dir / in_name).write_text(text, encoding="utf-8")
    manifest_cases.append({
        "id": case_id, "tag": tag, "in_file": "cases/" + in_name,
        "out_file": "cases/" + out_name, "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description})
manifest = {"schema_version": "2.0", "task_id": "p411_party_class_balancer",
            "default_timeout_ms": 2000, "float_tol": None, "cases": manifest_cases}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(manifest_cases), "cases")
