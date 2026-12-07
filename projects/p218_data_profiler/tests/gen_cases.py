"""Deterministic semantic-preservation corpus for the Data Profiler."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
TASK_ID = "p218_data_profiler"
rng = random.Random(2026)


def text_block(lines):
    return "\n".join(lines) + "\n"


def make_smoke():
    return [
        "CREATE 3 Carol 77 Rome",
        "CREATE 1 Alice 91 Berlin",
        "CREATE 2 Bob 77 Amsterdam",
        "RANK 3",
        "UPDATE 2 score 98",
        "QUERY score >= 80",
        "PROFILE",
    ]


def make_workflow():
    return [
        "CREATE 7 Dana 60 Oslo",
        "CREATE 8 Evan _ Lisbon",
        "UPDATE 8 name Evan",
        "UPDATE 8 score 84",
        "DELETE 7",
        "UNDO",
        "QUERY name = Evan",
        "UNDO",
        "RANK 5",
        "PROFILE",
    ]


def base_rows():
    return [
        "CREATE 1 Anna 88 Prague",
        "CREATE 2 Ben _ Prague",
        "CREATE 3 Cara 72 Madrid",
        "CREATE 4 Dan 95 Berlin",
        "CREATE 5 Eve 72 Berlin",
        "CREATE 6 Finn _ _",
    ]


def functional_cases():
    crud = base_rows() + [
        "UPDATE 2 score 61",
        "UPDATE 5 city Lisbon",
        "DELETE 3",
        "CREATE 9 Gia 100 Tokyo",
        "RANK 4",
        "QUERY city = Berlin",
        "PROFILE",
        "UNDO",
        "UNDO",
        "QUERY score < 70",
    ]
    filters = [
        "CREATE 10 Hana 0 Seoul",
        "CREATE 11 Ian 1000 Busan",
        "CREATE 12 Jo 500 Seoul",
        "QUERY score >= 500",
        "QUERY score < 500",
        "QUERY score = 0",
        "QUERY score != 500",
        "QUERY name ~ a",
        "QUERY city = Seoul",
        "QUERY score = _",
    ]
    missing = [
        "CREATE 20 Kim _ Seoul",
        "CREATE 21 Lea 44 _",
        "CREATE 22 Max _ _",
        "CREATE 23 Nina 44 Osaka",
        "PROFILE",
        "QUERY city = _",
        "QUERY name != _",
        "UPDATE 21 name Lea2",
        "PROFILE",
    ]
    ties = [
        "CREATE 9 Zara 90 York",
        "CREATE 2 Yuki 90 York",
        "CREATE 5 Xena 90 York",
        "CREATE 1 Wei 91 York",
        "CREATE 3 Vera _ York",
        "RANK 10",
        "QUERY score = 90",
        "RANK 3",
        "RANK 0",
    ]
    undo = [
        "CREATE 1 Alpha 10 A",
        "UPDATE 1 score 20",
        "UPDATE 1 name Beta",
        "UPDATE 1 city B",
        "DELETE 1",
        "UNDO",
        "PROFILE",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "PROFILE",
        "UNDO",
    ]
    recreate = [
        "CREATE 5 Old 55 Rome",
        "UPDATE 5 name Older",
        "DELETE 5",
        "CREATE 5 New 66 Rome",
        "UNDO",
        "CREATE 5 New 66 Rome",
        "UNDO",
        "QUERY name = Older",
        "UNDO",
        "QUERY name = _",
    ]
    search = [
        "CREATE 31 apricot 33 Apple",
        "CREATE 32 berry 44 Banana",
        "CREATE 33 apricot 55 Cherry",
        "CREATE 34 _ 66 Apple",
        "QUERY name ~ ap",
        "QUERY city ~ a",
        "QUERY city = Apple",
        "QUERY name != _",
        "QUERY score <= 44",
    ]
    cross = [
        "CREATE 40 Rosa 70 Lima",
        "CREATE 41 Sam 80 Lima",
        "UPDATE 40 city Miami",
        "DELETE 41",
        "QUERY city = Lima",
        "UNDO",
        "UPDATE 41 score 85",
        "RANK 2",
        "UNDO",
        "PROFILE",
        "QUERY score >= 80",
    ]
    return [crud, filters, missing, ties, undo, recreate, search, cross]


def boundary_cases():
    empty = ["", "   ", "\t", "QUIT"]
    thresholds = [
        "CREATE 1 Zero 0 A",
        "CREATE 2 High 1000 B",
        "CREATE 3 Low 69 C",
        "CREATE 4 Mid 70 D",
        "CREATE 5 Top 71 E",
        "QUERY score >= 70",
        "QUERY score <= 70",
        "QUERY score > 69",
        "QUERY score < 71",
        "UPDATE 3 score 70",
        "QUERY score = 70",
        "QUERY score != 70",
        "PROFILE",
    ]
    extremes = [
        "CREATE 100000 Max 1000 Z",
        "CREATE 1 Min 0 A",
        "CREATE 2 Missing _ B",
        "QUERY score > 0",
        "QUERY score >= 0",
        "QUERY score <= 1000",
        "DELETE 1",
        "UNDO",
        "UPDATE 100000 score 0",
        "PROFILE",
    ]
    single = [
        "CREATE 8 Solo 50 Home",
        "PROFILE",
        "RANK 1",
        "UPDATE 8 score 50",
        "QUERY score = 50",
        "CREATE 9 Twin 50 Home",
        "RANK 2",
        "QUERY city = Home",
        "DELETE 8",
        "PROFILE",
    ]
    return [empty, thresholds, extremes, single]


def control_cases():
    early = [
        "UNDO",
        "RANK 0",
        "CREATE 1 A 10 X",
        "QUERY score > 1000",
        "QUIT",
        "CREATE 2 B 20 Y",
        "PROFILE",
    ]
    loops = [
        "CREATE 1 A 10 X",
        "BOGUS 1 2",
        "CREATE 2 B 20 Y",
        "CREATE 1 C 30 Z",
        "QUERY score >= 10",
        "DELETE 2",
        "CREATE 3 C 30 Z",
        "UNDO",
        "QUERY name = C",
        "RANK 2",
        "PROFILE",
    ]
    return [early, loops]


def error_cases():
    syntax = [
        "CREATE",
        "CREATE 1 A 10",
        "CREATE 1 A 10 X extra",
        "UPDATE 1 score",
        "DELETE",
        "QUERY score >= 10",
        "RANK",
        "PROFILE now",
        "NOPE 1",
        "CREATE 1 A 10 X",
        "PROFILE",
    ]
    recovery = [
        "CREATE 1 A 10 X",
        "CREATE 1 B 20 Y",
        "CREATE 0 C 30 Z",
        "CREATE 2 D 1001 W",
        "UPDATE 9 score 5",
        "UPDATE 1 kind 7",
        "UPDATE 1 score nope",
        "DELETE 99",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "DELETE 1",
        "UNDO",
        "CREATE 2 E 40 Q",
        "QUERY score >= 0",
        "PROFILE",
    ]
    return [syntax, recovery]


def make_stress_scale():
    lines = []
    for i in range(1, 241):
        name = "n" + str(i % 37)
        city = "c" + str(i % 11)
        score = (i * 17) % 1001
        if i % 29 == 0:
            score = "_"
        lines.append("CREATE {} {} {} {}".format(i, name, score, city))
    for i in range(1, 241, 3):
        lines.append("UPDATE {} score {}".format(i, (i * 23) % 1001))
    for i in range(1, 241, 7):
        lines.append("DELETE {}".format(i))
    for i in range(1, 121, 5):
        lines.append("UNDO")
    for i in range(1, 241, 11):
        lines.append("QUERY score >= {}".format((i * 13) % 1001))
    for k in (1, 3, 10, 25, 50):
        lines.append("RANK {}".format(k))
    for _ in range(40):
        lines.append("PROFILE")
    while len(lines) < 620:
        i = len(lines) % 240 + 1
        lines.append("QUERY name ~ n{}".format(i % 10))
    return lines[:760]


def make_stress_churn():
    lines = []
    active = set()
    for step in range(280):
        op = step % 7
        rid = (step * 19) % 180 + 1
        if op == 0:
            lines.append("CREATE {} row{} {} spot{}".format(
                rid, rid % 13, (rid * 29) % 1001, rid % 9))
            active.add(rid)
        elif op == 1:
            lines.append("UPDATE {} score {}".format(rid, (rid * 31) % 1001))
        elif op == 2:
            lines.append("UPDATE {} city c{}".format(rid, rid % 9))
        elif op == 3:
            lines.append("DELETE {}".format(rid))
            active.discard(rid)
        elif op == 4:
            lines.append("UNDO")
        elif op == 5:
            lines.append("QUERY score >= {}".format((step * 37) % 1001))
        else:
            lines.append("RANK {}".format(step % 12))
        if step % 41 == 0:
            lines.append("PROFILE")
    while len(lines) < 560:
        lines.append("QUERY name ~ row{}".format(len(lines) % 13))
    return lines[:700]


def build_cases():
    cases = []
    smoke = [("01_smoke_basic", make_smoke()), ("02_smoke_workflow", make_workflow())]
    for item in smoke:
        cases.append((item[0], "smoke", item[1], "Basic protocol and state workflow"))
    functional = functional_cases()
    names = ["crud_all", "filter_ops", "missing_profile", "ranking_ties",
             "undo_chain", "recreate_restore", "text_search", "cross_state"]
    for index, lines in enumerate(functional):
        name = "0{}_func_{}".format(index + 3, names[index])
        cases.append((name, "functional", lines, "Functional coverage: " + names[index]))
    boundary = boundary_cases()
    bnames = ["empty", "thresholds", "zero_neg_extremes", "single_and_ties"]
    for index, lines in enumerate(boundary):
        name = "1{}_edge_{}".format(index + 1, bnames[index])
        cases.append((name, "boundary", lines, "Boundary behavior: " + bnames[index]))
    control = control_cases()
    cnames = ["early_exits", "loop_continue_break"]
    for index, lines in enumerate(control):
        name = "1{}_cf_{}".format(index + 5, cnames[index])
        cases.append((name, "control_flow", lines, "Control-flow path: " + cnames[index]))
    errors = error_cases()
    enames = ["syntax_args", "domain_recovery"]
    for index, lines in enumerate(errors):
        name = "1{}_err_{}".format(index + 7, enames[index])
        cases.append((name, "error_handling", lines, "Error recovery: " + enames[index]))
    cases.append(("19_stress_scale", "stress", make_stress_scale(), "Large deterministic profile batch"))
    cases.append(("20_stress_adversarial_churn", "stress", make_stress_churn(),
                  "Interleaved churn, undo and analytics"))
    return cases


def main():
    os.makedirs(CASES, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    seen = set()
    for case_id, tag, lines, description in build_cases():
        if case_id in seen:
            raise ValueError("duplicate case " + case_id)
        seen.add(case_id)
        in_file = "cases/" + case_id + ".in"
        out_file = "cases/" + case_id + ".out"
        with open(os.path.join(ROOT, in_file), "w", encoding="utf-8") as handle:
            handle.write(text_block(lines))
        timeout = 3000 if tag == "stress" else 2000
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": in_file,
            "out_file": out_file,
            "expected_exit_code": 0,
            "timeout_ms": timeout,
            "description": description,
        })
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(manifest["cases"]), "cases")


if __name__ == "__main__":
    main()
