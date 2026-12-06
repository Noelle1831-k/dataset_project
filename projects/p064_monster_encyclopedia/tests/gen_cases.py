"""Generate the deterministic semantic-preservation case corpus (22 cases)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")

CASES = []


def emit(cid, tag, lines, description):
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    path = os.path.join(CASE_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_cases():
    emit("01_smoke_basic", "smoke", [
        "ADD 1 Goblin fire 2 120 30 15 40 ice",
        "ADD 2 Slime water 1 60 10 5 12 fire",
        "QUERY 1",
        "QUERY 2",
        "STATS",
        "STATS fire",
    ], "Two adds, detail lookups and global/family stat lines.")
    emit("02_smoke_workflow", "smoke", [
        "ADD 10 Drake fire 5 400 120 80 210 ice",
        "ADD 11 Wisp air 3 90 45 20 65 earth",
        "ADD 12 Golem earth 7 800 90 300 480 water",
        "QUERY 10",
        "UPDATE 10 hp 500",
        "DEFEAT 10",
        "SEARCH fire 1 9 reward 5",
        "STATS",
        "UNDO",
        "STATS",
    ], "Add, update, defeat, search, undo and re-stat in one session.")


def functional_cases():
    emit("03_func_add_query", "functional", [
        "ADD 21 Imp shadow 2 90 25 12 35 light",
        "ADD 22 Sprite light 2 80 20 10 30 shadow",
        "ADD 23 Troll earth 4 320 70 60 120 fire",
        "QUERY 21",
        "QUERY 22",
        "QUERY 23",
        "QUERY 24",
        "STATS",
    ], "Insert three archetypes and read each detail record back.")
    emit("04_func_update_fields", "functional", [
        "ADD 30 Wisp air 3 90 45 20 65 earth",
        "QUERY 30",
        "UPDATE 30 name WispKing",
        "UPDATE 30 family light",
        "UPDATE 30 tier 9",
        "UPDATE 30 hp 777",
        "UPDATE 30 atk 99",
        "UPDATE 30 def 88",
        "UPDATE 30 reward 555",
        "UPDATE 30 weakness stone",
        "QUERY 30",
        "UPDATE 30 tier 11",
        "UPDATE 30 reward -3",
        "QUERY 30",
    ], "Every update field is exercised, including rejected values.")
    emit("05_func_defeat_ledger", "functional", [
        "ADD 41 Orc fire 3 200 50 30 44 ice",
        "ADD 42 Naga water 4 260 60 40 90 earth",
        "ADD 43 Bat air 1 40 12 4 9 stone",
        "DEFEAT 41",
        "DEFEAT 42",
        "DEFEAT 41",
        "DEFEAT 43",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "UNDO",
        "STATS",
    ], "Reward ledger accumulates once per monster and unwinds on undo.")
    emit("06_func_search_filters", "functional", [
        "ADD 51 Cub fire 1 50 10 5 8 ice",
        "ADD 52 Hound fire 3 140 35 18 26 ice",
        "ADD 53 Hound fire 6 480 110 70 130 ice",
        "ADD 54 Priest water 6 300 40 90 150 fire",
        "ADD 55 Titan earth 10 9999 999 999 2000 water",
        "SEARCH fire 1 10 id 0",
        "SEARCH fire 3 6 threat 5",
        "SEARCH * 6 10 reward 2",
        "SEARCH water 1 10 name 0",
        "SEARCH shadow 1 10 threat 5",
        "SEARCH * 1 10 id 0",
    ], "Family, tier range and limit predicates over the full store.")
    emit("07_func_sort_tiebreaks", "functional", [
        "ADD 61 Aaa fire 1 100 10 10 50 ice",
        "ADD 62 Bbb water 1 100 10 10 50 ice",
        "ADD 63 Ccc air 1 100 10 10 50 ice",
        "ADD 64 Ddd earth 1 100 10 10 50 ice",
        "ADD 65 Eee light 2 100 10 10 50 ice",
        "SEARCH * 1 10 threat 0",
        "SEARCH * 1 10 reward 0",
        "SEARCH * 1 10 name 3",
        "SEARCH * 1 10 tier 0",
        "SEARCH * 1 10 id 0",
        "STATS",
    ], "Equal threats and rewards force explicit id and name tie-breaks.")
    emit("08_func_undo_chain", "functional", [
        "ADD 71 Ghost shadow 5 300 80 55 140 light",
        "UPDATE 71 hp 350",
        "DEFEAT 71",
        "QUERY 71",
        "UNDO",
        "QUERY 71",
        "UNDO",
        "QUERY 71",
        "UNDO",
        "QUERY 71",
        "UNDO",
        "STATS",
    ], "Four-step mutation chain replayed backwards, one snapshot at a time.")
    emit("09_func_stats_aggregates", "functional", [
        "ADD 81 Fireling fire 2 100 10 10 5 ice",
        "ADD 82 Droplet water 1 1 0 0 3 fire",
        "ADD 83 Fireling fire 3 55 5 5 7 ice",
        "ADD 84 Droplet water 3 55 5 5 7 ice",
        "ADD 85 Shade shadow 4 19 7 1 11 light",
        "STATS",
        "STATS fire",
        "STATS water",
        "STATS shadow",
        "STATS void",
        "DEFEAT 81",
        "DEFEAT 83",
        "STATS",
        "STATS fire",
    ], "Floor mean, lower median, extremes and dominant-family ties.")
    emit("10_func_cross_state", "functional", [
        "ADD 91 Wolf ice 4 260 60 35 80 fire",
        "DEFEAT 91",
        "UPDATE 91 reward 200",
        "STATS",
        "QUERY 91",
        "UNDO",
        "UNDO",
        "STATS",
        "QUERY 91",
        "SEARCH ice 1 10 reward 5",
    ], "Defeat ledger, reward edit and undo interact across commands.")


def boundary_cases():
    emit("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "",
    ], "Whitespace-only stdin produces no output and exits cleanly.")
    emit("12_edge_thresholds", "boundary", [
        "ADD 1 T1 fire 1 1 0 0 0 ice",
        "ADD 2 T10 water 10 99999 9999 9999 9999 fire",
        "QUERY 1",
        "QUERY 2",
        "SEARCH * 1 1 id 0",
        "SEARCH * 10 10 threat 200",
        "SEARCH * 1 10 id 200",
        "ADD 3 Bad fire 0 1 0 0 0 ice",
        "ADD 4 Bad fire 11 1 0 0 0 ice",
        "ADD 5 Bad fire 1 0 0 0 0 ice",
        "ADD 6 Bad fire 1 100000 0 0 0 ice",
        "QUERY 9999",
    ], "Inclusive tier/hp limits, limit 0 versus 200, and just-outside rejects.")
    emit("13_edge_zero_neg_extremes", "boundary", [
        "ADD 1 Zero fire 1 1 0 0 0 ice",
        "QUERY 1",
        "STATS",
        "ADD 2 Neg fire 1 -5 0 0 0 ice",
        "ADD 3 Neg fire 1 1 -5 0 0 ice",
        "ADD -1 Neg fire 1 1 0 0 0 ice",
        "ADD 0 Zero fire 1 1 0 0 0 ice",
        "ADD 10000 Big fire 1 1 0 0 0 ice",
        "ADD 1234567 Big fire 1 1 0 0 0 ice",
        "ADD abc Big fire 1 1 0 0 0 ice",
        "ADD 2 Ok water 10 99999 9999 9999 9999 none",
        "STATS",
    ], "Zero stat records, negative tokens, oversized ids and recovery.")
    emit("14_edge_single_and_ties", "boundary", [
        "ADD 1 Alpha fire 1 100 10 10 50 ice",
        "QUERY 1",
        "STATS",
        "STATS fire",
        "STATS none",
        "DEFEAT 1",
        "STATS",
        "UNDO",
        "STATS",
        "ADD 2 Beta fire 1 100 10 10 50 ice",
        "ADD 3 Gamma water 1 100 10 10 50 ice",
        "ADD 4 Alpha water 1 100 10 10 50 ice",
        "SEARCH * 1 10 threat 0",
        "SEARCH * 1 10 name 5",
        "STATS",
    ], "Singleton state plus identical threat, reward, name and family counts.")
    emit("21_edge_capacity_full", "boundary", [
    ] + ["ADD %d Mon%d %s %d %d %d %d %d ice" % (
        i, i, ("fire", "water", "air", "earth")[i % 4], (i % 10) + 1,
        10 + i, i % 50, i % 40, i % 30) for i in range(1, 206)] + [
        "STATS",
        "UNDO",
        "UNDO",
        "ADD 201 Late fire 1 10 1 1 1 ice",
        "ADD 202 Late water 1 10 1 1 1 ice",
        "ADD 203 Late air 1 10 1 1 1 ice",
        "STATS",
    ], "Capacity ceiling at 200 records, then undo frees exactly two slots.")


def control_flow_cases():
    emit("15_cf_early_exits", "control_flow", [
        "BOGUS",
        "ADD 1",
        "UPDATE 1",
        "DEFEAT",
        "QUERY",
        "SEARCH",
        "STATS x y",
        "ADD 1 Gob fire 2 100 20 10 30 ice",
        "QUERY 1",
        "QUIT",
        "ADD 2 ShouldNotAppear fire 1 1 1 1 1 ice",
        "QUERY 2",
    ], "Guard clauses reject malformed lines; QUIT stops before later commands.")
    emit("16_cf_loop_continue_break", "control_flow", [
        "ADD 31 A1 fire 1 10 1 1 1 ice",
        "ADD 32 A2 fire 2 20 2 2 2 ice",
        "ADD 33 A3 fire 3 30 3 3 3 ice",
        "ADD 34 B1 water 4 40 4 4 4 fire",
        "ADD 35 B2 water 5 50 5 5 5 fire",
        "ADD 36 B3 water 6 60 6 6 6 fire",
        "ADD 37 C1 air 7 70 7 7 7 stone",
        "ADD 38 C2 air 8 80 8 8 8 stone",
        "SEARCH * 1 10 id 1",
        "SEARCH * 1 10 id 3",
        "SEARCH * 2 5 threat 2",
        "",
        "SEARCH * 5 2 id 0",
        "SEARCH * 1 10 id 200",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "SEARCH * 1 10 id 0",
        "STATS",
    ], "Scan truncation, inverted ranges and repeated undo drain the stack.")
    emit("22_cf_undo_underflow", "control_flow", [
        "UNDO",
        "UNDO",
        "ADD 1 Solo fire 1 10 1 1 1 ice",
        "UNDO",
        "UNDO",
        "ADD 2 Solo fire 1 10 1 1 1 ice",
        "DEFEAT 2",
        "DEFEAT 2",
        "UNDO",
        "QUERY 2",
        "UNDO",
        "QUERY 2",
        "STATS",
    ], "Undo on empty history, double defeat and full unwind recovery.")


def error_cases():
    emit("17_err_syntax_args", "error_handling", [
        "ADD 1 Gob fire 1 10 1 1 1",
        "ADD 1 Gob fire 1 10 1 1 1 ice extra",
        "ADD bad Gob fire 1 10 1 1 1 ice",
        "ADD 1 Go@b fire 1 10 1 1 1 ice",
        "ADD 1 Gob fi#re 1 10 1 1 1 ice",
        "UPDATE 1",
        "UPDATE 1 tier",
        "UPDATE 1 power 5",
        "UPDATE 1 name 10",
        "DEFEAT 1 2",
        "QUERY",
        "QUERY a",
        "SEARCH * 1 10 threat",
        "SEARCH * 1 10 bogus 5",
        "STATS a b",
        "ADD 1 Gob fire 1 10 1 1 1 ice",
        "QUERY 1",
    ], "Arity, token shape, field name and sort-mode failures then recovery.")
    emit("18_err_domain_recovery", "error_handling", [
        "ADD 0 Zero fire 1 10 1 1 1 ice",
        "ADD 10000 Big fire 1 10 1 1 1 ice",
        "ADD 1 Ok fire 0 10 1 1 1 ice",
        "ADD 1 Ok fire 11 10 1 1 1 ice",
        "ADD 1 Ok fire 1 0 1 1 1 ice",
        "ADD 1 Ok fire 1 10 10000 1 1 ice",
        "ADD 1 Ok fire 1 10 1 10000 1 ice",
        "ADD 1 Ok fire 1 10 1 1 10000 ice",
        "ADD 1 Ok fire 5 500 50 40 60 ice",
        "UPDATE 1 tier 0",
        "UPDATE 1 hp 0",
        "UPDATE 1 atk 10000",
        "UPDATE 1 reward 10000",
        "SEARCH * 0 10 id 0",
        "SEARCH * 1 10 id 201",
        "SEARCH * 6 4 id 0",
        "QUERY 1",
        "STATS",
    ], "Every numeric domain boundary rejects before a valid tail recovers.")


def stress_scale():
    rng = random.Random(2026)
    families = ["fire", "water", "air", "earth", "shadow", "light"]
    names = ["Grub", "Fang", "Moth", "Kite", "Rook", "Sable", "Husk", "Dune"]
    lines = []
    for mid in range(1, 151):
        tier = rng.randint(1, 10)
        hp = rng.randint(1, 99999)
        atk = rng.randint(0, 9999)
        dfn = rng.randint(0, 9999)
        reward = rng.randint(0, 9999)
        family = families[rng.randrange(len(families))]
        name = names[rng.randrange(len(names))]
        lines.append("ADD %d %s%d %s %d %d %d %d %d ice" % (
            mid, name, mid, family, tier, hp, atk, dfn, reward))
    fields = ["name", "family", "tier", "hp", "atk", "def", "reward", "weakness"]
    for step in range(450):
        bucket = rng.randrange(100)
        mid = rng.randint(1, 160)
        if bucket < 28:
            lines.append("QUERY %d" % mid)
        elif bucket < 58:
            field = fields[rng.randrange(len(fields))]
            if field == "name":
                value = "%s%d" % (names[rng.randrange(len(names))], rng.randrange(90))
            elif field == "family":
                value = families[rng.randrange(len(families))]
            elif field == "weakness":
                value = families[rng.randrange(len(families))]
            elif field == "tier":
                value = str(rng.randint(1, 10))
            elif field == "hp":
                value = str(rng.randint(1, 99999))
            else:
                value = str(rng.randint(0, 9999))
            lines.append("UPDATE %d %s %s" % (mid, field, value))
        elif bucket < 74:
            lines.append("DEFEAT %d" % mid)
        elif bucket < 86:
            family = families[rng.randrange(len(families))]
            low = rng.randint(1, 6)
            high = rng.randint(low, 10)
            sort = ["threat", "reward", "tier", "name", "id"][rng.randrange(5)]
            limit = rng.choice([0, 1, 2, 5, 20, 200])
            lines.append("SEARCH %s %d %d %s %d" % (family, low, high, sort, limit))
        elif bucket < 94:
            if rng.randrange(2) == 0:
                lines.append("STATS")
            else:
                lines.append("STATS %s" % families[rng.randrange(len(families))])
        else:
            lines.append("UNDO")
    return lines


def stress_churn():
    rng = random.Random(2027)
    families = ["fire", "water", "air", "earth", "shadow", "light"]
    lines = []
    for mid in range(1, 61):
        lines.append("ADD %d Base%d %s %d %d %d %d %d ice" % (
            mid, mid, families[mid % 6], (mid % 10) + 1, 50 + mid,
            mid % 60, mid % 30, mid % 40))
    junk = ["NOPE", "ADD", "ADD 99999 Bad fire 1 1 1 1 1 ice",
            "ADD 3 Dup fire 1 1 1 1 1 ice", "QUERY 0", "UPDATE 9999 hp 5",
            "DEFEAT 9999", "SEARCH * 9 2 id 0", "UNDO"]
    for step in range(700):
        bucket = rng.randrange(100)
        if bucket < 22:
            mid = rng.randint(1, 260)
            lines.append("ADD %d Churn%d %s %d %d %d %d %d %s" % (
                mid, step, families[rng.randrange(6)], rng.randint(1, 10),
                rng.randint(1, 10000), rng.randint(0, 900), rng.randint(0, 700),
                rng.randint(0, 900), families[rng.randrange(6)]))
        elif bucket < 42:
            mid = rng.randint(1, 260)
            field = ["hp", "atk", "def", "reward", "tier", "name", "family", "weakness"][rng.randrange(8)]
            if field == "name":
                value = "N%d" % rng.randrange(400)
            elif field in ("family", "weakness"):
                value = families[rng.randrange(6)]
            elif field == "tier":
                value = str(rng.randint(1, 10))
            elif field == "hp":
                value = str(rng.randint(1, 100000))
            else:
                value = str(rng.randint(0, 10000))
            lines.append("UPDATE %d %s %s" % (mid, field, value))
        elif bucket < 58:
            lines.append("DEFEAT %d" % rng.randint(1, 260))
        elif bucket < 72:
            lines.append("QUERY %d" % rng.randint(1, 260))
        elif bucket < 84:
            family = rng.choice(["*", "fire", "water", "shadow"])
            low = rng.randint(1, 5)
            high = rng.randint(low, 10)
            sort = ["threat", "reward", "tier", "name", "id"][rng.randrange(5)]
            lines.append("SEARCH %s %d %d %s %d" % (family, low, high, sort, rng.choice([0, 1, 4, 50])))
        elif bucket < 92:
            lines.append("STATS" if rng.randrange(3) else "STATS fire")
        elif bucket < 97:
            lines.append("UNDO")
        else:
            lines.append(junk[rng.randrange(len(junk))])
    lines.append("STATS")
    lines.append("SEARCH * 1 10 threat 10")
    return lines


def write_manifest():
    payload = {
        "schema_version": "2.0",
        "task_id": "p064_monster_encyclopedia",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(payload, handle, indent=2)
        handle.write("\n")


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    emit("19_stress_scale", "stress", stress_scale(),
         "150 seeded records plus 450 mixed queries, updates, defeats and searches.")
    emit("20_stress_adversarial_churn", "stress", stress_churn(),
         "700 interleaved adds, edits, defeats, undos and malformed junk commands.")
    write_manifest()
    print("cases=%d" % len(CASES))


if __name__ == "__main__":
    main()
