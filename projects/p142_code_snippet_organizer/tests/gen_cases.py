#!/usr/bin/env python3
"""Generate deterministic semantic-preservation cases and the test manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)
MANIFEST = []


def add_case(case_id, tag, lines, description):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def snippet_lines(rows):
    return "\n".join(rows)


def stress_scale():
    langs = ["py", "js", "cpp", "c"]
    tags = ["dp", "graph", "web", "math", "io", "sort", "parse", "cli"]
    ids = []
    lines = []
    for i in range(520):
        sid = "s{:03d}".format(i)
        ids.append(sid)
        chosen = [tags[(i + j) % len(tags)] for j in range(i % 4)]
        tag_token = ",".join(sorted(chosen)) if chosen else "-"
        lines.append("ADD {} {} {} {} {}".format(
            sid, langs[i % 4], RNG.randint(1, 100000),
            RNG.randint(0, 100), tag_token))
    for _ in range(70):
        lines.append("USE " + RNG.choice(ids[:260]))
    for _ in range(20):
        sid = RNG.choice(ids)
        chosen = [tags[(len(sid) + j) % len(tags)] for j in range(len(sid) % 3)]
        tag_token = ",".join(sorted(chosen)) if chosen else "-"
        lines.append("MOD {} {} {} {}".format(
            sid, RNG.randint(1, 100000), RNG.randint(0, 100), tag_token))
    for i in range(10):
        lines.append("RANK {} 7".format(tags[i % len(tags)]))
    lines.append("FIND * * 0 100000")
    lines.append("FIND py dp 1000 90000")
    lines.append("FIND c * 0 50000")
    lines.append("FIND * graph 20000 80000")
    lines.append("FIND nope tag 0 0")
    lines.append("STAT")
    return lines


def adversarial():
    langs = ["py", "js", "cpp", "c"]
    tags = ["dp", "graph", "web", "math", "io", "sort"]
    known = []
    lines = []
    for i in range(430):
        sid = "a{:03d}".format(i)
        known.append(sid)
        tag_token = ",".join(sorted([tags[i % 6], tags[(i + 2) % 6]]))
        lines.append("ADD {} {} {} {} {}".format(
            sid, langs[i % 4], RNG.randint(1, 90000),
            RNG.randint(0, 100), tag_token))
    fresh = 430
    for step in range(270):
        choice = step % 7
        target = RNG.choice(known)
        if choice == 0:
            sid = "a{:03d}".format(fresh)
            fresh += 1
            known.append(sid)
            lines.append("ADD {} {} {} {} {}".format(
                sid, RNG.choice(langs), RNG.randint(1, 90000),
                RNG.randint(0, 100), tags[step % 6]))
        elif choice == 1:
            lines.append("MOD {} {} {} {}".format(
                target, RNG.randint(1, 90000), RNG.randint(0, 100),
                ",".join(sorted([tags[step % 6], tags[(step + 1) % 6]]))))
        elif choice == 2:
            lines.append("USE " + target)
        elif choice == 3:
            lines.append("DROP " + target)
        elif choice == 4:
            lines.append("UNDO")
        elif choice == 5:
            lines.append("RANK {} 5".format(tags[step % 6]))
        else:
            lines.append("FIND {} * {} {}".format(
                langs[step % 4], RNG.randint(0, 40000), RNG.randint(40001, 90000)))
    lines.append("STAT")
    lines.append("UNDO")
    lines.append("STAT")
    return lines


add_case("01_smoke_basic", "smoke", [
    "ADD hello py 120 80 basic,io",
    "FIND * * 0 1000",
    "USE hello",
    "STAT",
    "QUIT",
], "Basic add, search, use, and aggregate.")

add_case("02_smoke_workflow", "smoke", [
    "",
    "ADD a1 js 64 55 web",
    "ADD a2 py 200 90 dp,graph",
    "MOD a1 70 60 web,cli",
    "USE a2",
    "RANK * 2",
    "UNDO",
    "FIND * * 0 300",
    "STAT",
    "QUIT",
], "Workflow with mutation, undo, and ranking.")

add_case("03_func_catalog_lifecycle", "functional", [
    "ADD s1 py 120 80 dp,math",
    "ADD s2 js 95 80 web",
    "ADD s3 py 300 60 dp",
    "MOD s1 140 90 dp,math,algo",
    "USE s1",
    "USE s1",
    "FIND py dp 0 500",
    "FIND * math 100 150",
    "STAT",
    "DROP s2",
    "FIND * * 0 1000",
    "UNDO",
    "RANK * 3",
], "Full catalog lifecycle and state continuity.")

add_case("04_func_tag_replacement", "functional", [
    "ADD t1 c 50 40 alpha,beta",
    "MOD t1 55 45 gamma",
    "FIND * beta 0 1000",
    "FIND * gamma 0 1000",
    "MOD t1 55 45 -",
    "FIND * * 0 1000",
    "STAT",
    "MOD t1 60 50 zeta,alpha,beta",
    "RANK alpha 2",
], "Tag replacement, empty tags, and unique tag counts.")

add_case("05_func_usage_rank", "functional", [
    "ADD u1 py 100 50 core",
    "ADD u2 py 100 50 core",
    "ADD u3 js 80 60 core",
    "USE u1",
    "USE u1",
    "USE u3",
    "USE u1",
    "RANK core 3",
    "USE u2",
    "RANK * 4",
    "FIND * core 0 1000",
], "Usage increments drive relevance rank.")

add_case("06_func_delete_undo", "functional", [
    "ADD d1 go 10 10 x",
    "ADD d2 go 20 20 x",
    "ADD d3 go 30 30 y",
    "DROP d2",
    "FIND * x 0 999",
    "UNDO",
    "FIND * x 0 999",
    "DROP d1",
    "DROP d3",
    "STAT",
    "UNDO",
    "STAT",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "STAT",
], "Delete and replay across multiple snapshots.")

add_case("07_func_search_filters", "functional", [
    "ADD f1 py 30 10 x,y",
    "ADD f2 js 40 20 y",
    "ADD f3 py 50 30 z",
    "ADD f4 c 60 40 x",
    "FIND py * 0 100",
    "FIND * y 35 100",
    "FIND js y 40 40",
    "FIND * * 50 60",
    "FIND rust x 0 100",
    "RANK y 1",
], "Language, tag, and inclusive size filter combinations.")

add_case("08_func_rank_ties", "functional", [
    "ADD r1 py 50 20 tie",
    "ADD r2 py 50 20 tie",
    "ADD r3 py 50 20 tie",
    "ADD r4 py 20 20 tie",
    "ADD r5 py 90 19 tie,extra",
    "USE r5",
    "RANK tie 10",
    "RANK * 2",
    "RANK missing 10",
], "Relevance ties resolve by size and id; k truncates.")

add_case("09_func_stats_integer", "functional", [
    "ADD m1 py 11 0 a",
    "ADD m2 py 12 1 a,b",
    "ADD m3 js 13 2 b",
    "ADD m4 js 14 3 c",
    "ADD m5 c 15 4 c,d",
    "STAT",
    "MOD m2 200 1 b",
    "STAT",
    "DROP m1",
    "STAT",
], "Integer average, lower median, and distinct counts.")

add_case("10_func_cross_history", "functional", [
    "ADD h1 py 10 10 a",
    "ADD h2 js 20 20 b",
    "USE h1",
    "MOD h2 25 25 a",
    "DROP h1",
    "UNDO",
    "FIND * * 0 1000",
    "UNDO",
    "FIND * * 0 1000",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "STAT",
], "Interleaved mutations and repeated inverse replay.")

add_case("11_func_empty_reset", "functional", [
    "STAT",
    "FIND * * 0 1000",
    "RANK * 5",
    "UNDO",
    "ADD e1 py 1 0 -",
    "STAT",
    "DROP e1",
    "STAT",
    "UNDO",
    "STAT",
], "Empty catalog responses and first insertion boundary.")

add_case("12_edge_empty", "boundary", [
    "",
    "   ",
    "\t",
    "",
], "Whitespace-only stdin produces no output.")

add_case("13_edge_thresholds", "boundary", [
    "ADD z1 py 1 0 low",
    "ADD z2 py 100000 100 high",
    "FIND * * 1 1",
    "FIND * * 100000 100000",
    "FIND * * 0 0",
    "FIND * * 99999 100000",
    "MOD z1 100000 100 low",
    "STAT",
], "Minimum and maximum legal sizes and inclusive bounds.")

add_case("14_edge_zero_negatives", "boundary", [
    "ADD n1 py 0 50 bad",
    "ADD n2 py -1 50 bad",
    "ADD n3 py 100001 50 bad",
    "ADD n4 py 10 101 bad",
    "ADD n5 py 10 -1 bad",
    "ADD ok py 10 0 -",
    "USE ok",
    "MOD ok 1 0 -",
    "STAT",
    "FIND * * 0 0",
], "Reject zero, negative, and over-limit numerics then recover.")

add_case("15_edge_single_ties", "boundary", [
    "ADD only js 7 7 solo",
    "FIND * solo 7 7",
    "RANK solo 100",
    "USE only",
    "RANK solo 1",
    "STAT",
    "UNDO",
    "RANK solo 1",
], "Single-item catalog and exact-boundary ties.")

add_case("16_edge_history_bound", "boundary", [
    "ADD cap py 10 10 -",
    "USE cap", "USE cap", "USE cap", "USE cap", "USE cap",
    "USE cap", "USE cap", "USE cap", "USE cap", "USE cap",
    "USE cap", "USE cap", "USE cap", "USE cap", "USE cap",
    "USE cap", "USE cap", "USE cap", "USE cap", "USE cap",
    "USE cap", "USE cap", "USE cap", "USE cap", "USE cap",
    "USE cap", "USE cap", "USE cap", "USE cap", "USE cap",
    "USE cap", "USE cap", "USE cap", "USE cap", "USE cap",
    "USE cap", "USE cap", "USE cap", "USE cap", "USE cap",
    "USE cap", "USE cap", "USE cap", "USE cap", "USE cap",
    "USE cap", "USE cap", "USE cap", "USE cap", "USE cap",
    "USE cap", "USE cap", "USE cap", "USE cap", "USE cap",
    "USE cap", "USE cap", "USE cap", "USE cap",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
    "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
], "Sixty-five uses exceed the 64-frame history limit.")

add_case("17_cf_early_exits", "control_flow", [
    "ADD c1 py 10 10 a",
    "ADD c1 py 20 20 b",
    "MOD absent 30 30 c",
    "USE absent",
    "DROP absent",
    "FIND * a 0 9",
    "FIND * a 11 100",
    "FIND py a 10 10",
    "RANK absent 2",
    "STAT",
    "QUIT",
    "ADD after py 1 1 no",
], "Guard clauses return before mutation and QUIT stops input.")

add_case("18_cf_loop_continue_break", "control_flow", [
    "ADD l1 py 13 50 keep",
    "ADD l2 js 13 51 skip",
    "ADD l3 py 17 52 keep",
    "ADD l4 c 17 53 skip",
    "ADD l5 py 19 54 keep",
    "FIND py keep 0 100000",
    "FIND * * 17 17",
    "RANK keep 2",
    "RANK keep 1",
    "USE l1",
    "USE l2",
    "USE l3",
    "RANK keep 100",
    "FIND missing keep 0 100",
], "Filter continues, rank limit break, and alternating matches.")

add_case("19_err_syntax_args", "error_handling", [
    "HELLO",
    "ADD",
    "ADD bad! py 10 10 a",
    "ADD id js 10 10 a",
    "ADD id py x 10 a",
    "ADD id py 10 101 a",
    "ADD id py 10 10 a,a",
    "ADD id py 10 10",
    "MOD id 10 10 a extra",
    "USE",
    "DROP id extra",
    "FIND py a 100",
    "RANK a 0",
    "STAT extra",
    "UNDO extra",
    "ADD good py 10 10 ok",
    "STAT",
], "Syntax, type, arity, and selector errors before recovery.")

add_case("20_err_domain_recovery", "error_handling", [
    "ADD base py 50 50 a",
    "ADD base py 5 5 b",
    "MOD ghost 10 10 a",
    "USE ghost",
    "DROP ghost",
    "FIND py a 80 20",
    "FIND py a -1 10",
    "FIND py a 0 100001",
    "RANK * 101",
    "RANK * -1",
    "UNDO",
    "FIND * * 0 1000",
    "UNDO",
    "STAT",
    "ADD base py 60 60 b",
    "USE base",
    "MOD base 61 61 b",
    "DROP base",
    "UNDO",
    "STAT",
], "Exists, missing, range, and k errors followed by recovery.")

add_case("21_stress_scale", "stress", stress_scale(),
        "Six hundred twenty-six commands over a 520-item catalog.")

add_case("22_stress_adversarial_churn", "stress", adversarial(),
        "Seven hundred and two interleaved CRUD, undo, query, and rank commands.")


def main():
    payload = {
        "schema_version": "2.0",
        "task_id": "p142_code_snippet_organizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(payload, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(MANIFEST)))


if __name__ == "__main__":
    main()
