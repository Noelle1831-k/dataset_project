"""Generate the deterministic TimeSync conformance corpus and manifest."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(7777)


def add(case_id, tag, description, lines):
    """Write one input file and return its manifest entry."""
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def stress_scale():
    """Build exactly 600 commands over a sixty-identifier pool."""
    lines = []
    active = []
    waiting = ["S%02d" % i for i in range(1, 61)]
    for ident in waiting[:30]:
        duration = 20 + int(ident[1:]) % 80
        start = (int(ident[1:]) * 37) % (1440 - duration + 1)
        lines.append("REGISTER %s Task%s %d %d %d" % (
            ident, ident, 1 + int(ident[1:]) % 5, duration, start))
        active.append(ident)
    waiting = waiting[30:]
    for step in range(570):
        roll = RNG.randrange(100)
        if roll < 21 and active:
            ident = RNG.choice(active)
            if RNG.randrange(2) == 0:
                lines.append("UPDATE %s progress=%d" % (ident, RNG.randrange(101)))
            else:
                lines.append("UPDATE %s priority=%d" % (ident, 1 + RNG.randrange(5)))
        elif roll < 24 and active:
            ident = RNG.choice(active)
            active.remove(ident)
            lines.append("REMOVE " + ident)
        elif roll < 27 and waiting:
            ident = waiting.pop(0)
            duration = 10 + RNG.randrange(120)
            start = RNG.randrange(1440 - duration + 1)
            lines.append("REGISTER %s Task%s %d %d %d" % (
                ident, ident, 1 + RNG.randrange(5), duration, start))
            active.append(ident)
        elif roll < 31:
            lines.append("ROLLBACK %d" % RNG.randrange(3))
        elif roll < 55:
            lines.append("FILTER min_priority=%d start_to=%d" % (
                1 + RNG.randrange(5), RNG.randrange(1441)))
        elif roll < 75:
            lines.append("LEADERBOARD %d" % RNG.randrange(0, 16))
        elif roll < 90:
            lines.append("REPORT")
        else:
            lines.append("FILTER status=%s" % RNG.choice(["OPEN", "DONE"]))
    lines.append("REPORT")
    return lines


def adversarial_churn():
    """Build forty interleaved create/update/remove/rollback cycles."""
    lines = []
    for index in range(40):
        ident = "C%02d" % index
        duration = 10 + (index * 7) % 120
        start = (index * 29) % (1440 - duration + 1)
        lines.append("REGISTER %s Cycle%d %d %d %d" % (
            ident, index, 1 + index % 5, duration, start))
        lines.append("UPDATE %s progress=%d" % (ident, (index * 7) % 101))
        lines.append("FILTER min_score=%d max_score=%d" % (
            index * 10, index * 10 + 500))
        lines.append("REMOVE " + ident)
        lines.append("ROLLBACK 1")
        lines.append("LEADERBOARD 5")
        lines.append("REPORT")
        lines.append("UPDATE %s status=DONE" % ident)
    lines.append("FILTER")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def build_entries():
    """Return the ordered twenty-case manifest list."""
    return [
        add("01_smoke_basic", "smoke", "Empty report then two registrations and one filter",
            ["REPORT", "REGISTER A1 Focus 2 60 540",
             "REGISTER B2 Review 1 30 600", "FILTER", "REPORT", "EXIT"]),
        add("02_smoke_workflow", "smoke", "Register, update, rank, remove, rollback and report",
            ["REGISTER T1 Plan 3 90 480", "REGISTER T2 Write 1 120 600",
             "UPDATE T1 progress=40", "UPDATE T2 status=DONE",
             "FILTER status=OPEN", "LEADERBOARD 3", "REMOVE T1",
             "ROLLBACK 1", "REPORT", "EXIT"]),
        add("03_func_register", "functional", "Canonical identifiers and duplicate rejection",
            ["REGISTER alpha Alpha 1 30 0", "REGISTER Beta Beta_Task 5 240 1200",
             "REGISTER alpha Duplicate 2 20 10", "FILTER", "REPORT", "EXIT"]),
        add("04_func_update", "functional", "Atomic multi-field updates and DONE progress policy",
            ["REGISTER A Alpha 1 60 0", "UPDATE A title=Renamed priority=3 progress=42",
             "FILTER", "UPDATE A status=DONE", "UPDATE A duration=120 start=600",
             "FILTER", "EXIT"]),
        add("05_func_remove", "functional", "Removal, missing-id error and snapshot restoration",
            ["REGISTER R1 Keep 2 50 100", "REGISTER R2 Drop 4 30 200",
             "REMOVE R2", "REMOVE R2", "FILTER", "ROLLBACK 1", "FILTER",
             "REPORT", "EXIT"]),
        add("06_func_rollback", "functional", "Multi-step rollback chains and zero-count undo",
            ["REGISTER A Alpha 2 40 100", "REGISTER B Beta 3 20 200",
             "UPDATE A progress=50", "REMOVE B", "REGISTER B Again 5 30 100",
             "ROLLBACK 2", "FILTER", "ROLLBACK 3", "REPORT", "ROLLBACK 0", "EXIT"]),
        add("07_func_filter", "functional", "Every filter key and compound predicates",
            ["REGISTER F1 Early 5 30 0", "REGISTER F2 Mid 2 45 300",
             "UPDATE F2 progress=50", "REGISTER F3 Late 1 60 900",
             "UPDATE F3 status=DONE", "FILTER", "FILTER priority=2",
             "FILTER min_score=100", "FILTER max_score=250",
             "FILTER start_from=300 start_to=900", "FILTER status=DONE",
             "FILTER title=Mid", "EXIT"]),
        add("08_func_leaderboard", "functional", "Top-K limits and four-key tie breaking",
            ["REGISTER L1 Alpha 3 60 0", "REGISTER L2 Bravo 3 60 120",
             "UPDATE L1 progress=80", "UPDATE L2 progress=80",
             "REGISTER L3 Charlie 1 30 240", "UPDATE L3 status=DONE",
             "REGISTER L4 Delta 3 10 60", "UPDATE L4 progress=80",
             "LEADERBOARD 0", "LEADERBOARD 10", "LEADERBOARD 1", "EXIT"]),
        add("09_func_report", "functional", "Odd/even report means, median, p90 and basis points",
            ["REPORT", "REGISTER P1 One 1 60 0", "REGISTER P2 Two 2 90 60",
             "UPDATE P1 status=DONE", "UPDATE P2 progress=25", "FILTER",
             "REPORT", "REMOVE P1", "REPORT", "EXIT"]),
        add("10_func_cross_state", "functional", "Cross-command state, rollback and identifier reuse",
            ["REGISTER X1 Alpha 2 40 100", "REGISTER X2 Beta 4 80 300",
             "UPDATE X2 title=Gamma progress=60", "REMOVE X1", "ROLLBACK 1",
             "FILTER", "ROLLBACK 2", "FILTER",
             "REGISTER X2 Reused 1 10 0", "UPDATE X2 status=DONE",
             "LEADERBOARD 5", "REPORT", "EXIT"]),
        add("11_edge_empty", "boundary", "Empty queries, no-op rollback and range failure",
            ["", "REPORT", "FILTER", "LEADERBOARD 5", "ROLLBACK 0",
             "ROLLBACK 1", "FILTER status=DONE", "REPORT", "EXIT"]),
        add("12_edge_thresholds", "boundary", "Exact equality, inclusion and slot extremes",
            ["REPORT", "REGISTER E0 Zero 5 1 0", "REGISTER E1 One 1 1 1439",
             "REGISTER E2 Two 5 240 1200", "UPDATE E0 progress=0",
             "UPDATE E1 progress=100", "UPDATE E2 status=DONE",
             "FILTER min_score=0 max_score=0", "FILTER min_score=500",
             "FILTER max_score=500", "FILTER min_priority=1 max_priority=1",
             "FILTER min_priority=5", "FILTER min_priority=2 max_priority=4",
             "FILTER start_from=0 start_to=0",
             "FILTER start_from=1439 start_to=1439", "LEADERBOARD 2",
             "REPORT", "EXIT"]),
        add("13_edge_zero_neg_extremes", "boundary", "Zero, negative, overflow-range and maximum slots",
            ["REGISTER Z1 Zero 0 10 0", "REGISTER Z1 Zero 1 0 0",
             "REGISTER Z1 Zero 1 10 -1", "REGISTER Z1 Zero 1 10 1440",
             "REGISTER Z1 Zero 1 241 0", "UPDATE NOPE progress=1",
             "ROLLBACK -1", "FILTER priority=0", "REGISTER Z1 Last 1 1 1439",
             "UPDATE Z1 progress=0", "UPDATE Z1 progress=100 duration=240 start=1200",
             "FILTER", "REPORT", "EXIT"]),
        add("14_edge_single_and_ties", "boundary", "Single-task statistics and exact ranking ties",
            ["REGISTER S1 Solo 3 60 0", "FILTER", "LEADERBOARD 3",
             "UPDATE S1 progress=100", "REPORT", "REGISTER S2 Pair 3 60 0",
             "UPDATE S2 progress=100", "LEADERBOARD 5", "FILTER", "REPORT", "EXIT"]),
        add("15_cf_early_exits", "control_flow", "QUIT terminates immediately and leaves EOF path unused",
            ["REGISTER Q1 Quit 1 10 0", "REPORT", "QUIT",
             "REGISTER Q2 Ignored 2 20 20", "REPORT", "EXIT"]),
        add("16_cf_loop_continue_break", "control_flow", "Blank-line continue, guards and alternating filters",
            ["REGISTER C1 Alpha 2 30 50", "REGISTER C2 Beta 4 60 200", "",
             "UNKNOWN", "FILTER status=OPEN", "UPDATE C1 progress=10",
             "FILTER min_score=10 max_score=10", "UPDATE C1 progress=100",
             "FILTER status=OPEN", "FILTER status=DONE", "REMOVE C2",
             "FILTER", "EXIT"]),
        add("17_err_syntax_args", "error_handling", "Bad arity, types, keys and ranking bounds then recovery",
            ["REGISTER", "REGISTER A", "REGISTER A Alpha 2 60",
             "REGISTER A Alpha two 60 0", "REGISTER A Alpha 9 60 0",
             "UPDATE", "UPDATE A", "UPDATE A progress=abc",
             "UPDATE A unknown=1", "REMOVE", "ROLLBACK", "ROLLBACK 1",
             "LEADERBOARD", "LEADERBOARD x", "LEADERBOARD 101",
             "REPORT extra", "FILTER bad", "FILTER priority=9",
             "REGISTER A Alpha 2 60 0", "UPDATE A progress=50",
             "FILTER", "REPORT", "EXIT"]),
        add("18_err_domain_recovery", "error_handling", "Duplicate/not-found/range errors with valid recovery",
            ["REGISTER D1 Alpha 2 60 0", "REGISTER D1 Again 3 30 30",
             "REGISTER D2 Beta 1 90 240", "UPDATE D2 status=DONE",
             "UPDATE D9 progress=50", "UPDATE D2 duration=240 start=1300",
             "REMOVE D9", "ROLLBACK 9", "FILTER", "ROLLBACK 1", "FILTER",
             "UPDATE D2 status=OPEN progress=25", "REMOVE D1", "REPORT",
             "REGISTER D1 Reborn 3 20 10", "UPDATE D1 status=DONE",
             "REPORT", "EXIT"]),
        add("19_stress_scale", "stress", "Six hundred deterministic mixed commands over sixty ids",
            stress_scale()),
        add("20_stress_adversarial_churn", "stress", "Forty churn cycles with remove/rollback and repeated snapshots",
            adversarial_churn()),
    ]


def main():
    """Create all input files and the schema-2.0 manifest."""
    os.makedirs(CASES, exist_ok=True)
    entries = build_entries()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p150_timesync",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
