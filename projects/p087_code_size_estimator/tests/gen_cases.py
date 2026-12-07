#!/usr/bin/env python3
"""Deterministic generator for the Code Size Estimator acceptance cases."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(2026)
LANGS = ["py", "js", "cpp", "c"]
KINDS = ["core", "util", "test"]
FIELDS = ["lang", "kind", "loc", "blank", "comment", "cplx"]


def add(fid, lang, kind, loc, blank, comment, cplx):
    return "ADD {} {} {} {} {} {} {}".format(
        fid, lang, kind, loc, blank, comment, cplx
    )


def render(lines):
    body = "\n".join(lines)
    if body:
        body += "\n"
    return body


def build_stress_scale():
    lines = []
    alive = {}
    for i in range(28):
        fid = "s{:03d}".format(i)
        lang = LANGS[i % 4]
        kind = KINDS[i % 3]
        loc = 20 + i * 7
        blank = i % 6
        comment = i % 9
        cplx = i * 3
        alive[fid] = [lang, kind, loc, blank, comment, cplx]
        lines.append(add(fid, lang, kind, loc, blank, comment, cplx))
    for step in range(560):
        choice = RNG.randint(0, 99)
        if choice < 34 and len(alive) < 150:
            fid = "s{:03d}".format(1000 + step)
            loc = RNG.randint(1, 400)
            blank = RNG.randint(0, min(30, loc))
            comment = RNG.randint(0, loc - blank)
            lang = RNG.choice(LANGS)
            kind = RNG.choice(KINDS)
            cplx = RNG.randint(0, 500)
            alive[fid] = [lang, kind, loc, blank, comment, cplx]
            lines.append(add(fid, lang, kind, loc, blank, comment, cplx))
        elif choice < 62 and alive:
            fid = RNG.choice(sorted(alive))
            field = RNG.choice(FIELDS)
            row = alive[fid]
            if field == "lang":
                row[0] = RNG.choice(LANGS)
                lines.append("SET {} lang {}".format(fid, row[0]))
            elif field == "kind":
                row[1] = RNG.choice(KINDS)
                lines.append("SET {} kind {}".format(fid, row[1]))
            elif field == "loc":
                row[2] = RNG.randint(max(1, row[3] + row[4]), 600)
                lines.append("SET {} loc {}".format(fid, row[2]))
            elif field == "blank":
                row[3] = RNG.randint(0, row[2] - row[4])
                lines.append("SET {} blank {}".format(fid, row[3]))
            elif field == "comment":
                row[4] = RNG.randint(0, row[2] - row[3])
                lines.append("SET {} comment {}".format(fid, row[4]))
            else:
                row[5] = RNG.randint(0, 800)
                lines.append("SET {} cplx {}".format(fid, row[5]))
        elif choice < 72 and alive:
            fid = RNG.choice(sorted(alive))
            del alive[fid]
            lines.append("DEL " + fid)
        elif choice < 80:
            lang = RNG.choice(LANGS + ["*"])
            kind = RNG.choice(KINDS + ["*"])
            lines.append("LIST {} {}".format(lang, kind))
        elif choice < 87:
            metric = RNG.choice(["loc", "code", "blank", "comment", "cplx", "density", "risk"])
            lines.append("RANK {} {}".format(RNG.randint(1, 12), metric))
        elif choice < 93:
            lines.append("STATS")
        elif choice < 97:
            lines.append("UNDO {}".format(RNG.randint(1, 4)))
        else:
            lines.append("REDO {}".format(RNG.randint(1, 3)))
    lines.append("LIST")
    lines.append("STATS")
    lines.append("HISTORY")
    return lines


def build_churn():
    lines = []
    for rnd in range(6):
        lines.append("BATCH BEGIN")
        for j in range(4):
            fid = "k{}x{}".format(rnd, j)
            loc = 30 + rnd * 10 + j
            blank = j + 1
            comment = j
            lines.append(add(fid, LANGS[(rnd + j) % 4], KINDS[j % 3], loc, blank, comment, rnd * 5 + j))
        lines.append("SET k{}x0 loc 90".format(rnd))
        lines.append("DEL k{}x3".format(rnd))
        lines.append("LIST")
        lines.append("STATS")
        lines.append("RANK 3 code")
        lines.append("BATCH ROLLBACK")
        lines.append("BATCH BEGIN")
        for j in range(3):
            fid = "m{}x{}".format(rnd, j)
            lines.append(add(fid, LANGS[j % 4], KINDS[(rnd + j) % 3], 40 + j, 2, 3, 10 + j))
        lines.append("SET m{}x1 comment 9".format(rnd))
        lines.append("DEL m{}x2".format(rnd))
        lines.append("BATCH COMMIT")
        lines.append("LIST")
        lines.append("STATS")
        lines.append("UNDO")
        lines.append("RANK 4 loc")
        lines.append("REDO")
        lines.append("UNDO 2")
        lines.append("LIST py")
        lines.append("REDO 3")
        lines.append("HISTORY")
        lines.append("ADD m{}x0 py core 4 1 1 1".format(rnd))
        lines.append("UNDO")
        lines.append("ADD z{} py test 7 0 0 0".format(rnd))
    lines.append("QUIT")
    return lines


def build_cases():
    cases = []

    def case(cid, tag, lines, desc):
        cases.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
            "lines": lines,
        })

    case("01_smoke_basic", "smoke", [
        "ADD a1 py core 120 10 20 30",
        "ADD a2 js util 60 5 5 8",
        "LIST",
        "STATS",
    ], "Add two files, list them and print aggregate statistics.")

    case("02_smoke_workflow", "smoke", [
        "ADD w1 py core 100 5 15 10",
        "ADD w2 js util 60 3 7 4",
        "SET w1 loc 140",
        "DEL w2",
        "LIST * *",
        "STATS",
        "UNDO",
        "STATS",
        "REDO",
        "HISTORY",
    ], "Basic create/update/delete/undo/redo workflow with history.")

    case("03_func_add_list", "functional", [
        add("aa", "py", "core", 120, 10, 20, 30),
        add("bb", "js", "util", 80, 4, 6, 12),
        add("cc", "cpp", "test", 45, 5, 5, 7),
        add("dd", "c", "core", 210, 20, 30, 44),
        add("ee", "py", "test", 33, 3, 0, 2),
        add("ff", "js", "core", 95, 0, 15, 19),
        "LIST",
        "LIST py",
        "LIST * test",
        "LIST cpp core",
        "LIST js",
        "LIST * *",
        "LIST c util",
    ], "Populate every language/kind and exercise filtered listings.")

    case("04_func_set_del", "functional", [
        add("s1", "py", "core", 100, 10, 20, 15),
        add("s2", "js", "util", 70, 5, 5, 9),
        add("s3", "c", "test", 50, 2, 3, 4),
        "SET s1 loc 160",
        "SET s1 blank 20",
        "SET s1 comment 30",
        "SET s1 cplx 40",
        "SET s2 lang cpp",
        "SET s2 kind core",
        "SET s2 loc 90",
        "SET s3 comment 10",
        "LIST",
        "STATS",
        "DEL s2",
        "LIST",
        "STATS c test",
    ], "Update every mutable field, then delete and recompute.")

    case("05_func_undo_redo", "functional", [
        add("u1", "py", "core", 100, 10, 10, 5),
        add("u2", "js", "core", 80, 8, 8, 4),
        add("u3", "cpp", "util", 60, 6, 6, 3),
        "SET u1 loc 150",
        "SET u2 comment 20",
        "DEL u3",
        "UNDO 2",
        "LIST",
        "REDO 1",
        "LIST",
        "HISTORY",
        "SET u1 cplx 11",
        "REDO",
        "HISTORY",
    ], "Undo multiple frames, redo, then clear the redo branch with a new mutation.")

    case("06_func_batch_rollback", "functional", [
        "BATCH BEGIN",
        add("b1", "py", "core", 50, 5, 5, 6),
        add("b2", "js", "test", 40, 4, 4, 5),
        "SET b1 loc 70",
        "DEL b2",
        "STATS",
        "BATCH ROLLBACK",
        "LIST",
        "STATS",
        "BATCH BEGIN",
        add("b3", "cpp", "util", 25, 2, 3, 4),
        "SET b3 comment 12",
        "BATCH COMMIT",
        "STATS",
        "UNDO",
        "LIST",
        "REDO",
        "HISTORY",
    ], "Eager batch mutations, full rollback, committed batch and composite undo.")

    case("07_func_rank_metrics", "functional", [
        add("r1", "py", "core", 300, 30, 90, 60),
        add("r2", "js", "util", 200, 10, 10, 20),
        add("r3", "cpp", "test", 120, 20, 40, 35),
        add("r4", "c", "core", 90, 0, 0, 8),
        add("r5", "py", "test", 500, 100, 200, 50),
        "RANK 3 loc",
        "RANK 2 code",
        "RANK 5 density",
        "RANK 4 risk",
        "RANK 1 blank",
        "RANK 3 comment",
        "RANK 2 cplx",
    ], "Rank by every supported metric with several top-K limits.")

    case("08_func_rank_ties", "functional", [
        add("t1", "py", "core", 100, 10, 10, 5),
        add("t2", "js", "core", 100, 10, 10, 5),
        add("t3", "c", "test", 100, 10, 10, 5),
        add("t4", "cpp", "util", 100, 10, 10, 5),
        "RANK 2 code",
        "RANK 9 density",
        "RANK 1 loc",
        "RANK 50 risk",
        "SET t3 kind core",
        "RANK 3 loc",
    ], "Equal metrics must fall back to ascending id ordering.")

    case("09_func_stats", "functional", [
        add("g1", "py", "core", 100, 10, 10, 5),
        add("g2", "py", "util", 40, 0, 0, 9),
        add("g3", "js", "core", 300, 100, 100, 30),
        add("g4", "c", "test", 60, 20, 0, 2),
        add("g5", "cpp", "core", 500, 50, 150, 70),
        "STATS",
        "STATS py",
        "STATS * core",
        "STATS c test",
        "STATS js util",
        "STATS",
    ], "Aggregates with filtered and empty subsets expose mean/median/outliers.")

    case("10_func_cross_state", "functional", [
        "BATCH BEGIN",
        add("x1", "py", "core", 100, 10, 20, 12),
        add("x2", "js", "util", 55, 5, 5, 6),
        "SET x1 loc 130",
        "BATCH COMMIT",
        "STATS",
        "RANK 2 density",
        "UNDO",
        "STATS",
        "RANK 2 density",
        "REDO",
        "DEL x2",
        "STATS",
        "UNDO",
        "LIST",
    ], "Cross-command state: batch, stats, rank, undo and redo interact.")

    case("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "  \t  ",
    ], "Whitespace-only stdin must produce no output and exit zero.")

    case("12_edge_thresholds", "boundary", [
        add("e1", "py", "core", 1, 0, 0, 0),
        add("e2", "c", "test", 20000, 20000, 0, 5000),
        add("e3", "js", "util", 20000, 0, 20000, 5000),
        add("e4", "cpp", "core", 20000, 10000, 10000, 5000),
        "LIST",
        "STATS",
        "RANK 1 loc",
        "RANK 50 code",
        "SET e1 loc 20000",
        "SET e1 blank 10000",
        "SET e1 comment 10000",
        "STATS",
    ], "Exact lower and upper numeric bounds plus limit boundaries.")

    case("13_edge_zero_neg_extremes", "boundary", [
        add("z0", "py", "core", 10, 0, 0, 0),
        "SET z0 cplx 0",
        "SET z0 blank 0",
        add("zneg", "py", "core", -1, 0, 0, 0),
        add("zbad", "py", "core", 10, -1, 0, 0),
        add("zplus", "py", "core", "+10", 0, 0, 0),
        add("zbig", "py", "core", 20001, 0, 0, 0),
        "SET z0 cplx -5",
        "SET z0 cplx 5000",
        "UNDO 5",
        "STATS",
        "REDO 2",
        "HISTORY",
    ], "Zero values, negative and signed tokens, and over-limit extremes.")

    case("14_edge_single_and_ties", "boundary", [
        add("v1", "py", "core", 50, 10, 10, 5),
        "STATS",
        "RANK 5 loc",
        "UNDO",
        "STATS",
        "REDO",
        add("v2", "js", "core", 50, 10, 10, 5),
        add("v3", "c", "test", 50, 10, 10, 5),
        "RANK 2 code",
        "RANK 9 density",
        "SET v2 comment 5",
        "STATS",
    ], "Single-record statistics, then a tie group ranked deterministically.")

    case("15_edge_all_blank_comment", "boundary", [
        add("h1", "py", "util", 100, 60, 40, 0),
        add("h2", "js", "core", 80, 80, 0, 10),
        add("h3", "c", "test", 40, 0, 40, 3),
        "STATS",
        "RANK 3 density",
        "RANK 3 risk",
        "LIST",
        "SET h1 comment 41",
        "SET h1 loc 101",
        "RANK 3 code",
    ], "All lines blank or comment yields zero code, density and outliers.")

    case("16_cf_early_exits", "control_flow", [
        add("q1", "py", "core", 10, 1, 1, 2),
        "BADCMD",
        "QUIT",
        add("q2", "js", "core", 20, 2, 2, 3),
        "STATS",
    ], "QUIT must exit immediately and ignore all trailing commands.")

    case("17_cf_loop_continue_break", "control_flow", [
        "BATCH BEGIN",
        add("c1", "py", "core", 30, 5, 5, 4),
        "BATCH BEGIN",
        "SET c1 loc 40",
        "LIST",
        "SET c1 blank 10",
        "STATS",
        "DEL c1",
        "UNDO",
        "BATCH COMMIT",
        "LIST",
        "HISTORY",
        "BATCH COMMIT",
        "BATCH ROLLBACK",
        "UNDO",
        "REDO",
    ], "Alternating guard branches: nested batch, blocked undo, commit, undo and redo.")

    case("18_err_syntax_args", "error_handling", [
        "FOO",
        "ADD",
        "ADD a py core 10 0 0",
        "ADD a py core 10 0 0 1 extra",
        "ADD a px core 10 0 0 1",
        "ADD a py nope 10 0 0 1",
        "ADD a py core ten 0 0 1",
        "ADD a py core 10 0 0 1x",
        "SET a",
        "SET a loc",
        "SET a loc ten",
        "SET a bogus 5",
        "RANK 0 loc",
        "RANK 2 nope",
        "LIST py extra more",
        "STATS xx",
        "BATCH",
        "BATCH JUMP",
        "UNDO 0",
        "REDO 101",
        "HISTORY extra",
        add("ok", "py", "core", 10, 0, 0, 1),
        "STATS",
    ], "Malformed commands must emit precise ERR codes and recover afterwards.")

    case("19_err_domain_recovery", "error_handling", [
        add("d1", "py", "core", 20, 2, 3, 5),
        add("d1", "js", "core", 20, 2, 3, 5),
        "SET nope loc 5",
        "DEL nope",
        "SET d1 blank 19",
        "SET d1 comment 19",
        "SET d1 loc 1",
        "LIST",
        "UNDO",
        "UNDO 2",
        "REDO",
        "BATCH COMMIT",
        "BATCH ROLLBACK",
        add("d2", "js", "util", 15, 3, 2, 1),
        "STATS",
    ], "Duplicate/missing ids and invariant violations followed by valid recovery.")

    case("20_stress_scale", "stress", build_stress_scale(),
         "Hundreds of deterministic adds, updates, deletes, queries and history moves.")

    case("21_stress_adversarial_churn", "stress", build_churn(),
         "Interleaved batch rollback/commit churn with undo, redo and queries.")

    return cases


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = build_cases()
    manifest_cases = []
    for item in cases:
        path = os.path.join(CASES, item["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(render(item.pop("lines")))
        item.pop("lines", None)
        manifest_cases.append(item)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p087_code_size_estimator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated {} cases".format(len(cases)))


if __name__ == "__main__":
    main()
