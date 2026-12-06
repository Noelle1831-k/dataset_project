#!/usr/bin/env python3
"""Deterministic semantic-preservation case generator for Culture Explorer."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
RNG = random.Random(2026)
ENTRIES = []
MEDIUMS = ("LIT", "MUS", "ART", "FILM")
CULTURES = ("japan", "india", "italy", "ghana", "peru", "iran")


def emit(cid, tag, lines, desc):
    body = "\n".join(lines)
    if body:
        body += "\n"
    with open(os.path.join(CASE_DIR, cid + ".in"), "w", encoding="utf-8") as fh:
        fh.write(body)
    ENTRIES.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        }
    )


def stress_scale():
    lines = []
    for i in range(1, 301):
        wid = "s%d" % i
        lines.append(
            "ADD %s %s %s %d %d"
            % (wid, MEDIUMS[i % 4], CULTURES[i % 6], 1200 + (i * 7) % 800, (i * 13) % 101)
        )
    for _ in range(150):
        lines.append("UPDATE s%d %d" % (RNG.randint(1, 300), RNG.randint(0, 100)))
    for _ in range(40):
        lines.append("DEL s%d" % RNG.randint(1, 300))
    for _ in range(110):
        pick = RNG.randint(0, 2)
        if pick == 0:
            lines.append("LIST %s %s" % (RNG.choice(MEDIUMS), RNG.choice(CULTURES)))
        elif pick == 1:
            lines.append("RANK %s %d" % (RNG.choice(MEDIUMS), RNG.choice([1, 3, 7, 20])))
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def stress_churn():
    lines = []
    pool = ["k%d" % i for i in range(1, 41)]
    fresh = 41
    for step in range(120):
        lines.append(
            "ADD k%d %s %s %d %d"
            % (
                fresh,
                MEDIUMS[fresh % 4],
                CULTURES[fresh % 6],
                1300 + (fresh * 11) % 700,
                (fresh * 17) % 101,
            )
        )
        fresh += 1
        if step % 17 == 0:
            lines.append("")
        for _ in range(3):
            action = RNG.randint(0, 5)
            target = RNG.choice(pool)
            if action == 0:
                lines.append("UPDATE %s %d" % (target, RNG.randint(0, 100)))
            elif action == 1:
                lines.append("DEL " + target)
            elif action == 2:
                lines.append("UNDO")
            elif action == 3:
                lines.append("LIST %s *" % RNG.choice(MEDIUMS))
            elif action == 4:
                lines.append("RANK * %d" % RNG.choice([1, 2, 7]))
            else:
                lines.append("STATS")
    lines.extend(["STATS", "RANK * 5", "QUIT"])
    return lines


def build():
    os.makedirs(CASE_DIR, exist_ok=True)
    emit(
        "01_smoke_basic",
        "smoke",
        [
            "ADD b1 LIT haiku 1689 88",
            "ADD b2 MUS gamelan 1950 74",
            "ADD b3 ART ukiyo 1830 91",
            "LIST * *",
            "RANK * 2",
            "STATS",
            "QUIT",
        ],
        "Basic add, list, rank and stats smoke flow.",
    )
    emit(
        "02_smoke_workflow",
        "smoke",
        [
            "ADD w1 LIT poem 1820 65",
            "ADD w2 FILM silent 1925 80",
            "ADD w3 MUS chorus 1750 90",
            "UPDATE w1 71",
            "DEL w2",
            "UNDO",
            "LIST * *",
            "STATS",
            "QUIT",
        ],
        "Smoke workflow with update, delete and undo.",
    )
    emit(
        "03_func_add_update",
        "functional",
        [
            "ADD a1 LIT sonnet 1609 72",
            "ADD a2 MUS raga 1750 84",
            "ADD a3 ART mural 1932 61",
            "ADD a4 FILM noir 1948 95",
            "ADD a5 LIT novel 1866 58",
            "ADD a6 ART print 1820 77",
            "UPDATE a1 79",
            "UPDATE a3 68",
            "UPDATE a6 91",
            "UPDATE a4 95",
            "LIST * *",
            "STATS",
        ],
        "Adds across all mediums then updates several scores.",
    )
    emit(
        "04_func_delete_undo",
        "functional",
        [
            "ADD x1 LIT ode 1700 60",
            "ADD x2 MUS drum 1900 75",
            "ADD x3 FILM reel 1955 82",
            "DEL x2",
            "LIST * *",
            "UNDO",
            "LIST * *",
            "DEL zz",
            "DEL x3",
            "DEL x1",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS",
            "QUIT",
        ],
        "Delete and multi-step undo restoring removed records.",
    )
    emit(
        "05_func_list_filter",
        "functional",
        [
            "ADD f1 LIT japan 1010 40",
            "ADD f2 LIT japan 1400 55",
            "ADD f3 MUS india 1500 70",
            "ADD f4 ART italy 1620 66",
            "ADD f5 FILM ghana 1960 88",
            "ADD f6 MUS japan 1990 93",
            "LIST LIT *",
            "LIST * japan",
            "LIST MUS japan",
            "LIST FILM *",
            "LIST * *",
        ],
        "Filtered listings with medium, culture and wildcard predicates.",
    )
    emit(
        "06_func_rank_ties",
        "functional",
        [
            "ADD r1 ART a 1900 80",
            "ADD r2 ART b 1950 80",
            "ADD r3 ART c 1950 80",
            "ADD r4 ART d 1970 91",
            "ADD r5 MUS m 1990 70",
            "RANK ART 3",
            "RANK * 5",
            "RANK * 2",
            "RANK * 99",
        ],
        "Ranking with score, year and id tie-breaking plus oversized k.",
    )
    emit(
        "07_func_stats_mixed",
        "functional",
        [
            "ADD t1 LIT a 1800 30",
            "ADD t2 LIT b 1850 50",
            "ADD t3 MUS c 1900 60",
            "ADD t4 ART d 1920 80",
            "ADD t5 FILM e 1970 95",
            "STATS",
            "DEL t2",
            "STATS",
            "RANK * 3",
        ],
        "Aggregate statistics before and after a deletion.",
    )
    emit(
        "08_func_undo_chain",
        "functional",
        [
            "ADD u1 LIT c 1800 50",
            "UPDATE u1 60",
            "UPDATE u1 70",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS",
            "LIST * *",
            "UNDO",
            "STATS",
        ],
        "Nested update undo chain unwinding back to an empty store.",
    )
    emit(
        "09_func_cross_state",
        "functional",
        [
            "ADD c1 LIT a 1700 66",
            "ADD c2 LIT b 1750 72",
            "DEL c1",
            "LIST LIT *",
            "UNDO",
            "UPDATE c1 95",
            "RANK LIT 2",
            "DEL c2",
            "STATS",
            "UNDO",
            "STATS",
        ],
        "Cross-command state after delete, undo, update and restore.",
    )
    emit(
        "10_func_wildcards",
        "functional",
        [
            "ADD g1 LIT japan 1500 61",
            "ADD g2 ART japan 1700 72",
            "ADD g3 FILM japan 1950 83",
            "ADD g4 MUS india 1600 94",
            "LIST * *",
            "LIST LIT *",
            "LIST * japan",
            "LIST ART japan",
            "RANK * 3",
            "RANK FILM 1",
        ],
        "Wildcard combinations across listing and ranking.",
    )
    emit(
        "11_edge_empty",
        "boundary",
        ["", "   ", "\t", ""],
        "Whitespace-only input produces no output.",
    )
    emit(
        "12_edge_thresholds",
        "boundary",
        [
            "ADD t0 LIT c 1000 0",
            "ADD t1 MUS c 2100 100",
            "ADD t2 ART c 1000 1",
            "RANK * 3",
            "RANK * 1",
            "LIST * c",
            "UPDATE t1 100",
            "STATS",
            "ADD t3 FILM c 999 50",
            "ADD t4 FILM c 1000 101",
            "RANK * 1000",
            "RANK * 1001",
            "QUIT",
        ],
        "Boundary sweeps for year, score and rank limits.",
    )
    emit(
        "13_edge_zero_neg_extremes",
        "boundary",
        [
            "ADD n1 LIT c 1000 0",
            "UPDATE n1 -1",
            "ADD n2 MUS c 0999 50",
            "ADD n3 ART c +1000 +100",
            "ADD n4 LIT c 1000000000 5",
            "ADD n5 LIT c 1000 999999999999",
            "DEL n1",
            "STATS",
            "UNDO",
            "STATS",
        ],
        "Zero, negative, signed and oversized integer extremes.",
    )
    emit(
        "14_edge_single_and_ties",
        "boundary",
        [
            "ADD s1 FILM solo 2000 42",
            "RANK * 5",
            "LIST * *",
            "LIST LIT *",
            "UPDATE s1 42",
            "UNDO",
            "STATS",
            "QUIT",
        ],
        "Single record, oversized k, empty filter and equal-value update.",
    )
    emit(
        "15_cf_early_exits",
        "control_flow",
        [
            "ADD q1 LIT a 1800 55",
            "BOGUS",
            "QUIT now",
            "ADD q2 MUS b 1900 66",
            "QUIT",
            "ADD q3 ART c 2000 77",
        ],
        "Early exit guards, extra QUIT arguments and dead trailing input.",
    )
    emit(
        "16_cf_loop_continue_break",
        "control_flow",
        [
            "",
            "ADD l1 LIT a 1700 40",
            "",
            "LIST * *",
            "ADD l2 MUS b 1750 41",
            "ADD l3 ART c 1800 42",
            "NOPE",
            "",
            "UPDATE l1 90",
            "UPDATE l2 91",
            "UPDATE l3 92",
            "LIST * *",
            "DEL l2",
            "",
            "RANK * 3",
            "UNDO",
            "DEL l1",
            "DEL l3",
            "STATS",
            "LIST * *",
            "UNDO",
            "UNDO",
            "STATS",
            "QUIT",
        ],
        "Alternating valid and invalid commands with blank lines and guards.",
    )
    emit(
        "17_err_syntax_args",
        "error_handling",
        [
            "ADD",
            "ADD a LIT j 1800",
            "UPDATE a",
            "DEL",
            "UNDO x",
            "LIST a",
            "LIST BAD ja",
            "LIST LIT bad*c",
            "RANK BAD 3",
            "RANK LIT x",
            "RANK LIT 0",
            "ADD good LIT j 1800 40",
            "foo bar",
            "quit",
            "STATS extra",
            "QUIT",
        ],
        "Syntax, argument count and token validation error matrix.",
    )
    emit(
        "18_err_domain_recovery",
        "error_handling",
        [
            "ADD d1 LIT j 1900 55",
            "ADD d1 LIT k 1950 60",
            "UPDATE zz 88",
            "DEL zz",
            "UNDO",
            "UNDO",
            "STATS",
            "ADD d2 MUS q 1999 70",
            "UPDATE d2 90",
            "RANK * 2",
            "QUIT",
        ],
        "Domain errors followed by successful recovery operations.",
    )
    emit(
        "19_stress_scale",
        "stress",
        stress_scale(),
        "Six hundred deterministic operations over a large catalogue.",
    )
    emit(
        "20_stress_adversarial_churn",
        "stress",
        stress_churn(),
        "Interleaved add, update, delete, undo, list, rank and stats churn.",
    )
    emit(
        "21_func_rank_year_tiebreak",
        "functional",
        [
            "ADD y1 ART a 1900 77",
            "ADD y2 ART b 1990 77",
            "ADD y3 ART c 1990 77",
            "ADD y4 ART d 1950 77",
            "RANK ART 4",
            "RANK * 2",
            "STATS",
        ],
        "Year and id secondary keys under a fully tied score.",
    )
    emit(
        "22_func_stats_empty",
        "functional",
        [
            "STATS",
            "ADD e1 FILM f 2000 30",
            "DEL e1",
            "STATS",
            "UNDO",
            "STATS",
            "LIST * *",
            "QUIT",
        ],
        "Empty statistics, delete and undo restoring a single record.",
    )
    manifest = {"schema_version": "2.0", "task_id": "p486_culture_explorer"}
    manifest["default_timeout_ms"] = 2000
    manifest["float_tol"] = None
    manifest["cases"] = ENTRIES
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")


if __name__ == "__main__":
    build()
