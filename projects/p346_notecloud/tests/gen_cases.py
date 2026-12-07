"""Deterministic semantic-preservation case generator for NoteCloud."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
CASES = []


def case(cid, tag, lines, description):
    CASES.append({
        "id": cid,
        "tag": tag,
        "lines": lines,
        "description": description,
    })


def build_basic():
    case("01_smoke_basic", "smoke", [
        "NB main Main 10",
        "NOTE main n1 First 100 70 api",
        "NOTE main n2 Second 40 90 ui",
        "LIST main 0",
        "TOP 1",
        "STATS",
        "QUIT",
    ], "Create a notebook, two notes, list, rank and summarize.")

    case("02_smoke_workflow", "smoke", [
        "NB work Work 5",
        "NB home Home 5",
        "NOTE work w1 Design 240 88 api,ui",
        "NOTE work w2 Bugs 130 75 api",
        "NOTE home h1 Journal 90 60 life",
        "EDIT w1 260 92 api,ui,db",
        "DEL w2",
        "UNDO 1",
        "SYNC",
        "STATS",
        "LIST work 80",
        "QUIT",
    ], "Cross-notebook create, edit, delete, undo and sync workflow.")

    case("03_func_nb_lifecycle", "functional", [
        "NB alpha Alpha 2",
        "NB beta Beta 2",
        "NB alpha Clash 3",
        "NOTE alpha a1 AlphaOne 100 70 api",
        "NOTE alpha a2 AlphaTwo 50 60 -",
        "NOTE alpha a3 AlphaThree 10 10 ui",
        "NOTE beta b1 BetaOne 75 85 api",
        "LIST alpha 0",
        "STATS",
    ], "Notebook creation, duplicate rejection and per-notebook capacity.")

    case("04_func_notes_crud", "functional", [
        "NB box Box 3",
        "NOTE box x1 ExOne 12 40 -",
        "NOTE box x2 ExTwo 0 55 t1,t2",
        "EDIT x2 99 77 t2",
        "EDIT x1 13 41 t1",
        "DEL x1",
        "DEL x1",
        "NOTE box x1 New 7 20 -",
        "LIST box 0",
        "STATS",
    ], "Note CRUD plus reserved-id behaviour after deletion.")

    case("05_func_edit_tags", "functional", [
        "NB tags Tags 8",
        "NOTE tags a A 10 10 red,green,blue",
        "EDIT a 11 11 blue",
        "EDIT a 12 12 -",
        "EDIT a 13 13 solo",
        "EDIT a 14 14 a,b,c,d",
        "EDIT a 15 15 a,a",
        "EDIT a 16 16 a,b,c,d,e",
        "LIST tags 0",
        "STATS",
    ], "Tag list replacement, removal, growth and invalid tag shapes.")

    case("06_func_delete_undo", "functional", [
        "NB del Del 3",
        "NOTE del n1 One 10 30 x",
        "NOTE del n2 Two 20 40 x",
        "NOTE del n3 Three 30 50 y",
        "DEL n2",
        "DEL n3",
        "LIST del 0",
        "UNDO 1",
        "LIST del 0",
        "UNDO 2",
        "LIST del 0",
        "NOTE del n4 Four 44 44 z",
        "STATS",
    ], "Deletion restores notebook slots and undo replays inverse states.")

    case("07_func_list_filter", "functional", [
        "NB f Filter 6",
        "NOTE f a Fa 100 0 -",
        "NOTE f b Fb 101 59 api",
        "NOTE f c Fc 102 60 api",
        "NOTE f d Fd 103 89 db",
        "NOTE f e Fe 104 90 db",
        "NOTE f g Fg 105 1000 ui",
        "LIST f 0",
        "LIST f 60",
        "LIST f 89",
        "LIST f 90",
        "LIST f 1000",
        "LIST f 1001",
    ], "Score threshold sweeps across the LIST filter boundary.")

    case("08_func_top_ties", "functional", [
        "NB ties Ties 10",
        "NOTE ties z1 Same 10 50 api",
        "NOTE ties a1 Same 20 50 api",
        "NOTE ties m1 Same 30 50 ui",
        "NOTE ties z2 Zed 40 50 ui",
        "TOP 1",
        "TOP 3",
        "TOP 10",
        "LIST ties 50",
    ], "Deterministic tie breaking by title then identifier.")

    case("09_func_undo_stack", "functional", [
        "NB u Undo 5",
        "NOTE u k1 K1 5 10 -",
        "NOTE u k2 K2 6 20 -",
        "NOTE u k3 K3 7 30 -",
        "EDIT k2 66 22 t",
        "UNDO 1",
        "STATS",
        "UNDO 2",
        "STATS",
        "UNDO 3",
        "NOTE u k9 K9 9 90 q",
        "UNDO 1",
        "STATS",
    ], "Nested undo levels, exact depth checks and post-undo mutation.")

    case("10_func_sync_stats", "functional", [
        "NB s Sync 5",
        "NOTE s p1 P1 10 10 api",
        "NOTE s p2 P2 20 20 -",
        "SYNC",
        "SYNC",
        "EDIT p1 11 11 api,ui",
        "DEL p2",
        "SYNC",
        "STATS",
        "UNDO 2",
        "STATS",
        "SYNC",
    ], "Dirty tracking across sync, edit, delete and undo restoration.")


def build_advanced(rng):
    case("11_edge_empty", "boundary", [
        "",
        "",
        "   ",
        "\t\t",
        "  \t ",
    ], "Whitespace-only input terminates silently at EOF.")

    case("12_edge_thresholds", "boundary", [
        "NB c Cap 1",
        "NOTE c c1 C1 0 0 -",
        "NOTE c c2 C2 1 1 -",
        "DEL c1",
        "NOTE c c2 Dup 1 1 -",
        "NOTE c c3 C3 0 0 x",
        "LIST c 0",
        "NB big Big 200",
        "NOTE big g1 G1 100000 1000 tag",
        "LIST big 1000",
        "UNDO 0",
        "UNDO 1",
        "UNDO 1",
        "UNDO 1",
        "UNDO 1",
    ], "Capacity one, max score, zero byte note and exact undo depth.")

    case("13_edge_zero_neg_extremes", "boundary", [
        "NB ext Ext 3",
        "NB plus PlusNotebook +2",
        "NOTE ext e0 Zero 0 0 -",
        "NOTE ext e1 Max 100000 1000 a,b,c,d",
        "EDIT e1 -5 5 -",
        "EDIT e1 5 -5 -",
        "NOTE ext e2 Neg 12 -1 -",
        "NOTE ext e3 Plus +12 +99 -",
        "LIST ext 0",
        "STATS",
    ], "Zero and maximum integer fields plus signed out-of-range rejects.")

    case("14_edge_single_and_ties", "boundary", [
        "NB solo Solo 1",
        "NOTE solo one Only 42 7 tag",
        "TOP 1",
        "TOP 100",
        "LIST solo 7",
        "LIST solo 8",
        "STATS",
        "UNDO 1",
        "STATS",
        "TOP 1",
        "UNDO 1",
        "SYNC",
        "DEL one",
    ], "Single note notebook, empty results and undo on empty history.")

    case("15_cf_early_exits", "control_flow", [
        "NB e Early 5",
        "BADCMD",
        "NOTE e n1 N1 10 10 -",
        "STATS extra",
        "NOTE e n1 N1 10 10 -",
        "NOTE e n2 N2 11 11 t",
        "LIST e 100",
        "EDIT n1 12 12 t",
        "UNDO 0",
        "SYNC",
        "STATS",
        "QUIT",
        "NOTE e n3 N3 3 3 -",
        "STATS",
    ], "Guard clauses keep the session alive while QUIT stops the stream.")

    loop_lines = ["NB loop Loop 40"]
    for i in range(36):
        score = (i * 7) % 101
        body = i * 3
        tag = "-" if i % 5 == 0 else ("api" if i % 2 == 0 else "ui,db")
        loop_lines.append("NOTE loop t%d T%d %d %d %s" % (i, i, body, score, tag))
    loop_lines.extend([
        "DEL t34",
        "DEL t99",
        "UNDO 4",
        "LIST loop 50",
        "LIST loop 90",
        "TOP 5",
        "TOP 7",
        "STATS",
        "SYNC",
        "STATS",
    ])
    case("16_cf_loop_continue_break", "control_flow", loop_lines,
         "Bulk loop creation then filtered scans and repeated undo draining.")

    case("17_err_syntax_args", "error_handling", [
        "NOTE",
        "NOTE x",
        "nb small Small 2",
        "NB bad!name Name 2",
        "NB n2 Name with space",
        "NB n3 Name 0",
        "NB n4 Name 201",
        "NB n5 Name abc",
        "NB good Good 2",
        "NOTE good id1 Title 10 10 ok",
        "NOTE good id1 Other 10 10 -",
        "NOTE good x2 T -1 10 -",
        "NOTE good x3 T 10 1001 -",
        "NOTE good x4 T 10 10 a,,b",
        "NOTE good x5 T 10 10 a,b,c,d,e",
        "NOTE good x6 T 10 10 a,a",
        "NOTE good x7 ThisTitleIsWayTooLongForValidation 10 10 -",
        "EDIT ghost 10 10 -",
        "DEL ghost",
        "UNDO 1001",
        "UNDO",
        "UNDO 999",
        "LIST good 0 extra",
        "TOP 0",
        "TOP 101",
        "STATS",
        "QUIT now",
    ], "Malformed commands, arities, identifiers and numeric ranges.")

    case("18_err_domain_recovery", "error_handling", [
        "NOTE no n1 T 1 1 -",
        "NB core Core 2",
        "NOTE core n1 T 1 1 -",
        "NOTE core n2 T 2 2 -",
        "NOTE core n3 T 3 3 -",
        "NOTE core n1 T 1 1 -",
        "EDIT miss 1 1 -",
        "UNDO 50",
        "LIST absent 0",
        "TOP 2",
        "UNDO 1",
        "NOTE core n4 T 4 4 -",
        "LIST core 0",
        "STATS",
        "SYNC",
    ], "Domain errors followed by successful recovery operations.")

    stress = ["NB s1 ScaleOne 200", "NB s2 ScaleTwo 200", "NB s3 ScaleThree 200"]
    tag_pool = ["-", "api", "ui", "db", "api,ui", "db,perf"]
    for i in range(300):
        target = "s%d" % (1 + i % 3)
        score = rng.randrange(0, 1001)
        body = rng.randrange(0, 100001)
        stress.append("NOTE %s m%d M%d %d %d %s"
                      % (target, i, i, body, score, tag_pool[i % len(tag_pool)]))
    for i in range(300):
        if i % 10 == 0:
            stress.append("EDIT m%d %d %d api,db"
                          % (i, rng.randrange(0, 100001), rng.randrange(0, 1001)))
        elif i % 10 == 3:
            stress.append("DEL m%d" % i)
        elif i % 10 == 6:
            stress.append("LIST s%d %d" % (1 + i % 3, rng.randrange(0, 1001)))
        elif i % 10 == 8:
            stress.append("TOP %d" % rng.randrange(1, 30))
        else:
            stress.append("STATS" if i % 2 == 0 else "SYNC")
    stress.append("STATS")
    stress.append("QUIT")
    case("19_stress_scale", "stress", stress,
         "603 command scale run with ranked scans and integer aggregates.")

    churn = ["NB c1 ChurnOne 200", "NB c2 ChurnTwo 200"]
    churn_tag = ["api", "ui", "-", "db,api"]
    for i in range(110):
        target = "c%d" % (1 + i % 2)
        score = (i * 13) % 151
        body = (i * 31) % 500
        tag = churn_tag[i % 4]
        churn.append("NOTE %s n%d N%d %d %d %s" % (target, i, i, body, score, tag))
        if i % 11 == 0:
            churn.append("NOTE %s n%d N%d %d %d %s"
                         % (target, i, i, body, score, tag))
        if i % 3 == 0 and i >= 3:
            churn.append("EDIT n%d %d %d api" % (i - 2, body + 7, (score + 3) % 1000))
        if i % 5 == 0 and i >= 5:
            churn.append("DEL n%d" % (i - 4))
        if i % 7 == 0 and i >= 7:
            churn.append("UNDO 2")
        if i % 4 == 0:
            churn.append("LIST %s %d" % (target, (i * 9) % 120))
            churn.append("TOP 5")
        if i % 6 == 0:
            churn.append("STATS")
        if i % 8 == 0:
            churn.append("SYNC")
    churn.append("TOP 9")
    churn.append("UNDO 5")
    churn.append("STATS")
    case("20_stress_adversarial_churn", "stress", churn,
         "Interleaved create, edit, delete, undo and query churn.")

    case("21_func_multi_notebook_rank", "functional", [
        "NB p Prod 10",
        "NB r Research 10",
        "NB x Archive 10",
        "NOTE p p1 Shared 10 80 api",
        "NOTE r r1 Shared 20 80 api",
        "NOTE x x1 Shared 30 80 api",
        "NOTE p p2 Prod 40 95 db",
        "NOTE r r2 RLab 50 60 db",
        "NOTE x x2 Old 60 0 -",
        "TOP 6",
        "TOP 2",
        "LIST p 0",
        "LIST r 80",
        "STATS",
    ], "Global ranking across notebooks with cross-notebook tie breaks.")

    long_lines = ["NB main Main 120"]
    long_tags = ["api", "ui", "db", "perf", "design"]
    for i in range(40):
        tag = "-" if i % 7 == 0 else long_tags[i % 5]
        long_lines.append("NOTE main q%d Q%d %d %d %s"
                          % (i, i, rng.randrange(0, 90000),
                             rng.randrange(0, 1001), tag))
    for i in range(0, 40, 2):
        long_lines.append("EDIT q%d %d %d %s"
                          % (i, rng.randrange(0, 90000),
                             rng.randrange(0, 1001), long_tags[i % 5]))
    for i in range(0, 40, 5):
        long_lines.append("DEL q%d" % i)
    long_lines.extend([
        "LIST main 0",
        "TOP 12",
        "STATS",
        "SYNC",
        "UNDO 9",
        "LIST main 500",
        "TOP 20",
        "STATS",
        "SYNC",
        "UNDO 9",
        "STATS",
    ])
    for i in range(40, 60):
        long_lines.append("NOTE main q%d Q%d %d %d api"
                          % (i, i, rng.randrange(0, 90000),
                             rng.randrange(0, 1001)))
    long_lines.extend([
        "LIST main 900",
        "TOP 3",
        "STATS",
        "DEL q50",
        "UNDO 3",
        "SYNC",
        "STATS",
    ])
    case("22_func_long_session", "functional", long_lines,
         "Long mixed session with repeated ranking, sync and rollback.")


def main():
    rng = random.Random(2026)
    os.makedirs(CASES_DIR, exist_ok=True)
    build_basic()
    build_advanced(rng)
    manifest_cases = []
    for item in CASES:
        in_path = os.path.join(CASES_DIR, item["id"] + ".in")
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(item["lines"]) + "\n")
        manifest_cases.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + item["id"] + ".in",
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p346_notecloud",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
