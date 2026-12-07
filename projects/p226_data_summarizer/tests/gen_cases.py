"""Deterministic generator for the Data Summarizer preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
ENGINE = os.path.join(HERE, "..", "py", "src", "main.py")
RNG = random.Random(2026)
CASES = []
GROUPS = ["north", "south", "east", "west"]


def emit(case_id, tag, lines, description):
    """Write one input file and register its manifest record."""
    if lines:
        text = "\n".join(lines) + "\n"
    else:
        text = "   \n\t\n\n"
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_basic():
    emit("01_smoke_basic", "smoke", [
        "CREATE sales",
        "ADD sales alpha east 10",
        "ADD sales beta west 20",
        "ADD sales gamma east 15",
        "SUMMARY sales",
        "LIST sales",
        "GROUPS sales",
        "QUIT",
    ], "Create, populate, summarize, list and group-distribute one dataset")


def smoke_workflow():
    emit("02_smoke_workflow", "smoke", [
        "CREATE inv",
        "ADD inv bolt a 7",
        "ADD inv nut a 3",
        "ADD inv gear b 12",
        "UPDATE inv 2 group b",
        "UPDATE inv 2 value 9",
        "RANK inv 2",
        "SUMMARY inv",
        "UNDO",
        "UNDO",
        "LIST inv",
        "QUIT",
    ], "CRUD followed by ranking, summary and two-step rollback")


def func_numeric_summary():
    emit("03_func_numeric_summary", "functional", [
        "CREATE odd",
        "ADD odd a g 5",
        "ADD odd b g -2",
        "ADD odd c h 11",
        "SUMMARY odd",
        "CREATE even",
        "ADD even p x -9",
        "ADD even q x -4",
        "ADD even r y 0",
        "ADD even s y 7",
        "SUMMARY even",
        "CREATE trunc",
        "ADD trunc a g -1",
        "ADD trunc b g -1",
        "ADD trunc c g 0",
        "SUMMARY trunc",
        "QUIT",
    ], "Odd/even medians and truncate-toward-zero mean on negatives")


def func_groups():
    emit("04_func_categorical_groups", "functional", [
        "CREATE cats",
        "ADD cats a red 1",
        "ADD cats b blue 2",
        "ADD cats c red 3",
        "ADD cats d green 4",
        "ADD cats e blue 5",
        "ADD cats f red 6",
        "ADD cats g amber 7",
        "GROUPS cats",
        "LIST cats blue",
        "LIST cats amber",
        "QUIT",
    ], "Frequency rows ordered by count then label with floored basis points")


def func_ranking():
    emit("05_func_ranking_ties", "functional", [
        "CREATE board",
        "ADD board aa x 50",
        "ADD board bb y 50",
        "ADD board cc z 50",
        "ADD board dd x 70",
        "ADD board ee y -5",
        "ADD board ff z 70",
        "RANK board 3",
        "RANK board 10",
        "RANK board 2 x",
        "RANK board 1 z",
        "QUIT",
    ], "Value ties resolved by ascending id, k clamping and group filters")


def func_update():
    emit("06_func_update_fields", "functional", [
        "CREATE people",
        "ADD people ann core 30",
        "ADD people bob core 40",
        "ADD people cid edge 50",
        "UPDATE people 1 name annie",
        "UPDATE people 2 group edge",
        "UPDATE people 3 value 45",
        "UPDATE people 2 value 41",
        "LIST people edge",
        "SUMMARY people",
        "GROUPS people",
        "QUIT",
    ], "Update every payload field then read back with three queries")


def func_undo():
    emit("07_func_undo_stack", "functional", [
        "CREATE u",
        "ADD u a g 1",
        "ADD u b g 2",
        "UPDATE u 1 value 10",
        "DEL u 2",
        "UNDO",
        "UNDO",
        "UNDO 2",
        "LIST u",
        "UNDO 9",
        "QUIT",
    ], "Layered undo of delete, update and adds, then empty-history error")


def func_delete():
    emit("08_func_delete_reinsert", "functional", [
        "CREATE d",
        "ADD d a g 5",
        "ADD d b g 6",
        "ADD d c h 7",
        "ADD d e h 8",
        "DEL d 2",
        "LIST d",
        "RANK d 3",
        "UNDO",
        "LIST d",
        "SUMMARY d",
        "QUIT",
    ], "Deleting a middle record and restoring its original position")


def func_cross():
    emit("09_func_cross_command", "functional", [
        "CREATE one",
        "CREATE two",
        "ADD one a g 3",
        "ADD two b h 9",
        "ADD one c h 4",
        "ADD two d g 8",
        "SUMMARY one",
        "SUMMARY two",
        "RANK one 1",
        "GROUPS two",
        "DEL one 1",
        "SUMMARY one",
        "UNDO",
        "GROUPS one",
        "QUIT",
    ], "Two datasets evolve independently across every command family")


def func_mode():
    emit("10_func_mode_ties", "functional", [
        "CREATE m",
        "ADD m a g 4",
        "ADD m b g 4",
        "ADD m c g 2",
        "ADD m d g 2",
        "ADD m e g 9",
        "SUMMARY m",
        "GROUPS m",
        "RANK m 2",
        "QUIT",
    ], "Mode tie picks the smaller value while median stays positional")


def edge_empty():
    emit("11_edge_empty", "boundary", [], "Whitespace-only stdin must be silent")


def edge_thresholds():
    long_ok = "abcdefghijklmnopqrstuvwx"
    long_bad = "abcdefghijklmnopqrstuvwxy"
    emit("12_edge_thresholds", "boundary", [
        "CREATE " + long_ok,
        "ADD " + long_ok + " a g 1000000000",
        "ADD " + long_ok + " b g -1000000000",
        "ADD " + long_ok + " c g 0",
        "SUMMARY " + long_ok,
        "CREATE " + long_bad,
        "ADD " + long_bad + " a g 1",
        "RANK " + long_ok + " 3",
        "RANK " + long_ok + " 4",
        "QUIT",
    ], "24/25 character identifiers and the exact value magnitude limits")


def edge_zero_neg():
    emit("13_edge_zero_neg_extremes", "boundary", [
        "CREATE z",
        "ADD z a g 0",
        "ADD z b g -0",
        "ADD z c g 0007",
        "SUMMARY z",
        "CREATE n",
        "ADD n a g -5",
        "ADD n b g -15",
        "SUMMARY n",
        "GROUPS n",
        "QUIT",
    ], "Signed zero, leading zeros and an all-negative dataset")


def edge_single():
    emit("14_edge_single_and_ties", "boundary", [
        "CREATE solo",
        "ADD solo only g -42",
        "SUMMARY solo",
        "RANK solo 5",
        "GROUPS solo",
        "LIST solo",
        "CREATE ties",
        "ADD ties a g 3",
        "ADD ties b g 3",
        "RANK ties 2",
        "QUIT",
    ], "Single-record dataset plus a fully tied ranking")


def cf_early_exits():
    emit("15_cf_early_exits", "control_flow", [
        "CREATE s",
        "ADD s a g 1",
        "QUIT",
        "this line must never be parsed",
        "CREATE s",
    ], "QUIT short-circuits the stream and trailing junk is ignored")


def cf_loops():
    emit("16_cf_loop_continue_break", "control_flow", [
        "CREATE loop",
        "ADD loop a aa 1",
        "ADD loop b bb 2",
        "ADD loop c aa 3",
        "LIST loop zz",
        "RANK loop 2 zz",
        "UPDATE loop 99 value 4",
        "UPDATE loop 2 name z",
        "UNDO 3",
        "LIST loop aa",
        "SUMMARY loop",
        "QUIT",
    ], "Empty filters, failed guards and a multi-step rollback across adds")


def err_syntax():
    emit("17_err_syntax_args", "error_handling", [
        "create",
        "CREATE",
        "CREATE a b",
        "ADD",
        "ADD a",
        "ADD a b",
        "ADD a b c",
        "ADD a b c 1.5",
        "ADD a b c +5",
        "ADD a b c 1000000001",
        "UPDATE a",
        "UPDATE a x y z",
        "DEL a",
        "DEL a x",
        "DEL a 0",
        "UNDO 0",
        "UNDO x",
        "QUIT extra",
        "QUIT",
    ], "Arity, numeric syntax and identifier validation each report once")


def err_recovery():
    emit("18_err_domain_recovery", "error_handling", [
        "CREATE r",
        "CREATE r",
        "ADD r a g 1",
        "ADD r b g 2",
        "UPDATE r 1 bogus 5",
        "UPDATE r 9 value 5",
        "DEL r 9",
        "SUMMARY empty",
        "SUMMARY r",
        "UNDO 2",
        "UNDO 99",
        "ADD r c g 3",
        "RANK r 1",
        "QUIT",
    ], "Duplicate, missing dataset/id and bad field, then clean recovery")


def stress_scale():
    lines = ["CREATE big"]
    for index in range(420):
        value = RNG.randint(-500, 500)
        lines.append("ADD big item%d %s %d" % (
            index, GROUPS[index % 4], value))
        if (index + 1) % 100 == 0:
            lines.append("SUMMARY big")
            lines.append("GROUPS big")
            lines.append("RANK big 5")
    for index in range(90):
        lines.append("UPDATE big %d value %d" % (
            index + 1, RNG.randint(-1000, 1000)))
        if (index + 1) % 30 == 0:
            lines.append("RANK big 4 east")
    for index in range(40):
        lines.append("DEL big %d" % (index + 1))
    for index in range(60):
        lines.append("ADD big late%d %s %d" % (
            index, GROUPS[(index + 2) % 4], RNG.randint(-500, 500)))
    lines.extend([
        "SUMMARY big",
        "GROUPS big",
        "RANK big 5",
        "LIST big north",
        "QUIT",
    ])
    emit("19_stress_scale", "stress", lines,
         "420 adds with periodic reports, 90 updates, 40 deletes, 60 late adds")


def stress_churn():
    lines = ["CREATE churn", "ADD churn anchor core 0"]
    for index in range(50):
        lines.append("ADD churn a%d grp%d %d" % (
            index, index % 3, RNG.randint(-300, 300)))
        lines.append("ADD churn b%d grp%d %d" % (
            index, (index + 1) % 3, RNG.randint(-300, 300)))
        lines.append("UPDATE churn 1 value %d" % RNG.randint(-50, 50))
        lines.append("DEL churn 1")
        lines.append("UNDO 1")
        if index % 5 == 0:
            lines.append("UNDO 1")
        if index % 4 == 0:
            lines.append("LIST churn")
        if index % 7 == 0:
            lines.append("SUMMARY churn")
        if index % 6 == 0:
            lines.append("GROUPS churn")
        if index % 8 == 0:
            lines.append("RANK churn 3")
    lines.extend(["SUMMARY churn", "GROUPS churn", "RANK churn 5", "QUIT"])
    emit("20_stress_adversarial_churn", "stress", lines,
         "50 interleaved add/update/delete/undo rounds with live queries")


def func_group_semantics():
    emit("21_func_group_semantics", "functional", [
        "CREATE g",
        "ADD g a red 1",
        "ADD g b blue 2",
        "ADD g c red 3",
        "DEL g 1",
        "GROUPS g",
        "LIST g red",
        "DEL g 3",
        "GROUPS g",
        "LIST g red",
        "SUMMARY g",
        "QUIT",
    ], "Removing a whole group updates distribution and empty filters")


def edge_capacity():
    lines = []
    for index in range(33):
        lines.append("CREATE ds%d" % index)
    lines.append("ADD ds0 n1 all 1")
    for value in range(2, 2001):
        lines.append("ADD ds0 n%d all %d" % (value, value))
    lines.extend([
        "ADD ds0 extra all 0",
        "UNDO",
        "ADD ds0 extra all 7",
        "SUMMARY ds0",
        "RANK ds0 2",
        "GROUPS ds0",
        "QUIT",
    ])
    emit("22_edge_capacity_limits", "boundary", lines,
         "32 dataset cap, 33rd rejected, 2000 row cap and rollback reuse")


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    smoke_basic()
    smoke_workflow()
    func_numeric_summary()
    func_groups()
    func_ranking()
    func_update()
    func_undo()
    func_delete()
    func_cross()
    func_mode()
    edge_empty()
    edge_thresholds()
    edge_zero_neg()
    edge_single()
    cf_early_exits()
    cf_loops()
    err_syntax()
    err_recovery()
    stress_scale()
    stress_churn()
    func_group_semantics()
    edge_capacity()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p226_data_summarizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    target = os.path.join(HERE, "manifest.json")
    with open(target, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
