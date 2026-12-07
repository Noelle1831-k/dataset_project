#!/usr/bin/env python3
"""Deterministically build the 20-case Model-B protocol suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CASES = ROOT / "tests" / "cases"
rng = random.Random(7777)
MANIFEST = []


def add_case(case_id, tag, description, lines):
    """Write one input file and register its metadata."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", "Inventory, bookings, availability, inspection, and ranking.", [
    "ADD_ROOM room=ATLAS capacity=10 floor=3",
    "ADD_ROOM room=BOREAL capacity=6 floor=1",
    "ADD_ROOM room=CEDAR capacity=6 floor=3",
    "BOOK room=ATLAS start=540 duration=60 host=ana",
    "BOOK room=BOREAL start=540 duration=45 host=ben",
    "FIND start=600 duration=30 seats=6",
    "INSPECT room=ATLAS",
    "LEADERBOARD k=3",
    "EXIT",
])

add_case("02_smoke_workflow", "smoke", "Cancel followed by one-step rollback restoring the booking.", [
    "ADD_ROOM room=ALPHA capacity=8 floor=2",
    "ADD_ROOM room=BETA capacity=4 floor=1",
    "BOOK room=ALPHA start=600 duration=60 host=alice",
    "BOOK room=BETA start=600 duration=30 host=bob",
    "CANCEL booking=B1",
    "FIND start=620 duration=30 seats=4",
    "ROLLBACK steps=1",
    "INSPECT room=ALPHA",
    "EXIT",
])

add_case("03_func_inventory", "functional", "Room creation, boundary inspection, duplicates, and missing rooms.", [
    "ADD_ROOM room=DELTA capacity=50 floor=0",
    "ADD_ROOM room=ECHO capacity=1 floor=50",
    "INSPECT room=DELTA",
    "BOOK room=DELTA start=0 duration=15 host=zed",
    "BOOK room=DELTA start=10065 duration=15 host=yan",
    "INSPECT room=DELTA",
    "ADD_ROOM room=DELTA capacity=5 floor=5",
    "INSPECT room=NOPE",
    "EXIT",
])

add_case("04_func_conflict", "functional", "Conflict rejection and legal adjacent half-open intervals.", [
    "ADD_ROOM room=HALL capacity=20 floor=5",
    "BOOK room=HALL start=600 duration=60 host=a",
    "BOOK room=HALL start=600 duration=15 host=b",
    "BOOK room=HALL start=660 duration=15 host=c",
    "BOOK room=HALL start=645 duration=30 host=d",
    "BOOK room=HALL start=540 duration=60 host=e",
    "FIND start=600 duration=60 seats=1",
    "EXIT",
])

add_case("05_func_find_order", "functional", "Availability ordering by floor, capacity, and room identifier.", [
    "ADD_ROOM room=ZULU capacity=6 floor=2",
    "ADD_ROOM room=ALPHA capacity=6 floor=2",
    "ADD_ROOM room=MINT capacity=6 floor=1",
    "ADD_ROOM room=TALL capacity=10 floor=2",
    "BOOK room=ALPHA start=600 duration=30 host=ann",
    "FIND start=600 duration=30 seats=6",
    "FIND start=600 duration=30 seats=6 floor=2",
    "FIND start=600 duration=30 seats=10",
    "FIND start=600 duration=30 seats=11",
    "EXIT",
])

add_case("06_func_cancel", "functional", "Cancellation updates state and repeated cancellation is rejected.", [
    "ADD_ROOM room=NOVA capacity=10 floor=1",
    "BOOK room=NOVA start=600 duration=60 host=ann",
    "BOOK room=NOVA start=700 duration=30 host=bo",
    "CANCEL booking=B1",
    "FIND start=600 duration=60 seats=5",
    "CANCEL booking=B1",
    "CANCEL booking=B2",
    "FIND start=600 duration=60 seats=5",
    "INSPECT room=NOVA",
    "EXIT",
])

add_case("07_func_rollback", "functional", "Two-step rollback across cancellation and booking snapshots.", [
    "ADD_ROOM room=ONE capacity=6 floor=1",
    "ADD_ROOM room=TWO capacity=6 floor=2",
    "BOOK room=ONE start=300 duration=30 host=a",
    "BOOK room=TWO start=300 duration=30 host=b",
    "CANCEL booking=B1",
    "INSPECT room=ONE",
    "ROLLBACK steps=2",
    "INSPECT room=ONE",
    "INSPECT room=TWO",
    "ROLLBACK steps=1",
    "CANCEL booking=B1",
    "FIND start=300 duration=30 seats=6",
    "EXIT",
])

add_case("08_func_leaderboard", "functional", "Clipped windows, ties by room ID, k truncation, and default window.", [
    "ADD_ROOM room=A capacity=4 floor=1",
    "ADD_ROOM room=B capacity=4 floor=1",
    "ADD_ROOM room=C capacity=4 floor=1",
    "ADD_ROOM room=D capacity=4 floor=1",
    "BOOK room=A start=600 duration=60 host=a",
    "BOOK room=A start=900 duration=30 host=a",
    "BOOK room=B start=0 duration=120 host=b",
    "BOOK room=C start=500 duration=200 host=c",
    "BOOK room=D start=400 duration=60 host=d",
    "LEADERBOARD k=10 from=400 to=800",
    "LEADERBOARD k=2 from=0 to=10080",
    "LEADERBOARD k=10",
    "EXIT",
])

add_case("09_func_rollback_chain", "functional", "Three-step chained rollback then mutation after a failed operation.", [
    "ADD_ROOM room=A capacity=8 floor=1",
    "ADD_ROOM room=B capacity=8 floor=2",
    "BOOK room=A start=100 duration=30 host=a",
    "BOOK room=B start=100 duration=30 host=b",
    "CANCEL booking=B1",
    "ADD_ROOM room=C capacity=8 floor=3",
    "BOOK room=C start=500 duration=60 host=c",
    "ROLLBACK steps=3",
    "INSPECT room=A",
    "INSPECT room=B",
    "INSPECT room=C",
    "ADD_ROOM room=C capacity=8 floor=3",
    "BOOK room=A start=100 duration=30 host=x",
    "ROLLBACK steps=1",
    "INSPECT room=C",
    "EXIT",
])

add_case("10_func_cross_state", "functional", "Cross-command state across search, cancellation, and reports.", [
    "ADD_ROOM room=OAK capacity=6 floor=2",
    "ADD_ROOM room=PINE capacity=8 floor=2",
    "BOOK room=OAK start=480 duration=120 host=kai",
    "BOOK room=PINE start=500 duration=30 host=lee",
    "FIND start=480 duration=60 seats=6",
    "LEADERBOARD k=2 from=0 to=720",
    "CANCEL booking=B2",
    "FIND start=480 duration=60 seats=6",
    "INSPECT room=PINE",
    "EXIT",
])

add_case("11_edge_empty", "boundary", "Blank lines only; semantics engine emits nothing.", [
    "",
    "",
    "   ",
    "EXIT",
])

add_case("12_edge_thresholds", "boundary", "Exact capacity, floor, duration, and week-end thresholds.", [
    "ADD_ROOM room=TINY capacity=1 floor=0",
    "ADD_ROOM room=BIG capacity=50 floor=50",
    "BOOK room=TINY start=0 duration=15 host=x",
    "BOOK room=TINY start=10065 duration=15 host=y",
    "BOOK room=TINY start=10066 duration=15 host=z",
    "BOOK room=TINY start=0 duration=481 host=z",
    "BOOK room=TINY start=0 duration=14 host=z",
    "FIND start=0 duration=15 seats=1 floor=0",
    "FIND start=15 duration=15 seats=1 floor=0",
    "ADD_ROOM room=LOW capacity=0 floor=0",
    "ADD_ROOM room=HIGH capacity=51 floor=0",
    "ADD_ROOM room=FLOOR capacity=1 floor=51",
    "LEADERBOARD k=50",
    "INSPECT room=TINY",
    "EXIT",
])

add_case("13_edge_zero_neg_extremes", "boundary", "Zero, negative, and out-of-window values followed by valid probes.", [
    "ADD_ROOM room=NEG capacity=1 floor=0",
    "BOOK room=NEG start=-1 duration=15 host=x",
    "BOOK room=NEG start=0 duration=0 host=x",
    "BOOK room=NEG start=10080 duration=15 host=x",
    "LEADERBOARD k=0",
    "LEADERBOARD k=51",
    "LEADERBOARD k=1 from=0 to=0",
    "ROLLBACK steps=0",
    "ROLLBACK steps=-1",
    "ROLLBACK steps=2",
    "INSPECT room=NEG",
    "FIND start=-5 duration=15 seats=1",
    "EXIT",
])

add_case("14_edge_single_and_ties", "boundary", "Single-tie ranking with k below inventory and exact-seat filter.", [
    "ADD_ROOM room=ZED capacity=5 floor=1",
    "ADD_ROOM room=AMY capacity=5 floor=1",
    "ADD_ROOM room=BOB capacity=5 floor=1",
    "BOOK room=ZED start=600 duration=60 host=z",
    "BOOK room=AMY start=600 duration=60 host=a",
    "BOOK room=BOB start=600 duration=60 host=b",
    "LEADERBOARD k=2",
    "LEADERBOARD k=10",
    "INSPECT room=AMY",
    "FIND start=600 duration=60 seats=5",
    "EXIT",
])

add_case("15_cf_early_exits", "control_flow", "EXIT stops immediately and trailing commands are ignored.", [
    "",
    "ADD_ROOM room=SOLO capacity=3 floor=1",
    "INSPECT room=SOLO",
    "EXIT",
    "ADD_ROOM room=LATE capacity=3 floor=1",
    "INSPECT room=LATE",
])

add_case("16_cf_loop_continue_break", "control_flow", "Blank lines, unknown command recovery, and EOF termination.", [
    "ADD_ROOM room=LOOP capacity=5 floor=1",
    "",
    "FROBNICATE mode=fast",
    "ADD_ROOM room=FLOW capacity=5 floor=2",
    "BOOK room=LOOP start=200 duration=30 host=a",
    "CANCEL booking=B9",
    "BOOK room=FLOW start=200 duration=60 host=b",
    "FIND start=200 duration=30 seats=5",
    "LEADERBOARD k=2",
    "INSPECT room=FLOW",
])

add_case("17_err_syntax_args", "error_handling", "Malformed key/value syntax and numeric arguments recover to valid commands.", [
    "ADD_ROOM",
    "ADD_ROOM room=ALPHA capacity=8 floor=2 extra=1",
    "ADD_ROOM room=ALPHA capacity=8 capacity=9 floor=2",
    "BOOK room",
    "BOOK room=ALPHA start=abc duration=30 host=x",
    "BOOK room=ALPHA start=10 duration=30 host=x=y",
    "FIND start=600 duration=30",
    "INSPECT room=ALPHA junk=1",
    "ADD_ROOM room=ALPHA capacity=8 floor=2",
    "LEADERBOARD k=2 extra=3",
    "EXIT extra=1",
    "INSPECT room=ALPHA",
])

add_case("18_err_domain_recovery", "error_handling", "Domain failures for missing IDs, conflicts, and ranges with recovery.", [
    "ADD_ROOM room=ALPHA capacity=8 floor=2",
    "ADD_ROOM room=ALPHA capacity=8 floor=2",
    "BOOK room=NOPE start=600 duration=30 host=x",
    "BOOK room=ALPHA start=600 duration=30 host=x",
    "BOOK room=ALPHA start=600 duration=30 host=y",
    "CANCEL booking=B99",
    "FIND start=600 duration=30 seats=99",
    "INSPECT room=NOPE",
    "ROLLBACK steps=99",
    "CANCEL booking=B1",
    "FIND start=600 duration=30 seats=8",
    "LEADERBOARD k=1",
    "EXIT",
])

rooms = ["R%02d" % i for i in range(12)]
stress = [
    "ADD_ROOM room=R%02d capacity=%d floor=%d" % (i, 4 + (i % 7), i % 5)
    for i in range(12)
]
for i in range(588):
    action = i % 12
    room = rng.choice(rooms)
    other = rng.choice(rooms)
    slot = rng.randint(0, 160) * 60
    if action == 0:
        stress.append("BOOK room=%s start=%d duration=%d host=h%d" %
                      (room, slot, rng.choice([15, 30, 60]), i % 20))
    elif action == 1:
        stress.append("FIND start=%d duration=30 seats=%d" % (slot, rng.randint(1, 10)))
    elif action == 2:
        stress.append("INSPECT room=%s" % room)
    elif action == 3:
        stress.append("BOOK room=%s start=%d duration=60 host=g%d" % (other, slot + 15, i % 20))
    elif action == 4:
        stress.append("LEADERBOARD k=%d" % rng.randint(1, 8))
    elif action == 5:
        stress.append("CANCEL booking=B%d" % rng.randint(1, 40))
    elif action == 6 and i > 40:
        stress.append("ROLLBACK steps=1")
    elif action == 7 and len(rooms) < 36:
        new_room = "S%02d" % (len(rooms) - 12)
        rooms.append(new_room)
        stress.append("ADD_ROOM room=%s capacity=%d floor=1" % (new_room, 3 + i % 9))
    elif action == 8:
        stress.append("FIND start=%d duration=60 seats=%d floor=%d" %
                      (slot, rng.randint(1, 6), rng.randint(0, 4)))
    elif action == 9:
        stress.append("CANCEL booking=B%d" % rng.randint(1, 80))
    elif action == 10:
        stress.append("FIND start=%d duration=15 seats=1" % slot)
    else:
        stress.append("LEADERBOARD k=3 from=0 to=10080")
add_case("19_stress_scale", "stress", "Six hundred deterministic interleaved commands over a growing inventory.", stress)

churn = [
    "ADD_ROOM room=C%02d capacity=%d floor=%d" % (i, 2 + i, i % 3)
    for i in range(6)
]
for i in range(394):
    action = i % 10
    room = "C%02d" % (i % 6)
    if action == 0 and i < 260:
        churn.append("ADD_ROOM room=N%02d capacity=4 floor=2" % i)
    elif action == 1:
        churn.append("BOOK room=%s start=%d duration=30 host=c%d" % (room, (i * 45) % 10000, i % 12))
    elif action == 2:
        churn.append("BOOK room=%s start=%d duration=30 host=d%d" % (room, (i * 45) % 10000, i % 12))
    elif action == 3:
        churn.append("CANCEL booking=B%d" % rng.randint(1, 120))
    elif action == 4:
        churn.append("ROLLBACK steps=1")
    elif action == 5:
        churn.append("FIND start=%d duration=30 seats=%d" % ((i * 45) % 10000, 1 + i % 8))
    elif action == 6:
        churn.append("INSPECT room=%s" % room)
    elif action == 7:
        churn.append("LEADERBOARD k=%d" % (1 + i % 5))
    elif action == 8:
        churn.append("BOOK room=%s start=%d duration=60 host=e%d" % (room, (i * 70) % 9900, i % 9))
    else:
        churn.append("ROLLBACK steps=%d" % rng.choice([1, 2, 3]))
add_case("20_stress_adversarial_churn", "stress", "Four hundred create/update/remove/rollback/query churn commands.", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p382_office_meeting_room_scheduler",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(ROOT / "tests" / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(MANIFEST))
