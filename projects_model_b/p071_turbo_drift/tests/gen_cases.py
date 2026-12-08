#!/usr/bin/env python3
"""Generate the deterministic Turbo Drift semantic-preservation corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(7777)
MANIFEST = []

def add(case_id, tag, description, lines):
    """Write one input file and append its manifest record."""
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    path = CASES / (case_id + ".in")
    path.write_text(text, encoding="utf-8")
    MANIFEST.append({
        "id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })

add("01_smoke_basic", "smoke", "register, drift, report, exit",
    ["REGISTER car=apex name=Apex power=55 grip=60 weight=80",
     "RUN car=apex angle=45 combo=3 speed=120", "REPORT", "EXIT"])

add("02_smoke_workflow", "smoke", "garage workflow with tuning and board",
    ["REGISTER car=a name=Alpha power=40 grip=50 weight=90",
     "REGISTER car=b name=Beta power=70 grip=65 weight=70",
     "TUNE car=a power=10 grip=5", "RUN car=a angle=60 combo=4 speed=140",
     "RUN car=b angle=30 combo=8 speed=160", "LEADERBOARD limit=5 min_score=0",
     "REPORT", "QUIT"])

add("03_func_register", "functional", "duplicate detection and stable ids",
    ["REGISTER car=one name=One power=20 grip=20 weight=80",
     "REGISTER car=one name=Again power=30 grip=30 weight=80",
     "REGISTER car=two name=Two power=10 grip=50 weight=60",
     "LEADERBOARD limit=8 min_score=0", "REPORT", "EXIT"])

add("04_func_tune", "functional", "tuning clamps and counters",
    ["REGISTER car=clamp name=Clamp power=95 grip=3 weight=80",
     "TUNE car=clamp power=40 grip=-40", "TUNE car=clamp power=-40 grip=40",
     "TUNE car=clamp power=41 grip=0", "TUNE car=clamp power=1 grip=2",
     "REPORT", "EXIT"])

add("05_func_scoring", "functional", "score branches across drift inputs",
    ["REGISTER car=s name=Slider power=50 grip=50 weight=80",
     "RUN car=s angle=0 combo=0 speed=0", "RUN car=s angle=90 combo=10 speed=200",
     "RUN car=s angle=30 combo=5 speed=80", "RUN car=s angle=30 combo=5 speed=80",
     "RUN car=s angle=90 combo=0 speed=200", "REPORT", "EXIT"])

add("06_func_order", "functional", "leaderboard multi-key ordering",
    ["REGISTER car=z name=Zulu power=80 grip=80 weight=60",
     "REGISTER car=a name=Alpha power=80 grip=80 weight=60",
     "REGISTER car=m name=Mike power=80 grip=80 weight=60",
     "RUN car=z angle=60 combo=6 speed=150", "RUN car=a angle=60 combo=6 speed=150",
     "RUN car=m angle=40 combo=6 speed=150", "RUN car=z angle=10 combo=1 speed=50",
     "LEADERBOARD limit=3 min_score=0", "LEADERBOARD limit=2 min_score=0", "EXIT"])

add("07_func_rollback", "functional", "rollback chains and replay",
    ["REGISTER car=a name=Alpha power=50 grip=50 weight=80",
     "RUN car=a angle=40 combo=4 speed=100", "ROLLBACK steps=1",
     "REGISTER car=b name=Beta power=60 grip=60 weight=70", "RUN car=b angle=50 combo=5 speed=120",
     "ROLLBACK steps=2", "REPORT", "RUN car=a angle=90 combo=10 speed=200",
     "ROLLBACK steps=1", "LEADERBOARD limit=5 min_score=0", "EXIT"])

add("08_func_filters", "functional", "leaderboard filters and limits",
    ["REGISTER car=a name=A power=90 grip=90 weight=50",
     "REGISTER car=b name=B power=50 grip=50 weight=80",
     "REGISTER car=c name=C power=10 grip=10 weight=100",
     "RUN car=a angle=90 combo=10 speed=200", "RUN car=b angle=45 combo=3 speed=120",
     "RUN car=c angle=0 combo=0 speed=0", "LEADERBOARD limit=254 min_score=0",
     "LEADERBOARD limit=2 min_score=1000", "LEADERBOARD limit=4 min_score=0 car=b",
     "REPORT", "EXIT"])

add("09_func_totals", "functional", "best, total and run accumulation",
    ["REGISTER car=x name=X power=30 grip=40 weight=90",
     "RUN car=x angle=10 combo=1 speed=40", "RUN car=x angle=20 combo=2 speed=60",
     "RUN car=x angle=30 combo=3 speed=80", "RUN car=x angle=80 combo=8 speed=180",
     "RUN car=x angle=5 combo=0 speed=5", "LEADERBOARD limit=1 min_score=0", "REPORT", "EXIT"])

add("10_func_state", "functional", "cross-command state and alert state",
    ["REGISTER car=r name=Rocket power=80 grip=70 weight=55",
     "TUNE car=r power=20 grip=30", "RUN car=r angle=90 combo=10 speed=200",
     "REGISTER car=t name=Turtle power=10 grip=20 weight=100",
     "RUN car=t angle=10 combo=0 speed=10", "TUNE car=t power=-10 grip=-20",
     "RUN car=t angle=20 combo=1 speed=20", "REPORT", "LEADERBOARD limit=9 min_score=0", "EXIT"])

add("11_edge_empty", "boundary", "empty garage policies",
    ["", "LEADERBOARD limit=3 min_score=0", "REPORT", "ROLLBACK steps=1", "", "EXIT"])

add("12_edge_thresholds", "boundary", "exact alert and filter thresholds",
    ["REGISTER car=slow name=Slow power=60 grip=60 weight=100",
     "REGISTER car=edge name=Edge power=60 grip=60 weight=100",
     "REGISTER car=fast name=Fast power=60 grip=60 weight=100",
     "RUN car=slow angle=90 combo=10 speed=80",
     "RUN car=edge angle=90 combo=10 speed=84",
     "RUN car=fast angle=90 combo=10 speed=86",
     "REPORT", "LEADERBOARD limit=3 min_score=1500",
     "LEADERBOARD limit=3 min_score=1501", "EXIT"])

add("13_edge_zero_neg", "boundary", "zero scores and signed extremes",
    ["REGISTER car=flat name=Flat power=0 grip=0 weight=100",
     "RUN car=flat angle=0 combo=0 speed=0", "TUNE car=flat power=-40 grip=-40",
     "TUNE car=flat power=-41 grip=0", "RUN car=flat angle=-1 combo=0 speed=0",
     "RUN car=flat angle=90 combo=10 speed=201", "REGISTER car=hi name=Hi power=100 grip=100 weight=50",
     "RUN car=hi angle=90 combo=10 speed=200", "REPORT", "LEADERBOARD limit=2 min_score=0", "EXIT"])

add("14_edge_ties", "boundary", "single-car and identical-tie ordering",
    ["REGISTER car=b name=B power=44 grip=44 weight=80",
     "REGISTER car=a name=A power=44 grip=44 weight=80",
     "RUN car=b angle=33 combo=3 speed=99", "RUN car=a angle=33 combo=3 speed=99",
     "LEADERBOARD limit=1 min_score=0", "LEADERBOARD limit=2 min_score=0",
     "LEADERBOARD limit=2 min_score=0 car=zzz", "REPORT", "EXIT"])

add("15_cf_early_exits", "control_flow", "explicit EXIT short-circuits tail",
    ["REGISTER car=e name=Exit power=1 grip=1 weight=100", "RUN car=e angle=1 combo=1 speed=1",
     "EXIT", "REGISTER car=dead name=Dead power=99 grip=99 weight=50",
     "RUN car=dead angle=90 combo=10 speed=200", "REPORT"])

add("16_cf_quit_blanks", "control_flow", "blank loops and QUIT alias",
    ["", "", "REGISTER car=q name=Quit power=12 grip=34 weight=56", "", "TUNE car=q power=1 grip=1",
     "RUN car=q angle=12 combo=1 speed=34", "", "QUIT", "LEADERBOARD limit=2 min_score=0", "BOGUS"])

add("17_err_syntax", "error_handling", "malformed/type/arity errors then recovery",
    ["REGISTER", "REGISTER car", "REGISTER car=x name=x power=1 grip=1 weight=80 extra=1",
     "REGISTER car=x name=x power=1=2 grip=1 weight=80", "BOGUS", "ROLLBACK",
     "REGISTER car=ok name=Ok power=20 grip=20 weight=80",
     "RUN car=ok angle=20 combo=2 speed=20", "LEADERBOARD limit=1 min_score=0", "EXIT"])

add("18_err_domain", "error_handling", "bad ids/args/history followed by valid work",
    ["REGISTER car=a name=A power=30 grip=30 weight=80", "REGISTER car=a name=A2 power=20 grip=20 weight=80",
     "RUN car=ghost angle=1 combo=1 speed=1", "TUNE car=ghost power=1 grip=1",
     "ROLLBACK steps=0", "ROLLBACK steps=99", "TUNE car=a power=-10 grip=10",
     "RUN car=a angle=45 combo=4 speed=110", "ROLLBACK steps=1", "LEADERBOARD limit=2 min_score=0",
     "REPORT", "EXIT"])

scale = []
for i in range(50):
    scale.append("REGISTER car=c{0:03d} name=N{0:03d} power={1} grip={2} weight={3}".format(
        i, (i * 7) % 101, (i * 11) % 101, 50 + (i % 51)))
for i in range(520):
    car = RNG.randrange(50)
    scale.append("RUN car=c{0:03d} angle={1} combo={2} speed={3}".format(
        car, RNG.randrange(91), RNG.randrange(11), RNG.randrange(201)))
    if i % 18 == 17:
        scale.append("LEADERBOARD limit={0} min_score={1}".format(
            1 + (i // 18) % 10, (i * 13) % 900))
extra = 600 - len(scale)
for i in range(extra):
    scale.insert(50 + i * 9, "LEADERBOARD limit=7 min_score=0")
add("19_stress_scale", "stress", "600 deterministic mixed commands", scale)

churn = ["REGISTER car=base name=Base power=50 grip=50 weight=80"]
for cycle in range(24):
    cid = "n{0:02d}".format(cycle)
    churn.append("REGISTER car={0} name={0} power={1} grip={2} weight={3}".format(
        cid, (cycle * 9) % 101, (cycle * 17) % 101, 50 + (cycle % 51)))
    churn.append("TUNE car={0} power={1} grip={2}".format(cid, RNG.randrange(-20, 21), RNG.randrange(-20, 21)))
    churn.append("RUN car={0} angle={1} combo={2} speed={3}".format(cid, RNG.randrange(91), RNG.randrange(11), RNG.randrange(201)))
    churn.append("ROLLBACK steps={0}".format(1 + (cycle % 3)))
    churn.append("RUN car={0} angle={1} combo={2} speed={3}".format(cid, RNG.randrange(91), RNG.randrange(11), RNG.randrange(201)))
    churn.append("TUNE car=base power={0} grip={1}".format(1 + cycle % 5, -(1 + cycle % 5)))
    churn.append("RUN car=base angle={0} combo={1} speed={2}".format(RNG.randrange(91), RNG.randrange(11), RNG.randrange(201)))
    churn.append("LEADERBOARD limit=6 min_score={0}".format(cycle * 10))
    churn.append("LEADERBOARD limit=4 min_score=0 car={0}".format(cid))
    churn.append("REPORT")
add("20_stress_churn", "stress", "interleaved create/tune/run/rollback/query cycles", churn)

manifest = {"schema_version": "2.0", "task_id": "p071_turbo_drift",
            "default_timeout_ms": 2000, "float_tol": None, "cases": MANIFEST}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(MANIFEST), "cases")
