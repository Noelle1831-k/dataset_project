"""Deterministic generator for the Dungeon Hero semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p333_dungeon_hero"

CASES = []


def add(cid, tag, description, body):
    text = body.strip("\n")
    if text:
        text = text + "\n"
    CASES.append({
        "id": cid,
        "tag": tag,
        "description": description,
        "body": text,
    })


def build_cases():
    add("01_smoke_basic", "smoke", "Initialize, add one room, move and inspect.",
        """
INIT 50 10 3 1
QUERY STATE
ROOM ADD a 1 0 0 5 0 0
MOVE a
QUERY ALL
STATS
QUIT
""")

    add("02_smoke_workflow", "smoke", "Full explore, fight, loot and undo workflow.",
        """
INIT 90 12 4 1
ROOM ADD gate 1 24 6 15 1 0
ROOM ADD crypt 2 30 9 40 0 1
ROOM LINK gate crypt
QUERY TOP 5
MOVE gate
FIGHT
QUERY STATE
MOVE crypt
FIGHT
UNDO 1
QUERY STATE
QUERY STATS
""")

    add("03_func_rooms_crud", "functional", "Room add, field updates, delete and recreate.",
        """
INIT 100 15 4 2
ROOM ADD hall 1 20 6 30 0 0
ROOM SET hall gold 45
ROOM SET hall depth 2
ROOM SET hall ehp 10
ROOM SET hall key 1
ROOM SET hall hidden 1
ROOM SET hall eatk 9
QUERY hall
ROOM ADD vault 5 0 0 100 1 0
ROOM DEL vault
QUERY ALL
ROOM ADD vault 3 0 0 80 1 0
QUERY vault
ROOM SET ghost gold 5
ROOM DEL hall
QUERY ALL
""")

    add("04_func_links_move", "functional", "Undirected links, duplicate guard and reachability.",
        """
INIT 60 12 2 1
ROOM ADD a 1 0 0 5 0 0
ROOM ADD b 2 0 0 6 0 0
ROOM ADD c 1 0 0 7 0 0
ROOM LINK a b
ROOM LINK a c
ROOM LINK a b
ROOM LINK b b
QUERY a
MOVE b
MOVE a
MOVE c
QUERY c
MOVE a
MOVE c
QUERY STATE
""")

    add("05_func_combat", "functional", "Combat win, defeat, minimum damage and rollback.",
        """
INIT 30 6 2 0
ROOM ADD weak 1 5 3 10 0 0
ROOM ADD brute 1 40 9 50 0 0
MOVE weak
FIGHT
QUERY STATE
MOVE brute
FIGHT
QUERY STATE
FIGHT
UNDO 1
QUERY STATE
FIGHT
STATS
""")

    add("06_func_treasure_keys", "functional", "Hidden doors consume keys, treasure auto-looting.",
        """
INIT 50 12 3 0
ROOM ADD entry 1 0 0 25 1 0
ROOM ADD secret 2 0 0 60 1 1
ROOM ADD boss 3 80 14 200 1 0
ROOM LINK entry secret
ROOM LINK secret boss
MOVE entry
QUERY STATE
MOVE secret
QUERY STATE
QUERY secret
MOVE boss
FIGHT
QUERY STATE
STATS
""")

    add("07_func_undo", "functional", "Multi-step undo, clamping and history exhaustion.",
        """
INIT 80 10 4 1
ROOM ADD a 1 0 0 10 0 0
ROOM ADD b 2 0 0 20 0 0
ROOM LINK a b
MOVE a
UNDO 1
QUERY STATE
MOVE a
UNDO 3
QUERY STATE
UNDO 1
ROOM ADD c 1 0 0 5 0 0
UNDO 5
QUERY ALL
""")

    add("08_func_ranking_ties", "functional", "Score ordering with identifier tie-breaks.",
        """
INIT 90 10 2 0
ROOM ADD x1 1 0 0 12 0 0
ROOM ADD x2 2 10 0 8 0 0
ROOM ADD x3 1 0 0 12 0 0
ROOM ADD x4 2 0 0 12 0 0
ROOM ADD x5 1 1 0 12 0 0
QUERY TOP 10
QUERY TOP 3
QUERY TOP 1
QUERY x3
STATS
""")

    add("09_func_stats", "functional", "Aggregates, lower median, average and best room.",
        """
INIT 70 9 3 2
ROOM ADD d1 1 0 0 0 0 0
ROOM ADD d2 2 0 0 0 0 0
ROOM ADD d3 3 5 1 0 0 0
ROOM ADD d4 4 0 0 0 0 0
ROOM ADD d5 9 7 2 0 0 1
QUERY STATS
STATS
QUERY ALL
""")

    add("10_func_cross_state", "functional", "Room edits interact with movement and combat state.",
        """
INIT 100 25 5 1
ROOM ADD r1 1 20 8 10 1 0
ROOM ADD r2 2 0 0 15 0 1
ROOM ADD r3 2 0 0 25 0 0
ROOM LINK r1 r2
ROOM LINK r1 r3
MOVE r1
FIGHT
MOVE r2
QUERY STATE
MOVE r3
MOVE r1
ROOM SET r3 gold 99
MOVE r3
QUERY r3
STATS
""")

    add("11_edge_empty", "boundary", "Blank and whitespace-only input yields no output.",
        """
   
\t
""")

    add("12_edge_thresholds", "boundary", "Exact inclusive bounds and one-past errors.",
        """
INIT 1 1 0 0
ROOM ADD lo 1 0 0 0 0 0
ROOM ADD hi 99 9999 999 9999 1 1
ROOM ADD bad_depth 100 1 1 1 0 0
ROOM ADD bad_ehp 1 10000 1 1 0 0
ROOM ADD bad_eatk 1 1 1000 1 0 0
ROOM ADD bad_gold 1 1 1 10000 0 0
ROOM ADD bad_key 1 1 1 1 2 0
ROOM ADD bad_hidden 1 1 1 1 0 -1
ROOM LINK lo hi
QUERY lo
MOVE lo
FIGHT
MOVE hi
QUERY hi
QUERY TOP 5
STATS
""")

    add("13_edge_zero_neg_extremes", "boundary", "Zero stats, negative scores and minimum damage.",
        """
INIT 3 1 0 0
ROOM ADD z 1 1 1 0 0 0
MOVE z
FIGHT
QUERY STATE
ROOM ADD neg 1 50 0 0 0 0
ROOM LINK z neg
MOVE neg
QUERY neg
QUERY TOP 3
STATS
""")

    add("14_edge_single_and_ties", "boundary", "Single-room limits and full score ties.",
        """
INIT 40 10 5 1
ROOM ADD a1 1 0 0 10 0 0
ROOM ADD b2 1 0 0 10 0 0
ROOM ADD c3 1 0 0 10 0 0
QUERY TOP 2
QUERY TOP 99
QUERY ALL
MOVE a1
STATS
QUERY TOP 1
""")

    add("15_cf_early_exits", "control_flow", "Guard clauses before INIT and dead-hero short circuits.",
        """
QUERY STATE
ROOM ADD a 1 1 1 1 0 0
MOVE a
FIGHT
STATS
UNDO 1
INIT 5 5 5 5
ROOM ADD b 1 0 0 1 0 0
MOVE b
QUIT
ROOM ADD ignored 1 1 1 1 0 0
""")

    add("16_cf_loop_continue_break", "control_flow", "Long combat loop, undo break and locked-door retry.",
        """
INIT 5 1 999 0
ROOM ADD tank 1 9999 999 0 0 0
MOVE tank
FIGHT
UNDO 1
ROOM SET tank ehp 3
FIGHT
QUERY STATE
ROOM ADD h 1 0 0 0 1 0
MOVE h
ROOM ADD lock 1 0 0 0 0 1
ROOM ADD path 1 0 0 0 1 0
ROOM LINK h lock
MOVE lock
MOVE h
MOVE lock
QUERY lock
QUIT
""")

    add("17_err_syntax_args", "error_handling", "Malformed arities, tokens and ranges.",
        """
INIT 50
INIT a b c d
INIT 50 10 2 1 extra
ROOM
ROOM FROB a
ROOM ADD
ROOM ADD bad_id! 1 1 1 1 0 0
ROOM ADD ok 1 x 1 1 0 0
ROOM ADD ok 1 1 1 1 0 0
ROOM SET ok weird 5
ROOM SET ok depth -1
ROOM SET ok gold 10000
ROOM LINK ok nowhere
QUERY TOP
QUERY TOP 0
QUERY TOP -2
QUERY TOP abc
QUERY missing
QUERY bad!id
MOVE
MOVE nowhere
FIGHT extra
UNDO 0
UNDO abc
UNDO 1 2
STATS x
QUIT x
""")

    add("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery.",
        """
INIT 40 8 3 0
ROOM ADD dup 1 0 0 5 0 0
ROOM ADD dup 1 0 0 5 0 0
ROOM LINK dup nope
ROOM ADD solo 1 5 1 0 0 0
ROOM LINK solo solo
ROOM DEL nope
MOVE nope
MOVE dup
ROOM DEL dup
UNDO 1
MOVE solo
FIGHT
ROOM SET solo ehp 100
FIGHT
UNDO 2
QUERY STATE
INIT 10 2 1 0
ROOM ADD fresh 1 0 0 3 0 0
MOVE fresh
QUERY STATE
""")

    add("19_stress_scale", "stress", "Scale run with hundreds of rooms, fights and queries.",
        stress_scale())

    add("20_stress_adversarial_churn", "stress", "Adversarial churn across add/update/delete/undo.",
        stress_churn())

    add("21_func_history_overflow", "functional", "History cap drops the oldest snapshots.",
        """
INIT 10 1 0 0
""" + "\n".join("ROOM ADD a%03d 1 0 0 %d 0 0" % (i, i % 7) for i in range(130)) + """
UNDO 200
QUERY ALL
QUERY STATE
STATS
""")

    add("22_edge_capacity_limits", "boundary", "Room count, link degree and history caps.",
        capacity_case())


def stress_scale():
    rng = random.Random(2026)
    lines = ["INIT 5000 40 6 3"]
    count = 60
    for i in range(count):
        rid = "s%02d" % i
        depth = 1 + (i % 9)
        ehp = (i * 7) % 180
        eatk = i % 25
        gold = (i * 13) % 90
        key = 1 if i % 11 == 0 else 0
        hidden = 0 if i % 23 else 1
        lines.append("ROOM ADD %s %d %d %d %d %d %d" % (rid, depth, ehp, eatk, gold, key, hidden))
    for i in range(1, count):
        lines.append("ROOM LINK s%02d s%02d" % (i - 1, i))
    for i in range(count):
        rid = "s%02d" % i
        lines.append("MOVE " + rid)
        lines.append("QUERY " + rid)
        if (i * 7) % 180 > 0:
            lines.append("FIGHT")
        lines.append("QUERY STATE")
        if i % 4 == 0:
            lines.append("STATS")
        if i % 5 == 0:
            lines.append("UNDO 1")
            lines.append("MOVE " + rid)
            lines.append("FIGHT")
    for step in range(220):
        pick = rng.randint(0, 4)
        rid = "s%02d" % rng.randint(0, count - 1)
        if pick == 0:
            lines.append("QUERY TOP %d" % rng.randint(1, 12))
        elif pick == 1:
            lines.append("ROOM SET %s gold %d" % (rid, rng.randint(0, 200)))
        elif pick == 2:
            lines.append("UNDO 1")
        elif pick == 3:
            lines.append("QUERY STATS")
        else:
            lines.append("QUERY " + rid)
    lines.append("QUERY ALL")
    lines.append("STATS")
    return "\n".join(lines)


def stress_churn():
    rng = random.Random(777)
    lines = ["INIT 900 15 5 2"]
    live = []
    for i in range(40):
        rid = "c%02d" % i
        live.append(rid)
        depth = 1 + (i % 6)
        ehp = (i * 11) % 120
        eatk = i % 18
        gold = (i * 17) % 70
        key = i % 9 == 0
        hidden = i % 13 == 0
        lines.append("ROOM ADD %s %d %d %d %d %d %d" % (rid, depth, ehp, eatk, gold, int(key), int(hidden)))
    for i in range(1, 40):
        lines.append("ROOM LINK c%02d c%02d" % (i - 1, i))
    for i in range(1, 40, 3):
        lines.append("ROOM LINK c%02d c%02d" % (i - 1, i))
    for step in range(420):
        pick = rng.randint(0, 7)
        rid = live[rng.randint(0, len(live) - 1)] if live else "c00"
        if pick == 0:
            lines.append("MOVE " + rid)
        elif pick == 1:
            lines.append("FIGHT")
        elif pick == 2:
            field = ["gold", "ehp", "eatk", "depth", "key", "hidden"][step % 6]
            if field == "depth":
                value = rng.randint(1, 9)
            elif field == "eatk":
                value = rng.randint(0, 40)
            elif field in ("key", "hidden"):
                value = rng.randint(0, 1)
            else:
                value = rng.randint(0, 300)
            lines.append("ROOM SET %s %s %d" % (rid, field, value))
        elif pick == 3:
            lines.append("UNDO %d" % rng.choice([1, 1, 1, 2, 3]))
        elif pick == 4:
            lines.append("ROOM DEL " + rid)
            if rid in live and len(live) > 1:
                live.remove(rid)
        elif pick == 5:
            new_id = "n%02d" % step
            live.append(new_id)
            lines.append("ROOM ADD %s %d %d %d %d %d %d" % (
                new_id, 1 + step % 9, step % 90, step % 20, step % 50, step % 2, 0))
        elif pick == 6:
            lines.append("QUERY " + rid)
        else:
            lines.append("QUERY TOP %d" % rng.randint(1, 8))
    lines.append("QUERY ALL")
    lines.append("STATS")
    return "\n".join(lines)


def capacity_case():
    lines = ["INIT 20 4 1 0"]
    for i in range(128):
        lines.append("ROOM ADD r%03d 1 0 0 %d 0 0" % (i, i % 5))
    lines.append("ROOM ADD r128 1 0 0 0 0 0")
    for i in range(1, 17):
        lines.append("ROOM LINK r000 r%03d" % i)
    lines.append("ROOM LINK r000 r017")
    lines.append("ROOM LINK r000 r000")
    for i in range(130):
        lines.append("ROOM SET r001 gold %d" % (i % 9))
    lines.append("UNDO 200")
    lines.append("QUERY r000")
    lines.append("QUERY STATE")
    lines.append("STATS")
    return "\n".join(lines)


def main():
    build_cases()
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    manifest_cases = []
    for item in CASES:
        in_name = item["id"] + ".in"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(item["body"])
        manifest_cases.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    total_lines = 0
    for item in CASES:
        total_lines += len(item["body"].splitlines())
    print("generated %d cases, %d input lines" % (len(CASES), total_lines))


if __name__ == "__main__":
    main()
