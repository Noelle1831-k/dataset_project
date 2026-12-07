"""Deterministic generator for the TimeMaster protocol corpus (seed 7777)."""
import json
import os
import random

SEED = 7777
TASK_ID = "p104_timemaster"
HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
records = []


def reg(tid, day, start, dur, pri):
    return "REGISTER id=%s day=%d start=%d dur=%d pri=%d" % (tid, day, start, dur, pri)


def write_case(name, tag, lines, description):
    path = os.path.join(CASES_DIR, name + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    records.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_smoke():
    lines = [
        reg("alpha", 0, 480, 90, 3),
        reg("beta", 0, 600, 45, 5),
        reg("gamma", 1, 540, 120, 2),
        "UPDATE id=beta state=done",
        "REPORT day=0",
        "PLAN day=0 limit=2",
        "LEADERBOARD k=2",
        "EXIT",
    ]
    write_case("01_smoke_basic", "smoke", lines,
               "register a few blocks, mark done, report, plan and rank")


def build_smoke_workflow():
    lines = [
        reg("w1", 2, 540, 60, 4),
        reg("w2", 2, 660, 30, 3),
        "UPDATE id=w1 dur=75 state=done",
        "PLAN day=2 limit=3",
        "ROLLBACK n=1",
        "REPORT day=2",
        "REMOVE id=w2",
        "REPORT",
        "QUIT",
    ]
    write_case("02_smoke_workflow", "smoke", lines,
               "mutation, packing, undo, removal and both report scopes")


def build_register():
    lines = [
        reg("r0", 0, 0, 1, 1),
        reg("r1", 0, 1439, 720, 5),
        reg("r2", 6, 480, 120, 3),
        reg("r1", 3, 100, 30, 2),
        reg("r3", 6, 480, 120, 3),
        reg("r4", 6, 600, 120, 3),
        reg("r5", 6, 599, 2, 3),
        "REGISTER id=r6 day=6 start=720 dur=1 pri=5",
        "REGISTER id=r7 day=7 start=10 dur=10 pri=2",
        "REGISTER id=r8 day=0 start=1440 dur=10 pri=2",
        "REGISTER id=r9 day=0 start=0 dur=0 pri=2",
        "REGISTER id=r10 day=0 start=0 dur=10 pri=6",
        "REGISTER id=with space day=0 start=0 dur=10 pri=2",
        "REPORT day=6",
        "PLAN day=6 limit=4",
        "EXIT",
    ]
    write_case("03_func_register_validation", "functional", lines,
               "boundary registers, duplicate ids, overlaps and out-of-range fields")


def build_update():
    lines = [
        reg("u1", 3, 600, 60, 2),
        reg("u2", 3, 700, 60, 4),
        "UPDATE id=u1 state=done",
        "UPDATE id=u1 pri=5 dur=45",
        "UPDATE id=u1 state=skipped",
        "UPDATE id=u2 start=611",
        "UPDATE id=u2 start=660 state=pending",
        "UPDATE id=u1 state=cancelled",
        "UPDATE id=u1 dur=0",
        "UPDATE id=u1 pri=9",
        "UPDATE id=u1 day=-1",
        "UPDATE id=u1",
        "UPDATE id=ghost state=done",
        "UPDATE id=ghost day=2 dur=30",
        "UPDATE id=u1",
        "REPORT day=3",
        "PLAN day=3 limit=2",
        "EXIT",
    ]
    write_case("04_func_update_state_machine", "functional", lines,
               "state transitions, field edits, conflict rejection and recovery")


def build_remove():
    lines = [
        reg("x1", 4, 480, 60, 3),
        reg("x2", 4, 600, 90, 4),
        "REMOVE id=x2",
        "REPORT day=4",
        "ROLLBACK n=1",
        "REPORT day=4",
        "REMOVE id=x2",
        "REGISTER id=x2 day=4 start=600 dur=45 pri=4",
        "REMOVE id=x1",
        "ROLLBACK n=2",
        "REMOVE id=ghost",
        "REMOVE id=x_",
        "PLAN day=4 limit=2",
        "EXIT",
    ]
    write_case("05_func_remove_recovery", "functional", lines,
               "removal, restoration through undo, re-registration and bad ids")


def build_plan_packing():
    lines = [
        reg("p1", 5, 300, 60, 5),
        reg("p2", 5, 480, 30, 4),
        reg("p3", 5, 540, 120, 3),
        reg("p4", 5, 700, 45, 2),
        reg("p5", 5, 800, 15, 5),
        "UPDATE id=p4 state=skipped",
        "PLAN day=5 limit=2",
        "PLAN day=5 limit=4",
        "PLAN day=5 limit=10",
        "PLAN day=5 limit=11",
        "PLAN day=5 limit=0",
        "PLAN day=5",
        "PLAN day=3",
        "PLAN day=5 limit=abc",
        "EXIT",
    ]
    write_case("06_func_plan_packing", "functional", lines,
               "priority selection, back-to-back packing and limit boundaries")


def build_plan_ties():
    lines = [
        reg("t1", 1, 480, 60, 4),
        reg("t2", 1, 600, 60, 4),
        reg("t3", 1, 720, 30, 4),
        reg("t4", 1, 800, 60, 3),
        reg("t5", 1, 900, 30, 3),
        "UPDATE id=t3 state=skipped",
        "PLAN day=1 limit=3",
        "PLAN day=1 limit=1",
        "UPDATE id=t1 dur=30",
        "PLAN day=1 limit=4",
        "REPORT day=1",
        "EXIT",
    ]
    write_case("07_func_plan_ties", "functional", lines,
               "equal priority ties resolved by duration then start minute")


def build_report_scope():
    lines = [
        reg("s1", 0, 540, 90, 3),
        reg("s2", 0, 700, 30, 4),
        reg("s3", 1, 480, 120, 5),
        reg("s4", 1, 660, 60, 2),
        reg("s5", 2, 500, 45, 3),
        "UPDATE id=s1 state=done",
        "UPDATE id=s3 state=done",
        "UPDATE id=s4 state=skipped",
        "REPORT day=0",
        "REPORT day=1",
        "REPORT day=2",
        "REPORT day=6",
        "REPORT",
        "REPORT day=all",
        "REPORT day=7",
        "REPORT day=x",
        "EXIT",
    ]
    write_case("08_func_report_scope", "functional", lines,
               "per-day and global rollups with empty scopes and odd medians")


def build_leaderboard():
    lines = [
        reg("l1", 0, 480, 60, 5),
        reg("l2", 0, 600, 120, 3),
        reg("l3", 1, 480, 60, 5),
        reg("l4", 1, 600, 120, 3),
        reg("l5", 2, 480, 240, 4),
        "UPDATE id=l1 state=done",
        "UPDATE id=l2 state=done",
        "UPDATE id=l3 state=pending",
        "UPDATE id=l4 state=skipped",
        "LEADERBOARD",
        "LEADERBOARD k=5",
        "LEADERBOARD k=1",
        "LEADERBOARD k=10",
        "LEADERBOARD k=0",
        "LEADERBOARD day=2",
        "LEADERBOARD day=4",
        "LEADERBOARD day=all k=2",
        "EXIT",
    ]
    write_case("09_func_leaderboard", "functional", lines,
               "task scoring, day ties, k bounds and day-filtered ranking")


def build_rollback_chain():
    lines = [
        reg("c1", 2, 480, 60, 2),
        reg("c2", 2, 600, 60, 3),
        "UPDATE id=c1 dur=90 state=done",
        "UPDATE id=c2 pri=5",
        "REMOVE id=c1",
        "ROLLBACK n=2",
        "REPORT day=2",
        "ROLLBACK n=3",
        "REPORT day=2",
        "ROLLBACK n=1",
        "ROLLBACK n=0",
        "ROLLBACK n=51",
        "ROLLBACK n=x",
        "ROLLBACK",
        "ROLLBACK n=50",
        "LEADERBOARD k=3",
        "EXIT",
    ]
    write_case("10_func_rollback_chain", "functional", lines,
               "nested undo chains, exhausted journal and rollback bounds")


def build_cross_command():
    lines = [
        reg("g1", 3, 300, 60, 4),
        reg("g2", 3, 420, 30, 5),
        reg("g3", 4, 600, 90, 2),
        "UPDATE id=g2 state=done",
        "UPDATE id=g1 state=done",
        "PLAN day=3 limit=2",
        "REPORT",
        "LEADERBOARD k=2",
        "REMOVE id=g1",
        "ROLLBACK n=1",
        "UPDATE id=g1 start=500",
        "UPDATE id=g3 dur=120 state=done",
        "REPORT day=4",
        "LEADERBOARD k=3 day=4",
        "ROLLBACK n=4",
        "REPORT",
        "PLAN day=3 limit=3",
        "EXIT",
    ]
    write_case("11_func_cross_command", "functional", lines,
               "long mixed sequence interleaving every stateful command")


def build_empty():
    lines = [
        "",
        "   ",
        "REPORT",
        "REPORT day=3",
        "LEADERBOARD k=4",
        "PLAN day=2 limit=5",
        "ROLLBACK n=2",
        "REMOVE id=none",
        "",
        "QUIT",
    ]
    write_case("12_edge_empty", "boundary", lines,
               "empty registry: zero counters, empty plan and empty ranking")


def build_thresholds():
    lines = [
        reg("h1", 0, 0, 1, 1),
        reg("h2", 0, 1439, 1, 5),
        reg("h3", 0, 719, 720, 1),
        reg("h4", 1, 0, 720, 5),
        reg("h5", 1, 479, 1, 2),
        "UPDATE id=h3 dur=720",
        "UPDATE id=h3 dur=721",
        "UPDATE id=h4 pri=5",
        "UPDATE id=h4 pri=0",
        "UPDATE id=h4 pri=6",
        "UPDATE id=h5 start=1439",
        "UPDATE id=h5 start=1440",
        "UPDATE id=h5 day=6",
        "UPDATE id=h5 day=7",
        "REPORT day=0",
        "PLAN day=0 limit=10",
        "EXIT",
    ]
    write_case("13_edge_thresholds", "boundary", lines,
               "inclusive bounds sweeps for every numeric field")


def build_extremes():
    lines = [
        "REGISTER id=n1 day=-0 start=-0 dur=007 pri=01",
        reg("n2", 6, 1439, 720, 5),
        "REGISTER id=n3 day=0 start=-5 dur=10 pri=2",
        "REGISTER id=n4 day=0 start=0 dur=-5 pri=2",
        "REGISTER id=n5 day=0 start=0 dur=10 pri=-5",
        "REGISTER id=n6 day=0 start=1.5 dur=10 pri=2",
        "REGISTER id=n7 day=0 start=+5 dur=10 pri=2",
        "REGISTER id=n8 day=abc start=0 dur=10 pri=2",
        "REGISTER id=n9 day=999999 start=0 dur=10 pri=2",
        "REGISTER id= day=0 start=0 dur=10 pri=2",
        "REPORT",
        "PLAN day=6 limit=1",
        "LEADERBOARD k=2",
        "EXIT",
    ]
    write_case("14_edge_zero_neg_extremes", "boundary", lines,
               "signed zero, leading zeros, negative and padded numeric literals")


def build_single_and_ties():
    lines = [
        reg("only", 2, 700, 30, 3),
        "REPORT day=2",
        "REPORT",
        "LEADERBOARD k=3",
        "PLAN day=2 limit=3",
        "ROLLBACK n=1",
        "REPORT day=2",
        reg("only", 2, 700, 30, 3),
        reg("twin", 2, 730, 30, 3),
        "UPDATE id=twin state=done",
        "UPDATE id=only state=done",
        "LEADERBOARD k=3",
        "REPORT day=2",
        "EXIT",
    ]
    write_case("15_edge_single_and_ties", "boundary", lines,
               "single-task day, equal durations and repeated-id recovery")


def build_limit_bounds():
    lines = [
        reg("k1", 3, 480, 30, 2),
        reg("k2", 3, 520, 30, 2),
        reg("k3", 3, 560, 30, 2),
        "PLAN day=3 limit=1",
        "PLAN day=3 limit=10",
        "PLAN day=3 limit=11",
        "PLAN day=3 limit=-3",
        "LEADERBOARD k=1",
        "LEADERBOARD k=10",
        "LEADERBOARD k=11",
        "LEADERBOARD k=-1",
        "ROLLBACK n=1",
        "ROLLBACK n=50",
        "ROLLBACK n=51",
        "ROLLBACK n=-2",
        "REPORT day=3",
        "EXIT",
    ]
    write_case("16_edge_limit_bounds", "boundary", lines,
               "limit, k and rollback-count bound sweeps around min and max")


def build_early_exits():
    lines = [
        reg("e1", 5, 480, 60, 4),
        "REPORT day=5",
        "EXIT",
        reg("e2", 5, 600, 60, 2),
        "REPORT day=5",
        "EXIT reason=done",
        "BOGUS",
    ]
    write_case("17_cf_early_exits", "control_flow", lines,
               "exit verbs short-circuit the stream before later commands")


def build_loop_control():
    lines = [
        "",
        reg("f1", 2, 540, 30, 2),
        "",
        "   ",
        reg("f2", 2, 600, 30, 4),
        "UPDATE id=f1 state=done",
        "REPORT day=1",
        "UPDATE id=f1 state=done",
        "PLAN day=2 limit=2",
        "REMOVE id=ghost",
        "ROLLBACK n=9",
        "LEADERBOARD k=2",
        "REMOVE id=f2",
        "REPORT day=2",
        "",
        "EXIT",
        reg("f3", 2, 700, 30, 1),
    ]
    write_case("18_cf_loop_continue_break", "control_flow", lines,
               "blank-line skipping, alternating guards and trailing lines after exit")


def build_syntax_errors():
    lines = [
        "register id=s1 day=0 start=0 dur=10 pri=1 extra",
        "REGISTER id=s2 day=0 start=0",
        "REGISTER id=s3 day=0 start=0 dur=10 pri=1 day=2",
        "REGISTER id=s4 day=0 start=0=5 dur=10 pri=1",
        "REGISTER id=s5 day=0 start dur=10 pri=1",
        "REGISTER id=s6 day=0 start= dur=10 pri=1",
        "REGISTER ID=s7 DAY=0 START=0 DUR=10 PRI=1",
        "register id=s8 day=0 start=0 dur=10 pri=1",
        "UPDATE id=s1 state=done now=1",
        "REMOVE id=s1 n=2",
        "PLAN day=0 limit=2 extra=3",
        "REPORT day=0 scope=2",
        "LEADERBOARD k=2 extra=1",
        "FROBNICATE id=s9",
        "REGISTER id=s10 day=0 start=0 dur=10 pri=1",
        "PLAN day=0 limit=1",
        "REPORT day=0",
        "EXIT",
    ]
    write_case("19_err_syntax_args", "error_handling", lines,
               "malformed tokens, duplicate and unknown keys, then clean recovery")


def build_domain_errors():
    lines = [
        reg("d1", 0, 480, 60, 3),
        reg("d2", 0, 540, 60, 4),
        reg("d1", 1, 480, 60, 3),
        "REGISTER id=d3 day=0 start=500 dur=30 pri=2",
        "UPDATE id=d2 start=500",
        "UPDATE id=d1 state=unknown",
        "UPDATE id=d4 pri=5",
        "REMOVE id=d4",
        "REGISTER id=d5 day=0 start=700 dur=30 pri=6",
        "ROLLBACK n=1",
        "UPDATE id=d1 state=done pri=5 dur=90",
        "REPORT day=0",
        "PLAN day=0 limit=2",
        "LEADERBOARD k=2",
        "EXIT",
    ]
    write_case("20_err_domain_recovery", "error_handling", lines,
               "duplicate, conflict, missing-id and range failures with recovery")


def build_stress_scale():
    rng = random.Random(SEED)
    lines = []
    known = []
    for step in range(560):
        roll = rng.randrange(100)
        if roll < 44 or not known:
            tid = "bulk%03d" % (step // 2 + 1)
            day = rng.randrange(7)
            start = rng.randrange(0, 46) * 30
            dur = rng.choice((15, 30, 45, 60, 90, 120, 180))
            pri = rng.randrange(1, 6)
            lines.append(reg(tid, day, start, dur, pri))
            known.append(tid)
        elif roll < 60:
            tid = known[rng.randrange(len(known))]
            lines.append("UPDATE id=%s dur=%d pri=%d" % (
                tid, rng.choice((15, 30, 45, 60, 90)), rng.randrange(1, 6)))
        elif roll < 70:
            tid = known[rng.randrange(len(known))]
            lines.append("UPDATE id=%s state=%s" % (
                tid, rng.choice(("pending", "done", "skipped"))))
        elif roll < 78:
            tid = known[rng.randrange(len(known))]
            lines.append("REMOVE id=%s" % tid)
        elif roll < 86:
            lines.append("ROLLBACK n=%d" % rng.randrange(1, 5))
        elif roll < 93:
            lines.append("PLAN day=%d limit=%d" % (rng.randrange(7), rng.randrange(1, 7)))
        else:
            lines.append("LEADERBOARD k=%d" % rng.randrange(1, 8))
    lines.append("REPORT")
    lines.append("EXIT")
    write_case("21_stress_scale", "stress", lines,
               "560-command deterministic stream mixing every command")


def build_stress_churn():
    lines = []
    for cycle in range(10):
        day = cycle % 7
        base = 300
        for slot in range(4):
            lines.append(reg("cy%d_%d" % (cycle, slot), day, base + slot * 120, 60, slot + 1))
        lines.append("UPDATE id=cy%d_0 state=done" % cycle)
        lines.append("UPDATE id=cy%d_2 state=skipped" % cycle)
        lines.append("PLAN day=%d limit=3" % day)
        lines.append("REMOVE id=cy%d_1" % cycle)
        lines.append("ROLLBACK n=2")
        lines.append("REPORT day=%d" % day)
        lines.append("LEADERBOARD k=3")
        lines.append("ROLLBACK n=3")
        lines.append("REPORT")
        lines.append("PLAN day=%d limit=1" % day)
    lines.append("EXIT")
    write_case("22_stress_adversarial_churn", "stress", lines,
               "ten create/update/remove/undo/query churn cycles")


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    build_smoke()
    build_smoke_workflow()
    build_register()
    build_update()
    build_remove()
    build_plan_packing()
    build_plan_ties()
    build_report_scope()
    build_leaderboard()
    build_rollback_chain()
    build_cross_command()
    build_empty()
    build_thresholds()
    build_extremes()
    build_single_and_ties()
    build_limit_bounds()
    build_early_exits()
    build_loop_control()
    build_syntax_errors()
    build_domain_errors()
    build_stress_scale()
    build_stress_churn()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(records))


if __name__ == "__main__":
    main()
