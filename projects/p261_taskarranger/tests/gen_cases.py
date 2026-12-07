"""Deterministic generator for the TaskArranger semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
RNG = random.Random(2026)
CATS = ("WORK", "PERSONAL", "STUDY", "HOME")

CASES = []


def add_case(case_id, tag, body, description):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "body": body,
    })


def stress_scale_body():
    lines = ["ADD S%02d Task%d %s %d %d -1" % (i, i, CATS[i % 4], 1 + (i % 5), 5 + (i % 4) * 5)
             for i in range(60)]
    for i in range(60):
        lines.append("SCHED S%02d %d" % (i, i * 20))
    for i in range(60):
        lines.append("UPD S%02d %d %d %d" % (i, 1 + ((i + 2) % 5), 15, i * 20))
    for i in range(6):
        lines.append("UNDO")
    for i in range(60):
        lines.append("TOP %d" % (1 + (i % 12)))
        lines.append("STATS")
        lines.append("LIST %s %d 0" % (CATS[i % 4], i % 4))
        lines.append("LIST * %d %d" % (i % 3, 0 if i % 2 else 120))
    for i in range(16):
        lines.append("ADD X%02d Task%d %s %d 15 %d" % (i, i, CATS[(i + 1) % 4], 1 + (i % 5), 1200 + i * 15))
    for i in range(8):
        lines.append("DEL X%02d" % (i * 2))
        lines.append("UNDO")
    for i in range(40):
        lines.append("STATS")
    for i in range(20):
        lines.append("TOP 5")
    lines.append("QUIT")
    return "\n".join(lines)


def stress_churn_body():
    lines = []
    live = []
    for step in range(150):
        ident = "C%02d" % step
        cat = CATS[step % 4]
        prio = 1 + (step % 5)
        dur = 5 + (step % 6) * 5
        start = -1 if step % 3 else (step * 15) % 1200
        lines.append("ADD %s Item%d %s %d %d %d" % (ident, step, cat, prio, dur, start))
        live.append((ident, dur))
        if step % 4 == 0:
            lines.append("UPD %s %d %d -1" % (ident, 1 + ((prio + 1) % 5), dur))
        if step % 7 == 0 and live:
            victim = live.pop(0)[0]
            lines.append("DEL %s" % victim)
        if step % 5 == 0:
            lines.append("UNDO")
        if step % 3 == 0:
            lines.append("TOP %d" % (2 + step % 9))
        if step % 3 == 1:
            lines.append("LIST %s 0 0" % cat)
        if step % 3 == 2:
            lines.append("STATS")
        if step % 11 == 0:
            lines.append("SCHED %s %d" % (ident, step * 10))
        if step % 13 == 0:
            lines.append("ADD %s dup WORK 3 30 -1" % ident)
    for ident, _dur in live:
        lines.append("DEL %s" % ident)
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("QUIT")
    return "\n".join(lines)


add_case("01_smoke_basic", "smoke",
         "ADD T1 WriteReport WORK 4 90 -1\n"
         "ADD T2 Gym PERSONAL 2 60 480\n"
         "ADD T3 ReadPaper STUDY 5 45 600\n"
         "LIST * 0 0\n"
         "TOP 3\n"
         "STATS\n"
         "QUIT\n",
         "Add three tasks, list them, rank the top three and print statistics.")

add_case("02_smoke_workflow", "smoke",
         "ADD A1 Design WORK 5 120 -1\n"
         "ADD A2 Review WORK 3 60 -1\n"
         "UPD A1 4 90 480\n"
         "SCHED A2 600\n"
         "LIST WORK 3 0\n"
         "STATS\n"
         "UNDO\n"
         "STATS\n",
         "Full create/update/schedule/query/undo workflow on two tasks.")

add_case("03_func_add_list", "functional",
         "ADD T1 WriteReport WORK 4 90 -1\n"
         "ADD T2 Gym PERSONAL 2 60 480\n"
         "ADD T3 ReadPaper STUDY 5 45 600\n"
         "ADD T4 Cook HOME 3 30 780\n"
         "LIST * 0 0\n"
         "LIST WORK 0 0\n"
         "LIST PERSONAL 4 60\n"
         "LIST STUDY 5 0\n"
         "LIST * 4 60\n",
         "Exercise every LIST filter combination over a mixed task set.")

add_case("04_func_update_sched", "functional",
         "ADD A1 Design WORK 5 120 -1\n"
         "ADD A2 Review WORK 3 60 300\n"
         "UPD A1 4 90 600\n"
         "UPD A2 3 60 240\n"
         "SCHED A1 720\n"
         "SCHED A2 -1\n"
         "UPD A2 2 45 -1\n"
         "LIST * 0 0\n"
         "STATS\n"
         "TOP 2\n",
         "Update numeric fields, move slots, unschedule and re-rank.")

add_case("05_func_delete_stats", "functional",
         "ADD A Alpha WORK 5 60 0\n"
         "ADD B Beta WORK 1 30 60\n"
         "ADD C Gamma HOME 3 120 120\n"
         "ADD D Delta STUDY 2 45 -1\n"
         "STATS\n"
         "DEL B\n"
         "STATS\n"
         "DEL B\n"
         "DEL C\n"
         "STATS\n"
         "LIST * 0 0\n",
         "Delete tasks and confirm statistics shrink, duplicate delete fails.")

add_case("06_func_ranking_ties", "functional",
         "ADD K3 TieC WORK 4 60 -1\n"
         "ADD K1 TieA WORK 4 30 -1\n"
         "ADD K2 TieB WORK 4 30 -1\n"
         "ADD K4 Top WORK 5 90 -1\n"
         "ADD K5 Low HOME 1 20 -1\n"
         "TOP 10\n"
         "TOP 2\n"
         "TOP 1\n"
         "TOP 6\n",
         "Ranking order: priority descending, duration ascending, id ascending.")

add_case("07_func_undo_chain", "functional",
         "ADD U1 First WORK 5 60 -1\n"
         "ADD U2 Second HOME 2 30 300\n"
         "UPD U1 1 30 100\n"
         "UNDO\n"
         "LIST * 0 0\n"
         "UNDO\n"
         "UNDO\n"
         "UNDO\n"
         "UNDO\n"
         "STATS\n",
         "Undo replays snapshots: update, add, add and then the empty stack.")

add_case("08_func_filter_matrix", "functional",
         "ADD F1 One WORK 5 15 0\n"
         "ADD F2 Two PERSONAL 4 30 15\n"
         "ADD F3 Three STUDY 3 45 45\n"
         "ADD F4 Four HOME 2 60 90\n"
         "ADD F5 Five WORK 1 75 150\n"
         "ADD F6 Six STUDY 3 15 -1\n"
         "LIST * 0 0\n"
         "LIST WORK 0 0\n"
         "LIST HOME 2 60\n"
         "LIST STUDY 3 0\n"
         "LIST * 1 75\n"
         "LIST * 5 15\n"
         "STATS\n",
         "Filter matrix crossing categories, priorities and durations.")

add_case("09_func_overlap_bounds", "functional",
         "ADD O1 Base WORK 3 60 0\n"
         "ADD O2 Touch WORK 3 30 60\n"
         "ADD O3 Inside WORK 3 15 20\n"
         "ADD O4 Before WORK 3 15 130\n"
         "SCHED O4 100\n"
         "UPD O1 3 30 120\n"
         "SCHED O1 120\n"
         "SCHED O1 -1\n"
         "LIST * 0 0\n",
         "Interval semantics: touching intervals fit, nested intervals conflict.")

add_case("10_func_cross_state", "functional",
         "ADD X1 Plan WORK 5 60 -1\n"
         "ADD X2 Cook HOME 2 45 -1\n"
         "SCHED X1 540\n"
         "LIST * 0 0\n"
         "UPD X2 4 30 600\n"
         "TOP 2\n"
         "DEL X1\n"
         "STATS\n"
         "UNDO\n"
         "STATS\n"
         "LIST * 5 60\n",
         "Cross-command state drift: schedule, update, delete, undo, re-query.")

add_case("11_edge_empty", "boundary",
         "\n   \n\t\n\n",
         "Empty and whitespace-only stdin exits cleanly with no output.")

add_case("12_edge_thresholds", "boundary",
         "ADD B5 Five WORK 1 5 0\n"
         "ADD B480 Full HOME 5 480 480\n"
         "ADD Bend Edge WORK 3 5 960\n"
         "ADD Bover Over WORK 3 5 1000\n"
         "ADD B6 Sixer WORK 1 6 -1\n"
         "ADD B485 Long WORK 2 485 -1\n"
         "ADD Bp0 ZeroPri WORK 0 30 -1\n"
         "ADD Bp6 SixPri WORK 6 30 -1\n"
         "ADD Bneg NegDur WORK 2 -30 -1\n"
         "ADD Bzero ZeroDur WORK 2 0 -1\n"
         "ADD Bneg5 NegStart WORK 2 30 -5\n"
         "ADD Bplus Plus WORK 2 30 +100\n"
         "ADD B1440 Late WORK 2 30 1440\n"
         "UPD Bover 3 5 960\n"
         "UPD B5 1 5 1435\n"
         "SCHED Bend 1435\n"
         "SCHED Bend 1440\n"
         "LIST * 0 0\n"
         "TOP 4\n"
         "STATS\n",
         "Every inclusive/exclusive threshold: dur 5/480/485, prio 1/5/6, start -1/0/1435/1440.")

add_case("13_edge_zero_neg_extremes", "boundary",
         "ADD Z1 Zero WORK 0 0 -1\n"
         "ADD Z2 NegDur WORK 2 -30 -1\n"
         "ADD Z3 NegStart WORK 2 30 -5\n"
         "ADD Z4 Plus WORK 2 30 +100\n"
         "ADD Z5 Huge WORK 2 30 999999999999\n"
         "ADD Z6 Leading WORK 02 030 007\n"
         "ADD -bad BadId WORK 2 30 -1\n"
         "ADD Z7bad x WORK 2 30 -1\n"
         "ADD Z8 Good_1 WORK 2 30 -1\n"
         "UPD Z8 0005 0030 -0001\n"
         "LIST * 0 0\n"
         "STATS\n",
         "Zeros, negatives, plus signs, oversized numbers and leading zeros.")

add_case("14_edge_single_and_ties", "boundary",
         "ADD S1 Solo WORK 3 30 -1\n"
         "TOP 1\n"
         "TOP 3\n"
         "LIST * 0 0\n"
         "LIST HOME 0 0\n"
         "STATS\n"
         "ADD S2 TwinA STUDY 3 30 -1\n"
         "ADD S3 TwinB HOME 3 30 -1\n"
         "TOP 4\n"
         "UNDO\n"
         "TOP 2\n",
         "Single task, empty filter results, undo of a single addition.")

add_case("15_cf_early_exits", "control_flow",
         "QUIT\n"
         "ADD X1 After WORK 1 10 -1\n",
         "QUIT on the first line suppresses every following command.")

add_case("15b_cf_guard_exits", "control_flow",
         "ADD G1 Good WORK 2 30 -1\n"
         "\n"
         "ADD G1 Bad WORK 2 30 -1\n"
         "ADD G2 Good HOME 4 60 120\n"
         "UPD G9 3 30 -1\n"
         "DEL G1\n"
         "DEL G1\n"
         "LIST * 0 0\n"
         "QUIT\n"
         "STATS\n",
         "Early-return guards: duplicate, missing id and repeated delete stop before mutation.")

add_case("16_cf_loop_continue_break", "control_flow",
         "ADD L1 A WORK 2 30 -1\n"
         "ADD L1 A WORK 2 30 -1\n"
         "badcmd\n"
         "ADD L2 B HOME 4 45 100\n"
         "SCHED L2 100\n"
         "SCHED L2 105\n"
         "ADD L3 C STUDY 1 20 -1\n"
         "DEL L3\n"
         "DEL L3\n"
         "LIST * 0 0\n"
         "TOP 2\n"
         "STATS\n",
         "Repeated verb failures interleave with valid commands; loop keeps draining.")

add_case("17_err_syntax_args", "error_handling",
         "ADD\n"
         "ADD T1\n"
         "ADD T1 Title WORK 3 30\n"
         "ADD T1 Title WORK 3 30 -1 EXTRA\n"
         "UPD\n"
         "UPD T9 3 30 -1\n"
         "DEL\n"
         "DEL T1 T2\n"
         "SCHED T1\n"
         "SCHED\n"
         "LIST\n"
         "LIST WORK\n"
         "LIST WORK 3\n"
         "LIST WORK 6 30\n"
         "LIST NOPE 0 0\n"
         "TOP\n"
         "TOP abc\n"
         "TOP -2\n"
         "TOP 1000\n"
         "add lower WORK 2 30 -1\n"
         "STATS extra\n"
         "UNDO now\n"
         "QUIT\n",
         "Malformed arity, wrong types, out-of-range filters and lowercase verbs.")

add_case("18_err_domain_recovery", "error_handling",
         "ADD D1 Plan WORK 5 60 0\n"
         "ADD D2 Meet WORK 3 30 30\n"
         "ADD D3 Deep WORK 4 45 90\n"
         "UPD D1 5 60 20\n"
         "SCHED D2 0\n"
         "ADD D4 Flex HOME 2 15 -1\n"
         "SCHED D4 70\n"
         "LIST * 0 0\n"
         "UNDO\n"
         "STATS\n"
         "UPD D4 2 15 140\n"
         "SCHED D4 -1\n"
         "LIST HOME 0 0\n"
         "ADD D4 Again HOME 1 20 -1\n",
         "Overlap rejections followed by valid recovery commands keep state consistent.")

add_case("19_stress_scale", "stress", stress_scale_body(),
         "Sixty tasks scheduled, updated, ranked and filtered across 700 commands.")

add_case("20_stress_adversarial_churn", "stress", stress_churn_body(),
         "Interleaved add/update/delete/schedule/undo/query churn at scale.")

add_case("21_err_undo_recovery", "error_handling",
         "UNDO\n"
         "UNDO\n"
         "ADD E1 One WORK 3 30 -1\n"
         "ADD E1 Two WORK 3 30 -1\n"
         "UNDO\n"
         "STATS\n"
         "DEL E1\n"
         "UNDO\n"
         "UPD E1 0 30 -1\n"
         "UPD E1 3 0 -1\n"
         "SCHED E1 2000\n"
         "LIST * 0 0\n"
         "TOP 1\n",
         "Undo on empty history and after failures restores the last good snapshot.")

add_case("22_func_stats_math", "functional",
         "ADD M1 A WORK 1 25 0\n"
         "ADD M2 B PERSONAL 2 35 25\n"
         "ADD M3 C STUDY 2 200 800\n"
         "ADD M4 D WORK 4 5 -1\n"
         "STATS\n"
         "TOP 4\n"
         "LIST * 0 0\n",
         "Integer mean priority and basis-point utilisation floor correctly.")


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    for case in CASES:
        path = os.path.join(CASE_DIR, case["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["body"])
    manifest = {
        "schema_version": "2.0",
        "task_id": "p261_taskarranger",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        entry = {key: case[key] for key in
                 ("id", "tag", "in_file", "out_file",
                  "expected_exit_code", "timeout_ms", "description")}
        manifest["cases"].append(entry)
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(CASES))


if __name__ == "__main__":
    main()
