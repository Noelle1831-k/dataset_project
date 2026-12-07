"""Deterministic generator for the 24-case party formation suite."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
ROLES = ["TANK", "HEALER", "DPS", "CASTER", "SUPPORT"]
CASES = []


def add_case(cid, tag, desc, lines):
    if isinstance(lines, str):
        text = lines
    else:
        text = "\n".join(lines) + "\n"
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
        "text": text,
    })


def hero_block(pairs):
    lines = []
    for hid, role, atk, dfn, util, name in pairs:
        lines.append("ADD %s %s %d %d %d %s" % (hid, role, atk, dfn, util, name))
    return lines


BASE = [
    ("H1", "TANK", 80, 90, 20, "Aegis"),
    ("H2", "HEALER", 30, 40, 95, "Lumen"),
    ("H3", "DPS", 95, 30, 15, "Vex"),
    ("H4", "SUPPORT", 20, 50, 80, "Echo"),
    ("H5", "CASTER", 70, 25, 60, "Nova"),
]


def build_cases():
    add_case("01_smoke_basic", "smoke", "roster listing and aggregate stats", [
        "INIT"] + hero_block(BASE[:3]) + [
        "QUERY ALL", "STATS", "QUIT"])

    add_case("02_smoke_workflow", "smoke", "add, form, evaluate, rank, undo", [
        "INIT"] + hero_block(BASE[:4]) + [
        "FORM 3", "EVAL", "QUERY TOP 2 atk", "UNDO 1", "STATS", "QUIT"])

    add_case("03_func_add_query", "functional", "every add validation and listing mode", [
        "INIT"] + hero_block(BASE) + [
        "ADD H2 DPS 10 10 10 Clone", "ADD H6 TANK -5 10 10 Bad",
        "QUERY ID H2", "QUERY ID H5", "QUERY ROLE DPS", "QUERY ROLE CASTER",
        "QUERY ALL", "QUERY ID ZZ", "QUIT"])

    add_case("04_func_update", "functional", "update each field and observe the roster", [
        "INIT"] + hero_block(BASE[:4]) + [
        "UPD H1 atk 99", "UPD H2 defn 77", "UPD H3 util 66",
        "UPD H4 role CASTER", "UPD H1 name Rampart", "QUERY ALL",
        "UPD H1 total 5", "UPD H9 atk 5", "STATS", "EVAL", "QUIT"])

    add_case("05_func_delete", "functional", "delete shifts the id index", [
        "INIT"] + hero_block(BASE) + [
        "DEL H2", "QUERY ALL", "STATS", "DEL H2", "DEL H5",
        "QUERY TOP 2 total", "QUIT"])

    add_case("06_func_form_tie", "functional", "identical heroes force id tie-breaks", [
        "INIT",
        "ADD H1 TANK 50 50 50 Same", "ADD H2 TANK 50 50 50 Same",
        "ADD H3 TANK 50 50 50 Same", "ADD H4 TANK 50 50 50 Same",
        "ADD H5 TANK 50 50 50 Same",
        "FORM 2", "EVAL", "FORM 4", "EVAL", "QUERY TOP 3 atk", "QUIT"])

    add_case("07_func_synergy", "functional", "coverage bonus and duplicate penalty", [
        "INIT"] + hero_block([
        ("H1", "TANK", 40, 60, 10, "Bulwark"),
        ("H2", "HEALER", 20, 30, 70, "Mend"),
        ("H3", "DPS", 90, 20, 10, "Slash"),
        ("H4", "CASTER", 60, 15, 50, "Spark"),
        ("H5", "SUPPORT", 15, 40, 65, "Ward"),
        ("H6", "TANK", 45, 55, 12, "Second"),
        ("H7", "DPS", 85, 25, 12, "Blade")]) + [
        "FORM 4", "EVAL", "FORM 5", "EVAL", "FORM 3", "EVAL", "QUIT"])

    add_case("08_func_undo_chain", "functional", "stacked rollback replays prior rosters", [
        "INIT"] + hero_block(BASE[:3]) + [
        "UPD H1 atk 5", "DEL H2", "UNDO 2", "QUERY ALL",
        "UNDO 10", "STATS", "FORM 2", "UNDO 1", "QUIT"])

    add_case("09_func_range_top", "functional", "inclusive range scans and metric ranking", [
        "INIT",
        "ADD H1 TANK 0 0 0 Zero", "ADD H2 HEALER 50 50 0 Half",
        "ADD H3 DPS 75 75 0 Mid", "ADD H4 CASTER 100 100 0 Peak",
        "ADD H5 SUPPORT 333 333 333 Cap",
        "QUERY RANGE 100 200", "QUERY RANGE 0 0", "QUERY RANGE 200 100",
        "QUERY TOP 4 defn", "QUERY TOP 12 util", "QUERY TOP 3 total", "QUIT"])

    add_case("10_func_cross_state", "functional", "mutations invalidate the formed party", [
        "INIT"] + hero_block(BASE) + [
        "FORM 2", "EVAL", "ADD H6 DPS 40 40 40 Extra", "EVAL",
        "FORM 3", "EVAL", "DEL H1", "FORM 3", "EVAL", "QUIT"])

    add_case("11_edge_empty", "boundary", "whitespace-only input exits silently", "   \n\n\t\n  \n")

    add_case("12_edge_thresholds", "boundary", "stat and size threshold sweeps", [
        "INIT",
        "ADD L0 TANK 0 0 0 Zero", "ADD L999 TANK 999 999 999 Max",
        "ADD L1000 TANK 1000 0 0 Over", "ADD Lneg TANK -1 0 0 Neg",
        "FORM 0", "FORM 1", "FORM 5", "FORM 6", "FORM 2", "EVAL",
        "QUERY RANGE 2997 2997", "QUERY RANGE 0 0",
        "QUERY TOP 1 total", "UNDO 1", "UNDO 0", "STATS", "QUIT"])

    add_case("13_edge_zero_neg_extremes", "boundary", "signed parsing and long tokens", [
        "INIT",
        "ADD H1 TANK +5 -0 7 Signed", "ADD H2 DPS 999999 0 0 Huge",
        "ADD H3 TANK 0 0 0 ThisIdIsTooLongX",
        "ADD H4 TANK 0 0 0 ThisNameIsWayTooLong",
        "EDIT H1 atk 4", "FORM -1", "UNDO -3", "UPD H1 atk -1",
        "UPD H1 atk 12", "QUERY RANGE -5 10", "STATS", "QUIT"])

    add_case("14_edge_single_and_ties", "boundary", "one hero roster and equal metrics", [
        "INIT", "ADD S1 CASTER 7 7 7 Solo",
        "FORM 1", "EVAL", "FORM 2", "QUERY TOP 5 atk", "STATS",
        "ADD S2 CASTER 7 7 7 Twin", "QUERY TOP 5 total",
        "FORM 2", "EVAL", "QUIT"])

    add_case("15_cf_early_exits", "control_flow", "unknown verb then QUIT stops consumption", [
        "INIT", "BOGUS H1", "ADD H1 TANK 30 30 30 First",
        "", "   ", "QUERY ALL", "QUIT", "ADD H9 TANK 1 1 1 Ignored",
        "QUERY ALL"])

    add_case("16_cf_loop_continue_break", "control_flow", "blank lines, duplicate churn and undo sweeps", [
        "", "INIT", "   ", "ADD H1 DPS 10 20 30 One",
        "", "ADD H1 DPS 11 21 31 Dup", "ADD H2 HEALER 5 6 7 Two",
        "\t", "UNDO abc", "UNDO 0", "ADD H3 TANK 8 9 10 Three",
        "QUERY ALL", "", "UNDO 1", "UNDO 2", "STATS", "QUIT"])

    add_case("17_err_syntax_args", "error_handling", "wrong arity for every command verb", [
        "INIT", "ADD", "ADD H1", "ADD H1 TANK 1 2", "UPD H1 atk",
        "UPD H1", "DEL", "DEL H1 H2", "FORM", "FORM 1 2",
        "UNDO 1 2", "QUERY", "QUERY ALL x", "QUERY TOP 2", "QUERY RANGE 1",
        "STATS x", "EVAL 1", "INIT x", "QUIT"])

    add_case("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery", [
        "INIT", "ADD H1 WIZARD 10 10 10 Bad",
        "ADD H1 TANK 10 10 10 Okay", "ADD H1 TANK 11 11 11 Dup",
        "ADD H2 TANK x 1 1 Bad", "ADD H2 TANK 1000 1 1 Bad",
        "UPD H1 role WIZARD", "UPD H1 atk -4", "UPD H7 atk 4",
        "UPD H1 size 4", "QUERY ROLE WIZARD", "QUERY TOP 0 atk",
        "QUERY ID NOPE", "FORM 3", "QUERY ALL", "STATS", "QUIT"])

    add_case("19_stress_scale", "stress", "600+ mixed commands over a rolling roster", build_scale())

    add_case("20_stress_adversarial_churn", "stress", "interleaved add/update/delete/undo/form churn",
             build_churn())

    add_case("21_func_eval_invalidation", "functional", "EVAL requires a fresh FORM after edits", [
        "INIT"] + hero_block(BASE[:4]) + [
        "EVAL", "FORM 2", "EVAL", "UPD H4 util 99", "EVAL",
        "FORM 2", "EVAL", "DEL H2", "EVAL", "QUIT"])

    add_case("22_boundary_history_overflow", "boundary", "history window caps at 64 frames", [
        "INIT"] + hero_block(BASE[:2]) + [
        "UPD H1 atk %d" % i for i in range(70)] + [
        "UNDO 64", "STATS", "UNDO 100", "STATS", "QUIT"])

    add_case("23_error_unknown", "error_handling", "unknown or mistyped verbs never abort", [
        "INIT", "init", "Add H1 TANK 1 1 1 Low", "HELP", "FOO BAR",
        "QUERY ALL", "query all", "ADD H2 DPS 2 2 2 Two",
        "QUERY role DPS", "QUERY ALL", "STATS", "QUIT"])

    add_case("24_func_full_roster_sweep", "functional", "full roster swept for every party size", [
        "INIT"] + hero_block([
        ("H1", "TANK", 12, 88, 4, "A1"), ("H2", "HEALER", 3, 44, 71, "A2"),
        ("H3", "DPS", 91, 22, 9, "A3"), ("H4", "CASTER", 64, 18, 40, "A4"),
        ("H5", "SUPPORT", 11, 33, 58, "A5"), ("H6", "TANK", 21, 79, 8, "A6"),
        ("H7", "HEALER", 5, 41, 66, "A7"), ("H8", "DPS", 87, 25, 13, "A8"),
        ("H9", "CASTER", 58, 20, 44, "A9"), ("H10", "SUPPORT", 14, 36, 61, "A10"),
        ("H11", "DPS", 78, 29, 17, "A11"), ("H12", "HEALER", 6, 48, 69, "A12")]) + [
        "FORM %d" % k for k in range(1, 6)] + [
        "EVAL", "QUERY TOP 5 total", "STATS", "UNDO 3", "STATS", "QUIT"])


def build_scale():
    rng = random.Random(2026)
    lines = ["INIT"]
    live = []
    for i in range(1, 301):
        hid = "S%03d" % i
        while len(live) >= 10:
            lines.append("DEL " + live.pop(0))
        role = ROLES[rng.randrange(5)]
        lines.append("ADD %s %s %d %d %d Unit%d" % (
            hid, role, rng.randrange(1000), rng.randrange(1000), rng.randrange(1000), i))
        live.append(hid)
        if len(live) >= 3 and i % 7 == 0:
            lines.append("UPD %s atk %d" % (rng.choice(live), rng.randrange(1000)))
        if i % 11 == 0:
            lines.append("QUERY TOP 5 total")
        if i % 17 == 0:
            lines.append("UNDO 2")
        if i % 23 == 0:
            lines.append("STATS")
        if i % 29 == 0:
            lines.append("FORM %d" % rng.randrange(1, 6))
    lines.append("QUERY ALL")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_churn():
    rng = random.Random(2026)
    lines = ["INIT"]
    live = []
    for i in range(1, 241):
        hid = "C%03d" % i
        action = rng.randrange(6)
        if action == 0 and len(live) >= 2:
            lines.append("DEL " + live.pop(0))
        elif action == 1 and live:
            lines.append("UNDO %d" % (rng.randrange(1, 4)))
        elif action == 2:
            lines.append("QUERY ROLE %s" % ROLES[rng.randrange(5)])
        elif action == 3:
            lines.append("EVAL")
        elif action == 4 and live:
            target = rng.choice(live)
            lines.append("UPD %s util %d" % (target, rng.randrange(1000)))
        else:
            role = ROLES[rng.randrange(5)]
            while len(live) >= 11:
                lines.append("DEL " + live.pop(0))
            lines.append("ADD %s %s %d %d %d C%d" % (
                hid, role, rng.randrange(1000), rng.randrange(1000),
                rng.randrange(1000), i))
            live.append(hid)
        if i % 9 == 0:
            lines.append("FORM %d" % rng.randrange(1, 6))
        if i % 31 == 0:
            lines.append("QUERY TOP 3 defn")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def write_all():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p231_party_formation_simulator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        in_path = os.path.join(HERE, case["in_file"])
        with open(in_path, "w") as handle:
            handle.write(case["text"])
        entry = {key: case[key] for key in case if key != "text"}
        manifest["cases"].append(entry)
    with open(os.path.join(HERE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases_total=%d" % len(CASES))
    tags = {}
    for case in CASES:
        tags[case["tag"]] = tags.get(case["tag"], 0) + 1
    print("tags=%s" % json.dumps(tags, sort_keys=True))


if __name__ == "__main__":
    write_all()
