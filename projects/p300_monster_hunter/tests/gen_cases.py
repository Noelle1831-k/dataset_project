"""Deterministic generator for the Monster Hunter semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(2026)


def block(*lines):
    return "\n".join(lines) + "\n"


def build_cases():
    cases = []

    cases.append((
        "01_smoke_basic", "smoke",
        "init, register, track, chip damage and stats",
        block(
            "INIT 8",
            "ADD 1 3 2 400 500",
            "TRACK 1",
            "STRIKE 1 120",
            "STATS",
            "QUIT",
        ),
    ))
    cases.append((
        "02_smoke_workflow", "smoke",
        "full hunt loop with query, kill and rank",
        block(
            "INIT 16",
            "ADD 7 2 3 900 400",
            "ADD 8 2 4 1500 700",
            "TRACK 7",
            "TRACK 8",
            "STRIKE 8 500",
            "QUERY 2 3",
            "STRIKE 8 1000",
            "RANK 2",
            "STATS",
        ),
    ))
    cases.append((
        "03_func_init_add", "functional",
        "re-init clears state and registration order",
        block(
            "INIT 4",
            "ADD 11 1 1 100 0",
            "INIT 6",
            "ADD 12 5 5 100000 1000000",
            "ADD 13 9 2 250 60",
            "QUERY 0 0",
            "STATS",
        ),
    ))
    cases.append((
        "04_func_strike_kill", "functional",
        "exact, partial and overkill damage with bounties",
        block(
            "INIT 10",
            "ADD 21 4 2 300 150",
            "STRIKE 21 300",
            "ADD 22 4 4 500 50",
            "STRIKE 22 900",
            "ADD 23 4 1 200 900",
            "STRIKE 23 199",
            "STRIKE 23 1",
            "RANK 3",
            "STATS",
        ),
    ))
    cases.append((
        "05_func_track_escape", "functional",
        "tracking counters, escape removal and state guards",
        block(
            "INIT 8",
            "ADD 31 1 1 100 10",
            "TRACK 31",
            "TRACK 31",
            "ADD 32 2 2 200 20",
            "ESCAPE 32",
            "TRACK 32",
            "ESCAPE 31",
            "STATS",
        ),
    ))
    cases.append((
        "06_func_query_filter", "functional",
        "zone locks, threat floors and wildcard zone scans",
        block(
            "INIT 12",
            "ADD 41 1 1 100 10",
            "ADD 42 1 3 900 20",
            "ADD 43 1 3 300 30",
            "ADD 44 2 5 500 40",
            "ADD 45 2 2 700 50",
            "QUERY 1 3",
            "QUERY 1 0",
            "QUERY 2 5",
            "QUERY 0 4",
            "QUERY 0 0",
        ),
    ))
    cases.append((
        "07_func_rank_tiebreak", "functional",
        "bounty ties resolved by threat then id",
        block(
            "INIT 12",
            "ADD 55 1 2 100 300",
            "ADD 51 2 3 100 200",
            "ADD 53 3 3 100 200",
            "ADD 52 4 2 100 300",
            "STRIKE 55 100",
            "STRIKE 51 100",
            "STRIKE 53 100",
            "STRIKE 52 100",
            "RANK 4",
            "RANK 2",
        ),
    ))
    cases.append((
        "08_func_undo_rollback", "functional",
        "single and multi-step rollback of every mutation kind",
        block(
            "INIT 10",
            "ADD 61 1 2 400 100",
            "TRACK 61",
            "STRIKE 61 400",
            "RANK 1",
            "ESCAPE 62",
            "UNDO 1",
            "UNDO 1",
            "STATS",
            "ADD 63 2 1 100 5",
            "UNDO 2",
            "STATS",
            "UNDO 99",
            "STATS",
        ),
    ))
    cases.append((
        "09_func_stats_aggregate", "functional",
        "avg hp floor and odd-count median bounty",
        block(
            "INIT 12",
            "ADD 71 1 1 101 50",
            "ADD 72 2 2 202 150",
            "ADD 73 3 3 303 250",
            "STRIKE 71 101",
            "STRIKE 72 202",
            "STRIKE 73 202",
            "STATS",
            "RANK 3",
        ),
    ))
    cases.append((
        "10_func_cross_state", "functional",
        "rollback then replay mutations on restored state",
        block(
            "INIT 8",
            "ADD 81 1 1 500 10",
            "ADD 82 2 2 600 20",
            "STRIKE 81 100",
            "STRIKE 82 200",
            "UNDO 1",
            "UNDO 1",
            "TRACK 81",
            "STRIKE 81 500",
            "ADD 83 3 3 700 30",
            "QUERY 0 0",
            "STATS",
            "RANK 2",
        ),
    ))
    cases.append((
        "11_edge_empty", "boundary",
        "whitespace-only stdin must produce no output",
        "   \n\t\n \n\n",
    ))
    cases.append((
        "12_edge_thresholds", "boundary",
        "exact domain edges and inclusive filters",
        block(
            "INIT 1",
            "ADD 1 9 5 100000 1000000",
            "STRIKE 1 100000",
            "QUERY 9 5",
            "ADD 2 1 1 1 0",
            "QUERY 0 0",
            "UNDO 1",
            "RANK 1",
            "ADD 1 1 1 1 0",
        ),
    ))
    cases.append((
        "13_edge_zero_neg_extremes", "boundary",
        "negative, zero and oversized integers are rejected cleanly",
        block(
            "INIT 2",
            "ADD -1 1 1 100 10",
            "ADD 91 0 1 100 10",
            "ADD 91 1 0 100 10",
            "ADD 91 1 1 0 10",
            "ADD 91 1 1 100 -5",
            "ADD 91 1 1 100 10",
            "STRIKE 91 0",
            "STRIKE 91 -9",
            "UNDO 0",
            "UNDO -1",
            "QUERY 0 0",
            "STATS",
        ),
    ))
    cases.append((
        "14_edge_single_and_ties", "boundary",
        "one roster slot, duplicate lookups and identical sort keys",
        block(
            "INIT 3",
            "ADD 101 1 2 300 100",
            "ADD 102 1 2 300 100",
            "ADD 103 1 2 300 100",
            "ADD 101 1 2 300 100",
            "QUERY 1 2",
            "STRIKE 103 300",
            "STRIKE 102 300",
            "STRIKE 101 300",
            "RANK 3",
            "STATS",
        ),
    ))
    cases.append((
        "15_cf_early_exits", "control_flow",
        "NOINIT guard clauses and QUIT early termination",
        block(
            "STATS",
            "ADD 1 1 1 100 1",
            "RANK 1",
            "INIT 5",
            "QUIT",
            "ADD 2 2 2 200 2",
            "STATS",
        ),
    ))
    cases.append((
        "16_cf_loop_continue_break", "control_flow",
        "filters skip hunted/escaped rows while scans continue",
        block(
            "INIT 6",
            "ADD 111 1 1 50 10",
            "ADD 112 1 2 60 20",
            "ADD 113 2 3 70 30",
            "ADD 114 2 4 80 40",
            "STRIKE 111 50",
            "ESCAPE 113",
            "TRACK 112",
            "QUERY 0 0",
            "QUERY 1 1",
            "STRIKE 112 1",
            "QUERY 0 2",
            "STATS",
            "UNDO 3",
            "QUERY 0 0",
        ),
    ))
    cases.append((
        "17_err_syntax_args", "error_handling",
        "malformed tokens, arity errors and unknown verbs",
        block(
            "INIT 4",
            "ADD 1 1 1 100",
            "ADD 1 1 1 100 10 extra",
            "ADD +1 1 1 100 10",
            "ADD 1.5 1 1 100 10",
            "ADD abc 1 1 100 10",
            "STRIKE",
            "TRACK 1 2",
            "UNDO x",
            "QUERY 1",
            "RANK",
            "STATS 1",
            "DANCE 1",
            "ADD 1 1 1 100 10",
            "STATS",
        ),
    ))
    cases.append((
        "18_err_domain_recovery", "error_handling",
        "domain violations followed by valid recovery commands",
        block(
            "INIT 3",
            "ADD 121 10 1 100 10",
            "ADD 121 1 6 100 10",
            "ADD 121 1 1 100001 10",
            "ADD 121 1 1 100 1000001",
            "ADD 121 1 1 100 10",
            "STRIKE 121 100001",
            "STRIKE 121 100",
            "STRIKE 121 10",
            "TRACK 121",
            "ESCAPE 121",
            "UNDO 2",
            "QUERY 0 0",
            "STATS",
        ),
    ))
    cases.append((
        "21_boundary_capacity", "boundary",
        "roster saturation, FULL recovery and snapshot eviction",
        block(
            "INIT 128",
            *["ADD %d %d %d %d %d" % (i, (i % 9) + 1, (i % 5) + 1, 100 + i, i * 10)
              for i in range(1, 129)],
            "ADD 129 1 1 100 10",
            "ESCAPE 1",
            "ADD 129 1 1 100 10",
            "UNDO 2",
            "QUERY 0 0",
            "RANK 1",
            "STATS",
        ),
    ))
    cases.append((
        "22_func_stats_median", "functional",
        "even-length integer median followed by an odd-length median",
        block(
            "INIT 10",
            "ADD 131 1 1 100 100",
            "ADD 132 1 1 100 200",
            "ADD 133 1 1 100 300",
            "ADD 134 1 1 100 400",
            "STRIKE 131 100",
            "STRIKE 132 100",
            "STRIKE 133 100",
            "STRIKE 134 100",
            "STATS",
            "ADD 135 1 1 100 800",
            "STRIKE 135 100",
            "STATS",
            "RANK 5",
        ),
    ))

    return cases


def stress_scale():
    lines = ["INIT 128"]
    ids = []
    for i in range(48):
        mid = 1000 + i
        ids.append(mid)
        lines.append(
            "ADD %d %d %d %d %d"
            % (mid, RNG.randint(1, 9), RNG.randint(1, 5), RNG.randint(200, 5000),
               RNG.randint(0, 900))
        )
    for _ in range(90):
        mid = RNG.choice(ids)
        lines.append("STRIKE %d %d" % (mid, RNG.randint(50, 2200)))
    for _ in range(30):
        lines.append("TRACK %d" % RNG.choice(ids))
    for _ in range(12):
        lines.append("ESCAPE %d" % RNG.choice(ids))
    for _ in range(15):
        lines.append("UNDO %d" % RNG.randint(1, 3))
    for _ in range(120):
        if RNG.randint(0, 3) == 0:
            lines.append("QUERY %d %d" % (RNG.randint(0, 9), RNG.randint(0, 5)))
        else:
            lines.append("QUERY 0 %d" % RNG.randint(0, 5))
    for _ in range(40):
        lines.append("RANK %d" % RNG.randint(1, 10))
    for _ in range(20):
        lines.append("STATS")
    for i in range(30):
        mid = 5000 + i
        ids.append(mid)
        lines.append("ADD %d 3 2 900 250" % mid)
    for _ in range(40):
        lines.append("STRIKE %d %d" % (RNG.choice(ids), RNG.randint(100, 1500)))
    for _ in range(30):
        lines.append("TRACK %d" % RNG.choice(ids))
    for _ in range(20):
        lines.append("RANK %d" % RNG.randint(1, 12))
    for _ in range(60):
        lines.append("QUERY 0 %d" % RNG.randint(0, 5))
    for _ in range(10):
        lines.append("UNDO %d" % RNG.randint(0, 4))
    for _ in range(30):
        lines.append("STATS")
    return block(*lines, "QUIT")


def stress_churn():
    lines = ["INIT 32"]
    for i in range(20):
        lines.append("ADD %d %d %d %d %d"
                     % (2000 + i, (i % 9) + 1, (i % 5) + 1, 300 + i * 10, i * 7))
    counter = 0
    while counter < 380:
        op = RNG.randint(0, 9)
        mid = RNG.randint(2000, 2040)
        if op <= 1:
            lines.append("ADD %d %d %d %d %d"
                         % (mid, RNG.randint(1, 9), RNG.randint(1, 5),
                            RNG.randint(100, 900), RNG.randint(0, 300)))
        elif op <= 4:
            lines.append("STRIKE %d %d" % (mid, RNG.randint(20, 700)))
        elif op <= 5:
            lines.append("TRACK %d" % mid)
        elif op <= 6:
            lines.append("UNDO %d" % RNG.randint(0, 4))
        elif op <= 7:
            lines.append("QUERY %d %d" % (RNG.randint(0, 9), RNG.randint(0, 4)))
        elif op <= 8:
            lines.append("RANK %d" % RNG.randint(1, 8))
        else:
            lines.append("STATS")
        counter += 1
    return block(*lines, "QUIT")


def main():
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for case_id, tag, description, text in build_cases():
        path = os.path.join(CASES, case_id + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })

    for case_id, tag, text in (
        ("19_stress_scale", "stress", stress_scale()),
        ("20_stress_adversarial_churn", "stress", stress_churn()),
    ):
        with open(os.path.join(CASES, case_id + ".in"), "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": (
                "deterministic high-volume scale sweep"
                if case_id == "19_stress_scale"
                else "interleaved add, strike, track, escape, undo and query churn"
            ),
        })

    entries.sort(key=lambda item: item["id"])
    manifest = {
        "schema_version": "2.0",
        "task_id": "p300_monster_hunter",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(entries))


if __name__ == "__main__":
    main()
