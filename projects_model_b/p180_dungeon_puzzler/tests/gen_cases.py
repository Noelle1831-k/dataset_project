#!/usr/bin/env python3
"""Deterministic generator for the Dungeon Puzzler case corpus (seed 7777).

Writes tests/cases/*.in and tests/manifest.json; expected .out files are
recorded from the Python reference implementation by the harness.
"""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
SEED = 7777
CASES = []


def add(cid, tag, body, description):
    """Register one case body with its manifest metadata."""
    text = body.strip("\n") + "\n"
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "text": text,
            "description": description,
        }
    )


add(
    "01_smoke_basic",
    "smoke",
    """
INIT
ROOM id=A1 tier=1 reward=50 cost=2
ROOM id=A2 tier=3 reward=200 cost=6
FILTER
STATS
EXIT
""",
    "Initialize, register two rooms, list and summarize them.",
)

add(
    "02_smoke_workflow",
    "smoke",
    """
INIT maxhp=60 focus=12
ROOM id=S1 tier=2 reward=120 cost=4
ROOM id=S2 tier=4 reward=400 cost=8
ENTER room=S1
SOLVE room=S1
ENTER room=S2
HINT room=S2
SOLVE room=S2
STATS
QUIT
""",
    "Full happy path: enter, solve, hint-penalized solve, stats, quit.",
)

add(
    "03_func_room_registration",
    "functional",
    """
INIT
ROOM id=R1 tier=1 reward=10 cost=1
ROOM id=R2 tier=2 reward=100 cost=2
ROOM id=R1 tier=3 reward=300 cost=3
ROOM id=R3 tier=5 reward=900 cost=25
ROOM id=R-4_ tier=4 reward=450 cost=12
FILTER sort=id
ROOM id= tier=1 reward=10 cost=1
ROOM id=R5 tier=1 reward=10 cost=1 extra=1
STATS
""",
    "Registration, duplicate rejection, identifier shapes, unknown key.",
)

add(
    "04_func_enter_focus",
    "functional",
    """
INIT maxhp=80 focus=10
ROOM id=E1 tier=1 reward=60 cost=3
ROOM id=E2 tier=2 reward=90 cost=10
ROOM id=E3 tier=3 reward=200 cost=11
ENTER room=E1
ENTER room=E1
ENTER room=E2
ENTER room=E9
ENTER room=E3
SOLVE room=E2
FILTER state=OPEN
STATS
""",
    "Focus payment, repeated enter guard, missing room, locked solve.",
)

add(
    "05_func_hint_penalty",
    "functional",
    """
INIT maxhp=100 focus=40
ROOM id=H1 tier=3 reward=300 cost=5
ROOM id=H2 tier=3 reward=300 cost=5
ENTER room=H1
HINT room=H1
HINT room=H1
HINT room=H1
SOLVE room=H1
ENTER room=H2
SOLVE room=H2
STATS
""",
    "Three hints reduce payout 171 versus a clean 300 solve.",
)

add(
    "06_func_solve_rewards",
    "functional",
    """
INIT maxhp=20 focus=20
ROOM id=P1 tier=1 reward=45 cost=2
ROOM id=P2 tier=2 reward=123 cost=3
ROOM id=P3 tier=5 reward=899 cost=4
ENTER room=P1
SOLVE room=P1
ENTER room=P2
HINT room=P2
SOLVE room=P2
ENTER room=P3
HINT room=P3
HINT room=P3
SOLVE room=P3
STATS
""",
    "Integer-floor payouts across tiers plus capped hp regains.",
)

add(
    "07_func_rollback_chains",
    "functional",
    """
INIT maxhp=100 focus=30
ROOM id=C1 tier=2 reward=100 cost=3
ROOM id=C2 tier=4 reward=400 cost=6
ENTER room=C1
HINT room=C1
SOLVE room=C1
STATS
ROLLBACK n=1
STATS
ROLLBACK n=2
STATS
ROLLBACK n=1
FILTER
ROLLBACK n=3
STATS
""",
    "Chained rollbacks unwind solve, hint, enter and registration steps.",
)

add(
    "08_func_filter_predicates",
    "functional",
    """
INIT
ROOM id=F1 tier=1 reward=30 cost=2
ROOM id=F2 tier=2 reward=150 cost=5
ROOM id=F3 tier=2 reward=150 cost=5
ROOM id=F4 tier=5 reward=800 cost=20
ENTER room=F1
HINT room=F1
SOLVE room=F1
ENTER room=F4
FILTER state=LOCKED
FILTER tier=2
FILTER minreward=150
FILTER id=F4
FILTER state=OPEN tier=5
FILTER state=SOLVED
FILTER sort=tier
""",
    "Every predicate combination plus a state+tier conjunction.",
)

add(
    "09_func_sort_tiebreaks",
    "functional",
    """
INIT
ROOM id=B2 tier=3 reward=200 cost=4
ROOM id=B1 tier=3 reward=200 cost=4
ROOM id=B3 tier=3 reward=300 cost=4
ROOM id=A9 tier=1 reward=200 cost=1
ROOM id=B0 tier=5 reward=200 cost=2
FILTER sort=reward
FILTER sort=tier
FILTER sort=reward k=2
FILTER sort=tier k=0
FILTER k=0
""",
    "Multi-key sorts, equal-reward id ties, and top-K truncation.",
)

add(
    "10_func_stats_metrics",
    "functional",
    """
INIT maxhp=90 focus=30
ROOM id=M1 tier=1 reward=50 cost=1
ROOM id=M2 tier=2 reward=100 cost=2
ROOM id=M3 tier=3 reward=200 cost=3
ROOM id=M4 tier=4 reward=400 cost=4
ENTER room=M1
SOLVE room=M1
ENTER room=M2
SOLVE room=M2
ENTER room=M3
HINT room=M3
HINT room=M3
SOLVE room=M3
ENTER room=M4
SOLVE room=M4
STATS
""",
    "Even-count median, p90 index and mean_x100 over four payouts.",
)

add(
    "11_edge_empty",
    "boundary",
    """
INIT
STATS
FILTER
FILTER k=0
FILTER state=SOLVED
ROOM id=E1 tier=1 reward=10 cost=1
FILTER k=0
STATS
EXIT
""",
    "Empty registry listings and zero-count metric fallback.",
)

add(
    "12_edge_thresholds",
    "boundary",
    """
INIT maxhp=10 focus=1
ROOM id=T1 tier=1 reward=10 cost=1
ROOM id=T2 tier=5 reward=900 cost=25
ENTER room=T1
SOLVE room=T1
STATS
INIT maxhp=1000 focus=200
ROOM id=T3 tier=5 reward=900 cost=25
ENTER room=T3
HINT room=T3
HINT room=T3
HINT room=T3
HINT room=T3
HINT room=T3
SOLVE room=T3
STATS
ROOM id=T4 tier=0 reward=10 cost=1
ROOM id=T5 tier=6 reward=10 cost=1
ROOM id=T6 tier=1 reward=9 cost=1
ROOM id=T7 tier=1 reward=901 cost=1
ROOM id=T8 tier=1 reward=10 cost=0
ROOM id=T9 tier=1 reward=10 cost=26
INIT maxhp=9
INIT maxhp=1001
INIT focus=0
INIT focus=201
FILTER tier=5
STATS
EXIT
""",
    "Exact min/max acceptance and one-past rejection for every bound.",
)

add(
    "13_edge_zero_neg_extremes",
    "boundary",
    """
ROOM id=Z0 tier=1 reward=10 cost=1
STATS
INIT maxhp=1000 focus=200
ROOM id=Z0 tier=1 reward=10 cost=1
FILTER k=0
FILTER minreward=0
ROOM id=Z0 tier=1 reward=10 cost=1
ROOM id=Z1 tier=1 reward=010 cost=01
ROOM id=Z2 tier=1 reward=-10 cost=1
ROOM id=Z3 tier=1 reward=10 cost=-1
ROOM id=Z4 tier=1 reward=10 cost=999999999999
ROOM id=Z5 tier=1 reward=10 cost=
FILTER k=000
ROLLBACK n=0
ROLLBACK n=1001
ROLLBACK n=1
STATS
EXIT
""",
    "Zero, negative, oversized and zero-padded numeric literals.",
)

add(
    "14_edge_single_and_ties",
    "boundary",
    """
INIT maxhp=10 focus=1
ROOM id=Q1 tier=1 reward=10 cost=1
ENTER room=Q1
FILTER
SOLVE room=Q1
STATS
ROOM id=Q2 tier=1 reward=10 cost=1
ROOM id=Q3 tier=1 reward=10 cost=1
FILTER sort=reward
FILTER sort=tier k=2
STATS
""",
    "Single-room run, identical rewards and identical tiers.",
)

add(
    "15_cf_early_exits",
    "control_flow",
    """
INIT maxhp=20 focus=5

ROOM id=X1 tier=1 reward=20 cost=1

STATS
EXIT
ROOM id=X2 tier=2 reward=40 cost=2
STATS
""",
    "EXIT stops the loop early; trailing lines must be ignored.",
)

add(
    "16_cf_loop_continue_break",
    "control_flow",
    """
INIT maxhp=30 focus=6
ROOM id=L1 tier=2 reward=60 cost=2
ENTER room=L1
HINT room=L1
HINT room=L1
HINT room=L1
SOLVE room=L1
STATS
ENTER room=L1
SOLVE room=L1
FILTER state=SOLVED
QUIT
""",
    "Hint guard falls through on focus shortage, then solve and quit.",
)

add(
    "17_err_syntax_args",
    "error_handling",
    """
ROOM id=R1 tier=2 reward=120 cost=4
INIT
ROOM id=R1 tier=2 reward=120 cost=4
ROOM id=R1 xtra=5 tier=1 reward=10 cost=1
ROOM id=R1 tier=1 tier=2 reward=10 cost=1
ROOM id=R1 tier=abc reward=10 cost=1
ROOM id=R1 tier=1 reward=10 cost=1 =5
ROOM id=R1 tier=1 reward=10 cost=
room id=r2 tier=2 reward=100 cost=4
RoOm
ROOM
FILTER sort=price
FILTER state=open
INIT maxhp=5 focus=1
ROOM id=R1 tier=1 reward=10 cost=1 a=1 b=2 c=3 d=4 e=5 f=6 g=7 h=8 i=9 j=10
STATS
EXIT
""",
    "Malformed tokens, duplicate keys, bad types, missing keys, unknown command.",
)

add(
    "18_err_domain_recovery",
    "error_handling",
    """
INIT maxhp=40 focus=8
ROOM id=G1 tier=2 reward=100 cost=4
ROOM id=G2 tier=3 reward=200 cost=5
ENTER room=G9
ENTER room=G1
HINT room=G9
HINT room=G1
ENTER room=G2
HINT room=G2
HINT room=G2
HINT room=G2
SOLVE room=G1
STATS
ENTER room=G1
ROLLBACK n=9
ROLLBACK n=2
FILTER
STATS
""",
    "Domain errors followed by valid recovery commands and rollback.",
)


def build_stress_scale():
    """Register a wide dungeon, then run hundreds of mixed operations."""
    rng = random.Random(SEED)
    lines = ["INIT maxhp=400 focus=120"]
    rooms = []
    for index in range(1, 81):
        rid = "R%03d" % index
        tier = rng.randint(1, 5)
        reward = rng.randint(10, 900)
        cost = rng.randint(1, 20)
        lines.append("ROOM id=%s tier=%d reward=%d cost=%d" % (rid, tier, reward, cost))
        rooms.append(rid)
    for step in range(420):
        rid = rooms[rng.randrange(len(rooms))]
        pick = rng.randrange(6)
        if pick == 0:
            lines.append("ENTER room=" + rid)
        elif pick == 1:
            lines.append("HINT room=" + rid)
        elif pick == 2:
            lines.append("SOLVE room=" + rid)
        elif pick == 3:
            lines.append("FILTER tier=%d k=%d" % (rng.randint(1, 5), rng.randint(0, 6)))
        elif pick == 4:
            lines.append("ENTER room=" + rooms[rng.randrange(len(rooms))])
        else:
            lines.append("STATS")
        if step % 40 == 39:
            lines.append("ROLLBACK n=%d" % rng.randint(1, 4))
    lines.append("FILTER sort=reward k=12")
    lines.append("STATS")
    lines.append("EXIT")
    add("19_stress_scale", "stress", "\n".join(lines), "Eighty rooms and 420 mixed operations.")


def build_stress_churn():
    """Interleave create, enter, hint, solve, rollback and query cycles."""
    rng = random.Random(SEED)
    ids = ["K1", "K2", "K3", "K4", "K5"]
    lines = ["INIT maxhp=200 focus=40"]
    for cycle in range(90):
        first = ids[rng.randrange(len(ids))]
        second = ids[rng.randrange(len(ids))]
        lines.append(
            "ROOM id=%s tier=%d reward=%d cost=%d"
            % (first, rng.randint(1, 5), rng.randint(10, 900), rng.randint(1, 15))
        )
        lines.append("ENTER room=" + second)
        lines.append("HINT room=" + first)
        lines.append("SOLVE room=" + second)
        if cycle % 3 == 0:
            lines.append("ROLLBACK n=%d" % rng.randint(1, 3))
        if cycle % 7 == 0:
            lines.append("FILTER sort=tier")
        if cycle % 11 == 0:
            lines.append("STATS")
    lines.append("FILTER sort=reward")
    lines.append("STATS")
    add(
        "20_stress_adversarial_churn",
        "stress",
        "\n".join(lines),
        "Five hot rooms churned through create, hint, solve and rollback cycles.",
    )


def write_corpus():
    """Emit every .in file plus the manifest with two-second timeouts."""
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p180_dungeon_puzzler",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        in_name = case["id"] + ".in"
        with open(os.path.join(CASE_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest["cases"].append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": "cases/" + in_name,
                "out_file": "cases/" + case["id"] + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote {0} cases".format(len(CASES)))


if __name__ == "__main__":
    build_stress_scale()
    build_stress_churn()
    write_corpus()
