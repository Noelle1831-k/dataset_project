"""Deterministic generator for the p456 semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
TASK_ID = "p456_sports_team_performance_tracker"

CASES = []


def add(case_id, tag, description, lines):
    if isinstance(lines, str):
        text = lines
    else:
        text = "\n".join(lines) + "\n"
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "text": text,
    })


add("01_smoke_basic", "smoke", "Register one team, record one game, read stats and rank.", [
    "TEAM falcons Falcons",
    "GAME g1 falcons 2 1 7 6100",
    "STATS falcons",
    "RANK 1",
    "QUIT",
])

add("02_smoke_workflow", "smoke", "Two-team workflow with update, list, compare, undo.", [
    "TEAM wolves Wolves",
    "TEAM bears Bears",
    "GAME w1 wolves 3 2 9 5600",
    "GAME w2 wolves 1 0 4 6200",
    "GAME b1 bears 2 4 10 4900",
    "STATS wolves",
    "LIST wolves",
    "RANK 2",
    "UPDATE w1 4 3 11 5700",
    "STATS wolves bears",
    "UNDO",
    "STATS wolves",
    "QUIT",
])

add("03_func_crud_teams", "functional", "Team creation, duplicate rejection and name validation.", [
    "TEAM red Reds",
    "TEAM blue Blues_2024",
    "TEAM green Green-Machine",
    "TEAM red Second",
    "TEAM 9lives Nine",
    "TEAM gold golden",
    "TEAM bad bad name here",
    "TEAM blue2 Blues_2024",
    "STATS red",
    "STATS blue",
    "STATS gold",
    "QUIT",
])

add("04_func_game_lifecycle", "functional", "Game create, duplicate guard, update and delete cycle.", [
    "TEAM hawks Hawks",
    "GAME x1 hawks 1 1 3 5000",
    "GAME x1 hawks 2 2 6 5200",
    "GAME x2 hawks 0 0 0 3000",
    "GAME x3 hawks 5 4 12 6800",
    "UPDATE x1 2 2 6 5200",
    "UPDATE nope 1 1 1 5000",
    "LIST hawks",
    "DEL x2",
    "LIST hawks",
    "DEL nope",
    "STATS hawks",
    "QUIT",
])

add("05_func_stats_report", "functional", "Integer mean floors, rating formula and best-game selection.", [
    "TEAM sharks Sharks",
    "GAME s1 sharks 1 0 2 4000",
    "GAME s2 sharks 2 1 5 6000",
    "GAME s3 sharks 0 2 3 7000",
    "GAME s4 sharks 3 1 4 5500",
    "STATS sharks",
    "GAME s5 sharks 4 3 9 6100",
    "STATS sharks",
    "GAME s6 sharks 4 3 9 6200",
    "STATS sharks",
    "QUIT",
])

add("06_func_ranking_ties", "functional", "Ranking tie-break chain: rating, goals, possession, identifier.", [
    "TEAM ti One",
    "TEAM ta Two",
    "TEAM tb Three",
    "TEAM tc Four",
    "GAME g1 ti 2 1 4 5000",
    "GAME g2 ta 2 1 4 5000",
    "GAME g3 tb 2 1 4 5000",
    "GAME g4 tc 2 1 4 5000",
    "RANK 4",
    "UPDATE g3 3 1 4 5000",
    "UPDATE g4 2 1 4 6000",
    "RANK 4",
    "UPDATE g1 2 1 4 6000",
    "RANK 3",
    "RANK 10",
    "QUIT",
])

add("07_func_undo_rollback", "functional", "Inverse replay across create, update, delete and team removal.", [
    "TEAM ravens Ravens",
    "GAME r1 ravens 1 0 2 4500",
    "GAME r2 ravens 2 1 5 5200",
    "UPDATE r1 3 2 7 5800",
    "DEL r2",
    "UNDO",
    "LIST ravens",
    "STATS ravens",
    "UNDO",
    "STATS ravens",
    "UNDO",
    "STATS ravens",
    "UNDO",
    "LIST ravens",
    "UNDO",
    "STATS ravens",
    "QUIT",
])

add("08_func_compare_teams", "functional", "Head-to-head comparison diffs and verdict branches.", [
    "TEAM n1 North",
    "TEAM n2 South",
    "GAME a1 n1 3 2 8 5600",
    "GAME a2 n1 2 1 6 5400",
    "GAME b1 n2 1 1 5 5800",
    "GAME b2 n2 4 3 10 5100",
    "STATS n1 n2",
    "STATS n2 n1",
    "STATS n1",
    "STATS n1 n1",
    "QUIT",
])

add("09_func_list_order", "functional", "Byte-order listing of interleaved identifiers.", [
    "TEAM chaos Chaos",
    "GAME g10 chaos 1 1 1 5000",
    "GAME g2 chaos 2 2 2 5000",
    "GAME g1 chaos 3 3 3 5000",
    "GAME A1 chaos 4 4 4 5000",
    "GAME _x chaos 0 0 0 5000",
    "GAME zz chaos 1 0 1 5000",
    "LIST chaos",
    "DEL g2",
    "LIST chaos",
    "UNDO",
    "LIST chaos",
    "QUIT",
])

add("10_func_bulk_workflow", "functional", "Cross-command state accumulation over many teams and games.", [
    "TEAM p1 Panthers",
    "TEAM p2 Pumas",
    "TEAM p3 Pikes",
    "GAME q1 p1 2 1 6 5500",
    "GAME q2 p1 1 2 5 6000",
    "GAME q3 p2 3 0 7 4800",
    "GAME q4 p2 0 1 4 6200",
    "GAME q5 p3 1 1 4 5000",
    "UPDATE q1 3 2 8 5600",
    "STATS p1",
    "STATS p2",
    "STATS p3",
    "RANK 5",
    "LIST p2",
    "DEL q5",
    "STATS p3",
    "UNDO",
    "STATS p3",
    "STATS p1 p3",
    "RANK 2",
    "QUIT",
])

add("11_edge_empty", "boundary", "Empty and whitespace-only stdin produces no output.", "\n \n\t\n  \n\n")
add("12_edge_thresholds", "boundary", "Exact 0/10000 acceptance and one-past rejection.", [
    "TEAM edge Edge",
    "GAME t1 edge 0 0 0 0",
    "GAME t2 edge 10000 10000 10000 10000",
    "GAME t3 edge 10001 0 0 5000",
    "GAME t4 edge 0 10001 0 5000",
    "GAME t5 edge 0 0 10001 5000",
    "GAME t6 edge 1 1 1 10001",
    "GAME t7 edge 1 1 1 9999",
    "GAME t8 edge 1 1 1 1",
    "STATS edge",
    "LIST edge",
    "QUIT",
])

add("13_edge_zero_neg_extremes", "boundary", "Signed, zero-padded, negative and overflow integers.", [
    "TEAM zero Zero",
    "GAME z1 zero -0 +0 0007 0500",
    "GAME z2 zero -1 0 0 5000",
    "GAME z3 zero 0 -2 0 5000",
    "GAME z4 zero 0 0 -3 5000",
    "GAME z5 zero 0 0 0 -4",
    "GAME z6 zero 100000000 0 0 5000",
    "GAME z7 zero 100000001 0 0 5000",
    "GAME z8 zero 12a 0 0 5000",
    "GAME z9 zero 99999999999999999999 0 0 5000",
    "STATS zero",
    "LIST zero",
    "QUIT",
])

add("14_edge_single_and_ties", "boundary", "Single entity, identical aggregates and best-game ties.", [
    "TEAM solo Solo",
    "GAME only solo 2 2 2 5000",
    "STATS solo",
    "RANK 1",
    "TEAM twin A",
    "TEAM twin2 B",
    "GAME u2 twin 2 2 2 5000",
    "GAME u1 twin2 2 2 2 5000",
    "STATS twin twin2",
    "RANK 3",
    "DEL only",
    "STATS solo",
    "RANK 3",
    "QUIT",
])

add("15_cf_early_exits", "control_flow", "Guard clauses, arity failures and an early QUIT fence.", [
    "TEAM",
    "GAME",
    "UPDATE",
    "DEL",
    "LIST",
    "STATS",
    "RANK",
    "BOGUS a b c",
    "team early Early",
    "GAME e1 early 1 1 1 5000",
    "QUIT",
    "GAME e2 early 2 2 2 5000",
    "STATS early",
])

add("16_cf_loop_continue_break", "control_flow", "Dense invalid/valid alternation over a long scan loop.", [
    "TEAM loop Loop",
    "GAME l1 loop 1 0 2 5000",
    "NOPE",
    "GAME l2 loop 0 1 3 5100",
    "GAME l2 loop 9 9 9 9000",
    "UPDATE l1 2 1 4 5200",
    "UPDATE ghost 0 0 0 0",
    "STATS loop",
    "STATS ghost",
    "LIST loop",
    "LIST ghost",
    "RANK 1",
    "RANK 0",
    "RANK x",
    "UNDO",
    "UNDO",
    "UNDO x",
    "GAME l3 loop 3 2 5 5300",
    "STATS loop",
    "QUIT",
])

add("17_err_syntax_args", "error_handling", "Syntax, identifier, integer and arity errors across verbs.", [
    "HELLO world",
    "TEAM 1bad Team",
    "TEAM ok_1 Team Name",
    "TEAM ok_1 Dup",
    "TEAM ok_2 9start",
    "GAME g1 missing 1 1 1 5000",
    "GAME g1 ok_1 one 1 1 5000",
    "GAME g1 ok_1 1 1 1",
    "GAME g1 ok_1 1 1 1 5000 extra",
    "UPDATE g1 1 1 1",
    "UPDATE g1 a 1 1 5000",
    "DEL",
    "DEL g1 extra",
    "LIST",
    "STATS",
    "RANK",
    "RANK 1 2",
    "UNDO now",
    "GAME g1 ok_1 1 1 1 5000",
    "STATS ok_1",
    "QUIT",
])

add("18_err_domain_recovery", "error_handling", "Domain failures followed by successful recovery commands.", [
    "STATS ghost",
    "LIST ghost",
    "GAME g1 ghost 1 1 1 5000",
    "UPDATE g1 1 1 1 5000",
    "DEL g1",
    "UNDO",
    "TEAM ghost Ghost",
    "GAME g1 ghost 1 1 1 5000",
    "GAME g1 ghost 2 2 2 5000",
    "UPDATE g1 2 2 2 6000",
    "STATS ghost",
    "TEAM ghost2 Ghost",
    "STATS ghost ghost2",
    "RANK 2",
    "QUIT",
])

add("19_stress_scale", "stress", "600+ deterministic commands across eight teams and 320 games.", [
    "PLACEHOLDER",
])

add("20_stress_adversarial_churn", "stress", "Interleaved add/update/delete/undo/query churn with noise.", [
    "PLACEHOLDER",
])


def build_scale():
    rng = random.Random(2026)
    teams = ["st%02d" % i for i in range(1, 9)]
    out = []
    for index in range(len(teams)):
        out.append("TEAM " + teams[index] + " Squad" + str(index + 1))
    games = []
    for i in range(320):
        gid = "g%03d" % i
        tid = teams[i % len(teams)]
        goals = rng.randint(0, 6)
        assists = rng.randint(0, 5)
        shots = rng.randint(0, 14)
        poss = rng.randint(2000, 8000)
        out.append("GAME " + gid + " " + tid + " " + str(goals) + " " + str(assists) + " " + str(shots) + " " + str(poss))
        games.append((gid, tid, goals, assists, shots, poss))
    live = [item[0] for item in games]
    for step in range(300):
        pick = rng.randint(0, 5)
        if pick == 0:
            tid = teams[rng.randint(0, len(teams) - 1)]
            out.append("STATS " + tid)
        elif pick == 1:
            out.append("RANK " + str(rng.randint(1, 12)))
        elif pick == 2:
            tid = teams[rng.randint(0, len(teams) - 1)]
            out.append("LIST " + tid)
        elif pick == 3 and len(live) > 0:
            gid = live[rng.randint(0, len(live) - 1)]
            out.append("UPDATE " + gid + " " + str(rng.randint(0, 6)) + " " + str(rng.randint(0, 5)) + " " + str(rng.randint(0, 14)) + " " + str(rng.randint(2000, 8000)))
        elif pick == 4:
            gid = "x%03d" % step
            tid = teams[rng.randint(0, len(teams) - 1)]
            out.append("GAME " + gid + " " + tid + " " + str(rng.randint(0, 6)) + " " + str(rng.randint(0, 5)) + " " + str(rng.randint(0, 14)) + " " + str(rng.randint(2000, 8000)))
            live.append(gid)
        elif pick == 5 and len(live) > 0:
            gid = live.pop(rng.randint(0, len(live) - 1))
            out.append("DEL " + gid)
        elif pick == 5 and len(live) == 0:
            out.append("UNDO")
    out.append("STATS st01")
    out.append("STATS st08 st02")
    out.append("RANK 8")
    out.append("QUIT")
    return out


def build_churn():
    rng = random.Random(2026)
    teams = ["c1", "c2", "c3", "c4"]
    out = []
    for tid in teams:
        out.append("TEAM " + tid + " Churn" + tid)
    games = []
    noise = ["NOPE", "TEAM c1 Again", "GAME g1 c9 1 1 1 5000", "UPDATE nope 1 1 1 5000", "DEL nope", "RANK 0", "STATS missing", "LIST missing", "GAME g1 c1 1 1 1 5000"]
    for step in range(440):
        pick = rng.randint(0, 7)
        if pick == 0:
            gid = "g%03d" % step
            tid = teams[rng.randint(0, 3)]
            out.append("GAME " + gid + " " + tid + " " + str(rng.randint(0, 5)) + " " + str(rng.randint(0, 4)) + " " + str(rng.randint(0, 10)) + " " + str(rng.randint(2500, 7500)))
            games.append(gid)
        elif pick == 1 and len(games) > 0:
            gid = games[rng.randint(0, len(games) - 1)]
            out.append("UPDATE " + gid + " " + str(rng.randint(0, 5)) + " " + str(rng.randint(0, 4)) + " " + str(rng.randint(0, 10)) + " " + str(rng.randint(2500, 7500)))
        elif pick == 2 and len(games) > 0:
            gid = games.pop(rng.randint(0, len(games) - 1))
            out.append("DEL " + gid)
        elif pick == 3:
            out.append("UNDO")
        elif pick == 4:
            out.append("RANK " + str(rng.randint(1, 6)))
        elif pick == 5:
            tid = teams[rng.randint(0, 3)]
            out.append("STATS " + tid)
        elif pick == 6:
            tid = teams[rng.randint(0, 3)]
            out.append("LIST " + tid)
        else:
            out.append(noise[rng.randint(0, len(noise) - 1)])
    out.append("STATS c1 c3")
    out.append("RANK 4")
    out.append("QUIT")
    return out


def materialize():
    os.makedirs(CASES_DIR, exist_ok=True)
    for case in CASES:
        if case["text"] == "PLACEHOLDER\n":
            if case["id"] == "19_stress_scale":
                case["text"] = "\n".join(build_scale()) + "\n"
            else:
                case["text"] = "\n".join(build_churn()) + "\n"
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        in_name = case["id"] + ".in"
        path = os.path.join(CASES_DIR, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases:", len(manifest["cases"]))


if __name__ == "__main__":
    materialize()
