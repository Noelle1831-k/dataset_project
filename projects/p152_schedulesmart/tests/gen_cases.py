#!/usr/bin/env python3
"""Deterministic generator for the ScheduleSmart semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK_ID = "p152_schedulesmart"


def emit(name, tag, body, description):
    return {"id": name, "tag": tag, "body": body, "description": description}


def add_cases():
    rng = random.Random(2026)
    blocks = []

    basic = "\n".join([
        "ADD alpha write_spec 90 3 4",
        "ADD beta build_engine 120 2 5",
        "ADD gamma review_notes 60 5 2",
        "SCHED",
        "STATS",
        "RANK 2",
        "QUIT",
    ])
    blocks.append(emit("01_smoke_basic", "smoke", basic,
                       "small schedule with sched/stats/rank output and QUIT"))

    workflow = "\n".join([
        "ADD alpha design_api 200 4 3",
        "ADD beta parse_input 45 1 5",
        "ADD gamma write_docs 300 7 2",
        "UPD alpha prio 5",
        "UPD beta dur 60",
        "SCHED",
        "DEL gamma",
        "STATS",
        "UNDO",
        "STATS",
    ])
    blocks.append(emit("02_smoke_workflow", "smoke", workflow,
                       "add/update/delete/undo cycle with statistics after each step"))

    functional = []
    functional.append(("03_func_sched_order",
                       "\n".join([
                           "ADD t1 flex_slot 120 9 1",
                           "ADD t2 tight_fix 100 2 3",
                           "ADD t3 mid_fix 120 4 5",
                           "ADD t4 quick 30 1 4",
                           "SCHED",
                       ]), "EDF ordering with priority tie-break and late detection"))
    functional.append(("04_func_rank_ties",
                       "\n".join([
                           "ADD a1 same_one 60 10 3",
                           "ADD a2 same_two 60 10 3",
                           "ADD a3 same_three 60 10 3",
                           "ADD a4 higher 50 10 4",
                           "RANK 3",
                       ]), "equal-score ties break by ascending id"))
    functional.append(("05_func_update_fields",
                       "\n".join([
                           "ADD z1 task_one 100 20 2",
                           "UPD z1 dur 480",
                           "UPD z1 deadline 1",
                           "UPD z1 prio 5",
                           "STATS",
                           "SCHED",
                       ]), "all three update fields reachable and reflected"))
    functional.append(("06_func_delete_scan",
                       "\n".join([
                           "ADD d1 keep_a 210 3 5",
                           "ADD d2 drop_me 90 3 1",
                           "ADD d3 keep_b 250 6 4",
                           "ADD d4 keep_c 30 6 2",
                           "DEL d2",
                           "STATS",
                           "SCHED",
                       ]), "deletion shrinks the scan set used by stats and sched"))
    functional.append(("07_func_undo_chain",
                       "\n".join([
                           "ADD u1 first 100 2 3",
                           "ADD u2 second 200 3 4",
                           "DEL u1",
                           "UNDO",
                           "UNDO",
                           "STATS",
                           "UNDO",
                           "STATS",
                       ]), "successive snapshots restore older states in order"))
    functional.append(("08_func_cross_command",
                       "\n".join([
                           "ADD c1 plan_a 300 10 2",
                           "ADD c2 plan_b 180 10 2",
                           "UPD c2 deadline 2",
                           "SCHED",
                           "RANK 5",
                           "STATS",
                           "DEL c1",
                           "SCHED",
                       ]), "state changes feed every downstream query"))
    functional.append(("09_func_median_even",
                       "\n".join([
                           "ADD n1 a 10 4 1",
                           "ADD n2 b 21 4 2",
                           "ADD n3 c 34 4 3",
                           "ADD n4 d 41 4 4",
                           "STATS",
                       ]), "even-count median uses floored pair average"))
    functional.append(("10_func_capacity_pack",
                       "\n".join([
                           "ADD p1 p_one 240 1 3",
                           "ADD p2 p_two 240 1 2",
                           "ADD p3 p_three 240 1 5",
                           "ADD p4 p_four 30 1 1",
                           "SCHED",
                       ]), "exact 480-minute day packing with overflow"))
    blocks.extend(emit(n, "functional", b, d) for n, b, d in functional)

    boundary = []
    boundary.append(("11_edge_empty", "   \n\n\t\n   \nQUIT\nQUIT\n",
                     "whitespace-only stdin exits cleanly"))
    boundary.append(("12_edge_thresholds", "\n".join([
        "ADD b1 t_low 1 1 1",
        "ADD b2 t_high 1440 365 5",
        "ADD b3 t_over 1441 1 1",
        "ADD b4 t_zero 0 1 1",
        "ADD b5 t_day0 10 0 1",
        "ADD b6 t_day366 10 366 1",
        "ADD b7 t_prio6 10 1 6",
        "UPD b1 dur 1440",
        "UPD b1 dur 1",
        "UPD b1 deadline 365",
        "UPD b2 prio 1",
        "STATS",
    ]), "inclusive bounds accepted, one past the bound rejected"))
    boundary.append(("13_edge_zero_neg_extremes", "\n".join([
        "ADD g1 neg_one 10 1 1",
        "UPD g1 dur -5",
        "UPD g1 deadline -1",
        "UPD g1 prio +0",
        "ADD g2 big_num 99999999999 1 1",
        "RANK 0",
        "RANK -2",
        "RANK 1000",
        "STATS",
    ]), "signed, zero and oversized integers map to ERR codes"))
    boundary.append(("14_edge_single_and_ties", "\n".join([
        "ADD s1 only_task 480 1 3",
        "SCHED",
        "STATS",
        "RANK 1000",
        "ADD s2 twin_a 480 1 3",
        "ADD s3 twin_b 480 1 3",
        "SCHED",
        "STATS",
        "RANK 3",
    ]), "single task then three identical-duration ties"))
    blocks.extend(emit(n, "boundary", b, d) for n, b, d in boundary)

    cf = []
    cf.append(("15_cf_early_exits", "\n".join([
        "ADD e1 early_one 10 1 1",
        "ADD e1 duplicate 20 2 2",
        "ADD e2 valid_after 30 3 3",
        "DEL ghost_id",
        "DEL e1",
        "UPD e2 nope 4",
        "UPD e2 prio 5",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
    ]), "guard-clause early returns interleaved with valid recovery"))
    cf.append(("16_cf_loop_continue_break", "\n".join([
        "ADD l1 loop_a 300 1 1",
        "ADD l2 loop_b 200 1 2",
        "ADD l3 loop_c 100 2 3",
        "ADD l4 loop_d 400 2 4",
        "ADD l5 loop_e 50 3 5",
        "SCHED",
        "RANK 4",
        "DEL l2",
        "SCHED",
        "STATS",
        "QUIT",
        "ADD ignored after quit 1 1 1",
    ]), "packing loop skips full days then stops at QUIT"))
    blocks.extend(emit(n, "control_flow", b, d) for n, b, d in cf)

    err = []
    err.append(("17_err_syntax_args", "\n".join([
        "ADD",
        "ADD only_id",
        "ADD e1 name 10 1",
        "ADD e1 name 10 1 2 3",
        "UPD e1 dur",
        "DEL",
        "RANK",
        "STATS extra",
        "SCHED extra",
        "UNDO extra",
        "FLUSH",
        "",
        "ADD ok1 good_task 10 1 2",
        "STATS",
    ]), "arity errors for every command followed by valid recovery"))
    err.append(("18_err_domain_recovery", "\n".join([
        "ADD Bad_ID name 10 1 1",
        "ADD good1 bad name! 10 1 1",
        "ADD good2 task_name abc 1 1",
        "ADD good3 task_name 10 1 9",
        "UPD good2 dur 0",
        "UPD missing_id dur 10",
        "DEL missing_id",
        "ADD good2 again 20 2 2",
        "SCHED",
        "STATS",
        "UNDO",
        "STATS",
    ]), "domain and lookup failures followed by state recovery"))
    blocks.extend(emit(n, "error_handling", b, d) for n, b, d in err)

    stress = []
    lines = []
    ids = []
    for i in range(320):
        tid = "k%03d" % i
        ids.append(tid)
        lines.append("ADD %s job_%d %d %d %d" % (
            tid, i, rng.randint(15, 400), rng.randint(1, 30), rng.randint(1, 5)))
    lines.append("SCHED")
    lines.append("STATS")
    lines.append("RANK 20")
    for i in range(0, 320, 7):
        lines.append("UPD %s prio %d" % (ids[i], rng.randint(1, 5)))
    for i in range(0, 320, 11):
        lines.append("DEL %s" % ids[i])
    for _ in range(60):
        lines.append("UNDO")
    lines.append("SCHED")
    lines.append("STATS")
    lines.append("RANK 5")
    stress.append(("19_stress_scale", "\n".join(lines),
                   "hundreds of adds, sched, rank, deletes and repeated undo"))

    churn = []
    live = []
    counter = 0
    for step in range(560):
        pick = step % 7
        if pick in (0, 1, 2):
            counter += 1
            tid = "c%04d" % counter
            live.append(tid)
            churn.append("ADD %s churn_%d %d %d %d" % (
                tid, counter, rng.randint(5, 500),
                rng.randint(1, 40), rng.randint(1, 5)))
        elif pick == 3 and live:
            churn.append("UPD %s dur %d" % (live[step % len(live)], rng.randint(1, 600)))
        elif pick == 4 and live:
            victim = live[step % len(live)]
            churn.append("DEL %s" % victim)
            if victim in live:
                live.remove(victim)
        elif pick == 5:
            churn.append("UNDO")
        elif pick == 6:
            churn.append("SCHED" if step % 3 == 0 else "STATS")
        else:
            churn.append("RANK 3")
    churn.append("STATS")
    churn.append("UNDO")
    churn.append("STATS")
    stress.append(("20_stress_adversarial_churn", "\n".join(churn),
                   "interleaved churn of add/update/delete/undo/query under undo pressure"))
    blocks.extend(emit(n, "stress", b, d) for n, b, d in stress)
    return blocks


def main():
    os.makedirs(CASES, exist_ok=True)
    blocks = add_cases()
    cases = []
    for block in blocks:
        in_name = block["id"] + ".in"
        out_name = block["id"] + ".out"
        with open(os.path.join(CASES, in_name), "w", encoding="utf-8") as handle:
            handle.write(block["body"])
        cases.append({
            "id": block["id"],
            "tag": block["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 3000 if block["tag"] == "stress" else 2000,
            "description": block["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(cases))


if __name__ == "__main__":
    main()
