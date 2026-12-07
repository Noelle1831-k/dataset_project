"""Deterministic NoteCloud case generator (seed 7777).

Writes tests/cases/*.in plus tests/manifest.json. Expected outputs are
recorded later by the shared oracle recorder, never hand-written here.
"""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
SEED = 7777
TAGS = ("smoke", "functional", "boundary", "control_flow",
        "error_handling", "stress")
rng = random.Random(SEED)
cases = []


def cmd_register(name, visibility="private"):
    return "REGISTER name=%s visibility=%s" % (name, visibility)


def cmd_add(nb, title, words, tags="-", pinned=0):
    return "ADD nb=%d title=%s tags=%s words=%d pinned=%d" % (
        nb, title, tags, words, pinned)


def cmd_update(note, **fields):
    parts = ["UPDATE note=%d" % note]
    for key in ("title", "tags", "words", "pinned"):
        if key in fields:
            parts.append("%s=%s" % (key, fields[key]))
    return " ".join(parts)


def cmd_filter(nb, **opts):
    parts = ["FILTER nb=%d" % nb]
    for key in ("tag", "minw", "maxw", "pinned", "sort", "top"):
        if key in opts:
            parts.append("%s=%s" % (key, opts[key]))
    return " ".join(parts)


def cmd_remove(note):
    return "REMOVE note=%d" % note


def emit(case_id, tag, lines, description):
    cases.append({
        "id": case_id,
        "tag": tag,
        "lines": list(lines),
        "description": description,
    })


def build_smoke():
    emit("01_smoke_basic", "smoke", [
        cmd_register("personal"),
        cmd_add(1, "Groceries", 45, "home,errand", 1),
        cmd_filter(1),
        "REPORT",
        "EXIT",
    ], "one notebook, one note, filter and global report")
    emit("02_smoke_workflow", "smoke", [
        cmd_register("work", "shared"),
        cmd_register("ideas"),
        cmd_add(1, "SprintPlan", 210, "plan,team", 1),
        cmd_add(2, "Sketch", 60, "idea"),
        cmd_update(2, words=90, tags="idea,draft"),
        cmd_remove(1),
        "REPORT",
        "ROLLBACK steps=2",
        "REPORT",
        "EXIT",
    ], "cross-command workflow with rollback recovery")


def build_functional():
    emit("03_func_register", "functional", [
        cmd_register("alpha", "shared"),
        cmd_register("beta"),
        cmd_register("alpha"),
        cmd_register("Alpha"),
        cmd_register("alpha!"),
        cmd_register("gamma", "team"),
        cmd_register("gamma", "shared"),
        "REPORT",
        "EXIT",
    ], "registration matrix with duplicates and invalid names")
    emit("04_func_add_update", "functional", [
        cmd_register("notes"),
        cmd_add(1, "First", 10, "a,b"),
        cmd_add(1, "Second", 20, "b", 1),
        cmd_add(1, "Third", 30, "c,c,a"),
        cmd_update(1, title="FirstEdit", tags="z,a"),
        cmd_update(2, words=25, pinned=0),
        cmd_update(1, pinned=1),
        cmd_update(3, tags="-"),
        cmd_filter(1, sort="id"),
        "REPORT nb=1",
        "EXIT",
    ], "add and multi-field update across three notes")
    emit("05_func_filter_sort", "functional", [
        cmd_register("rank"),
        cmd_add(1, "Delta", 20, "x"),
        cmd_add(1, "Alpha", 20, "x,y"),
        cmd_add(1, "Charlie", 10, "y"),
        cmd_add(1, "Bravo", 30, "x"),
        cmd_add(1, "Echo", 20, "z", 1),
        cmd_add(1, "Foxtrot", 5, "y,z"),
        cmd_filter(1, sort="words", top=3),
        cmd_filter(1, sort="title"),
        cmd_filter(1, sort="id"),
        "REPORT",
        "EXIT",
    ], "three sort modes over a six-note tie-heavy notebook")
    emit("06_func_filter_tags", "functional", [
        cmd_register("tagged"),
        cmd_add(1, "One", 5, "red,blue"),
        cmd_add(1, "Two", 15, "blue", 1),
        cmd_add(1, "Three", 25, "green,blue,red"),
        cmd_add(1, "Four", 35, "green"),
        cmd_add(1, "Five", 45, "-", 1),
        cmd_filter(1, tag="blue", sort="words"),
        cmd_filter(1, tag="green", minw=25, maxw=35),
        cmd_filter(1, pinned=1, sort="title"),
        cmd_filter(1, tag="blue", minw=10, maxw=20, top=1),
        "EXIT",
    ], "tag predicates combined with range and pin filters")
    emit("07_func_rollback_chain", "functional", [
        cmd_register("chain"),
        cmd_add(1, "A", 10, "a"),
        cmd_add(1, "B", 20, "b"),
        cmd_add(1, "C", 30, "c"),
        cmd_update(1, words=999),
        cmd_remove(2),
        "REPORT",
        "ROLLBACK steps=1",
        "FILTER nb=1 sort=id",
        "ROLLBACK steps=2",
        "REPORT nb=1",
        "ROLLBACK steps=99",
        "ROLLBACK steps=2",
        "REPORT nb=1",
        "EXIT",
    ], "nested rollback chain including over-long rejection")
    emit("08_func_report_metrics", "functional", [
        cmd_register("stats"),
        cmd_add(1, "Zero", 0, "-"),
        cmd_add(1, "Ten", 10, "k"),
        cmd_add(1, "Twenty", 20, "k,j"),
        cmd_add(1, "Thirty", 30, "j"),
        "REPORT nb=1",
        cmd_remove(1),
        "REPORT nb=1",
        cmd_register("empty"),
        "REPORT nb=2",
        "REPORT",
        "EXIT",
    ], "mean and lower-median rollups before and after removal")
    emit("09_func_remove_readd", "functional", [
        cmd_register("recycle"),
        cmd_add(1, "Keep", 10, "k"),
        cmd_add(1, "Drop", 20, "d"),
        cmd_remove(2),
        "ROLLBACK steps=1",
        "REPORT nb=1",
        cmd_add(1, "Fresh", 40, "f"),
        cmd_filter(1, sort="id"),
        "EXIT",
    ], "remove followed by rollback restore and fresh identifier")
    emit("10_func_multi_notebook", "functional", [
        cmd_register("daily"),
        cmd_register("weekly", "shared"),
        cmd_register("archive"),
        cmd_add(1, "Monday", 12, "day"),
        cmd_add(2, "Review", 80, "week,plan"),
        cmd_add(3, "Old", 300, "legacy"),
        cmd_add(2, "Retro", 60, "week"),
        "REPORT",
        "REPORT nb=2",
        cmd_filter(2, sort="words"),
        cmd_filter(3),
        "EXIT",
    ], "three notebooks with scoped and global reporting")


def build_boundary():
    emit("11_edge_empty", "boundary", ["", "   ", "\t", "EXIT", ""],
         "blank-only stream exits cleanly with empty output")
    emit("12_edge_thresholds", "boundary", [
        cmd_register("limits"),
        cmd_add(1, "Zero", 0, "-"),
        cmd_add(1, "Max", 100000, "top", 1),
        cmd_add(1, "Near", 99999, "top"),
        cmd_filter(1, minw=100000, maxw=100000),
        cmd_filter(1, minw=0, maxw=0),
        cmd_filter(1, pinned=1, sort="id"),
        cmd_filter(1, pinned=0, top=2),
        cmd_filter(1, top=200),
        cmd_filter(1, minw=100001),
        cmd_add(1, "Over", 100001),
        cmd_update(1, pinned=2),
        "REPORT",
        "EXIT",
    ], "exact inclusive boundaries and just-over rejections")
    emit("13_edge_zero_neg_extremes", "boundary", [
        cmd_register("extreme"),
        cmd_add(1, "Zero", 0, "-"),
        "ADD nb=-5 title=Ghost words=1",
        cmd_add(1, "Huge", 9999999999),
        cmd_register("bad!"),
        cmd_filter(1, minw=-1),
        "ROLLBACK steps=0",
        cmd_update(999, words=1),
        "REPORT nb=-1",
        "REPORT",
        "EXIT",
    ], "negative identifiers, zero words and oversized integers")
    emit("14_edge_single_and_ties", "boundary", [
        cmd_register("ties"),
        cmd_add(1, "Bravo", 50, "t"),
        cmd_add(1, "Alpha", 50, "t"),
        cmd_add(1, "Charlie", 50, "t"),
        cmd_filter(1, sort="words"),
        cmd_filter(1, sort="title"),
        cmd_filter(1, sort="id"),
        cmd_filter(1, sort="words", top=1),
        cmd_filter(1, tag="missing"),
        "REPORT",
        "EXIT",
    ], "complete word ties resolved by title then id")


def build_control():
    emit("15_cf_early_exits", "control_flow", [
        cmd_register("exitflow"),
        cmd_add(1, "Before", 10, "a"),
        "ADD nb=1 title=Never words=5",
        "EXIT",
        "REPORT",
        "ADD nb=1 title=AlsoNever words=5",
        "EXIT",
    ], "EXIT stops the stream and suppresses later commands")
    emit("16_cf_loop_continue_break", "control_flow", [
        "",
        cmd_register("loop"),
        "",
        cmd_add(1, "L0", 5, "even"),
        "",
    ] + [
        line
        for step in range(8)
        for line in (
            (cmd_add(1, "L%d" % (step + 1), step * 7, "even" if step % 2 else "odd", step % 2)),
            "",
            cmd_filter(1, tag="even" if step % 2 else "odd", top=2),
            cmd_update(1, pinned=step % 2, words=step * 7 + 1),
        )
    ] + [
        "REPORT",
        "EXIT",
    ], "blank-line skipping inside an alternating add/filter/update loop")


def build_errors():
    emit("17_err_syntax_args", "error_handling", [
        "BOGUS",
        "ADD nb",
        "ADD =1",
        "ADD nb=1=2",
        "ADD nb=1 title=X",
        "REGISTER name=x visibility=private extra=1",
        "FILTER nb=1 sort=bogus",
        "REPORT nb=abc",
        "ADD nb=1 title=Ok tags=a,a,b words=5",
        "FILTER nb=1",
        "EXIT",
    ], "syntax, arity and type failures followed by recovery")
    emit("18_err_domain_recovery", "error_handling", [
        cmd_register("recover", "shared"),
        cmd_register("recover"),
        cmd_add(2, "NoBook", 10),
        cmd_add(1, "BadTag", 10, "BadTag"),
        cmd_add(1, "One", 10, "ok"),
        cmd_update(7, words=5),
        "REMOVE note=7",
        "ROLLBACK steps=500",
        cmd_filter(2),
        cmd_filter(1, tag="none"),
        cmd_update(1, words=5),
        "REPORT",
        "EXIT",
    ], "domain rejections with valid recovery after each")


def build_stress():
    lines = []
    for i in range(6):
        lines.append(cmd_register("book%d" % i, "shared" if i % 2 else "private"))
    ids = []
    for i in range(300):
        nb = (i % 6) + 1
        tags = "t%d,g%d" % (i % 7, i % 3)
        lines.append(cmd_add(nb, "N%d" % i, rng.randint(0, 400), tags,
                             1 if i % 11 == 0 else 0))
        ids.append(i + 1)
    for i in range(70):
        note = ids[rng.randrange(len(ids))]
        field = "words=%d" % rng.randint(0, 400) if i % 2 == 0 else "pinned=%d" % (i % 2)
        lines.append("UPDATE note=%d %s" % (note, field))
    for i in range(60):
        lines.append(cmd_filter((i % 6) + 1,
                                sort=("words", "title", "id")[i % 3],
                                top=(0, 3, 5)[i % 3]))
    for i in range(20):
        lines.append("REPORT nb=%d" % ((i % 6) + 1))
    for i in range(30):
        lines.append("REMOVE note=%d" % ids[i * 2])
    for i in range(25):
        lines.append("ROLLBACK steps=1")
    lines.append("REPORT")
    lines.append("EXIT")
    emit("19_stress_scale", "stress", lines,
         "large deterministic scale run across six notebooks")

    churn = [cmd_register("churn", "shared")]
    for cycle in range(20):
        note = cycle + 1
        churn.append(cmd_add(1, "C%d" % cycle, cycle * 9, "c%d,t%d" % (cycle % 4, cycle % 3),
                             cycle % 2))
        churn.append(cmd_update(note, words=cycle * 9 + 3))
        churn.append(cmd_filter(1, sort="id", top=3))
        churn.append(cmd_remove(note))
        churn.append("ROLLBACK steps=2")
        churn.append("REPORT nb=1")
    churn.append("ROLLBACK steps=3")
    churn.append("REPORT")
    churn.append("EXIT")
    emit("20_stress_adversarial_churn", "stress", churn,
         "interleaved create/update/remove/rollback cycles")


def main():
    for builder in (build_smoke, build_functional, build_boundary,
                    build_control, build_errors, build_stress):
        builder()
    assert len(cases) == 20, "expected exactly 20 cases"
    for tag in TAGS:
        assert any(case["tag"] == tag for case in cases), "missing tag " + tag
    os.makedirs(CASES, exist_ok=True)
    manifest_cases = []
    for case in cases:
        in_name = case["id"] + ".in"
        with open(os.path.join(CASES, in_name), "w", encoding="utf-8",
                  newline="\n") as handle:
            handle.write("\n".join(case["lines"]) + "\n")
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p346_notecloud",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8",
              newline="\n") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
