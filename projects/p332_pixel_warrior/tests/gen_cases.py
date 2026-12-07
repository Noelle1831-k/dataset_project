"""Deterministic generator for the Pixel Warrior semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p332_pixel_warrior"
TYPES = ["grunt", "brute", "elite"]
WEAPONS = ["blade", "axe", "bow"]


def case(cid, tag, body, description):
    return {
        "id": cid,
        "tag": tag,
        "body": body,
        "description": description,
    }


def lines(*rows):
    return "\n".join(rows) + "\n"


def gen_stress_scale():
    rng = random.Random(2026)
    rows = ["INIT 20 600"]
    alive = []
    counter = 0
    for _step in range(600):
        roll = rng.randrange(100)
        if roll < 34:
            counter += 1
            eid = "s%03d" % counter
            rows.append("SPAWN %s %s %d %d" % (
                eid, TYPES[rng.randrange(3)], rng.randrange(1, 501),
                rng.randrange(0, 41)))
            alive.append(eid)
        elif roll < 62:
            if alive and rng.randrange(5) != 0:
                eid = alive[rng.randrange(len(alive))]
            else:
                eid = "s999"
            rows.append("STRIKE %s %d" % (eid, rng.randrange(1, 161)))
        elif roll < 72:
            rows.append("UPGRADE %s %d" % (
                WEAPONS[rng.randrange(3)], rng.randrange(1, 8)))
        elif roll < 80:
            rows.append("WAVE")
        elif roll < 84:
            rows.append("UNDO")
        elif roll < 90:
            rows.append("LIST %s" % rng.choice(["ALL", "1", "2", "3"]))
        elif roll < 95:
            rows.append("TOP %d" % rng.randrange(1, 31))
        else:
            rows.append("STATS" if rng.randrange(2) == 0 else "STATE")
    rows.extend(["STATE", "STATS", "TOP 20", "LIST ALL", "QUIT"])
    return lines(*rows)


def gen_stress_churn():
    rng = random.Random(2026)
    rows = ["INIT 6 250"]
    alive = []
    for step in range(240):
        roll = rng.randrange(100)
        if roll < 26:
            eid = "q%02d" % (step // 3)
            rows.append("SPAWN %s %s %d %d" % (
                eid, TYPES[rng.randrange(3)], rng.randrange(1, 241),
                rng.randrange(0, 26)))
            alive.append(eid)
        elif roll < 58:
            eid = alive[rng.randrange(len(alive))] if alive else "q00"
            rows.append("STRIKE %s %d" % (eid, rng.randrange(1, 90)))
            if alive and rng.randrange(3) == 0:
                del alive[0]
        elif roll < 70:
            rows.append("UNDO")
        elif roll < 80:
            rows.append("LIST %d" % rng.randrange(1, 7))
        elif roll < 88:
            rows.append("TOP %d" % rng.randrange(1, 13))
        elif roll < 94:
            rows.append("UPGRADE %s %d" % (
                WEAPONS[rng.randrange(3)], rng.randrange(1, 6)))
        else:
            rows.append(rng.choice(["STATE", "STATS", "WAVE"]))
    rows.extend(["STATS", "STATE", "QUIT"])
    return lines(*rows)


def build_cases():
    return [
        case("01_smoke_basic", "smoke",
             lines("INIT 3 120", "SPAWN a1 grunt 30 4", "SPAWN a2 brute 55 9",
                   "STRIKE a1 12", "LIST ALL", "STATE", "QUIT"),
             "Spawn two enemies, strike one, list the arena and print state."),
        case("02_smoke_workflow", "smoke",
             lines("INIT 4 100", "SPAWN b1 elite 60 9", "SPAWN b2 grunt 20 2",
                   "UPGRADE axe 1", "WAVE", "STATS", "UNDO", "STATE", "QUIT"),
             "Upgrade, retreat to the next wave, inspect stats and roll it back."),
        case("03_func_strike_kill_bounty", "functional",
             lines("INIT 2 50", "SPAWN k1 grunt 30 7", "SPAWN k2 brute 45 10",
                   "STRIKE k1 25", "STRIKE k1 1", "STRIKE k2 1", "STRIKE k2 39",
                   "STATE", "STATS", "QUIT"),
             "Exact kill, bounty payout, counter damage and NOTFOUND after death."),
        case("04_func_upgrade_chain", "functional",
             lines("INIT 5 200", "SPAWN u1 elite 1000 0", "SPAWN u2 elite 1000 0",
                   "SPAWN u3 elite 1000 0", "STRIKE u1 9999", "STRIKE u2 9999",
                   "STRIKE u3 9999", "UPGRADE blade 1", "UPGRADE blade 2",
                   "UPGRADE blade 3", "UPGRADE blade 4", "UPGRADE blade 5",
                   "UPGRADE blade 6", "UPGRADE axe 2", "UPGRADE axe 1",
                   "UPGRADE bow 3", "STATE", "STATS", "QUIT"),
             "Fund a full blade ladder, then probe level gaps and coin costs."),
        case("05_func_wave_retreat", "functional",
             lines("INIT 3 200", "SPAWN w1 grunt 30 5", "SPAWN w2 brute 60 10",
                   "SPAWN w3 elite 90 15", "WAVE", "SPAWN w4 grunt 40 4",
                   "LIST 1", "LIST 2", "WAVE", "LIST ALL", "WAVE", "STATS", "QUIT"),
             "Cross-wave retention, summed retreat damage and max wave guard."),
        case("06_func_undo_chain", "functional",
             lines("INIT 2 100", "SPAWN c1 grunt 50 5", "SPAWN c2 brute 50 5",
                   "STRIKE c1 10", "UNDO", "UNDO", "UNDO", "UNDO", "STATE",
                   "UPGRADE bow 1", "UPGRADE bow 2", "UNDO", "TOP 5", "QUIT"),
             "Layered undo replay back to INIT, then a partial upgrade rollback."),
        case("07_func_list_ordering", "functional",
             lines("INIT 2 100", "SPAWN zz grunt 50 1", "SPAWN aa elite 50 1",
                   "SPAWN mm brute 50 1", "SPAWN bb grunt 70 2", "LIST ALL",
                   "LIST 1", "LIST 2", "TOP 10", "QUIT"),
             "Listing order uses hp descending then ascending id for hp ties."),
        case("08_func_top_ranking", "functional",
             lines("INIT 3 200", "SPAWN b_2 brute 20 5", "SPAWN a_1 grunt 10 10",
                   "SPAWN c_3 elite 5 10", "SPAWN a_0 grunt 10 10", "TOP 3",
                   "TOP 1", "TOP 200", "STATS", "QUIT"),
             "Threat ties break on hp and then id; TOP truncation and k=200."),
        case("09_func_stats_aggregates", "functional",
             lines("INIT 3 100", "SPAWN s1 grunt 10 1", "SPAWN s2 grunt 20 2",
                   "SPAWN s3 brute 30 3", "SPAWN s4 elite 40 4", "STATS",
                   "STRIKE s1 100", "STATS", "STRIKE s4 1", "STATS", "STATE",
                   "QUIT"),
             "Even and odd integer medians, floor means and live max threat."),
        case("10_func_cross_state", "functional",
             lines("INIT 4 80", "SPAWN x1 grunt 25 3", "SPAWN x2 elite 80 12",
                   "STRIKE x2 60", "UPGRADE blade 1", "WAVE", "SPAWN y1 brute 55 8",
                   "TOP 3", "STATS", "UNDO", "STATE", "LIST 2", "QUIT"),
             "Wave advance, mid-wave spawn, ranked board and undo of a spawn."),
        case("11_edge_empty", "boundary",
             "\n   \n\t\n\n",
             "Whitespace-only stdin must produce no output and exit zero."),
        case("12_edge_thresholds", "boundary",
             lines("INIT 1 1", "SPAWN max1 grunt 10000 1000", "STRIKE max1 10000",
                   "UPGRADE blade 5", "TOP 200", "LIST 1", "STATS",
                   "INIT 20 100000", "SPAWN lv grunt 1 0", "UPGRADE axe 1",
                   "STRIKE lv 1", "WAVE", "STATE", "STATS", "QUIT"),
             "Exact upper and lower bounds for hp, atk, power, k and waves."),
        case("13_edge_zero_neg_extremes", "boundary",
             lines("INIT 0 100", "INIT -1 100", "INIT 3 0", "INIT 3 -5",
                   "INIT abc 100", "INIT 3 100", "SPAWN n1 grunt 0 5",
                   "SPAWN n2 grunt 10 -1", "SPAWN n3 grunt 10 1001",
                   "SPAWN n4 grunt 10 1000", "STRIKE n4 0", "STRIKE n4 -7",
                   "STRIKE n4 10000", "STRIKE n4 1", "STATE", "STATS", "QUIT"),
             "Zero and negative rejection followed by valid extreme recovery."),
        case("14_edge_single_and_ties", "boundary",
             lines("INIT 2 30", "SPAWN only grunt 7 3", "STATE", "STATS",
                   "TOP 1", "STRIKE only 1", "STATE", "STATS", "STRIKE only 50",
                   "LIST ALL", "STATS", "QUIT"),
             "One-enemy aggregates plus a one-hp survivor and final kill."),
        case("15_cf_early_exits", "control_flow",
             lines("STATE", "SPAWN a grunt 10 1", "FOO", "INIT 2", "INIT 2 50",
                   "QUIT now", "STATE", "STATS", "UNDO", "QUIT", "LIST ALL"),
             "Pre-init guards, argument arity guards and QUIT stopping the stream."),
        case("16_cf_loop_continue_break", "control_flow",
             "\n  \nINIT 3 60\n\t\nSPAWN e1 grunt 20 3\nDELETE e1\nLIST ALL\n"
             "STRIKE e1 5\nSTRIKE e1 5\nSTRIKE e1 5\nSTRIKE e1 5\n"
             "spawn e2 grunt 5 3\nWAVE\n   \nSTATE\nTOP 0\nTOP 2\nQUIT\n",
             "Blank-line skipping, continue after CMD errors, and kill short-circuit."),
        case("17_err_syntax_args", "error_handling",
             lines("INIT 2 100 7", "INIT 2 100", "SPAWN", "SPAWN a1",
                   "SPAWN a1 dragon 10 1", "SPAWN a1 grunt abc 1",
                   "SPAWN a1 grunt 10 xyz", "SPAWN bad!!id grunt 10 1",
                   "SPAWN __ grunt 5 1", "SPAWN __ grunt 5 1",
                   "SPAWN 123 grunt 10 1", "STRIKE 123", "STRIKE 123 1.5",
                   "STRIKE 123 -100", "STRIKE 123 10001", "UPGRADE sword 1",
                   "UPGRADE blade abc", "UPGRADE blade 0", "LIST", "LIST x",
                   "LIST 3", "TOP", "TOP abc", "TOP 201", "QUIT"),
             "Malformed arity, ids, types, numbers, weapons and query arguments."),
        case("18_err_domain_recovery", "error_handling",
             lines("INIT 2 40", "SPAWN r1 grunt 10 5", "SPAWN r1 grunt 10 5",
                   "STRIKE ghost 5", "UPGRADE blade 2", "UPGRADE blade 9",
                   "UPGRADE sword 1", "UNDO", "UNDO", "UNDO", "STATE",
                   "SPAWN r1 grunt 10 5", "STRIKE r1 100", "STATS",
                   "INIT 5 10", "SPAWN d1 brute 500 20", "STRIKE d1 1", "STATE",
                   "SPAWN d2 grunt 5 1", "UPGRADE blade 1", "WAVE", "UNDO",
                   "STATE", "STRIKE d1 1", "UNDO", "STATS", "QUIT"),
             "Duplicate, missing, level, coin and death errors each recover via undo."),
        case("19_stress_scale", "stress", gen_stress_scale(),
             "620 deterministic commands mixing every verb at arena scale."),
        case("20_stress_adversarial_churn", "stress", gen_stress_churn(),
             "Interleaved spawn, strike kills, undo, ranking and analytics churn."),
    ]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for item in build_cases():
        in_name = "cases/%s.in" % item["id"]
        out_name = "cases/%s.out" % item["id"]
        with open(os.path.join(HERE, in_name), "w", encoding="utf-8") as handle:
            handle.write(item["body"])
        timeout = 4000 if item["tag"] == "stress" else 2000
        entries.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": in_name,
            "out_file": out_name,
            "expected_exit_code": 0,
            "timeout_ms": timeout,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases into %s" % (len(entries), CASES_DIR))


if __name__ == "__main__":
    main()
