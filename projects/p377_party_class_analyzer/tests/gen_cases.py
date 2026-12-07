#!/usr/bin/env python3
"""Deterministic generator for the party analyzer semantic test corpus."""

import json
import os
import random

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE_DIR, "cases")
TASK_ID = "p377_party_class_analyzer"
ROLES = ["tank", "healer", "dps", "support", "control"]

ROSTER = [
    ("war", "Warden", "tank", 82, 88, 40, 520),
    ("clr", "Cleric", "healer", 24, 36, 94, 410),
    ("rog", "Rogue", "dps", 96, 28, 22, 330),
    ("brd", "Bard", "support", 38, 44, 78, 300),
    ("psi", "Psion", "control", 70, 50, 66, 470),
    ("pal", "Paladin", "tank", 66, 74, 52, 450),
    ("dru", "Druid", "healer", 44, 48, 86, 380),
    ("ber", "Berserker", "dps", 99, 18, 10, 280),
    ("mag", "Mage", "control", 88, 22, 58, 360),
    ("smg", "Smuggler", "support", 52, 40, 60, 260),
]


def roster_lines(rows):
    lines = []
    for row in rows:
        lines.append("ADDCLASS %s %s %s %d %d %d %d" % row)
    return lines


def case_basic():
    return [
        "INIT 4",
        "ADDCLASS war Warden tank 82 88 40 520",
        "ADDCLASS clr Cleric healer 24 36 94 410",
        "PICK war",
        "PICK clr",
        "EVAL",
        "STATS",
        "QUIT",
    ]


def case_workflow():
    return [
        "INIT 3",
        "ADDCLASS war Warden tank 82 88 40 520",
        "ADDCLASS rog Rogue dps 96 28 22 330",
        "ADDCLASS clr Cleric healer 24 36 94 410",
        "PICK war",
        "PICK rog",
        "PICK clr",
        "QUERY tank",
        "RANK 3",
        "EVAL",
        "UNDO",
        "DROP rog",
        "EVAL",
        "STATS",
        "QUIT",
    ]


def case_add_update():
    lines = ["INIT 4"]
    lines.extend(roster_lines(ROSTER[:5]))
    lines.extend([
        "UPDATE war 90 95 45 600",
        "UPDATE clr 10 20 100 999",
        "UPDATE rog 100 100 100 1000",
        "QUERY dps",
        "QUERY healer",
        "RANK 4",
        "EVAL",
        "STATS",
        "PICK psi",
        "EVAL",
        "QUIT",
    ])
    return lines


def case_pick_drop():
    return [
        "INIT 3",
        "ADDCLASS a Alpha dps 70 30 30 300",
        "ADDCLASS b Beta tank 50 80 20 400",
        "PICK a",
        "DROP a",
        "PICK a",
        "PICK b",
        "PICK a",
        "DROP b",
        "DROP a",
        "PICK b",
        "PICK a",
        "STATS",
        "EVAL",
        "RANK 2",
        "QUIT",
    ]


def case_undo_chain():
    return [
        "INIT 4",
        "ADDCLASS a Alpha dps 70 30 30 300",
        "ADDCLASS b Beta tank 50 80 20 400",
        "ADDCLASS c Gamma healer 20 20 90 200",
        "PICK a",
        "PICK b",
        "PICK c",
        "UPDATE a 40 40 40 400",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "EVAL",
        "UNDO",
        "UNDO",
        "RANK 3",
        "STATS",
        "QUIT",
    ]


def case_eval_composition():
    return [
        "INIT 4",
        "EVAL",
        "ADDCLASS a Alpha tank 50 80 20 400",
        "PICK a",
        "EVAL",
        "ADDCLASS b Beta dps 90 30 10 300",
        "PICK b",
        "EVAL",
        "ADDCLASS c Gamma healer 20 20 95 200",
        "PICK c",
        "EVAL",
        "ADDCLASS d Delta control 70 40 70 500",
        "PICK d",
        "EVAL",
        "UNDO",
        "EVAL",
        "STATS",
        "QUIT",
    ]


def case_query_roles():
    lines = ["INIT 6"]
    lines.extend(roster_lines(ROSTER))
    for role in ROLES:
        lines.append("QUERY %s" % role)
    lines.extend(["QUERY support", "RANK 10", "QUIT"])
    return lines


def case_rank_ties():
    return [
        "INIT 4",
        "ADDCLASS t1 TankOne tank 40 60 30 300",
        "ADDCLASS d1 DpsOne dps 40 60 30 300",
        "ADDCLASS d2 DpsTwo dps 40 60 30 300",
        "ADDCLASS h1 HealOne healer 40 60 30 300",
        "ADDCLASS h2 HealTwo healer 40 60 30 300",
        "RANK 1",
        "RANK 4",
        "RANK 9",
        "QUERY dps",
        "QUERY tank",
        "STATS",
        "QUIT",
    ]


def case_stats_aggregate():
    lines = ["INIT 7"]
    lines.extend(roster_lines(ROSTER))
    lines.extend([
        "RANK 10",
        "STATS",
        "PICK war",
        "PICK clr",
        "PICK mag",
        "STATS",
        "EVAL",
        "QUIT",
    ])
    return lines


def case_state_after_undo():
    return [
        "INIT 4",
        "ADDCLASS a Alpha tank 60 60 60 400",
        "ADDCLASS b Beta healer 30 40 90 300",
        "ADDCLASS c Gamma dps 90 20 20 200",
        "ADDCLASS d Delta control 50 50 70 300",
        "PICK a",
        "PICK b",
        "PICK c",
        "PICK d",
        "DROP b",
        "DROP d",
        "UNDO",
        "UNDO",
        "QUERY healer",
        "EVAL",
        "STATS",
        "RANK 4",
        "QUIT",
    ]


def case_empty():
    return ["", "   ", "\t", "   \t   "]


def case_thresholds():
    return [
        "INIT 1",
        "ADDCLASS low Low support 0 0 0 0",
        "ADDCLASS high High control 100 100 100 1000",
        "ADDCLASS edge Edge tank 100 0 100 1000",
        "PICK low",
        "PICK high",
        "DROP low",
        "PICK high",
        "DROP high",
        "PICK edge",
        "EVAL",
        "RANK 1",
        "RANK 2",
        "QUERY support",
        "QUERY control",
        "STATS",
        "QUIT",
    ]


def case_extremes():
    return [
        "INIT 2",
        "ADDCLASS zero Zero dps 0 0 0 0",
        "ADDCLASS neg Neg tank -1 10 10 10",
        "ADDCLASS over Over healer 101 10 10 10",
        "ADDCLASS big Big dps 2147483648 10 10 10",
        "ADDCLASS costy Costy support 10 10 10 1001",
        "ADDCLASS under Under control 10 10 10 -5",
        "ADDCLASS plus Plus dps +5 +6 +7 +8",
        "EVAL",
        "STATS",
        "QUERY dps",
        "QUIT",
    ]


def case_single_ties():
    return [
        "INIT 3",
        "ADDCLASS solo Solo healer 0 0 0 0",
        "ADDCLASS wall Wall tank 0 1 0 0",
        "QUERY healer",
        "QUERY tank",
        "RANK 1",
        "RANK 2",
        "RANK 9",
        "PICK solo",
        "PICK wall",
        "EVAL",
        "STATS",
        "QUIT",
    ]


def case_cap_full():
    lines = ["INIT 1", "ADDCLASS a A tank 10 10 10 10", "ADDCLASS b B healer 20 20 20 20"]
    lines.extend([
        "PICK a",
        "PICK b",
        "DROP a",
        "PICK b",
        "UNDO",
        "PICK b",
        "STATS",
        "INIT 12",
    ])
    for index in range(12):
        lines.append("ADDCLASS k%d K%d %s %d %d %d %d" % (
            index, index, ROLES[index % 5], index * 8, index * 7, index * 6, index * 50))
    for index in range(12):
        lines.append("PICK k%d" % index)
    lines.extend(["STATS", "EVAL", "RANK 12", "QUIT"])
    return lines


def case_early_exits():
    return [
        "INIT 4",
        "ADDCLASS war Warden tank 82 88 40 520",
        "QUERY wizard",
        "RANK 0",
        "PICK war",
        "EVAL",
        "QUIT",
        "ADDCLASS ghost Ghost dps 1 1 1 1",
        "PICK ghost",
        "STATS",
    ]


def case_loop_control():
    return [
        "",
        "INIT 3",
        "ADDCLASS a Alpha dps 70 30 30 300",
        "",
        "PICK a",
        "   ",
        "DROP a",
        "PICK a",
        "\t",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "PICK a",
        "",
        "PICK a",
        "DROP a",
        "DROP a",
        "EVAL",
        "STATS",
        "QUIT",
    ]


def case_error_syntax():
    return [
        "INIT 2 3",
        "ADDCLASS onlyone",
        "ADDCLASS a A tank 1 2 3",
        "UPDATE a 1 2 3",
        "PICK",
        "DROP a b",
        "EVAL 1",
        "QUERY",
        "QUERY tank extra",
        "RANK",
        "RANK x",
        "STATS x",
        "UNDO x",
        "NOPE",
        "addclass low Lower DPS 1 2 3 4",
        "INIT",
        "QUIT",
    ]


def case_error_domain():
    return [
        "INIT 4",
        "ADDCLASS a A wizard 10 10 10 10",
        "ADDCLASS a A dps 10 10 10 10",
        "ADDCLASS a A dps 20 20 20 20",
        "ADDCLASS b B tank 10 10 10 -1",
        "UPDATE ghost 1 1 1 1",
        "PICK ghost",
        "PICK a",
        "PICK a",
        "DROP ghost",
        "DROP a",
        "UNDO",
        "EVAL",
        "ADDCLASS b B healer 30 40 90 200",
        "ADDCLASS c C control 55 45 65 350",
        "PICK b",
        "PICK a",
        "PICK c",
        "EVAL",
        "STATS",
        "RANK 3",
        "QUERY healer",
        "QUIT",
    ]


def case_stress_scale():
    rng = random.Random(2026)
    pool = ["c%02d" % index for index in range(20)]
    lines = ["INIT 6"]
    for index, cid in enumerate(pool):
        role = ROLES[index % 5]
        lines.append("ADDCLASS %s N%s %s %d %d %d %d" % (
            cid, cid, role, rng.randint(0, 100), rng.randint(0, 100),
            rng.randint(0, 100), rng.randint(0, 1000)))
    for step in range(560):
        op = rng.randint(0, 99)
        cid = pool[rng.randrange(len(pool))]
        if op < 30:
            lines.append("PICK %s" % cid)
        elif op < 45:
            lines.append("DROP %s" % cid)
        elif op < 65:
            lines.append("UPDATE %s %d %d %d %d" % (
                cid, rng.randint(0, 100), rng.randint(0, 100),
                rng.randint(0, 100), rng.randint(0, 1000)))
        elif op < 75:
            lines.append("UNDO")
        elif op < 85:
            lines.append("EVAL")
        elif op < 92:
            lines.append("QUERY %s" % ROLES[rng.randrange(5)])
        elif op < 97:
            lines.append("RANK %d" % rng.randint(1, 25))
        else:
            lines.append("STATS")
    lines.extend(["STATS", "RANK 20", "QUIT"])
    return lines


def case_stress_churn():
    rng = random.Random(2026)
    pool = ["x%02d" % index for index in range(16)]
    lines = ["INIT 8"]
    for index, cid in enumerate(pool):
        lines.append("ADDCLASS %s Unit%s %s %d %d %d %d" % (
            cid, cid, ROLES[(index + 2) % 5], rng.randint(0, 100),
            rng.randint(0, 100), rng.randint(0, 100), rng.randint(0, 1000)))
    for step in range(460):
        op = rng.randint(0, 99)
        cid = pool[rng.randrange(len(pool))]
        if step % 17 == 0:
            lines.append("PICK ghost%d" % (step % 4))
        elif step % 23 == 0:
            lines.append("UPDATE %s 200 0 0 0" % cid)
        elif step % 29 == 0:
            lines.append("QUERY ghost")
        elif op < 26:
            lines.append("PICK %s" % cid)
        elif op < 42:
            lines.append("DROP %s" % cid)
        elif op < 62:
            lines.append("UPDATE %s %d %d %d %d" % (
                cid, rng.randint(0, 100), rng.randint(0, 100),
                rng.randint(0, 100), rng.randint(0, 1000)))
        elif op < 76:
            lines.append("UNDO")
        elif op < 86:
            lines.append("EVAL")
        elif op < 94:
            lines.append("QUERY %s" % ROLES[rng.randrange(5)])
        else:
            lines.append("RANK %d" % rng.randint(1, 18))
    lines.extend(["STATS", "EVAL", "UNDO", "UNDO", "STATS", "QUIT"])
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "register two classes, pick a party and evaluate", case_basic()),
    ("02_smoke_workflow", "smoke", "full workflow with query, rank, undo and drop", case_workflow()),
    ("03_func_add_update", "functional", "update stats and observe ranking changes", case_add_update()),
    ("04_func_pick_drop", "functional", "pick and drop transitions across capacity", case_pick_drop()),
    ("05_func_undo_chain", "functional", "sequential undo of picks and updates", case_undo_chain()),
    ("06_func_eval_composition", "functional", "party evaluation across growing compositions", case_eval_composition()),
    ("07_func_query_roles", "functional", "query every role including empty scans", case_query_roles()),
    ("08_func_rank_ties", "functional", "ranking ties resolved by ascending id", case_rank_ties()),
    ("09_func_stats_aggregate", "functional", "aggregate stats with even class count", case_stats_aggregate()),
    ("10_func_state_after_undo", "functional", "cross-command state after drop undo pair", case_state_after_undo()),
    ("11_edge_empty", "boundary", "empty and whitespace-only stdin", case_empty()),
    ("12_edge_thresholds", "boundary", "stat and capacity threshold sweep", case_thresholds()),
    ("13_edge_zero_neg_extremes", "boundary", "zero, negative, overflow and upper bounds", case_extremes()),
    ("14_edge_single_and_ties", "boundary", "single class and equal score tie break", case_single_ties()),
    ("15_edge_cap_full", "boundary", "exact party capacity fill and reset", case_cap_full()),
    ("16_cf_early_exits", "control_flow", "guard clause errors then QUIT stops input", case_early_exits()),
    ("17_cf_loop_continue_break", "control_flow", "blank lines and undo drain until empty", case_loop_control()),
    ("18_err_syntax_args", "error_handling", "bad arity and unknown command recovery", case_error_syntax()),
    ("19_err_domain_recovery", "error_handling", "domain errors followed by valid recovery", case_error_domain()),
    ("20_stress_scale", "stress", "560 mixed operations over twenty classes", case_stress_scale()),
    ("21_stress_adversarial_churn", "stress", "interleaved add drop undo query churn", case_stress_churn()),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, description, lines in CASES:
        text = "\n".join(lines) + "\n"
        in_path = os.path.join(CASES_DIR, cid + ".in")
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    out_path = os.path.join(BASE_DIR, "manifest.json")
    with open(out_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
