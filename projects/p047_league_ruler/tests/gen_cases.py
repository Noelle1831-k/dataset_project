"""Deterministic generator for the League Ruler semantic test corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
MANIFEST = {"schema_version": "2.0", "task_id": "p047_league_ruler",
            "default_timeout_ms": 2000, "float_tol": None, "cases": []}


def add(case_id, tag, description, text):
    in_name = f"{case_id}.in"
    out_name = f"{case_id}.out"
    (CASES / in_name).write_text(text, encoding="utf-8")
    MANIFEST["cases"].append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{in_name}",
        "out_file": f"cases/{out_name}",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", "Initialize one league and inspect a created team.",
"""INIT 100000 30000
TEAM 1 Comets 3
QUERY TEAM 1
STATS
QUIT
""")

add("02_smoke_workflow", "smoke", "Create clubs, sign a player, play a match and roll back.",
"""INIT 250000 90000
TEAM 1 Comets 4
TEAM 2 Rangers 3
SIGN 100 1 Nova FWD 88 7000
SIGN 101 2 Bolt GK 84 5000
MATCH 1 2 2 1
QUERY STANDINGS
STATS
UNDO 1
QUERY TEAM 1
QUIT
""")

add("03_func_team_roster", "functional", "Four roles and filtered roster queries.",
"""INIT 500000 200000
TEAM 1 Comets 3
TEAM 2 Rangers 2
SIGN 10 1 Keeper GK 81 5000
SIGN 11 1 Anchor DEF 78 4500
SIGN 12 1 Tempo MID 86 6000
SIGN 13 1 Striker FWD 93 9000
SIGN 14 2 Guard DEF 84 7000
QUERY PLAYERS 1 ALL
QUERY PLAYERS ALL MID
QUERY TOP 3
QUERY TEAM 1
QUIT
""")

add("04_func_match_revenue", "functional", "Home win, draw and away win revenue paths.",
"""INIT 100000 60000
TEAM 1 Comets 4
TEAM 2 Rangers 3
TEAM 3 City 5
MATCH 1 2 3 0
MATCH 2 3 1 1
MATCH 3 1 2 0
QUERY STANDINGS
QUERY TEAM 1
STATS
QUIT
""")

add("05_func_update_contract", "functional", "Renegotiation adjusts budget and wage bill.",
"""INIT 100000 40000
TEAM 1 Comets 3
SIGN 20 1 Alpha MID 75 6000
SIGN 21 1 Beta FWD 82 8000
UPDATE 20 90 12000
QUERY PLAYERS 1 ALL
UPDATE 20 91 3000
QUERY TOP 2
STATS
QUIT
""")

add("06_func_release_contract", "functional", "Release refunds salary and removes the contract.",
"""INIT 120000 50000
TEAM 1 Comets 3
TEAM 2 Rangers 2
SIGN 30 1 Gamma DEF 80 9000
SIGN 31 2 Delta GK 77 5000
RELEASE 30
QUERY PLAYERS ALL ALL
STATS
QUERY TEAM 1
QUIT
""")

add("07_func_undo_single", "functional", "Single-step rollback after a match update.",
"""INIT 80000 30000
TEAM 1 Comets 2
TEAM 2 Rangers 4
MATCH 2 1 1 2
QUERY TEAM 1
UNDO 1
QUERY TEAM 1
STATS
QUIT
""")

add("08_func_undo_multi", "functional", "Multi-step rollback followed by fresh mutations.",
"""INIT 300000 120000
TEAM 1 Comets 4
TEAM 2 Rangers 3
SIGN 40 1 Echo FWD 85 10000
SIGN 41 2 Foxtrot MID 79 6000
MATCH 1 2 4 2
UNDO 3
QUERY PLAYERS ALL ALL
TEAM 3 Galaxy 2
SIGN 42 3 Golf GK 88 7000
UNDO 1
STATS
QUIT
""")

add("09_func_standings_tiebreak", "functional", "Points, goal difference, goals-for and id tie-breaks.",
"""INIT 50000 25000
TEAM 1 Alpha 3
TEAM 2 Bravo 3
TEAM 3 Charlie 3
TEAM 4 Delta 3
MATCH 1 2 2 1
MATCH 3 4 2 1
MATCH 3 1 0 0
QUERY STANDINGS
STATS
QUIT
""")

add("10_func_query_filters", "functional", "Team/role filters and bounded top-K scans.",
"""INIT 300000 150000
TEAM 1 Comets 2
TEAM 2 Rangers 3
TEAM 3 City 4
SIGN 50 1 A DEF 70 3000
SIGN 51 2 B FWD 70 3000
SIGN 52 3 C FWD 70 3000
SIGN 53 1 D GK 95 8000
SIGN 54 2 E MID 60 2000
QUERY PLAYERS ALL FWD
QUERY PLAYERS 1 ALL
QUERY TOP 0
QUERY TOP 2
QUERY TOP 9
QUERY TEAM 3
QUIT
""")

add("11_edge_empty", "boundary", "Only whitespace and a terminator are supplied.",
"""
   
\t
QUIT
""")

add("12_edge_thresholds", "boundary", "Exact rating, market, goal and money boundaries.",
"""INIT 1000000000 1000000000
TEAM 1 Min 1
TEAM 2 Max 5
SIGN 60 1 Low GK 1 0
SIGN 61 2 High FWD 100 1000000000
MATCH 2 1 99 0
QUERY TEAM 2
QUERY TOP 2
STATS
QUIT
""")

add("13_edge_zero_neg_extremes", "boundary", "Zero budget/cap, zero goals, and rejected negatives.",
"""INIT 0 0
TEAM 1 Zero 1
SIGN 62 1 Free MID 1 0
MATCH 1 1 0 0
TEAM -5 Bad 0
SIGN -1 1 Bad DEF 0 0
QUERY STANDINGS
QUERY PLAYERS ALL ALL
STATS
QUIT
""")

add("14_edge_single_and_ties", "boundary", "Single club and equal player ranking keys.",
"""INIT 50000 10000
TEAM 1 Solo 1
SIGN 70 1 Zulu FWD 77 1000
SIGN 71 1 Yankee FWD 77 1000
SIGN 72 1 Xray FWD 77 1000
QUERY STANDINGS
QUERY TOP 10
STATS
QUIT
""")

add("15_cf_early_exits", "control_flow", "Guard clauses, non-exiting QUIT arguments and recovery.",
"""STATS
TEAM 1 Early 1
QUERY TEAM 1
INIT 50000 10000
QUIT now
TEAM 1 Comets 2
QUERY TOP 0
NOPE
STATS
QUIT
""")

add("16_cf_loop_continue_break", "control_flow", "Range failures, repeated undo scans and conditional listing.",
"""INIT 100000 40000
TEAM 1 Comets 2
TEAM 2 Rangers 2
SIGN 80 1 A MID 60 3000
SIGN 81 2 B MID 70 4000
MATCH 1 2 1 0
UNDO 99
UNDO 1
UNDO 1
QUERY PLAYERS ALL MID
SIGN 82 2 C DEF 80 5000
UPDATE 82 90 6000
UNDO 2
QUERY STANDINGS
STATS
QUIT
""")

add("17_err_syntax_args", "error_handling", "Bad verbs, arity, numeric syntax and enum values.",
"""INIT 1000 1000
DRAFT 1
TEAM 1
TEAM 9 Nine 6
TEAM 2 Two x
TEAM 3 Three 2 extra
SIGN 90 3 Name ST 55 100
SIGN 91 3 Name DEF 0 100
SIGN 92 3 Name DEF 101 100
SIGN 93x 3 Name DEF 50 100
UPDATE 999 40 100
MATCH 3 3 1 0
MATCH 3 4 -1 0
QUERY WHAT
QUERY TEAM -1
STATS extra
TEAM 3 Good 2
SIGN 94 3 Name DEF 50 100
STATS
QUIT
""")

add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery operations.",
"""INIT 10000 5000
TEAM 1 Comets 2
TEAM 1 Again 3
TEAM 2 Rangers 2
SIGN 100 9 Ghost FWD 80 1000
SIGN 100 1 Alpha FWD 80 9000
SIGN 101 1 Beta FWD 80 6000
MATCH 1 1 2 0
MATCH 1 3 1 0
UPDATE 999 50 100
RELEASE 999
UNDO 5
TEAM 3 City 2
SIGN 102 3 Gamma GK 70 500
MATCH 1 3 2 1
QUERY TEAM 3
STATS
QUIT
""")

add("19_stress_scale", "stress", "650 deterministic commands across a twenty-club league.",
"")


def build_scale():
    rng = random.Random(2026)
    lines = ["INIT 1000000000 1000000000"]
    for i in range(1, 21):
        lines.append(f"TEAM {i} Club{i} {rng.randint(1, 5)}")
    roles = ["GK", "DEF", "MID", "FWD"]
    for i in range(100, 200):
        lines.append(
            f"SIGN {i} {rng.randint(1, 20)} P{i} {roles[i % 4]} "
            f"{rng.randint(1, 100)} {rng.randint(100, 5000)}"
        )
    for _ in range(300):
        home = rng.randint(1, 20)
        away = rng.randint(1, 20)
        while away == home:
            away = rng.randint(1, 20)
        lines.append(f"MATCH {home} {away} {rng.randint(0, 6)} {rng.randint(0, 6)}")
    for _ in range(150):
        kind = rng.randrange(5)
        if kind == 0:
            lines.append("QUERY STANDINGS")
        elif kind == 1:
            lines.append(f"QUERY TOP {rng.randint(1, 30)}")
        elif kind == 2:
            lines.append(f"QUERY PLAYERS {rng.randint(1, 20)} ALL")
        elif kind == 3:
            lines.append(f"QUERY TEAM {rng.randint(1, 20)}")
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


SCALE_TEXT = build_scale()
MANIFEST["cases"][-1]["description"] = "Over 500 deterministic commands across a twenty-club league."
(CASES / "19_stress_scale.in").write_text(SCALE_TEXT, encoding="utf-8")

add("20_stress_adversarial_churn", "stress", "Interleaved add, sign, release, update, match, undo and query.",
"")


def build_churn():
    rng = random.Random(2026)
    lines = ["INIT 2000000 500000"]
    for i in range(1, 11):
        lines.append(f"TEAM {i} Side{i} {1 + i % 5}")
    for i in range(100, 140):
        lines.append(f"SIGN {i} {1 + i % 10} Q{i} {'DEF' if i % 2 else 'MID'} {60 + i % 31} 1000")
    for block in range(35):
        team = 30 + block
        player = 400 + block
        lines.append(f"TEAM {team} Churn{block} {1 + block % 5}")
        lines.append(f"SIGN {player} {team} R{block} FWD {50 + block} 1200")
        lines.append(f"UPDATE {player} {51 + block} 1300")
        lines.append(f"RELEASE {player}")
        lines.append("UNDO 1")
        lines.append(f"UPDATE {player} {52 + block} 1400")
        lines.append("UNDO 2")
        home = 1 + block % 10
        away = 1 + (block + 1) % 10
        lines.append(f"MATCH {home} {away} {block % 4} {(block + 1) % 4}")
        lines.append("UNDO 1")
        lines.append("QUERY TOP 5")
        lines.append(f"QUERY PLAYERS {1 + block % 10} ALL")
        lines.append("STATS")
        if block % 3 == 0:
            lines.append("UNDO 1")
            lines.append("STATS")
    for _ in range(40):
        home = rng.randint(1, 10)
        away = rng.randint(1, 10)
        while away == home:
            away = rng.randint(1, 10)
        lines.append(f"MATCH {home} {away} {rng.randint(0, 4)} {rng.randint(0, 4)}")
        lines.append(f"QUERY TEAM {rng.randint(1, 10)}")
    lines.append("QUERY STANDINGS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


CHURN_TEXT = build_churn()
MANIFEST["cases"][-1]["description"] = "Interleaved add, sign, release, update, match, undo and query."
(CASES / "20_stress_adversarial_churn.in").write_text(CHURN_TEXT, encoding="utf-8")

(ROOT / "manifest.json").write_text(json.dumps(MANIFEST, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(MANIFEST['cases'])} cases")
