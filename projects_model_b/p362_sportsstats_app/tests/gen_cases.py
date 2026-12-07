#!/usr/bin/env python3
"""Generate deterministic SportsStats protocol cases and the manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CASES = ROOT / "tests" / "cases"
RNG = random.Random(7777)
SPORTS = ("basketball", "football", "tennis", "running")
METRICS = ("impact", "points", "assists", "minutes", "efficiency")
ENTRIES = []


def add(case_id, tag, body, description):
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    path.write_text(body.strip("\n") + "\n", encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def register(player_id, name, sport, team, rating):
    return "REGISTER id={} name={} sport={} team={} rating={}".format(
        player_id, name, sport, team, rating)


def record(player_id, points, assists, minutes, result):
    return "RECORD id={} points={} assists={} minutes={} result={}".format(
        player_id, points, assists, minutes, result)


def update(player_id, team, rating):
    return "UPDATE id={} team={} rating={}".format(player_id, team, rating)


def leaderboard(metric, top, sport=None, min_games=None):
    text = "LEADERBOARD metric={} top={}".format(metric, top)
    if sport is not None:
        text += " sport=" + sport
    if min_games is not None:
        text += " min_games=" + str(min_games)
    return text


def stress_scale():
    lines = []
    ids = []
    for number in range(1, 81):
        player_id = "p{:03d}".format(number)
        ids.append(player_id)
        lines.append(register(player_id, "Player" + str(number),
                             RNG.choice(SPORTS), "T" + str(RNG.randint(1, 12)),
                             RNG.randint(40, 99)))
    for _ in range(440):
        player_id = RNG.choice(ids)
        choice = RNG.randrange(100)
        if choice < 62:
            lines.append(record(player_id, RNG.randint(0, 40), RNG.randint(0, 12),
                                RNG.randint(1, 48), RNG.choice(("win", "loss", "draw"))))
        elif choice < 78:
            lines.append(update(player_id, "T" + str(RNG.randint(1, 12)),
                                RNG.randint(40, 99)))
        elif choice < 86:
            lines.append("ROLLBACK steps=" + str(RNG.randint(0, 4)))
        elif choice < 94:
            lines.append(leaderboard(RNG.choice(METRICS), RNG.randint(1, 12)))
        elif choice < 98:
            lines.append("REPORT scope=summary")
        else:
            lines.append("REPORT id=" + player_id)
    lines.extend(["REPORT scope=summary", "EXIT"])
    add("19_stress_scale", "stress", "\n".join(lines),
        "520+ deterministic registrations, records, updates, rollbacks, and queries")


def stress_churn():
    lines = []
    base = []
    for number in range(1, 13):
        player_id = "c{:02d}".format(number)
        base.append(player_id)
        lines.append(register(player_id, "Churn" + str(number), RNG.choice(SPORTS),
                             "C" + str(RNG.randint(1, 5)), RNG.randint(55, 95)))
    for cycle in range(1, 31):
        temp_id = "tmp{:02d}".format(cycle)
        target = RNG.choice(base)
        lines.append(register(temp_id, "Temp" + str(cycle), RNG.choice(SPORTS),
                             "X" + str(RNG.randint(1, 4)), RNG.randint(40, 90)))
        lines.append(record(temp_id, RNG.randint(0, 30), RNG.randint(0, 10),
                            RNG.randint(2, 40), RNG.choice(("win", "loss", "draw"))))
        lines.append(update(target, "C" + str(RNG.randint(1, 5)), RNG.randint(55, 99)))
        lines.append(leaderboard(RNG.choice(METRICS), RNG.randint(2, 8)))
        lines.append("REMOVE id=" + temp_id)
        lines.append("ROLLBACK steps=2")
        lines.append("REPORT id=" + target)
    lines.append("EXIT")
    add("20_stress_adversarial_churn", "stress", "\n".join(lines),
        "Interleaved create/record/update/remove/rollback/query cycles")


add("01_smoke_basic", "smoke", """
REGISTER id=mia name=Mia sport=basketball team=Red rating=82
REPORT id=mia
LEADERBOARD metric=impact top=1

EXIT
""", "Register, inspect, and rank one player")

add("02_smoke_workflow", "smoke", """
REGISTER id=noah name=Noah sport=football team=Blue rating=76
REGISTER id=lee name=Lee sport=tennis team=Gold rating=88
RECORD id=noah points=18 assists=5 minutes=64 result=win
UPDATE id=noah team=Blue rating=80
ROLLBACK steps=1
REPORT scope=summary
LEADERBOARD metric=impact top=2
EXIT
""", "Cross-command workflow with rollback and summary")

add("03_func_register", "functional", """
REGISTER id=a1 name=Ada sport=basketball team=North rating=70
REGISTER id=b2 name=Bo sport=football team=South rating=65
REGISTER id=c3 name=Cy sport=tennis team=East rating=90
REGISTER id=d4 name=Dee sport=running team=West rating=55
REPORT id=a1
REPORT id=c3
LEADERBOARD metric=impact top=4
EXIT
""", "Registration across every supported sport")

add("04_func_record", "functional", """
REGISTER id=win name=Winn sport=basketball team=Alpha rating=75
REGISTER id=draw name=Drew sport=tennis team=Beta rating=60
RECORD id=win points=22 assists=6 minutes=38 result=win
RECORD id=win points=10 assists=2 minutes=25 result=loss
RECORD id=win points=14 assists=8 minutes=40 result=draw
RECORD id=draw points=5 assists=1 minutes=55 result=draw
REPORT id=win
REPORT id=draw
EXIT
""", "Accumulate win, loss, and draw match contributions")

add("05_func_update", "functional", """
REGISTER id=u1 name=Uma sport=football team=Old rating=61
UPDATE id=u1 team=New
REPORT id=u1
UPDATE id=u1 rating=84
UPDATE id=u1 name=Uma2 team=Elite
REPORT id=u1
LEADERBOARD metric=impact top=1
EXIT
""", "Update team, rating, and name in separate commands")

add("06_func_remove", "functional", """
REGISTER id=r1 name=Rae sport=tennis team=One rating=72
REGISTER id=r2 name=Rio sport=tennis team=Two rating=81
REGISTER id=r3 name=Ren sport=running team=Three rating=66
REMOVE id=r2
LEADERBOARD metric=impact top=3
REPORT id=r2
REMOVE id=r2
REPORT scope=summary sport=tennis
EXIT
""", "Remove players and verify absent records")

add("07_func_rollback", "functional", """
REGISTER id=x1 name=Xan sport=basketball team=Red rating=80
REGISTER id=x2 name=Xia sport=basketball team=Blue rating=85
RECORD id=x1 points=20 assists=7 minutes=35 result=win
UPDATE id=x2 team=Green rating=91
REMOVE id=x1
ROLLBACK steps=1
REPORT id=x1
LEADERBOARD metric=impact top=2
ROLLBACK steps=3
REPORT scope=summary
ROLLBACK steps=0
EXIT
""", "Rollback chains restore snapshots and truncate history")

add("08_func_leaderboard", "functional", """
REGISTER id=l1 name=Lia sport=basketball team=T1 rating=70
REGISTER id=l2 name=Max sport=basketball team=T2 rating=80
REGISTER id=l3 name=Nia sport=tennis team=T3 rating=60
REGISTER id=l4 name=Oli sport=running team=T4 rating=90
RECORD id=l1 points=10 assists=4 minutes=20 result=win
RECORD id=l2 points=20 assists=2 minutes=30 result=loss
RECORD id=l3 points=5 assists=1 minutes=10 result=draw
RECORD id=l4 points=7 assists=3 minutes=50 result=win
LEADERBOARD metric=impact top=3
LEADERBOARD metric=efficiency top=2
LEADERBOARD metric=points top=4 sport=basketball
LEADERBOARD metric=minutes top=2 min_games=1
LEADERBOARD metric=assists top=50
EXIT
""", "Every ranking metric with filters and top-K limits")

add("09_func_report", "functional", """
REGISTER id=q1 name=Quinn sport=football team=A rating=77
REGISTER id=q2 name=Quin sport=football team=B rating=69
REGISTER id=q3 name=Quill sport=tennis team=C rating=88
RECORD id=q1 points=12 assists=9 minutes=44 result=win
RECORD id=q2 points=3 assists=1 minutes=15 result=loss
RECORD id=q3 points=8 assists=2 minutes=22 result=win
REPORT id=q3
REPORT scope=summary
REPORT scope=summary sport=football
REPORT scope=summary min_games=1
EXIT
""", "Player detail and filtered statistical summaries")

add("10_func_cross_state", "functional", """
REGISTER id=s1 name=Sam sport=basketball team=One rating=71
REGISTER id=s2 name=Sue sport=tennis team=Two rating=83
RECORD id=s1 points=15 assists=3 minutes=28 result=win
UPDATE id=s1 team=Three
RECORD id=s2 points=9 assists=4 minutes=33 result=draw
REMOVE id=s2
ROLLBACK steps=1
RECORD id=s2 points=6 assists=2 minutes=21 result=win
LEADERBOARD metric=impact top=2
REPORT id=s2
ROLLBACK steps=2
REPORT scope=summary
EXIT
""", "Cross-command state changes, restoration, and recovery")

add("11_edge_empty", "boundary", """
LEADERBOARD metric=impact top=1
REPORT scope=summary
REMOVE id=ghost

ROLLBACK steps=1
REGISTER id=one name=Only sport=running team=Solo rating=50
LEADERBOARD metric=impact top=1
REPORT scope=summary
EXIT
""", "Empty-state errors followed by valid recovery")

add("12_edge_thresholds", "boundary", """
REGISTER id=lo name=Lo sport=running team=Z rating=1
REGISTER id=hi name=Hi sport=running team=Z rating=100
RECORD id=lo points=0 assists=0 minutes=1 result=loss
RECORD id=hi points=200 assists=100 minutes=120 result=win
LEADERBOARD metric=efficiency top=1
LEADERBOARD metric=impact top=50
REPORT scope=summary
REGISTER id=bad name=Bad sport=tennis team=T rating=0
REGISTER id=bad2 name=Bad2 sport=tennis team=T rating=101
RECORD id=hi points=201 assists=0 minutes=10 result=win
RECORD id=hi points=0 assists=100 minutes=120 result=win
RECORD id=hi points=1 assists=101 minutes=10 result=win
RECORD id=hi points=1 assists=1 minutes=0 result=win
RECORD id=hi points=1 assists=1 minutes=121 result=win
ROLLBACK steps=4
REPORT scope=summary
EXIT
""", "Inclusive boundary sweeps at minimum and maximum values")

add("13_edge_zero_neg_extremes", "boundary", """
REGISTER id=neg name=Neg sport=tennis team=T rating=-5
REGISTER id=zero name=Zero sport=tennis team=Z rating=1
RECORD id=zero points=-1 assists=0 minutes=1 result=win
RECORD id=zero points=0 assists=-1 minutes=1 result=win
RECORD id=zero points=0 assists=0 minutes=-2 result=win
LEADERBOARD metric=impact top=0
LEADERBOARD metric=impact top=-3
REPORT scope=summary min_games=-1
ROLLBACK steps=-1
RECORD id=zero points=0 assists=0 minutes=1 result=draw
LEADERBOARD metric=impact top=1
REPORT scope=summary min_games=0
EXIT
""", "Negative values are rejected, then zero-valued statistics work")

add("14_edge_single_and_ties", "boundary", """
REGISTER id=b_tie name=Bee sport=football team=Same rating=50
REGISTER id=a_tie name=Ay sport=football team=Same rating=50
LEADERBOARD metric=impact top=1
LEADERBOARD metric=impact top=2
LEADERBOARD metric=points top=2
REGISTER id=c_tie name=See sport=football team=Same rating=50
RECORD id=c_tie points=10 assists=0 minutes=10 result=win
RECORD id=a_tie points=20 assists=0 minutes=10 result=win
RECORD id=b_tie points=30 assists=0 minutes=10 result=win
LEADERBOARD metric=impact top=1
REPORT scope=summary
REPORT scope=summary min_games=1
EXIT
""", "Single-player top-K, index tie-breaks, and three-way median")

add("15_cf_early_exits", "control_flow", """
REGISTER id=e1 name=Eve sport=basketball team=A rating=70
EXIT extra=1
REPORT id=e1
UNKNOWN foo=bar
LEADERBOARD metric=bogus top=1
LEADERBOARD metric=impact top=2
QUIT
REGISTER id=late name=Late sport=tennis team=B rating=90
""", "Recoverable exit guard, unknown-command guard, and QUIT stop")

add("16_cf_loop_continue_break", "control_flow", """

RECORD id=missing points=1 assists=1 minutes=1 result=win
REGISTER id=f1 name=Fay sport=tennis team=A rating=64
RECORD id=f1 points=3 assists=0 minutes=10 result=loss
LEADERBOARD metric=points top=1 sport=football
REGISTER id=f2 name=Fox sport=football team=B rating=74
RECORD id=f2 points=9 assists=2 minutes=20 result=win
LEADERBOARD metric=points top=1 sport=tennis
LEADERBOARD metric=points top=1 sport=football
REPORT scope=summary min_games=1 sport=football
REPORT scope=summary min_games=1 sport=tennis
EXIT
""", "Blank lines, failed commands, and filtered continue branches")

add("17_err_syntax_args", "error_handling", """
REGISTER id=a name
REGISTER id=a id=b name=A sport=tennis team=T rating=10
REGISTER id=a name=A sport=chess team=T rating=10
REGISTER id=a name=A sport=tennis team=T rating=101
UPDATE id=ghost
LEADERBOARD metric=impact
LEADERBOARD metric=impact top=2 extra=1
REPORT scope=detail
ROLLBACK steps=abc
REGISTER id=ok name=Okay sport=tennis team=T rating=10
REPORT id=ok
EXIT
""", "Syntax, argument, enum, range, and recovery coverage")

add("18_err_domain_recovery", "error_handling", """
REGISTER id=d1 name= Dee sport=running team=R rating=66
REGISTER id=d1 name=Dup sport=tennis team=T rating=70
RECORD id=d2 points=1 assists=1 minutes=1 result=win
UPDATE id=d2 team=X
REMOVE id=d2
ROLLBACK steps=99
LEADERBOARD metric=impact top=1 sport=basketball
REPORT scope=summary sport=basketball
RECORD id=d1 points=5 assists=2 minutes=12 result=win
UPDATE id=d1 rating=74
LEADERBOARD metric=impact top=1
REPORT id=d1
ROLLBACK steps=1
REPORT id=d1
EXIT
""", "Duplicate, missing entity, rollback range, and empty query recovery")

stress_scale()
stress_churn()

manifest = {
    "schema_version": "2.0",
    "task_id": "p362_sportsstats_app",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
(ROOT / "tests" / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(ENTRIES), "cases")
