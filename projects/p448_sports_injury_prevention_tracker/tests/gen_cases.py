"""Deterministic generator for the semantic-preservation case suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
MANIFEST = os.path.join(BASE, "manifest.json")
RNG = random.Random(2026)


def emit(cases, cid, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = os.path.join(CASE_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8", newline="\n") as handle:
        handle.write(text)
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_smoke(cases):
    emit(cases, "01_smoke_basic", "smoke", "Create athlete, exercise, injury, progress and reports.", [
        "ATHLETE a1 Maya soccer 24 4",
        "EXERCISE e1 dynamic_warmup soccer 120 6",
        "EXERCISE e2 calf_raise soccer 60 4",
        "INJURY i1 a1 ankle 5 14",
        "PROGRESS i1 40",
        "ROUTINE a1 180",
        "STATUS a1",
        "STATS",
        "QUIT",
    ])
    emit(cases, "02_smoke_workflow", "smoke", "Two athletes with stacked undo operations.", [
        "ATHLETE a1 Maya soccer 24 4",
        "ATHLETE a2 Omar tennis 29 2",
        "EXERCISE e1 dynamic_warmup soccer 120 6",
        "EXERCISE e2 calf_raise soccer 90 5",
        "EXERCISE e3 serve_stretch tennis 60 3",
        "INJURY i1 a1 ankle 4 21",
        "INJURY i2 a2 wrist 6 35",
        "PROGRESS i1 25",
        "PROGRESS i2 10",
        "ROUTINE a1 300",
        "STATUS a1",
        "STATUS a2",
        "RANK soccer 3",
        "LIST soccer",
        "STATS",
        "UNDO",
        "UNDO",
        "STATS",
    ])


def build_functional(cases):
    emit(cases, "03_func_knapsack_budget", "functional", "Exact knapsack across six exercises and five budgets.", [
        "ATHLETE a1 Maya soccer 24 4",
        "EXERCISE e1 band_walk soccer 120 6",
        "EXERCISE e2 hamstring_curl soccer 90 9",
        "EXERCISE e3 lunge_matrix soccer 180 8",
        "EXERCISE e4 ankle_roll soccer 60 4",
        "EXERCISE e5 sprint_drill soccer 240 10",
        "EXERCISE e6 hip_open soccer 150 7",
        "ROUTINE a1 60",
        "ROUTINE a1 240",
        "ROUTINE a1 300",
        "ROUTINE a1 420",
        "ROUTINE a1 600",
        "STATUS a1",
        "UNDO",
        "STATUS a1",
    ])
    emit(cases, "04_func_progress_undo", "functional", "Recovery clamps at 0 and 100 with undo replay.", [
        "ATHLETE a1 Maya soccer 24 4",
        "INJURY i1 a1 ankle 3 10",
        "INJURY i2 a1 knee 7 4",
        "PROGRESS i1 100",
        "PROGRESS i1 1",
        "PROGRESS i1 -100",
        "UNDO",
        "UNDO",
        "PROGRESS i2 50",
        "STATUS a1",
        "UNDO",
        "STATUS a1",
        "UNDO",
        "STATUS a1",
    ])
    emit(cases, "05_func_ranking_ties", "functional", "Equal scores break ties by ascending athlete id.", [
        "ATHLETE a5 zed soccer 23 3",
        "ATHLETE a3 mia soccer 26 3",
        "ATHLETE a1 ada soccer 21 3",
        "ATHLETE a4 leo soccer 30 3",
        "ATHLETE a2 bob soccer 22 3",
        "ATHLETE b1 una running 28 5",
        "EXERCISE e1 drill soccer 120 8",
        "ROUTINE a1 240",
        "RANK soccer 3",
        "RANK soccer 10",
        "RANK running 5",
        "RANK swim 5",
        "STATUS a1",
    ])
    emit(cases, "06_func_filter_list", "functional", "LIST filters by sport and minimum level.", [
        "ATHLETE a1 Maya soccer 24 4",
        "ATHLETE a2 Leo soccer 31 2",
        "ATHLETE a3 Zoe soccer 19 5",
        "ATHLETE t1 Omar tennis 29 3",
        "ATHLETE t2 Nina tennis 22 1",
        "LIST soccer",
        "LIST soccer 4",
        "LIST tennis 3",
        "LIST swim 1",
        "LIST soccer 1",
    ])
    emit(cases, "07_func_stats_aggregate", "functional", "Global integer aggregates over four injuries.", [
        "ATHLETE a1 Maya soccer 24 4",
        "ATHLETE a2 Leo tennis 31 3",
        "INJURY i1 a1 ankle 5 14",
        "INJURY i2 a2 wrist 9 40",
        "INJURY i3 a1 knee 2 7",
        "INJURY i4 a2 elbow 4 3",
        "PROGRESS i1 60",
        "PROGRESS i4 20",
        "STATS",
        "STATUS a1",
        "STATUS a2",
        "STATS",
    ])
    emit(cases, "08_func_routine_refresh", "functional", "Re-planning stores plan state and undo restores it.", [
        "ATHLETE a1 Maya soccer 24 3",
        "EXERCISE e1 drill soccer 90 7",
        "EXERCISE e2 band soccer 120 9",
        "EXERCISE e3 balance soccer 60 3",
        "ROUTINE a1 240",
        "STATUS a1",
        "ROUTINE a1 600",
        "STATUS a1",
        "UNDO",
        "STATUS a1",
        "UNDO",
        "STATUS a1",
    ])
    emit(cases, "09_func_history_rollback", "functional", "Undo each creation in reverse cross-command order.", [
        "ATHLETE a1 Maya soccer 24 4",
        "EXERCISE e1 drill soccer 120 6",
        "INJURY i1 a1 ankle 5 14",
        "ATHLETE a2 Leo tennis 31 3",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "STATUS a1",
        "STATUS a2",
        "UNDO",
    ])
    emit(cases, "10_func_cross_state", "functional", "New injuries reorder the ranked list and later recovery.", [
        "ATHLETE a1 Amy soccer 22 3",
        "ATHLETE a2 Ben soccer 22 3",
        "ATHLETE a3 Cat soccer 22 3",
        "INJURY i1 a3 ankle 9 80",
        "RANK soccer 3",
        "PROGRESS i1 90",
        "RANK soccer 3",
        "INJURY i2 a2 knee 10 300",
        "RANK soccer 3",
        "STATUS a3",
        "LIST soccer 3",
    ])


def build_boundary(cases):
    emit(cases, "11_edge_empty", "boundary", "Blank and whitespace-only stdin produces no output.", [
        "", "   ", "\t", "", "  \t  ", ""])
    emit(cases, "12_edge_thresholds", "boundary", "Exact inclusive bounds accepted, one past rejected.", [
        "ATHLETE lo lo soccer 10 1",
        "ATHLETE hi hi soccer 90 5",
        "ATHLETE bad1 b soccer 9 1",
        "ATHLETE bad2 b soccer 91 5",
        "ATHLETE bad3 b soccer 10 0",
        "ATHLETE bad4 b soccer 10 6",
        "EXERCISE emin e1 soccer 30 1",
        "EXERCISE emax e2 soccer 600 10",
        "EXERCISE ex1 e1 soccer 29 5",
        "EXERCISE ex2 e1 soccer 601 5",
        "EXERCISE ex3 e1 soccer 60 0",
        "EXERCISE ex4 e1 soccer 60 11",
        "INJURY imin lo knee 1 0",
        "INJURY imax hi knee 10 3650",
        "INJURY ib1 lo knee 0 10",
        "INJURY ib2 lo knee 11 10",
        "INJURY ib3 lo knee 5 3651",
        "PROGRESS imin 100",
        "PROGRESS imin -100",
        "PROGRESS imin 101",
        "PROGRESS imax 100",
        "ROUTINE lo 60",
        "ROUTINE lo 1800",
        "ROUTINE lo 59",
        "ROUTINE lo 1801",
        "STATUS lo",
        "STATUS hi",
    ])
    emit(cases, "13_edge_zero_neg_extremes", "boundary", "Zero days, negative deltas, clamped score and empty stats.", [
        "STATS",
        "RANK soccer 2",
        "LIST soccer",
        "UNDO",
        "ATHLETE a1 low soccer 10 1",
        "INJURY i1 a1 tear 10 3650",
        "STATUS a1",
        "PROGRESS i1 -1",
        "PROGRESS i1 0",
        "EXERCISE e1 warm soccer 30 1",
        "ROUTINE a1 60",
        "STATUS a1",
    ])
    emit(cases, "14_edge_single_and_ties", "boundary", "Identical exercises tie by id; identical athletes tie by id.", [
        "ATHLETE a1 solo running 20 2",
        "ATHLETE a2 solo2 running 20 2",
        "EXERCISE e1 stretch running 100 5",
        "EXERCISE e2 stretch2 running 100 5",
        "ROUTINE a1 100",
        "ROUTINE a1 200",
        "ROUTINE a2 100",
        "RANK running 5",
        "LIST running",
        "STATUS a1",
        "STATUS a2",
    ])


def build_control_flow(cases):
    emit(cases, "15_cf_early_exits", "control_flow", "Case-insensitive commands and QUIT short circuit.", [
        "",
        "aThLeTe a1 Maya soccer 24 4",
        "   ",
        "ATHLETE a1 Maya2 soccer 25 4",
        "ATHLETE",
        "LIST soccer 2",
        "RANK soccer 1",
        "QUIT",
        "ATHLETE ghost G soccer 20 2",
        "STATS",
    ])
    emit(cases, "16_cf_loop_filters", "control_flow", "Filter predicates skip records while scans continue.", [
        "ATHLETE a1 A soccer 20 1",
        "ATHLETE a2 B soccer 20 2",
        "ATHLETE a3 C soccer 20 3",
        "ATHLETE a4 D soccer 20 4",
        "ATHLETE a5 E soccer 20 5",
        "ATHLETE t1 T tennis 20 5",
        "LIST soccer 1",
        "LIST soccer 4",
        "LIST soccer 5",
        "LIST tennis 5",
        "LIST swim 1",
        "EXERCISE s1 drill soccer 60 2",
        "EXERCISE s2 drill soccer 90 8",
        "EXERCISE s3 drill soccer 120 5",
        "EXERCISE s4 drill soccer 240 9",
        "EXERCISE s5 drill soccer 300 1",
        "EXERCISE t9 serve tennis 60 9",
        "ROUTINE a2 600",
        "ROUTINE a1 120",
        "ROUTINE t1 120",
        "INJURY i1 a1 ankle 4 9",
        "PROGRESS i1 10",
        "PROGRESS i1 -5",
        "PROGRESS i1 200",
        "PROGRESS i1 0",
        "STATUS a1",
    ])


def build_errors(cases):
    emit(cases, "17_err_syntax_args", "error_handling", "Bad arity, bad integers, bad tokens, unknown commands.", [
        "BOGUS",
        "ATHLETE",
        "ATHLETE a1 onlyname",
        "ATHLETE a1 name soccer x 3",
        "ATHLETE a1 name soccer 20 2 extra",
        "EXERCISE e1 name soccer 30 1 extra",
        "INJURY i1 a1 knee 5",
        "PROGRESS i1",
        "PROGRESS",
        "STATUS",
        "LIST",
        "RANK",
        "RANK soccer x",
        "LIST soccer 9",
        "UNDO x",
        "STATS 1",
        "ATHLETE !bad n soccer 20 3",
        "ATHLETE a1 n@me soccer 20 3",
        "QUIT extra",
        "STATS",
        "QUIT",
    ])
    emit(cases, "18_err_domain_recovery", "error_handling", "Duplicate ids, missing entities, range errors, then recovery.", [
        "ATHLETE a1 Maya soccer 24 4",
        "ATHLETE a1 Maya2 soccer 25 4",
        "EXERCISE e1 warm soccer 120 5",
        "EXERCISE e1 warm2 soccer 100 5",
        "INJURY i1 ghost knee 5 10",
        "INJURY i1 a1 knee 5 10",
        "INJURY i1 a1 knee2 5 10",
        "PROGRESS nope 10",
        "PROGRESS i1 90",
        "PROGRESS i1 20",
        "PROGRESS i1 -95",
        "ROUTINE ghost 100",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "ATHLETE a2 Leo tennis 31 3",
        "INJURY i2 a2 wrist 6 30",
        "PROGRESS i2 30",
        "STATUS a2",
    ])


def build_stress(cases):
    lines = []
    sports = ["soccer", "tennis", "running"]
    for sindex, sport in enumerate(sports):
        for idx in range(1, 11):
            lines.append("EXERCISE e%d_%02d drill_%d_%02d %s %d %d" % (
                sindex, idx, sindex, idx, sport,
                60 + (idx * 37 + sindex * 11) % 240,
                1 + (idx * 3 + sindex) % 10))
    athletes = []
    for idx in range(1, 31):
        aid = "a%02d" % idx
        sport = sports[idx % 3]
        lines.append("ATHLETE %s name%d %s %d %d" % (
            aid, idx, sport, 18 + (idx * 7) % 40, 1 + idx % 5))
        athletes.append((aid, sport))
    records = {}
    for idx in range(180):
        aid, _sport = athletes[idx % len(athletes)]
        iid = "i%03d" % idx
        lines.append("INJURY %s %s type%d %d %d" % (
            iid, aid, idx % 7, 1 + (idx * 5) % 10, (idx * 13) % 400))
        records[iid] = 0
    ids = list(records.keys())
    for idx in range(120):
        iid = ids[(idx * 29) % len(ids)]
        current = records[iid]
        if current >= 90:
            delta = -RNG.randint(1, 40)
        elif current <= 5:
            delta = RNG.randint(1, 25)
        else:
            delta = RNG.randint(-20, 25)
        if current + delta < 0:
            delta = -current
        if current + delta > 100:
            delta = 100 - current
        records[iid] += delta
        lines.append("PROGRESS %s %d" % (iid, delta))
    budgets = [120, 240, 360, 600]
    for idx in range(60):
        aid, _sport = athletes[(idx * 7) % len(athletes)]
        lines.append("ROUTINE %s %d" % (aid, budgets[idx % len(budgets)]))
    for idx in range(120):
        choice = idx % 4
        if choice == 0:
            lines.append("RANK %s %d" % (sports[idx % 3], 1 + idx % 8))
        elif choice == 1:
            lines.append("LIST %s %d" % (sports[idx % 3], 1 + idx % 5))
        elif choice == 2:
            lines.append("STATUS %s" % athletes[(idx * 11) % len(athletes)][0])
        else:
            lines.append("STATS")
    emit(cases, "19_stress_scale", "stress", "Five hundred forty deterministic mixed operations.", lines)

    churn = []
    sports2 = ["soccer", "tennis"]
    for idx in range(1, 25):
        aid = "c%02d" % idx
        churn.append("ATHLETE %s n%d %s %d %d" % (
            aid, idx, sports2[idx % 2], 16 + idx % 50, 1 + idx % 5))
    for idx in range(1, 19):
        churn.append("EXERCISE x%02d d%d %s %d %d" % (
            idx, idx, sports2[idx % 2], 45 + (idx * 23) % 300, 1 + idx % 10))
    for idx in range(220):
        aid = "c%02d" % (1 + idx % 24)
        iid = "j%03d" % idx
        churn.append("INJURY %s %s k%d %d %d" % (
            iid, aid, idx % 5, 1 + idx % 10, (idx * 17) % 200))
    for idx in range(160):
        step = idx % 10
        if step in (0, 1, 2):
            aid = "c%02d" % (1 + (idx * 13) % 24)
            churn.append("ROUTINE %s %d" % (aid, 120 + (idx * 60) % 480))
        elif step in (3, 4):
            iid = "j%03d" % ((idx * 7) % 220)
            churn.append("PROGRESS %s %d" % (iid, idx % 12))
        elif step == 5:
            churn.append("UNDO")
        elif step == 6:
            churn.append("RANK %s %d" % (sports2[idx % 2], 1 + idx % 6))
        elif step == 7:
            churn.append("LIST %s %d" % (sports2[idx % 2], 1 + idx % 4))
        elif step == 8:
            churn.append("STATUS c%02d" % (1 + (idx * 5) % 24))
        else:
            churn.append("STATS")
    for idx in range(40):
        churn.append("PROGRESS j%03d %d" % ((idx * 9) % 220, -(idx % 7)))
    emit(cases, "20_stress_adversarial_churn", "stress", "Interleaved creation, undo, progress, planning and queries.", churn)


def build_capacity(cases):
    lines = ["ATHLETE s1 Sam swim 25 4"]
    for idx in range(128):
        lines.append("EXERCISE y%03d move%d swim %d %d" % (
            idx, idx, 30 + (idx * 7) % 571, 1 + idx % 10))
    lines.append("EXERCISE y128 overflow swim 90 5")
    lines.append("ROUTINE s1 1800")
    lines.append("ROUTINE s1 600")
    lines.append("STATS")
    lines.append("RANK swim 2")
    lines.append("STATUS s1")
    emit(cases, "21_edge_capacity_limit", "boundary",
         "Exercise table accepts 128 rows then rejects one more.", lines)


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    cases = []
    build_smoke(cases)
    build_functional(cases)
    build_boundary(cases)
    build_control_flow(cases)
    build_errors(cases)
    build_stress(cases)
    build_capacity(cases)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p448_sports_injury_prevention_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(MANIFEST, "w", encoding="utf-8", newline="\n") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
