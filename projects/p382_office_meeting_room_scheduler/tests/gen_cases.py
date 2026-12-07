#!/usr/bin/env python3
"""Generate deterministic semantic-preservation cases for the scheduler."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
TASK_ID = "p382_office_meeting_room_scheduler"


def text(lines):
    return "\n".join(lines) + "\n"


def stress_scale():
    rng = random.Random(2026)
    lines = []
    for room in range(1, 21):
        lines.append("ROOM %d %d %d" % (room, 8 + room % 8, 3000 + room * 250))
    for i in range(1, 581):
        mode = rng.randrange(12)
        if mode <= 6:
            room = rng.randint(1, 20)
            start = rng.randint(0, 1380)
            duration = rng.choice([15, 30, 45, 60])
            attendees = rng.randint(1, 8)
            lines.append(
                "BOOK %d %d %d %d %d"
                % (2000 + i, room, start, min(1440, start + duration), attendees)
            )
        elif mode <= 8 and i > 3:
            booking = 2000 + rng.randint(max(1, i - 18), i - 1)
            room = rng.randint(1, 20)
            start = rng.randint(0, 1380)
            duration = rng.choice([20, 40, 60])
            lines.append(
                "MOVE %d %d %d %d"
                % (booking, room, start, min(1440, start + duration))
            )
        elif mode == 9 and i > 4:
            lines.append("CANCEL %d" % (2000 + rng.randint(max(1, i - 12), i - 1)))
        elif mode == 10:
            start = rng.randint(0, 1300)
            lines.append("QUERY %d %d %d" % (rng.randint(1, 20), start, start + 120))
        elif i % 48 == 0:
            lines.append("RANK 7")
        else:
            lines.append("UNDO")
        if i % 60 == 0:
            lines.append("STATS")
    lines.append("QUIT")
    return text(lines)


def stress_churn():
    rng = random.Random(2026)
    lines = []
    for room in range(1, 7):
        lines.append("ROOM %d %d %d" % (room, 12 + room, 4000 + room * 300))
    for i in range(1, 361):
        room = rng.randint(1, 6)
        start = rng.randint(0, 1380)
        duration = rng.choice([30, 45, 60])
        lines.append(
            "BOOK %d %d %d %d %d"
            % (5000 + i, room, start, min(1440, start + duration), rng.randint(1, 9))
        )
        if i % 11 == 0 and i > 2:
            lines.append(
                "MOVE %d %d %d %d"
                % (
                    5000 + rng.randint(1, i - 1),
                    rng.randint(1, 6),
                    rng.randint(0, 1350),
                    rng.randint(1360, 1440),
                )
            )
        if i % 7 == 0 and i > 2:
            lines.append("CANCEL %d" % (5000 + rng.randint(1, i - 1)))
        if i % 5 == 0:
            lines.append("UNDO")
        if i % 9 == 0:
            lines.append("QUERY %d %d %d" % (rng.randint(1, 6), 300, 900))
        if i % 13 == 0:
            lines.append("STATS")
        if i % 17 == 0:
            lines.append("RANK 4")
    lines.append("QUIT")
    return text(lines)


def loop_case():
    lines = []
    for room in range(1, 6):
        lines.append("ROOM %d 20 %d" % (room, 5000 + room * 500))
    for n in range(1, 25):
        room = (n % 5) + 1
        start = (n - 1) * 50
        lines.append("BOOK %d %d %d %d %d" % (100 + n, room, start, start + 30, 2 + n % 4))
    lines.append("MOVE 103 1 0 45")
    lines.append("MOVE 108 2 400 460")
    lines.append("QUERY 1 0 1440")
    lines.append("QUERY 2 200 500")
    lines.append("QUERY 5 900 1200")
    lines.append("RANK 5")
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("QUERY 1 0 100")
    lines.append("STATS")
    return text(lines)


CASES = [
    (
        "01_smoke_basic",
        "smoke",
        "Basic room setup, two bookings, filtered query, ranking, and stats.",
        text([
            "ROOM 1 8 6000", "ROOM 2 4 4500", "BOOK 10 1 540 600 6",
            "BOOK 11 1 600 660 4", "QUERY 1 550 610", "RANK 2", "STATS",
        ]),
    ),
    (
        "02_smoke_workflow",
        "smoke",
        "End-to-end create, move, cancel, undo, and report workflow.",
        text([
            "ROOM 1 6 6000", "ROOM 2 10 9000", "BOOK 7 1 60 120 5",
            "MOVE 7 2 300 390 5", "CANCEL 7", "UNDO", "QUERY 2 0 1440",
            "RANK 2", "STATS", "UNDO", "STATS", "QUIT",
        ]),
    ),
    (
        "03_func_room_crud",
        "functional",
        "Room insert, capacity/rate update, and price recalculation.",
        text([
            "ROOM 1 6 6000", "BOOK 1 1 0 30 4", "ROOM 1 10 7200",
            "BOOK 2 1 30 90 9", "QUERY 1 0 1440", "ROOM 2 4 3000",
            "BOOK 3 2 600 720 2", "RANK 3", "STATS", "UNDO", "STATS",
        ]),
    ),
    (
        "04_func_booking_lifecycle",
        "functional",
        "Create, cancel, reuse the identifier, undo, and query emptiness.",
        text([
            "ROOM 1 8 6000", "BOOK 10 1 480 540 6", "QUERY 1 480 540",
            "CANCEL 10", "QUERY 1 480 540", "BOOK 10 1 480 540 5",
            "STATS", "UNDO", "QUERY 1 0 1440", "STATS",
        ]),
    ),
    (
        "05_func_move_atomic",
        "functional",
        "Cross-room rescheduling, atomic failure, and undo restoration.",
        text([
            "ROOM 1 8 6000", "ROOM 2 10 9000", "BOOK 10 1 600 660 5",
            "BOOK 11 1 720 780 3", "MOVE 10 2 700 800", "QUERY 1 0 1440",
            "QUERY 2 0 1440", "MOVE 10 1 700 750", "MOVE 10 1 760 800",
            "QUERY 1 700 800", "STATS", "UNDO", "QUERY 1 700 750",
        ]),
    ),
    (
        "06_func_overlap_boundaries",
        "functional",
        "Half-open interval touching, intersection, and overlap rejection.",
        text([
            "ROOM 1 10 12000", "BOOK 10 1 100 200 2", "BOOK 11 1 200 300 3",
            "BOOK 12 1 300 400 4", "QUERY 1 150 250", "BOOK 13 1 199 201 1",
            "BOOK 14 1 50 100 1", "BOOK 15 1 400 500 1",
            "QUERY 1 0 600", "RANK 1", "STATS",
        ]),
    ),
    (
        "07_func_ranking_ties",
        "functional",
        "Minutes first, revenue second, room identifier as final tie-break.",
        text([
            "ROOM 4 8 100", "ROOM 2 8 12000", "ROOM 3 8 12000", "ROOM 5 8 500",
            "BOOK 1 4 0 60 2", "BOOK 2 2 0 30 2", "BOOK 3 2 30 60 2",
            "BOOK 4 3 60 90 2", "BOOK 5 3 90 120 2", "RANK 4",
            "RANK 9", "UNDO", "RANK 4",
        ]),
    ),
    (
        "08_func_stats_median",
        "functional",
        "Integer average, even median, revenue, utilization, and cancellation.",
        text([
            "ROOM 1 8 6000", "ROOM 2 8 4500", "ROOM 3 8 10000",
            "BOOK 1 1 0 30 2", "BOOK 2 1 30 75 3", "BOOK 3 2 100 160 4",
            "BOOK 4 3 200 275 5", "STATS", "CANCEL 3", "STATS",
            "UNDO", "STATS", "RANK 2",
        ]),
    ),
    (
        "09_func_undo_chain",
        "functional",
        "Four nested successful mutations unwound one snapshot at a time.",
        text([
            "ROOM 1 6 6000", "ROOM 2 9 8000", "BOOK 10 1 100 200 4",
            "MOVE 10 2 300 400", "CANCEL 10", "UNDO", "STATS",
            "UNDO", "QUERY 1 100 200", "UNDO", "STATS", "UNDO", "STATS",
            "UNDO",
        ]),
    ),
    (
        "10_func_cross_state",
        "functional",
        "Capacity update, multiple rooms, cancellation, move, and ranking.",
        text([
            "ROOM 1 5 3000", "ROOM 2 7 4500", "ROOM 3 10 6000",
            "BOOK 20 1 0 60 4", "BOOK 21 2 0 45 6", "BOOK 22 3 0 120 9",
            "ROOM 2 8 5000", "BOOK 23 2 45 90 8", "MOVE 20 2 100 150",
            "CANCEL 22", "RANK 3", "STATS", "UNDO", "RANK 3", "UNDO", "STATS",
        ]),
    ),
    (
        "11_edge_empty",
        "boundary",
        "Whitespace-only input reaches EOF without output.",
        "  \n\t\n\n   \n",
    ),
    (
        "12_edge_thresholds",
        "boundary",
        "Exact minimum/maximum capacity, time, rate, attendees, and k values.",
        text([
            "ROOM 1 1 100000", "ROOM 2 1000 0", "BOOK 1 1 0 1 1",
            "BOOK 2 2 1439 1440 1000", "QUERY 2 1439 1440", "RANK 1",
            "ROOM 3 1001 1", "BOOK 3 1 0 1 2", "RANK 0", "STATS",
        ]),
    ),
    (
        "13_edge_zero_neg_extremes",
        "boundary",
        "Zero values, signed strings, full-day booking, and large identifiers.",
        text([
            "ROOM 0 5 100", "ROOM 999999 1 0", "BOOK 1 999999 0 1440 1",
            "ROOM -1 5 100", "BOOK -1 999999 0 30 1", "BOOK 2 999999 0 0 1",
            "BOOK 3 999999 0 1441 1", "ROOM 999999 1 100000",
            "MOVE 1 999999 0 1439", "QUERY 999999 0 1440", "STATS", "UNDO",
        ]),
    ),
    (
        "14_edge_single_and_ties",
        "boundary",
        "Single booking and zero-utilization rooms ranked by identifier.",
        text([
            "ROOM 7 5 5000", "ROOM 3 5 5000", "ROOM 9 5 5000", "ROOM 1 5 5000",
            "RANK 10", "BOOK 1 3 0 30 1", "RANK 10", "QUERY 7 0 1440",
            "STATS", "UNDO", "RANK 2",
        ]),
    ),
    (
        "15_cf_early_exits",
        "control_flow",
        "Guard clauses reject duplicates, missing IDs, capacity loss, then recover.",
        text([
            "ROOM 1 3 6000", "BOOK 1 1 0 60 2", "BOOK 1 1 120 180 2",
            "CANCEL 99", "MOVE 99 1 0 30", "QUERY 99 0 60",
            "ROOM 1 1 500", "UNDO", "STATS", "UNDO", "STATS", "UNDO",
        ]),
    ),
    (
        "16_cf_loop_continue_break",
        "control_flow",
        "Wide scans with continue/break paths, repeated moves, and window queries.",
        loop_case(),
    ),
    (
        "17_err_syntax_args",
        "error_handling",
        "Wrong arity, nonnumeric tokens, unknown commands, then valid recovery.",
        text([
            "ROOM 1 8", "ROOM 1 eight 10", "RANK", "STATS 1",
            "FOO 1 2 3", "QUERY 1 x 200", "BOOK 12 1 100 200",
            "BOOK 12 1 100 200 2 extra", "CANCEL", "ROOM 1 8 5000",
            "BOOK 12 1 100 200 2", "STATS",
        ]),
    ),
    (
        "18_err_domain_recovery",
        "error_handling",
        "Overlap, duplicate, time, capacity, missing room/booking, then recovery.",
        text([
            "ROOM 1 4 6000", "BOOK 1 1 0 60 4", "BOOK 1 1 120 180 1",
            "BOOK 2 9 0 60 1", "BOOK 2 1 300 300 1", "BOOK 2 1 300 1441 1",
            "BOOK 2 1 120 180 5", "BOOK 2 1 30 90 1", "ROOM 1 3 7000",
            "CANCEL 2", "MOVE 2 1 200 220", "ROOM 1 4 7000",
            "BOOK 2 1 120 180 3", "MOVE 1 1 200 260", "QUERY 1 0 300",
            "STATS", "UNDO", "STATS", "UNDO", "STATS",
        ]),
    ),
    (
        "19_stress_scale",
        "stress",
        "600 deterministic mixed commands over twenty rooms with random windows.",
        stress_scale(),
    ),
    (
        "20_stress_adversarial_churn",
        "stress",
        "Interleaved create, move, cancel, undo, query, stats, and rank churn.",
        stress_churn(),
    ),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for case_id, tag, description, content in CASES:
        in_path = os.path.join(CASES_DIR, case_id + ".in")
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(content)
        manifest_cases.append(
            {
                "id": case_id,
                "tag": tag,
                "in_file": "cases/" + case_id + ".in",
                "out_file": "cases/" + case_id + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": description,
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
