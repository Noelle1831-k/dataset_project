"""Deterministic generator for the 21 semantic-preservation cases."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
TASK_ID = "p117_code_syntax_formatter"
SEED = 2026


def write_case(cases, cid, tag, lines, desc):
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        for line in lines:
            fh.write(line + "\n")
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def build_basic(cases):
    write_case(cases, "01_smoke_basic", "smoke", [
        "DEFINE s 4 50 allman",
        "LOAD b s py",
        "APPEND b x = 1",
        "APPEND b if (x > 0) {",
        "APPEND b y = x + 2",
        "APPEND b }",
        "FORMAT b",
        "CHECK b",
        "LIST * id 5",
        "STATS",
    ], "define/load/append/format/check/list/stats happy path")

    write_case(cases, "02_smoke_workflow", "smoke", [
        "DEFINE compact 2 70 knr",
        "LOAD one compact js",
        "APPEND one function f(a) {",
        "APPEND one if (a > 0) { return a; }",
        "APPEND one return 0;",
        "APPEND one }",
        "FORMAT one",
        "DEFINE wide 8 120 allman",
        "LOAD two wide c",
        "APPEND two int main(void) {",
        'APPEND two printf("hi");',
        "APPEND two return 0;",
        "APPEND two }",
        "CHECK two",
        "FORMAT two",
        "STATS",
    ], "two styles and languages through the full pipeline")


def build_functional(cases):
    write_case(cases, "03_func_define_load", "functional", [
        "DEFINE alpha 2 40 knr",
        "DEFINE beta 4 80 allman",
        "DEFINE alpha 2 40 knr",
        "DEFINE bad 4 80 tabs",
        "LOAD a alpha py",
        "LOAD b beta cpp",
        "LOAD a alpha py",
        "LOAD c missing js",
        "LOAD d alpha ruby",
        "LIST * id 10",
        "STATS",
    ], "style and buffer registration, duplicates and bad domains")

    write_case(cases, "04_func_format_knr", "functional", [
        "DEFINE k 4 40 knr",
        "LOAD b k cpp",
        "APPEND b void f()",
        "APPEND b {",
        "APPEND b int x = 1;",
        "APPEND b if (x > 0) {",
        "APPEND b x++;",
        "APPEND b }",
        "APPEND b }",
        "FORMAT b",
        "CHECK b",
        "LIST * lines 3",
        "FORMAT b",
        "LIST * chars 3",
    ], "knr lone brace merging and idempotent reformat")

    write_case(cases, "05_func_format_allman", "functional", [
        "DEFINE al 4 48 allman",
        "LOAD b al py",
        "APPEND b def f(x) {",
        "APPEND b if (x > 0) {",
        "APPEND b return x * 2;",
        "APPEND b } else {",
        "APPEND b return 0;",
        "APPEND b }",
        "APPEND b }",
        "FORMAT b",
        "CHECK b",
        "STATS",
    ], "allman brace splitting including else continuation")

    write_case(cases, "06_func_check_issues", "functional", [
        "DEFINE s 4 24 knr",
        "LOAD b s py",
        "APPEND b \tif (x>0) {",
        "APPEND b   y = x + 1;",
        "APPEND b }",
        "APPEND b this_is_a_much_too_long_line = 12345;",
        "APPEND b {",
        "CHECK b",
        "FORMAT b",
        "CHECK b",
        "LIST * issues 3",
    ], "tabs, bad indent, long line, knr lone brace lint codes")

    write_case(cases, "07_func_list_filters", "functional", [
        "DEFINE s 4 30 knr",
        "LOAD a s py",
        "LOAD b s js",
        "LOAD c s c",
        "LOAD d s cpp",
        "APPEND a x = 1",
        "APPEND b y = 2; z = 3;",
        "APPEND c int q;",
        "APPEND d auto w = 4;",
        "APPEND a if (x) { x++; }",
        "LIST py id 9",
        "LIST js id 9",
        "LIST cpp id 9",
        "LIST zz id 9",
        "LIST * chars 2",
        "LIST * lines 1",
        "STATS",
    ], "language filter validation and metric selection")

    write_case(cases, "08_func_ranking_ties", "functional", [
        "DEFINE s 2 40 knr",
        "LOAD t1 s py",
        "LOAD t2 s py",
        "LOAD t3 s py",
        "LOAD t4 s py",
        "APPEND t4 a",
        "APPEND t3 a",
        "APPEND t3 b",
        "APPEND t1 a",
        "APPEND t1 b",
        "APPEND t2 a",
        "APPEND t2 b",
        "APPEND t2 c",
        "LIST * lines 2",
        "LIST * lines 4",
        "LIST * id 3",
        "LIST * chars 4",
        "STATS",
    ], "descending metrics with ascending id tie-break and top-k")

    write_case(cases, "09_func_undo_rollback", "functional", [
        "DEFINE s 4 50 knr",
        "LOAD b s py",
        "APPEND b a = 1",
        "APPEND b b = 2",
        "APPEND b c = 3",
        "UNDO b",
        "LIST * lines 2",
        "UNDO b 2",
        "LIST * lines 2",
        "UNDO b 1",
        "UNDO b 5",
        "UNDO b 0",
        "UNDO b -3",
        "STATS",
    ], "undo depth accounting, exact restore and range errors")

    write_case(cases, "10_func_stats_median", "functional", [
        "DEFINE s 3 40 knr",
        "LOAD m1 s py",
        "APPEND m1 one",
        "LOAD m2 s js",
        "APPEND m2 one",
        "APPEND m2 two",
        "LOAD m3 s c",
        "APPEND m3 one",
        "APPEND m3 two",
        "APPEND m3 three",
        "LOAD m4 s cpp",
        "APPEND m4 a",
        "APPEND m4 b",
        "APPEND m4 c",
        "APPEND m4 d",
        "STATS",
        "FORMAT m1",
        "STATS",
    ], "integer floor mean, lower-pair median and max")

    write_case(cases, "21_func_wrap_and_indent", "functional", [
        "DEFINE n 3 30 knr",
        "LOAD w n py",
        "APPEND w def compute(alpha, beta, gamma, delta) {",
        "APPEND w total = alpha + beta + gamma + delta + 1",
        "APPEND w if (total > 10) {",
        "APPEND w total = total - 2",
        "APPEND w }",
        "APPEND w return total",
        "APPEND w }",
        "FORMAT w",
        "CHECK w",
        "LIST * lines 3",
        "STATS",
    ], "greedy wrap with continuation indent and long signature")


def build_boundary(cases):
    lines = [" ", "\t", "   ", ""]
    write_case(cases, "11_edge_empty", "boundary", lines,
               "whitespace-only stdin produces no output")

    write_case(cases, "12_edge_thresholds", "boundary", [
        "DEFINE i1 1 20 knr",
        "DEFINE i8 8 200 allman",
        "DEFINE i0 0 20 knr",
        "DEFINE i9 9 20 knr",
        "DEFINE w19 1 19 knr",
        "DEFINE w20 1 20 knr",
        "DEFINE w200 1 200 knr",
        "DEFINE w201 1 201 knr",
        "LOAD a i1 c",
        "LOAD b i8 js",
        "APPEND a int x; int y; int z; int w;",
        "APPEND b function g() {",
        "APPEND b value = 9;",
        "APPEND b }",
        "FORMAT a",
        "FORMAT b",
        "CHECK b",
        "LIST * id 4",
        "STATS",
    ], "indent and max width boundary inclusive ranges")

    write_case(cases, "13_edge_zero_neg_extremes", "boundary", [
        "DEFINE s 4 40 knr",
        "LOAD b s py",
        "APPEND b  x = -1;",
        "APPEND b y = +2;",
        "APPEND b z = 007;",
        "APPEND b",
        "LIST * lines 0",
        "LIST * lines -1",
        "UNDO b 0",
        "UNDO b -2",
        "UNDO b 999",
        "LOAD abcdefghijklmnopq s py",
        "LOAD ok_id-1 s py",
        "DEFINE q 007 40 knr",
        "DEFINE p +4 40 knr",
        "STATS",
    ], "zero/negative k and n, empty append text, id and int forms")

    write_case(cases, "14_edge_single_and_ties", "boundary", [
        "DEFINE s 1 20 knr",
        "LOAD a s py",
        "LOAD b s py",
        "APPEND a x",
        "APPEND a x",
        "APPEND b x",
        "APPEND b x",
        "APPEND b x",
        "LIST * lines 2",
        "LIST * chars 1",
        "LIST * issues 3",
        "LIST * id 2",
        "STATS",
        "CHECK a",
        "FORMAT a",
        "STATS",
    ], "single-character ids, identical rows and ties")


def build_control(cases):
    write_case(cases, "15_cf_early_exits", "control_flow", [
        "",
        "DEFINE s 4 30 knr",
        "",
        "LOAD b s py",
        "APPEND b if (x) {",
        "FOO bar",
        "APPEND b y = 2;",
        "APPEND b }",
        "FORMAT b",
        "CHECK b",
        "LIST * id 2",
        "QUIT",
        "APPEND b unreachable",
        "STATS",
        "QUIT",
    ], "blank-line skipping, error recovery and QUIT short circuit")

    write_case(cases, "16_cf_loop_continue_break", "control_flow", [
        "DEFINE s 2 26 knr",
        "LOAD d s py",
        "APPEND d for (i = 0; i < 5; i++) {",
        "APPEND d if (i == 2) { continue; }",
        "APPEND d total += i;",
        "APPEND d }",
        "APPEND d while (total > 0) {",
        "APPEND d total -= 1;",
        "APPEND d if (total == 2) { break; }",
        "APPEND d }",
        "APPEND d if (nested) {",
        "APPEND d if (deep) {",
        "APPEND d if (deeper) {",
        "APPEND d flag = 1;",
        "APPEND d } } }",
        "FORMAT d",
        "CHECK d",
        "LIST * lines 2",
        "STATS",
    ], "loop guards, continue/break lines and multi-closer dedent")


def build_errors(cases):
    write_case(cases, "17_err_syntax_args", "error_handling", [
        "DEFINE",
        "DEFINE s",
        "DEFINE s 4",
        "DEFINE s 4 40",
        "DEFINE s abc 40 knr",
        "DEFINE s 4 zz knr",
        "DEFINE s 4 40 knr extra",
        "LOAD",
        "LOAD b",
        "LOAD b s",
        "LOAD b s py extra",
        "APPEND",
        "APPEND b",
        "FORMAT",
        "FORMAT b extra",
        "CHECK",
        "CHECK b extra",
        "UNDO",
        "UNDO b nope",
        "UNDO b 1 2",
        "LIST",
        "LIST *",
        "LIST * lines",
        "LIST * bogus 2",
        "STATS extra",
        "DEFINE s 4 40 knr",
        "LOAD b s py",
        "APPEND b ok = 1;",
        "STATS",
    ], "arity, integer and key validation with a valid recovery tail")

    write_case(cases, "18_err_domain_recovery", "error_handling", [
        "DEFINE st 3 30 allman",
        "LOAD b st py",
        "APPEND b if (x) {",
        "CHECK b",
        "APPEND b }",
        "FORMAT b",
        "CHECK b",
        "APPEND b \tbad indent",
        "CHECK b",
        "FORMAT b",
        "CHECK b",
        "UNDO b",
        "CHECK b",
        "LOAD c st ruby",
        "LOAD c nosuch py",
        "UNDO ghost 1",
        "FORMAT ghost",
        "CHECK ghost",
        "LIST ghost id 2",
        "LIST * id 5",
        "STATS",
    ], "domain errors interleaved with valid recovery commands")

    write_case(cases, "19_err_numeric_edges", "error_handling", [
        "DEFINE s 4 40 knr",
        "LOAD b s py",
        "DEFINE huge 4 999999999 knr",
        "DEFINE tiny 4 -5 knr",
        "UNDO b 999999999",
        "LIST * lines 1001",
        "LIST * lines 1000",
        "APPEND b +1",
        "APPEND b -2",
        "STATS",
    ], "huge, negative and overflow-guarded numeric arguments")


def build_stress(cases):
    rng = random.Random(SEED)
    snippets = [
        "if (a > b) {",
        "} else {",
        "}",
        "for (i = 0; i < n; i++) {",
        "total += values[i];",
        "return total;",
        "value = (alpha + beta) * gamma / delta;",
        "int guard = 0;",
        "while (guard < 16) { guard++; }",
        "struct node *p = head;",
        "function handle(req) {",
        "const out = items.filter(x => x > 0);",
        "print(result)",
        "x = y + z + 1",
        "if (ready && count > 0) {",
        "} else if (fallback) {",
        "call_helper(one, two, three);",
        "this_is_a_very_long_assignment_expression = first + second + third + fourth;",
        "\tindented_with_tab = 1;",
        "} } }",
        "if (nested) {",
        "empty_marker = 0;",
    ]
    lines = []
    styles = []
    braces = ["knr", "allman"]
    for i in range(6):
        sid = "s" + str(i)
        lines.append("DEFINE %s %d %d %s" % (sid, 1 + 2 * (i % 4), 40 + 12 * i, braces[i % 2]))
        styles.append(sid)
    bufs = []
    for i in range(18):
        bid = "b%02d" % i
        lines.append("LOAD %s %s %s" % (bid, styles[i % 6], ["py", "js", "c", "cpp"][i % 4]))
        bufs.append(bid)
    count = len(lines)
    while count < 620:
        roll = rng.randrange(100)
        if roll < 60:
            bid = bufs[rng.randrange(len(bufs))]
            snippet = snippets[rng.randrange(len(snippets))]
            lines.append("APPEND %s %s" % (bid, snippet))
        elif roll < 76:
            lines.append("FORMAT " + bufs[rng.randrange(len(bufs))])
        elif roll < 84:
            lines.append("CHECK " + bufs[rng.randrange(len(bufs))])
        elif roll < 90:
            lines.append("UNDO %s %d" % (bufs[rng.randrange(len(bufs))], 1 + rng.randrange(3)))
        elif roll < 96:
            key = ["id", "lines", "chars", "issues"][rng.randrange(4)]
            filt = ["*", "py", "js", "c", "cpp"][rng.randrange(5)]
            lines.append("LIST %s %s %d" % (filt, key, 1 + rng.randrange(4)))
        else:
            lines.append("STATS")
        count += 1
    write_case(cases, "19_stress_scale", "stress", lines,
               "620 mixed commands over 18 buffers and 6 styles")

    churn = random.Random(SEED + 7)
    lines = [
        "DEFINE fast 2 36 knr",
        "DEFINE safe 4 64 allman",
        "LOAD keep fast py",
        "LOAD rot safe cpp",
        "LOAD thrash fast js",
    ]
    bufs = ["keep", "rot", "thrash"]
    for i in range(300):
        roll = churn.randrange(100)
        bid = bufs[churn.randrange(3)]
        if roll < 42:
            lines.append("APPEND %s %s" % (bid, snippets[churn.randrange(len(snippets))]))
        elif roll < 56:
            lines.append("FORMAT " + bid)
        elif roll < 68:
            lines.append("CHECK " + bid)
        elif roll < 82:
            lines.append("UNDO %s %d" % (bid, 1 + churn.randrange(2)))
        elif roll < 92:
            lines.append("LIST * lines %d" % (1 + churn.randrange(3)))
        elif roll < 97:
            lines.append("LOAD dup fast py")
        else:
            lines.append("STATS")
    lines.append("LIST * issues 3")
    lines.append("STATS")
    write_case(cases, "20_stress_adversarial_churn", "stress", lines,
               "300 interleaved append/format/undo/query churn commands")


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = []
    build_basic(cases)
    build_functional(cases)
    build_boundary(cases)
    build_control(cases)
    build_errors(cases)
    build_stress(cases)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    path = os.path.join(BASE, "manifest.json")
    with open(path, "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
