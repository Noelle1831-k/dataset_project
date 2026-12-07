"""Deterministic generator for the Project Tracker semantic-preservation suite."""

import json
import os
import random
import textwrap

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")

CASES = []


def case(cid, tag, desc, body):
    text = textwrap.dedent(body).strip("\n") + "\n"
    CASES.append({"id": cid, "tag": tag, "desc": desc, "text": text})


case("01_smoke_basic", "smoke", "create, start, log, list and stats", """
    ADD t1 alpha 2 500 alice
    SET t1 DOING
    LOG t1 120
    LIST alpha
    STATS alpha
    QUIT
""")

case("02_smoke_workflow", "smoke", "two projects with assignment and ranking", """
    ADD a1 apollo 5 400 alice
    ADD b1 borealis 3 250 bob
    ADD a2 apollo 4 900 carol
    ASSIGN b1 dave
    SET a1 DOING
    LOG a1 200
    SET a1 DONE
    RANK apollo 3
    LIST apollo
    LIST borealis
    STATS borealis
""")

case("03_func_add_set_list", "functional", "status transitions across three tasks", """
    ADD x1 core 1 10 ann
    ADD x2 core 5 20 ben
    ADD x3 core 3 30 cal
    SET x1 DOING
    SET x2 DOING
    SET x3 DOING
    SET x1 DONE
    SET x2 DONE
    LIST core
    LIST core TODO
    LIST core DOING
    LIST core DONE
""")

case("04_func_assign_relog", "functional", "reassignment revisions and repeated logging", """
    ADD j1 jet 4 300 ann
    ASSIGN j1 bob
    ASSIGN j1 cara
    SET j1 DOING
    LOG j1 40
    LOG j1 60
    LOG j1 100
    LIST jet
    UNDO 2
    LIST jet
    STATS jet
""")

case("05_func_priority_rank_ties", "functional", "priority then actual then estimate then id tie-break", """
    ADD k1 kite 5 800 zed
    ADD k2 kite 5 800 amy
    ADD k3 kite 5 500 bob
    ADD k4 kite 5 900 cid
    ADD k5 kite 3 100 dan
    SET k1 DOING
    LOG k1 250
    SET k2 DOING
    LOG k2 250
    SET k3 DOING
    LOG k3 400
    SET k4 DOING
    LOG k4 100
    RANK kite 10
    RANK kite 3
""")

case("06_func_stats_aggregate", "functional", "sums, integer mean, median and efficiency", """
    ADD s1 shop 1 0 eve
    ADD s2 shop 2 100 eve
    ADD s3 shop 4 300 eve
    ADD s4 shop 5 1000 eve
    SET s1 DOING
    SET s2 DOING
    SET s3 DOING
    SET s4 DOING
    LOG s1 10
    LOG s2 500
    LOG s3 250
    LOG s4 125
    SET s3 DONE
    STATS shop
""")

case("07_func_filtered_listing", "functional", "status and minimum priority filters", """
    ADD f1 forge 1 50 ivy
    ADD f2 forge 2 60 ivy
    ADD f3 forge 3 70 ivy
    ADD f4 forge 4 80 ivy
    ADD f5 forge 5 90 ivy
    SET f2 DOING
    SET f4 DOING
    SET f5 DONE
    LIST forge TODO 4
    LIST forge DOING 2
    LIST forge DONE 5
    LIST forge TODO 5
    LIST other
""")

case("08_func_undo_chain", "functional", "multi-step rollback replays inverse snapshots", """
    ADD u1 ultra 2 200 kim
    SET u1 DOING
    LOG u1 50
    ASSIGN u1 lee
    LOG u1 70
    UNDO 3
    LIST ultra
    STATS ultra
    UNDO 1
    LIST ultra
""")

case("09_func_delete_undo_restore", "functional", "delete removes and undo restores the record", """
    ADD d1 delta 3 300 max
    ADD d2 delta 4 400 max
    SET d2 DOING
    LOG d2 90
    DEL d1
    LIST delta
    STATS delta
    UNDO 1
    LIST delta
    STATS delta
""")

case("10_func_cross_project_scan", "functional", "listing is scoped per project", """
    ADD q1 quartz 2 20 nia
    ADD q2 quartz 4 40 nia
    ADD r1 ruby 5 60 omar
    ADD q3 quartz 1 80 nia
    ASSIGN q2 pam
    SET q3 DOING
    LIST quartz
    LIST ruby
    RANK ruby 5
    STATS quartz
    STATS ruby
""")

case("11_edge_empty", "boundary", "empty and whitespace-only input", """
    
    
	
""")

case("12_edge_thresholds", "boundary", "exact range boundaries for priority, estimate and actual", """
    ADD t1 lim 1 0 aa
    ADD t2 lim 5 1000000 bb
    ADD t3 lim 0 10 cc
    ADD t4 lim 6 10 cc
    ADD t5 lim 3 1000001 cc
    SET t1 DOING
    LOG t1 1000000
    LOG t1 1
    LOG t1 0
    UNDO 0
    UNDO 1000
    LIST lim
    STATS lim
""")

case("13_edge_zero_neg_extremes", "boundary", "signed, zero-padded and oversized integers", """
    ADD z1 zero 1 +5 007 aa
    ADD z1 zero 1 5 bb
    ADD z2 zero 2 -0 9 cc
    ADD z3 zero -1 0 dd
    ADD z4 zero 3 9999999999 ee
    ADD z5 zero 2 10 ff
    LOG z5 -5
    LOG z5 1
    STATS zero
""")

case("14_edge_single_and_ties", "boundary", "single task project with generous top-k", """
    ADD o1 one 1 10 solo
    RANK one 1000
    LIST one
    STATS one
    SET o1 DOING
    LOG o1 1
    RANK one 1
    LIST one DOING
""")

case("15_cf_early_exits", "control_flow", "guard clauses reject bad rows early then recover", """
    ADD g1 gate 1 10 aa
    SET g9 DOING
    SET g1 BOGUS
    LOG g1 0
    DEL g9
    LIST gate
    SET g1 DOING
    LOG g1 12
    ASSIGN g1 bb
    LIST gate DOING
    STATS gate
""")

case("16_cf_loop_continue_break", "control_flow", "scan loops skip non-matching rows", """
    ADD c1 corn 5 10 aa
    ADD c2 corn 4 10 bb
    ADD c3 corn 3 10 cc
    ADD c4 corn 2 10 dd
    ADD c5 corn 1 10 ee
    SET c1 DOING
    SET c3 DOING
    SET c5 DONE
    LIST corn TODO 4
    LIST corn DOING 1
    RANK corn 2
    RANK corn 99
""")

case("17_err_syntax_args", "error_handling", "unknown verbs and malformed arity", """
    BOGUS
    add x
    ADD
    ADD e1 eth 3
    ADD e1 eth 3 10
    ADD e1 eth 3 10 aa extra
    LIST
    RANK eth
    UNDO 1 2
    SET e1
    DEL
    ASSIGN e1
    LOG e1
    STATS
    LIST eth 1
    ADD e1 eth 3 10 aa
    LIST eth
""")

case("18_err_domain_recovery", "error_handling", "duplicate, missing, state errors then valid recovery", """
    ADD e1 eth 3 10 aa
    ADD e1 eth 3 10 aa
    SET e1 DONE
    SET e1 TODO
    ASSIGN e1 aa
    DEL e8
    LOG e1 100
    LOG e8 100
    SET e1 DOING
    SET e1 DOING
    LOG e1 100
    SET e1 DONE
    LOG e1 50
    ASSIGN e1 zz
    LIST eth DONE
    STATS eth
    UNDO 4
    LIST eth
""")

case("21_func_median_even_odd", "functional", "median of even and odd estimate sets", """
    ADD m1 med 1 10 aa
    ADD m2 med 1 20 aa
    ADD m3 med 1 40 aa
    STATS med
    ADD m4 med 5 90 aa
    STATS med
    SET m1 DOING
    LOG m1 15
    STATS med
""")

case("22_edge_capacity_limits", "boundary", "actual and estimate capacity ceilings", """
    ADD p1 peak 5 1000000 aa
    SET p1 DOING
    LOG p1 999999
    LOG p1 1
    LOG p1 2
    UNDO 2
    LIST peak
    ADD p2 peak 5 0 bb
    SET p2 DOING
    LOG p2 500000
    STATS peak
    DEL p1
    STATS peak
""")

case("23_cf_undo_depth_guard", "control_flow", "undo drains until the history guard trips", """
    ADD w1 wave 1 10 aa
    SET w1 DOING
    LOG w1 10
    ASSIGN w1 bb
    UNDO 1
    UNDO 1
    LIST wave
    UNDO 1
    UNDO 1
    LIST wave
    UNDO 1
    STATS wave
""")

case("24_func_quit_and_blank", "functional", "blank lines ignored and QUIT terminates the stream", """
    ADD n1 node 2 20 aa

    LIST node
    QUIT
    ADD n2 node 5 99 bb
    LIST node
""")


def build_stress_scale():
    rng = random.Random(2026)
    projects = ["pr%02d" % i for i in range(1, 9)]
    lines = []
    for i in range(1, 181):
        project = projects[(i * 7) % 8]
        pri = (i % 5) + 1
        est = (i * 37) % 900
        who = "u%d" % (i % 9)
        lines.append("ADD t%03d %s %d %d %s" % (i, project, pri, est, who))
    for i in range(1, 181):
        lines.append("SET t%03d DOING" % i)
    for i in range(1, 181):
        ms = rng.randint(1, 60)
        lines.append("LOG t%03d %d" % (i, ms))
    for i in range(1, 181, 2):
        lines.append("SET t%03d DONE" % i)
    for step in range(60):
        project = projects[step % 8]
        if step % 4 == 0:
            lines.append("LIST %s DOING" % project)
        elif step % 4 == 1:
            lines.append("RANK %s %d" % (project, (step % 7) + 1))
        elif step % 4 == 2:
            lines.append("STATS %s" % project)
        else:
            lines.append("LIST %s DONE 3" % project)
    return "\n".join(lines)


def build_stress_churn():
    rng = random.Random(2026)
    lines = []
    for i in range(1, 61):
        lines.append("ADD c%02d churn %d %d dev%d" % (i, (i % 5) + 1, i * 3, i % 7))
    for step in range(320):
        tid = "c%02d" % ((step * 11) % 60 + 1)
        op = step % 9
        if op == 0:
            lines.append("SET %s DOING" % tid)
        elif op == 1:
            lines.append("LOG %s %d" % (tid, rng.randint(1, 40)))
        elif op == 2:
            lines.append("ASSIGN %s dev%d" % (tid, step % 9))
        elif op == 3:
            lines.append("DEL %s" % tid)
        elif op == 4:
            lines.append("UNDO 1")
        elif op == 5:
            lines.append("LIST churn DOING")
        elif op == 6:
            lines.append("RANK churn 4")
        elif op == 7:
            lines.append("STATS churn")
        else:
            lines.append("UNDO 2")
    lines.append("LIST churn")
    lines.append("STATS churn")
    return "\n".join(lines)


CASES.append({"id": "19_stress_scale", "tag": "stress", "desc": "760 sequential commands over eight projects", "text": build_stress_scale() + "\n"})
CASES.append({"id": "20_stress_adversarial_churn", "tag": "stress", "desc": "interleaved add update delete undo and query churn", "text": build_stress_churn() + "\n"})
CASES.sort(key=lambda c: c["id"])


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p441_project_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for item in CASES:
        in_name = item["id"] + ".in"
        out_name = item["id"] + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as fh:
            fh.write(item["text"])
        manifest["cases"].append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["desc"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("wrote %d cases" % len(CASES))


if __name__ == "__main__":
    main()
