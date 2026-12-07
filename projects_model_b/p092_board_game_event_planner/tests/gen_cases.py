#!/usr/bin/env python3
"""Generate the deterministic 20-case Model-B protocol suite."""
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = [
    ("01_smoke_basic", "smoke", """EVENT id=spring name=Spring day=10 duration=240 capacity=6
GAME id=azul name=Azul min=2 max=4 minutes=45 complexity=2
JOIN event=spring player=ana
JOIN event=spring player=bo
PLAN event=spring game=azul
REPORT event=spring
EXIT
""", "Create one event and game, join two players, plan and report."),
    ("02_smoke_workflow", "smoke", """EVENT id=summer name=Summer day=40 duration=300 capacity=5
GAME id=g1 name=Quick min=2 max=4 minutes=30 complexity=1
GAME id=g2 name=Deep min=3 max=5 minutes=90 complexity=4
JOIN event=summer player=ana
JOIN event=summer player=bo
JOIN event=summer player=cy
PLAN event=summer game=g1
UNDO event=summer
PLAN event=summer game=g2
REPORT event=summer
QUIT
""", "Planning, undo and replanning across a small event."),
    ("03_func_event_catalog", "functional", """EVENT id=e1 name=Alpha day=1 duration=120 capacity=3
EVENT id=e2 name=Beta day=20 duration=240 capacity=8
EVENT id=e1 name=Again day=2 duration=60 capacity=1
REPORT event=e2
UNDO event=e2
EVENT id=e3 name=Gamma day=365 duration=720 capacity=64
EXIT
""", "Event catalog creation, duplicate rejection and empty report."),
    ("04_func_game_catalog", "functional", """GAME id=g1 name=First min=1 max=2 minutes=20 complexity=1
GAME id=g2 name=Second min=2 max=2 minutes=20 complexity=1
GAME id=g3 name=Third min=1 max=6 minutes=40 complexity=3
GAME id=g1 name=Twin min=1 max=1 minutes=10 complexity=1
GAME id=bad name=Bad min=4 max=2 minutes=10 complexity=2
REPORT event=missing
EXIT
""", "Game catalog flags, tie-ready ordering and reversed player range."),
    ("05_func_join_membership", "functional", """EVENT id=e name=Night day=8 duration=180 capacity=2
JOIN event=e player=ana
JOIN event=e player=bo
JOIN event=e player=ana
JOIN event=e player=cy
REPORT event=e
EXIT
""", "Unique attendance, duplicate member and capacity branches."),
    ("06_func_plan_policy", "functional", """EVENT id=e name=Long day=9 duration=120 capacity=4
GAME id=g1 name=Tiny min=2 max=2 minutes=45 complexity=1
GAME id=g2 name=Good min=3 max=4 minutes=90 complexity=3
GAME id=g3 name=Epic min=3 max=4 minutes=180 complexity=5
JOIN event=e player=ana
JOIN event=e player=bo
JOIN event=e player=cy
PLAN event=e game=g1
PLAN event=e game=g2
PLAN event=e game=g2
PLAN event=e game=g3
REPORT event=e
EXIT
""", "Player range, duration and duplicate-game plan guard clauses."),
    ("07_func_cancel_attendee", "functional", """EVENT id=e name=Meet day=11 duration=200 capacity=4
GAME id=g name=Stay min=2 max=3 minutes=50 complexity=2
JOIN event=e player=ana
JOIN event=e player=bo
JOIN event=e player=cy
PLAN event=e game=g
CANCEL event=e player=ana
CANCEL event=e player=zed
REPORT event=e
EXIT
""", "Attendee removal keeps planned sessions while reports recount guests."),
    ("08_func_cancel_plan", "functional", """EVENT id=e name=Back day=12 duration=300 capacity=5
GAME id=g1 name=One min=2 max=4 minutes=40 complexity=1
GAME id=g2 name=Two min=2 max=4 minutes=80 complexity=3
GAME id=g3 name=Three min=2 max=4 minutes=120 complexity=5
JOIN event=e player=ana
JOIN event=e player=bo
PLAN event=e game=g1
PLAN event=e game=g2
PLAN event=e game=g3
CANCEL event=e seq=2
UNDO event=e
CANCEL event=e seq=2
UNDO event=e
CANCEL event=e seq=1
UNDO event=e
EXIT
""", "Cancel plan removes its journal record; undo follows surviving stack."),
    ("09_func_report_recommend", "functional", """EVENT id=e name=Pick day=13 duration=100 capacity=6
GAME id=gc name=Casual min=3 max=3 minutes=70 complexity=1
GAME id=ga name=Alpha min=3 max=3 minutes=60 complexity=2
GAME id=gb name=Beta min=3 max=3 minutes=40 complexity=2
GAME id=gd name=Deep min=3 max=3 minutes=30 complexity=4
GAME id=ge name=Marathon min=3 max=3 minutes=120 complexity=2
GAME id=gf name=Planned min=3 max=3 minutes=50 complexity=2
JOIN event=e player=ana
JOIN event=e player=bo
JOIN event=e player=cy
PLAN event=e game=gf
REPORT event=e maxcomplexity=2 maxminutes=80
REPORT event=e
EXIT
""", "Recommendation filters and stable complexity/minutes/id ordering."),
    ("10_func_undo_chain", "functional", """EVENT id=e name=Chain day=14 duration=250 capacity=6
GAME id=g1 name=A min=2 max=4 minutes=30 complexity=1
GAME id=g2 name=B min=2 max=4 minutes=60 complexity=2
GAME id=g3 name=C min=2 max=4 minutes=90 complexity=3
JOIN event=e player=ana
JOIN event=e player=bo
PLAN event=e game=g1
PLAN event=e game=g2
PLAN event=e game=g3
UNDO event=e
UNDO event=e
UNDO event=e
UNDO event=e
REPORT event=e
EXIT
""", "Three-deep rollback chain and empty-stack recovery."),
    ("11_edge_empty", "boundary", """REPORT event=ghost
UNDO event=ghost
JOIN event=ghost player=ana
EVENT id=e name=Empty day=15 duration=30 capacity=1
REPORT event=e maxcomplexity=1 maxminutes=1
PLAN event=e game=ghost
EXIT
""", "Lookup failures before state exists and reports for an empty event."),
    ("12_edge_thresholds", "boundary", """EVENT id=floor name=Floor day=1 duration=1 capacity=1
GAME id=gm name=Mini min=1 max=1 minutes=1 complexity=1
JOIN event=floor player=ana
PLAN event=floor game=gm
REPORT event=floor
EVENT id=ceil name=Ceil day=365 duration=720 capacity=64
GAME id=gmax name=Max min=32 max=32 minutes=600 complexity=5
JOIN event=ceil player=p00
JOIN event=ceil player=p01
JOIN event=ceil player=p02
JOIN event=ceil player=p03
JOIN event=ceil player=p04
JOIN event=ceil player=p05
JOIN event=ceil player=p06
JOIN event=ceil player=p07
JOIN event=ceil player=p08
JOIN event=ceil player=p09
JOIN event=ceil player=p10
JOIN event=ceil player=p11
JOIN event=ceil player=p12
JOIN event=ceil player=p13
JOIN event=ceil player=p14
JOIN event=ceil player=p15
JOIN event=ceil player=p16
JOIN event=ceil player=p17
JOIN event=ceil player=p18
JOIN event=ceil player=p19
JOIN event=ceil player=p20
JOIN event=ceil player=p21
JOIN event=ceil player=p22
JOIN event=ceil player=p23
JOIN event=ceil player=p24
JOIN event=ceil player=p25
JOIN event=ceil player=p26
JOIN event=ceil player=p27
JOIN event=ceil player=p28
JOIN event=ceil player=p29
JOIN event=ceil player=p30
JOIN event=ceil player=p31
PLAN event=ceil game=gmax
REPORT event=ceil maxcomplexity=5 maxminutes=600
EXIT
""", "Inclusive lower and upper bounds for every numeric domain field."),
    ("13_edge_zero_neg_extremes", "boundary", """EVENT id=e name=Bad day=0 duration=1 capacity=1
EVENT id=e name=Bad day=1 duration=0 capacity=1
EVENT id=e name=Bad day=1 duration=1 capacity=0
EVENT id=e name=Bad day=366 duration=1 capacity=1
GAME id=g name=Bad min=0 max=1 minutes=1 complexity=1
GAME id=g name=Bad min=1 max=33 minutes=1 complexity=1
GAME id=g name=Bad min=1 max=1 minutes=601 complexity=1
GAME id=g name=Bad min=1 max=1 minutes=1 complexity=0
EVENT id=neg name=No day=-5 duration=-1 capacity=-2
GAME id=neg name=No min=-1 max=-2 minutes=-3 complexity=-4
EVENT id=plus name=Plus day=+1 duration=+2 capacity=+3
GAME id=plus name=Plus min=+1 max=+2 minutes=+3 complexity=+1
REPORT event=plus
EXIT
""", "Zeros, negatives and out-of-range extremes rejected; signed valid input accepted."),
    ("14_edge_single_and_ties", "boundary", """EVENT id=e name=Single day=17 duration=60 capacity=1
GAME id=gb name=Bee min=1 max=1 minutes=20 complexity=2
GAME id=ga name=Ay min=1 max=1 minutes=20 complexity=2
GAME id=gc name=See min=1 max=1 minutes=20 complexity=2
JOIN event=e player=solo
PLAN event=e game=gb
PLAN event=e game=ga
REPORT event=e
EXIT
""", "Single-player eligibility plus duplicate sort keys resolved by game id."),
    ("15_cf_early_exits", "control_flow", """EVENT id=e name=Stop day=18 duration=100 capacity=2
JOIN event=e player=ana
EXIT
EVENT id=late name=Never day=19 duration=20 capacity=1
JOIN event=e player=bo
""", "EXIT short-circuits the loop and discards all later commands."),
    ("16_cf_loop_continue_break", "control_flow", """EVENT id=e name=Flow day=20 duration=80 capacity=3
BOGUS payload

JOIN event=e player=ana
JOIN event=e player=bo
BOGUS still_here
PLAN event=e game=missing
GAME id=g name=Fit min=2 max=2 minutes=30 complexity=1
PLAN event=e game=g
REPORT event=e
QUIT
EVENT id=after name=Ignored day=21 duration=10 capacity=1
""", "Blank lines and failures continue; QUIT breaks the input loop."),
    ("17_err_syntax_args", "error_handling", """EVENT
EVENT id=x name=n day=1 duration=1
EVENT id=x id=y name=n day=1 duration=1 capacity=1
EVENT id=x name=n day=1 duration=1 capacity=1 extra=2
EVENT broken
EVENT id=x name=n day=1 duration=1 capacity=1
BOGUS
EXIT trailing
REPORT event=x
QUIT
""", "Missing, duplicate, unknown and non key=value arguments plus unknown command."),
    ("18_err_domain_recovery", "error_handling", """EVENT id=e name=E day=22 duration=100 capacity=2
EVENT id=e name=E day=23 duration=100 capacity=2
GAME id=g name=G min=3 max=2 minutes=40 complexity=2
GAME id=g name=G min=2 max=3 minutes=40 complexity=2
GAME id=g name=G min=2 max=3 minutes=40 complexity=2
JOIN event=none player=ana
JOIN event=e player=ana
JOIN event=e player=bo
JOIN event=e player=cy
PLAN event=e game=ghost
PLAN event=e game=g
PLAN event=e game=g
CANCEL event=e
CANCEL event=e player=ana seq=9
CANCEL event=e seq=999
UNDO event=e
REPORT event=e
QUIT
""", "Domain errors followed by valid recovery commands in the same session."),
]

RNG = random.Random(7777)


def add(cid, tag, text, description):
    """Append one canonical case record."""
    CASES.append((cid, tag, text, description))


def stress_scale():
    """Build a 636-command valid/invalid workload."""
    lines = []
    for i in range(12):
        lines.append(
            f"EVENT id=e{i} name=Event{i} day={1 + i} duration={120 + i * 10} "
            f"capacity=8"
        )
    for i in range(24):
        lines.append(
            f"GAME id=g{i} name=Game{i} min={1 + i % 5} max={2 + i % 6} "
            f"minutes={20 + i * 3} complexity={1 + i % 5}"
        )
    for k in range(100):
        lines.append(f"JOIN event=e{k % 12} player=p{k % 10}")
    for k in range(100):
        lines.append(f"PLAN event=e{k % 12} game=g{k % 24}")
    for k in range(100):
        lines.append(
            f"REPORT event=e{k % 12} maxcomplexity={1 + k % 5} "
            f"maxminutes={30 + k % 200}"
        )
    for k in range(100):
        lines.append(f"CANCEL event=e{k % 12} seq={1 + k % 50}")
    for k in range(100):
        lines.append(f"UNDO event=e{k % 12}")
    for k in range(100):
        lines.append(f"CANCEL event=e{k % 12} player=p{k % 10}")
    return "\n".join(lines) + "\nEXIT\n"


def stress_churn():
    """Build interleaved churn cycles with rollback and query pressure."""
    lines = ["EVENT id=churn name=Churn day=99 duration=300 capacity=8"]
    for i in range(6):
        lines.append(
            f"GAME id=c{i} name=Churn{i} min=2 max=6 minutes={20 + i * 20} "
            f"complexity={1 + i % 4}"
        )
    names = ["ana", "bo", "cy", "di", "eli", "fin", "gus", "hal"]
    for cycle in range(30):
        lines.append(f"JOIN event=churn player={names[cycle % 8]}")
        lines.append(f"JOIN event=churn player={names[(cycle + 1) % 8]}")
        lines.append(f"JOIN event=churn player={names[(cycle + 2) % 8]}")
        lines.append(f"PLAN event=churn game=c{cycle % 6}")
        lines.append(f"PLAN event=churn game=c{(cycle + 2) % 6}")
        lines.append(f"REPORT event=churn maxcomplexity={1 + cycle % 5} maxminutes={200 + cycle}")
        lines.append(f"CANCEL event=churn player={names[cycle % 8]}")
        lines.append(f"UNDO event=churn")
        lines.append(f"PLAN event=churn game=c{(cycle + 3) % 6}")
        lines.append(f"REPORT event=churn")
        lines.append(f"CANCEL event=churn seq={1 + cycle % 9}")
        lines.append(f"UNDO event=churn")
    lines.append("REPORT event=churn")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


add("19_stress_scale", "stress", stress_scale(),
    "636 deterministic commands mix creation, attendance, plans, reports and churn.")
add("20_stress_adversarial_churn", "stress", stress_churn(),
    "Interleaved attendance, plan, cancel, undo and filtered report cycles.")


def main():
    """Write all .in files and manifest.json with 20 tagged cases."""
    cases_dir = HERE / "cases"
    cases_dir.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for cid, tag, text, description in CASES:
        in_name = f"cases/{cid}.in"
        out_name = f"cases/{cid}.out"
        (HERE / in_name).write_text(text, encoding="utf-8")
        manifest_cases.append({
            "id": cid,
            "tag": tag,
            "in_file": in_name,
            "out_file": out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p092_board_game_event_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )


if __name__ == "__main__":
    main()
