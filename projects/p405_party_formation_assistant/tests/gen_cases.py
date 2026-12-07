"""Generate deterministic semantic-preservation cases for the party CLI."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
TASK = "p405_party_formation_assistant"
CLASSES = ["tank", "healer", "dps", "mage", "rogue", "support"]
CASES_LIST = []


def add(cid, name, cls, power, synergy):
    return "ADD %d %s %s %d %d" % (cid, name, cls, power, synergy)


def emit(case_id, tag, lines, description):
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        text = "\n".join(lines)
        if lines:
            text += "\n"
        handle.write(text)
    CASES_LIST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 4000 if tag == "stress" else 2000,
        "description": description,
    })


def build_fixed():
    emit("01_smoke_basic", "smoke", [
        "INIT",
        add(1, "Aria", "tank", 80, 40),
        add(2, "Bran", "healer", 60, 50),
        add(3, "Cade", "dps", 90, 30),
        "TOP 5",
        "EVAL",
        "QUIT",
    ], "Basic initialization, roster adds, ranking and party evaluation.")

    emit("02_smoke_workflow", "smoke", [
        "INIT",
        add(1, "Aria", "tank", 80, 40),
        add(2, "Bran", "healer", 60, 50),
        add(3, "Cade", "dps", 90, 30),
        add(4, "Dusk", "mage", 70, 60),
        "FORM 2",
        "EVAL",
        "QUERY PARTY",
        "STATS",
        "UNDO",
        "EVAL",
    ], "Formation, evaluation, query, stats and rollback in one workflow.")

    emit("03_func_crud", "functional", [
        "INIT",
        add(10, "Rook", "tank", 120, 30),
        add(11, "Luma", "healer", 95, 65),
        add(12, "Vex", "rogue", 140, 20),
        "DEL 11",
        "TOP 3",
        add(11, "Luma", "support", 95, 65),
        "SET 12 150 35",
        "DEL 11",
        "DEL 11",
        "TOP 3",
        "QUERY CLASS support",
    ], "Create, delete, re-add, update and missing-id behaviour.")

    emit("04_func_form_basic", "functional", [
        "INIT",
        add(1, "Aria", "tank", 80, 40),
        add(2, "Bran", "healer", 60, 50),
        add(3, "Cade", "dps", 90, 30),
        add(4, "Dusk", "mage", 70, 60),
        add(5, "Echo", "rogue", 85, 25),
        add(6, "Faye", "support", 55, 70),
        "FORM 1",
        "EVAL",
        "FORM 4",
        "EVAL",
        "FORM 8",
        "EVAL",
    ], "Formation at several sizes with role and synergy bonuses.")

    emit("05_func_form_tiebreak", "functional", [
        "INIT",
        add(9, "Nine", "dps", 50, 10),
        add(3, "Three", "dps", 50, 10),
        add(7, "Seven", "dps", 50, 10),
        add(1, "One", "dps", 50, 10),
        add(5, "Five", "dps", 50, 10),
        "FORM 2",
        "FORM 3",
        "FORM 5",
        "TOP 3",
    ], "Equal power, synergy and class exercise id tie-breaking.")

    emit("06_func_undo_chain", "functional", [
        "INIT",
        add(1, "Aria", "tank", 80, 40),
        add(2, "Bran", "healer", 60, 50),
        add(3, "Cade", "dps", 90, 30),
        "FORM 2",
        "SET 3 200 90",
        "DEL 2",
        "FORM 3",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "EVAL",
    ], "Deep undo chain replays inverse roster and party states.")

    emit("07_func_query_filter", "functional", [
        "INIT",
        add(1, "Aria", "tank", 80, 40),
        add(2, "Bran", "healer", 60, 50),
        add(3, "Cade", "dps", 90, 30),
        add(4, "Dusk", "mage", 70, 60),
        add(5, "Echo", "rogue", 85, 25),
        add(6, "Frost", "mage", 70, 55),
        "QUERY CLASS mage",
        "QUERY CLASS tank",
        "QUERY CLASS support",
        "FORM 3",
        "QUERY PARTY",
        "DEL 4",
        "QUERY PARTY",
    ], "Class filtering order, empty filters and party membership after delete.")

    emit("08_func_top_ties", "functional", [
        "INIT",
        add(1, "Alpha", "dps", 90, 10),
        add(2, "Beta", "tank", 90, 30),
        add(3, "Gamma", "mage", 90, 30),
        add(4, "Delta", "healer", 70, 99),
        add(5, "Epsilon", "rogue", 90, 5),
        "TOP 0",
        "TOP 3",
        "TOP 100",
        "TOP -2",
    ], "Top-k ranking with power and synergy ties resolved by id.")

    emit("09_func_stats_math", "functional", [
        "INIT",
        "STATS",
        add(1, "A", "tank", 1, 0),
        add(2, "B", "healer", 2, 0),
        add(3, "C", "dps", 10, 0),
        add(4, "D", "mage", 11, 0),
        "STATS",
        "SET 4 100 5",
        "STATS",
        add(5, "E", "support", 100, 5),
        "STATS",
    ], "Integer mean floor, min/max and distinct-class aggregates.")

    emit("10_func_cross_state", "functional", [
        "INIT",
        add(1, "Aria", "tank", 80, 40),
        add(2, "Bran", "healer", 60, 50),
        add(3, "Cade", "dps", 90, 30),
        add(4, "Dusk", "mage", 70, 60),
        "FORM 3",
        "DEL 4",
        "EVAL",
        add(5, "Nova", "mage", 99, 80),
        "FORM 3",
        "EVAL",
        "UNDO",
        "EVAL",
        "QUERY PARTY",
    ], "Formation reacts to delete, stronger re-add and undo of a formation.")

    emit("11_edge_empty", "boundary", ["", "   ", "\t", ""],
         "Whitespace-only stdin produces no output and exits cleanly.")

    emit("12_edge_thresholds", "boundary", [
        "INIT",
        add(1, "Zero", "tank", 0, 0),
        add(9999, "Max", "healer", 999, 999),
        add(2, "Mid", "dps", 500, 500),
        "FORM 1",
        "FORM 8",
        "SET 1 999 0",
        "SET 9999 0 999",
        "TOP 999",
        "STATS",
    ], "Minimum and maximum ids, stats, party sizes and top-k bounds.")

    emit("13_edge_zero_neg_extremes", "boundary", [
        "INIT",
        "ADD 0 Zero tank 10 10",
        add(-1, "Neg", "tank", 10, 10),
        add(3, "BadPower", "tank", -1, 10),
        add(4, "BadSyn", "tank", 10, 1000),
        add(5, "Huge", "tank", 1234567890123, 10),
        add(6, "Ok", "tank", 0, 999),
        "SET 6 -5 0",
        "SET 6 999999 0",
        "TOP 3",
        "STATS",
    ], "Zero and negative identifiers, out-of-range stats and huge integers.")

    emit("14_edge_single_and_ties", "boundary", [
        "INIT",
        add(42, "Solo", "dps", 0, 0),
        "FORM 8",
        "EVAL",
        "TOP 5",
        "SET 42 0 0",
        "UNDO",
        "EVAL",
        add(43, "Twin", "dps", 0, 0),
        "FORM 2",
        "TOP 2",
    ], "Single low-stat member, zero ties and a repeated no-op update.")

    emit("15_cf_early_exits", "control_flow", [
        "INIT",
        add(1, "Aria", "tank", 80, 40),
        "TOP",
        "QUERY CLASS",
        "BOGUS 1 2",
        "FORM 0",
        "TOP 1",
        "QUIT",
        add(2, "Ignored", "healer", 99, 99),
        "STATS",
    ], "Guard clauses, malformed guards, then QUIT stops later commands.")

    emit("16_cf_loop_continue_break", "control_flow", [
        "INIT",
    ] + [add(i, "Unit%d" % i, CLASSES[i % 6], (i * 37) % 200, (i * 53) % 200)
         for i in range(1, 13)] + [
        "FORM 2",
        "QUERY CLASS tank",
        "FORM 3",
        "QUERY CLASS healer",
        "FORM 4",
        "QUERY CLASS dps",
        "TOP 6",
        "FORM 6",
        "QUERY PARTY",
        "DEL 1",
        "EVAL",
    ], "Repeated scans, class sweeps and continuing after a delete.")

    emit("17_err_syntax_args", "error_handling", [
        "INIT",
        "ADD",
        "ADD 1 OnlyName tank 10",
        "ADD x Name tank 10 10",
        "ADD 2 Bad!Name tank 10 10",
        "ADD 3 Name wizard 10 10",
        "ADD 4 Name TANK 10 10",
        "SET 4 10",
        "SET x 10 10",
        "FORM",
        "FORM two",
        "QUERY CLASS wizard",
        "QUERY",
        "TOP x",
        "INIT extra",
        "EVAL extra",
        add(1, "Good", "tank", 50, 50),
        "FORM 2",
        "EVAL",
    ], "Syntax, arity, type, class and range errors followed by recovery.")

    emit("18_err_domain_recovery", "error_handling", [
        "INIT",
        add(7, "Rook", "tank", 70, 20),
        add(7, "Rook", "tank", 70, 20),
        "SET 8 10 10",
        "DEL 8",
        "FORM 0",
        "FORM 9",
        "UNDO",
        "UNDO",
        "TOP 2",
        add(8, "Luma", "healer", 60, 40),
        "FORM 2",
        "EVAL",
        "UNDO",
        "ADD 9 Ghost dps",
        "STATS",
    ], "Duplicate and missing ids, invalid sizes, undo empty and recovery.")

    emit("19_cf_quit_without_init", "control_flow", [
        add(1, "Aria", "tank", 80, 40),
        "QUERY PARTY",
        "TOP 1",
        "QUIT",
    ], "Commands operate before INIT and QUIT terminates immediately.")


def build_stress():
    rng = random.Random(2026)
    lines = ["INIT"]
    roster = set()
    next_id = 1
    for _ in range(80):
        cls = CLASSES[rng.randrange(len(CLASSES))]
        lines.append(add(next_id, "U%d" % next_id, cls,
                         rng.randrange(0, 1000), rng.randrange(0, 1000)))
        roster.add(next_id)
        next_id += 1
    for _ in range(560):
        roll = rng.random()
        if roll < 0.34:
            cls = CLASSES[rng.randrange(len(CLASSES))]
            lines.append(add(next_id, "U%d" % next_id, cls,
                             rng.randrange(0, 1000), rng.randrange(0, 1000)))
            roster.add(next_id)
            next_id += 1
        elif roll < 0.44 and roster:
            cid = rng.choice(sorted(roster))
            lines.append("SET %d %d %d" % (cid, rng.randrange(0, 1000), rng.randrange(0, 1000)))
        elif roll < 0.51 and roster:
            cid = rng.choice(sorted(roster))
            roster.discard(cid)
            lines.append("DEL %d" % cid)
        elif roll < 0.61:
            lines.append("FORM %d" % rng.randrange(1, 9))
        elif roll < 0.69:
            lines.append("EVAL")
        elif roll < 0.77:
            lines.append("QUERY CLASS " + CLASSES[rng.randrange(len(CLASSES))])
        elif roll < 0.85:
            lines.append("TOP %d" % rng.randrange(0, 12))
        elif roll < 0.92:
            lines.append("STATS")
        elif roll < 0.97:
            lines.append("UNDO")
        else:
            lines.append("ADD %d Bad_%d wizard 5 5" % (next_id, next_id))
            next_id += 1
    lines.append("STATS")
    lines.append("TOP 10")
    emit("19_stress_scale", "stress", lines,
         "650 deterministic mixed commands over a growing roster.")

    rng = random.Random(2026)
    lines = ["INIT"]
    for i in range(1, 13):
        lines.append(add(i, "C%d" % i, CLASSES[i % 6], i * 11, i * 7))
    for step in range(430):
        roll = rng.random()
        cid = rng.randrange(1, 45)
        if roll < 0.28:
            lines.append(add(cid, "C%d" % cid, CLASSES[cid % 6],
                             rng.randrange(0, 400), rng.randrange(0, 400)))
        elif roll < 0.40:
            lines.append("SET %d %d %d" % (cid, rng.randrange(0, 400), rng.randrange(0, 400)))
        elif roll < 0.50:
            lines.append("DEL %d" % cid)
        elif roll < 0.62:
            lines.append("FORM %d" % rng.randrange(0, 10))
        elif roll < 0.72:
            lines.append("UNDO")
        elif roll < 0.80:
            lines.append("QUERY CLASS " + CLASSES[rng.randrange(len(CLASSES))])
        elif roll < 0.88:
            lines.append("QUERY PARTY")
        elif roll < 0.95:
            lines.append("EVAL")
        else:
            lines.append("TOP %d" % rng.randrange(0, 8))
    lines.append("STATS")
    emit("20_stress_adversarial_churn", "stress", lines,
         "Adversarial add/delete/undo churn with replayed ids and errors.")


def main():
    os.makedirs(CASES, exist_ok=True)
    build_fixed()
    build_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES_LIST))


if __name__ == "__main__":
    main()
