"""Deterministic generator for the 20-case semantic-preservation suite."""

import json
import os
import random

CASES = []
ROOT = os.path.dirname(os.path.abspath(__file__))


def add_case(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "text": text,
    })


def build_smoke():
    add_case("01_smoke_basic", "smoke", "Basic init/add/rate/query/stats cycle", [
        "INIT",
        "ADD goblin_camp 40 2 120",
        "ADD frost_cave 88 5 90",
        "RATE goblin_camp",
        "RATE frost_cave",
        "QUERY",
        "STATS",
        "QUIT",
    ])
    add_case("02_smoke_workflow", "smoke", "Add/update/delete/undo workflow", [
        "INIT",
        "ADD scouted_ruins 50 3 100",
        "UPDATE scouted_ruins 60 4 80",
        "RATE scouted_ruins",
        "DELETE scouted_ruins",
        "QUERY",
        "UNDO 2",
        "QUERY",
        "STATS",
        "QUIT",
    ])


def add_quest_lines(prefix, entries):
    lines = []
    for qid, enemy, skills, limit in entries:
        lines.append("%s %s %d %d %d" % (prefix, qid, enemy, skills, limit))
    return lines


def build_functional():
    grades = [
        ("q_trivial_a", 0, 0, 1000),
        ("q_trivial_b", 10, 1, 100),
        ("q_trivial_c", 50, 5, 100),
        ("q_easy_a", 65, 0, 100),
        ("q_easy_b", 100, 10, 100),
        ("q_easy_c", 130, 0, 100),
        ("q_normal_a", 132, 0, 100),
        ("q_normal_b", 170, 10, 100),
        ("q_normal_c", 196, 0, 100),
        ("q_hard_a", 199, 0, 100),
        ("q_hard_b", 263, 0, 100),
        ("q_brutal_a", 265, 0, 100),
        ("q_brutal_max", 10000, 100, 1),
    ]
    lines = ["INIT"]
    lines += add_quest_lines("ADD", grades)
    for qid, _, _, _ in grades:
        lines.append("RATE %s" % qid)
    lines += ["QUERY ANY 0 10000 20", "STATS", "QUIT"]
    add_case("03_func_add_rate", "functional", "Add every grade band and rate each", lines)

    add_case("04_func_update_revision", "functional", "Repeated updates bump revision and rescore", [
        "INIT",
        "ADD forge_run 30 1 200",
        "RATE forge_run",
        "UPDATE forge_run 65 0 100",
        "UPDATE forge_run 132 0 100",
        "RATE forge_run",
        "UPDATE forge_run 1 1 1",
        "RATE forge_run",
        "QUERY ANY 0 10000 10",
        "STATS",
        "QUIT",
    ])

    add_case("05_func_delete_tombstone", "functional", "Deleted quests leave queries but stay undoable", [
        "INIT",
        "ADD keep_one 20 1 100",
        "ADD drop_me 80 5 50",
        "ADD keep_two 120 2 300",
        "DELETE drop_me",
        "QUERY",
        "STATS",
        "RATE drop_me",
        "DELETE drop_me",
        "UPDATE drop_me 1 1 1",
        "UNDO 1",
        "QUERY ANY 0 10000 10",
        "STATS",
        "QUIT",
    ])

    add_case("06_func_query_filters", "functional", "Grade, range, limit filters plus tie ordering", [
        "INIT",
        "ADD tie_zeta 65 0 100",
        "ADD tie_alpha 65 0 100",
        "ADD low_one 1 0 100",
        "ADD mid_one 132 0 100",
        "ADD high_one 265 0 100",
        "ADD huge_one 10000 100 1",
        "RATE tie_zeta",
        "RATE tie_alpha",
        "QUERY ANY 0 10000 3",
        "QUERY EASY 0 10000 10",
        "QUERY HARD 0 10000 10",
        "QUERY ANY 40 60 10",
        "QUERY ANY 50 40 10",
        "QUERY BRUTAL 0 39 10",
        "QUERY ANY 0 10000 1",
        "QUIT",
    ])

    add_case("07_func_undo_add", "functional", "Undo removes created ids and frees them for reuse", [
        "INIT",
        "ADD undo_a 10 1 100",
        "ADD undo_b 20 2 100",
        "ADD undo_c 30 3 100",
        "UNDO 2",
        "QUERY",
        "STATS",
        "ADD undo_b 50 5 100",
        "QUERY",
        "UNDO 10",
        "QUERY",
        "STATS",
        "QUIT",
    ])

    add_case("08_func_undo_update_delete", "functional", "Layered undo restores update then delete then add", [
        "INIT",
        "ADD chain_x 50 5 100",
        "RATE chain_x",
        "UPDATE chain_x 200 0 100",
        "RATE chain_x",
        "DELETE chain_x",
        "QUERY",
        "UNDO 1",
        "RATE chain_x",
        "UNDO 1",
        "RATE chain_x",
        "UNDO 1",
        "QUERY",
        "STATS",
        "QUIT",
    ])

    add_case("09_func_stats_aggregates", "functional", "Floor mean, lower median, min/max and histogram", [
        "STATS",
        "INIT",
        "ADD stat_zero 0 0 100",
        "ADD stat_one 2 0 100",
        "ADD stat_two 5 0 100",
        "ADD stat_twenty 65 0 100",
        "STATS",
        "QUERY",
        "UNDO 2",
        "STATS",
        "UNDO 5",
        "STATS",
        "QUIT",
    ])

    add_case("10_func_cross_command_state", "functional", "Interleaved mutations, queries, stats and undo", [
        "INIT",
        "ADD cross_a 40 2 90",
        "ADD cross_b 90 4 60",
        "UPDATE cross_b 130 0 100",
        "QUERY ANY 0 10000 10",
        "UNDO 1",
        "QUERY",
        "DELETE cross_a",
        "STATS",
        "UNDO 2",
        "QUERY",
        "ADD cross_b 10 1 500",
        "RATE cross_b",
        "STATS",
        "QUIT",
    ])


def build_boundary():
    add_case("11_edge_empty", "boundary", "Blank and whitespace lines only, then quit", [
        "   ",
        "",
        "\t\t",
        " ",
        "QUIT",
    ])

    add_case("12_edge_thresholds", "boundary", "Exact grade thresholds 19/20, 39/40, 59/60, 79/80", [
        "INIT",
        "ADD t19 64 0 100",
        "ADD t20 65 0 100",
        "ADD t39 130 0 100",
        "ADD t40 132 0 100",
        "ADD t59 196 0 100",
        "ADD t60 199 0 100",
        "ADD t79 263 0 100",
        "ADD t80 265 0 100",
        "ADD slack0 100 0 100",
        "ADD slack_neg1 100 0 99",
        "ADD slack_neg99 100 0 1",
        "RATE t19",
        "RATE t20",
        "RATE t39",
        "RATE t40",
        "RATE t59",
        "RATE t60",
        "RATE t79",
        "RATE t80",
        "QUERY ANY 19 20 10",
        "QUERY ANY 39 40 10",
        "QUERY ANY 59 60 10",
        "QUERY ANY 79 80 10",
        "QUERY TRIVIAL 0 19 10",
        "QUIT",
    ])

    add_case("13_edge_zero_neg_extremes", "boundary", "Zero, maximum and negative arguments", [
        "INIT",
        "ADD zero_ok 0 0 100",
        "ADD zero_time 0 0 1",
        "ADD max_all 10000 100 1",
        "ADD max_time 10000 100 10000",
        "RATE zero_ok",
        "RATE zero_time",
        "RATE max_all",
        "RATE max_time",
        "ADD neg_enemy -1 0 100",
        "ADD neg_skills 0 -1 100",
        "ADD neg_time 0 0 -1",
        "QUERY ANY -1 10 5",
        "QUERY ANY 0 -10 5",
        "STATS",
        "QUIT",
    ])

    add_case("14_edge_single_and_ties", "boundary", "Single entry and lexicographic tie order", [
        "INIT",
        "ADD solo 100 0 100",
        "RATE solo",
        "QUERY",
        "STATS",
        "ADD b2 65 0 100",
        "ADD a1 65 0 100",
        "ADD A3 65 0 100",
        "ADD Zz 65 0 100",
        "QUERY ANY 0 10000 10",
        "QUERY ANY 20 20 2",
        "QUERY ANY 20 20 10",
        "STATS",
        "QUIT",
    ])


def build_control_flow():
    add_case("15_cf_early_exits", "control_flow", "Guards, duplicated errors and quit stops input", [
        "INIT",
        "ADD guard_one 25 1 100",
        "RATE missing_quest",
        "ADD guard_one 1 1 1",
        "QUERY BADGRADE 0 10 5",
        "UPDATE guard_one 26 1 100",
        "RATE guard_one",
        "QUIT",
        "ADD after_quit 1 1 1",
        "STATS",
    ])

    add_case("16_cf_loop_continue_break", "control_flow", "Filtered scans skip entries and undo drains stack", [
        "INIT",
        "ADD loop_a 1 0 100",
        "ADD loop_b 20 0 100",
        "ADD loop_c 65 0 100",
        "ADD loop_d 70 0 100",
        "ADD loop_e 132 0 100",
        "ADD loop_f 200 0 100",
        "ADD loop_g 263 0 100",
        "ADD loop_h 265 0 100",
        "QUERY ANY 10 60 10",
        "QUERY NORMAL 0 10000 10",
        "UNDO 3",
        "QUERY",
        "UNDO 2",
        "UNDO 100",
        "QUERY",
        "STATS",
        "QUIT",
    ])


def build_errors():
    add_case("17_err_syntax_args", "error_handling", "Syntax and arity errors followed by recovery", [
        "INIT",
        "ADD",
        "ADD only_id 1 2",
        "ADD bad_num x 1 2",
        "ADD too_many 1 2 3 4",
        "ADD bad*id 1 2 3",
        "ADD bad/slash 1 2 3",
        "FOO bar",
        "UPDATE",
        "RATE",
        "QUERY 1 2 3",
        "UNDO x",
        "UNDO 1 2",
        "STATS extra",
        "ADD good_after 10 2 100",
        "RATE good_after",
        "UPDATE good_after 11 2 100",
        "RATE good_after",
        "STATS",
        "QUIT",
    ])

    add_case("18_err_domain_recovery", "error_handling", "Domain violations then successful recovery", [
        "INIT",
        "ADD dup_id 10 2 100",
        "ADD dup_id 1 1 1",
        "UPDATE absent 1 1 1",
        "DELETE absent",
        "RATE absent",
        "ADD too_strong 10001 0 100",
        "ADD too_skilled 0 101 100",
        "ADD no_time 0 0 0",
        "ADD ok_edge 10000 100 10000",
        "QUERY BOGUS 0 10 5",
        "QUERY ANY 0 10001 5",
        "QUERY ANY 0 10000 0",
        "QUERY ANY 100 10 5",
        "UPDATE dup_id 65 0 50",
        "RATE dup_id",
        "DELETE dup_id",
        "UNDO 1",
        "UNDO 1",
        "RATE dup_id",
        "STATS",
        "QUIT",
    ])


def build_stress():
    rng = random.Random(2026)
    lines = ["INIT"]
    for i in range(200):
        enemy = (i * 7) % 10001
        skills = i % 101
        limit = (i * 13) % 10000 + 1
        lines.append("ADD q%d %d %d %d" % (i, enemy, skills, limit))
    for i in range(150):
        enemy = (i * 31 + 5) % 10001
        skills = (i * 3) % 101
        limit = (i * 17) % 10000 + 1
        lines.append("UPDATE q%d %d %d %d" % (i, enemy, skills, limit))
    for i in range(100):
        lines.append("RATE q%d" % ((i * 11) % 200))
    grades = ["ANY", "TRIVIAL", "EASY", "NORMAL", "HARD", "BRUTAL"]
    for i in range(100):
        grade = grades[i % len(grades)]
        limit = (i * 19) % 1000 + 1
        lines.append("QUERY %s 0 10000 %d" % (grade, limit))
    for i in range(30):
        lines.append("UNDO %d" % ((i * 7) % 11))
    for i in range(20):
        lines.append("STATS")
    lines.append("QUIT")
    add_case("19_stress_scale", "stress", "601 deterministic mixed commands at scale", lines)

    rng = random.Random(2026)
    lines = ["INIT"]
    for i in range(90):
        enemy = rng.randrange(0, 10001)
        skills = rng.randrange(0, 101)
        limit = rng.randrange(1, 10001)
        lines.append("ADD churn%d %d %d %d" % (i, enemy, skills, limit))
    ops = ["UPDATE", "DELETE", "UNDO", "QUERY", "RATE", "ADD"]
    for i in range(180):
        op = ops[rng.randrange(0, len(ops))]
        target = "churn%d" % rng.randrange(0, 90)
        if op == "UPDATE":
            enemy = rng.randrange(0, 10001)
            skills = rng.randrange(0, 101)
            limit = rng.randrange(1, 10001)
            lines.append("UPDATE %s %d %d %d" % (target, enemy, skills, limit))
        elif op == "DELETE":
            lines.append("DELETE %s" % target)
        elif op == "UNDO":
            lines.append("UNDO %d" % rng.randrange(1, 6))
        elif op == "QUERY":
            lines.append("QUERY ANY %d %d %d" % (
                rng.randrange(0, 500), rng.randrange(500, 10001),
                rng.randrange(1, 50)))
        elif op == "RATE":
            lines.append("RATE %s" % target)
        else:
            lines.append("ADD churn%d %d %d %d" % (
                rng.randrange(0, 120), rng.randrange(0, 10001),
                rng.randrange(0, 101), rng.randrange(1, 10001)))
    for i in range(40):
        if i % 4 == 0:
            lines.append("STATS")
        elif i % 4 == 1:
            lines.append("QUERY BRUTAL 0 10000 20")
        elif i % 4 == 2:
            lines.append("UNDO 3")
        else:
            lines.append("RATE churn%d" % rng.randrange(0, 90))
    lines.append("QUIT")
    add_case("20_stress_adversarial_churn", "stress", "Interleaved add/update/delete/undo/query churn", lines)


def main():
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    cases_dir = os.path.join(ROOT, "cases")
    os.makedirs(cases_dir, exist_ok=True)
    manifest_cases = []
    for item in CASES:
        in_file = "cases/%s.in" % item["id"]
        out_file = "cases/%s.out" % item["id"]
        with open(os.path.join(ROOT, in_file), "w", encoding="utf-8") as handle:
            handle.write(item["text"])
        manifest_cases.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": in_file,
            "out_file": out_file,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p370_quest_difficulty_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
