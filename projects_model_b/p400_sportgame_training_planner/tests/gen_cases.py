#!/usr/bin/env python3
"""Deterministic case generator for the SportGame training planner."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASE_DIR = BASE / "cases"
RNG = random.Random(7777)
CASES = []


class Builder:
    """Tiny state model that emits valid plan/completion/rollback sequences."""

    def __init__(self):
        self.lines = []
        self.seq = 0
        self.pending = {}
        self.completed = {}

    def init(self, athlete, sport, equipment):
        self.lines.append(
            "INIT athlete=%s sport=%s equipment=%s" % (athlete, sport, equipment)
        )

    def plan(self, athlete, goal, readiness, minutes):
        self.seq += 1
        pid = "P%04d" % self.seq
        self.pending.setdefault(athlete, []).append(pid)
        self.lines.append(
            "PLAN athlete=%s goal=%s readiness=%d minutes=%d"
            % (athlete, goal, readiness, minutes)
        )
        return pid

    def complete(self, athlete, pid, effort):
        self.lines.append(
            "COMPLETE athlete=%s session=%s effort=%d" % (athlete, pid, effort)
        )
        if pid in self.pending.get(athlete, []):
            self.pending[athlete].remove(pid)
        self.completed.setdefault(athlete, []).append(pid)

    def rollback(self, athlete, steps):
        ready = self.completed.get(athlete, [])
        actual = min(steps, len(ready))
        self.lines.append(
            "ROLLBACK athlete=%s steps=%d" % (athlete, steps)
        )
        if actual:
            moved = ready[-actual:]
            del ready[-actual:]
            self.pending.setdefault(athlete, [])[0:0] = moved

    def report(self, athlete):
        self.lines.append("REPORT athlete=%s" % athlete)

    def inspect_athlete(self, athlete):
        self.lines.append("INSPECT athlete=%s" % athlete)

    def inspect_session(self, pid):
        self.lines.append("INSPECT session=%s" % pid)

    def leaderboard(self, top=5, sport=None):
        text = "LEADERBOARD"
        if sport:
            text += " sport=%s" % sport
        text += " top=%d" % top
        self.lines.append(text)


def add_case(case_id, tag, description, lines):
    """Write one input file and append its manifest record."""
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    path = CASE_DIR / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_thresholds():
    """Hit ROOKIE/STEADY/STRONG/ELITE boundaries exactly."""
    b = Builder()
    b.init("t100", "RUN", "NONE")
    for index in range(4):
        pid = b.plan("t100", "ENDURANCE", 0, 16)
        b.complete("t100", pid, 0)
        if index == 2:
            b.report("t100")
    b.report("t100")
    b.init("t300", "RUN", "BASIC")
    for index in range(3):
        pid = b.plan("t300", "STRENGTH", 24, 40)
        b.complete("t300", pid, 0)
        if index == 1:
            b.report("t300")
    b.report("t300")
    b.init("t600", "RUN", "BASIC")
    for index in range(6):
        pid = b.plan("t600", "STRENGTH", 24, 40)
        b.complete("t600", pid, 0)
        if index == 4:
            b.report("t600")
    b.report("t600")
    b.init("zmax", "RUN", "ADVANCED")
    pid = b.plan("zmax", "ENDURANCE", 100, 240)
    b.complete("zmax", pid, 100)
    b.report("zmax")
    b.init("zmin", "RUN", "NONE")
    pid = b.plan("zmin", "ENDURANCE", 0, 10)
    b.complete("zmin", pid, 0)
    b.inspect_session(pid)
    b.leaderboard(top=5, sport="RUN")
    return b.lines


def build_ties():
    """Three identical totals force id-based tie breaking."""
    b = Builder()
    for athlete in ("ta", "tb", "tc"):
        b.init(athlete, "RUN", "NONE")
        pid = b.plan(athlete, "ENDURANCE", 50, 30)
        b.complete(athlete, pid, 50)
    b.leaderboard(top=3)
    b.leaderboard(top=2, sport="RUN")
    b.leaderboard(top=1, sport="CYCLE")
    b.report("tb")
    b.inspect_athlete("tc")
    return b.lines


def build_stress_scale():
    """Six hundred interleaved deterministic scaling commands."""
    b = Builder()
    athletes = ["s%d" % i for i in range(8)]
    sports = ["RUN", "SWIM", "CYCLE", "ROW"]
    equipment = ["NONE", "BASIC", "ADVANCED"]
    for index, athlete in enumerate(athletes):
        b.init(athlete, sports[index % 4], equipment[index % 3])
    b.seq = 0
    while len(b.lines) < 599:
        athlete = RNG.choice(athletes)
        roll = RNG.random()
        if not b.pending.get(athlete) or roll < 0.34:
            b.plan(
                athlete,
                RNG.choice(["ENDURANCE", "SPEED", "STRENGTH", "RECOVERY"]),
                RNG.choice([0, 20, 45, 70, 100]),
                RNG.choice([10, 25, 40, 90, 180]),
            )
        elif roll < 0.78:
            pid = b.pending[athlete].pop(0)
            b.complete(athlete, pid, RNG.choice([0, 25, 60, 85, 100]))
        elif roll < 0.88 and b.completed.get(athlete):
            b.rollback(athlete, min(3, len(b.completed[athlete])))
        elif roll < 0.95:
            b.report(athlete)
        else:
            b.leaderboard(top=RNG.choice([1, 3, 5, 10]), sport=sports[RNG.randrange(4)])
    b.lines.append("EXIT")
    return b.lines


def build_churn():
    """Create/complete/rollback/recomplete churn with moving plan state."""
    b = Builder()
    athletes = ["c%d" % i for i in range(5)]
    for index, athlete in enumerate(athletes):
        b.init(athlete, ["RUN", "SWIM", "CYCLE", "ROW"][index % 4],
               ["NONE", "BASIC", "ADVANCED"][index % 3])
    rnd = 0
    while len(b.lines) < 499:
        athlete = athletes[rnd % 5]
        pid = b.plan(athlete, ["ENDURANCE", "SPEED", "STRENGTH", "RECOVERY"][rnd % 4],
                     20 + (rnd * 7) % 81, 20 + (rnd * 11) % 121)
        b.complete(athlete, pid, (rnd * 13) % 101)
        b.rollback(athlete, 1)
        b.complete(athlete, pid, (rnd * 17 + 5) % 101)
        b.report(athlete)
        b.inspect_athlete(athlete)
        b.leaderboard(top=3)
        b.lines.append("COMPLETE athlete=%s session=%s effort=10" % (athlete, pid))
        rnd += 1
    b.lines.append("EXIT")
    return b.lines


add_case("01_smoke_basic", "smoke", "Single athlete plan, completion and report.", [
    "INIT athlete=alice sport=RUN equipment=BASIC",
    "PLAN athlete=alice goal=ENDURANCE readiness=60 minutes=40",
    "COMPLETE athlete=alice session=P0001 effort=80",
    "REPORT athlete=alice",
    "INSPECT athlete=alice",
    "INSPECT session=P0001",
    "EXIT",
])

add_case("02_smoke_workflow", "smoke", "Two athletes, three plans and ranking.", [
    "INIT athlete=bob sport=CYCLE equipment=NONE",
    "INIT athlete=cara sport=SWIM equipment=ADVANCED",
    "PLAN athlete=bob goal=SPEED readiness=70 minutes=30",
    "PLAN athlete=cara goal=RECOVERY readiness=55 minutes=50",
    "COMPLETE athlete=bob session=P0001 effort=65",
    "COMPLETE athlete=cara session=P0002 effort=40",
    "PLAN athlete=bob goal=STRENGTH readiness=80 minutes=60",
    "COMPLETE athlete=bob session=P0003 effort=100",
    "LEADERBOARD top=2",
    "REPORT athlete=cara",
    "INSPECT athlete=bob",
    "EXIT",
])

add_case("03_func_init", "functional", "Sport/equipment combinations and profile rejects.", [
    "INIT athlete=a1 sport=RUN equipment=NONE",
    "INIT athlete=a2 sport=SWIM equipment=BASIC",
    "INIT athlete=a3 sport=CYCLE equipment=ADVANCED",
    "INIT athlete=a4 sport=ROW equipment=NONE",
    "INIT athlete=a2 sport=SWIM equipment=BASIC",
    "INIT athlete=1bad sport=RUN equipment=NONE",
    "INIT athlete=a6 sport=YOGA equipment=NONE",
    "INIT athlete=a7 sport=RUN equipment=PRO",
    "INSPECT athlete=a3",
    "INSPECT athlete=ghost",
    "LEADERBOARD top=4",
    "EXIT",
])

add_case("04_func_plans", "functional", "All goals and equipment-adjusted sets/reps.", [
    "INIT athlete=pn sport=RUN equipment=NONE",
    "INIT athlete=pb sport=RUN equipment=BASIC",
    "INIT athlete=pa sport=CYCLE equipment=ADVANCED",
    "PLAN athlete=pn goal=ENDURANCE readiness=60 minutes=40",
    "PLAN athlete=pb goal=SPEED readiness=40 minutes=25",
    "PLAN athlete=pa goal=STRENGTH readiness=80 minutes=30",
    "PLAN athlete=pn goal=RECOVERY readiness=20 minutes=120",
    "PLAN athlete=pn goal=YOGA readiness=50 minutes=20",
    "PLAN athlete=pn goal=ENDURANCE readiness=101 minutes=20",
    "PLAN athlete=pn goal=ENDURANCE readiness=50 minutes=9",
    "PLAN athlete=ghost goal=SPEED readiness=50 minutes=20",
    "INSPECT session=P0001",
    "INSPECT session=P0004",
    "EXIT",
])

add_case("05_func_complete", "functional", "Effort sweep and completion state guard.", [
    "INIT athlete=sco sport=RUN equipment=ADVANCED",
    "PLAN athlete=sco goal=ENDURANCE readiness=40 minutes=30",
    "PLAN athlete=sco goal=SPEED readiness=90 minutes=20",
    "PLAN athlete=sco goal=STRENGTH readiness=100 minutes=60",
    "COMPLETE athlete=sco session=P0001 effort=0",
    "COMPLETE athlete=sco session=P0002 effort=50",
    "COMPLETE athlete=sco session=P0003 effort=100",
    "COMPLETE athlete=sco session=P0003 effort=10",
    "INSPECT session=P0001",
    "INSPECT athlete=sco",
    "REPORT athlete=sco",
    "EXIT",
])

add_case("06_func_rollback", "functional", "Rollback chain, reopened plan and recompletion.", [
    "INIT athlete=rr sport=RUN equipment=BASIC",
    "PLAN athlete=rr goal=ENDURANCE readiness=50 minutes=30",
    "PLAN athlete=rr goal=SPEED readiness=70 minutes=25",
    "PLAN athlete=rr goal=RECOVERY readiness=30 minutes=40",
    "COMPLETE athlete=rr session=P0001 effort=60",
    "COMPLETE athlete=rr session=P0002 effort=80",
    "COMPLETE athlete=rr session=P0003 effort=40",
    "ROLLBACK athlete=rr steps=2",
    "REPORT athlete=rr",
    "INSPECT session=P0003",
    "COMPLETE athlete=rr session=P0003 effort=70",
    "PLAN athlete=rr goal=ENDURANCE readiness=80 minutes=50",
    "COMPLETE athlete=rr session=P0004 effort=100",
    "ROLLBACK athlete=rr steps=1",
    "REPORT athlete=rr",
    "EXIT",
])

add_case("07_func_leaderboard", "functional", "Multi-key ranking, sport filter and top-K.", [
    "INIT athlete=zed sport=RUN equipment=NONE",
    "INIT athlete=amy sport=RUN equipment=BASIC",
    "INIT athlete=bob sport=RUN equipment=ADVANCED",
    "INIT athlete=swim sport=SWIM equipment=NONE",
    "PLAN athlete=zed goal=ENDURANCE readiness=50 minutes=30",
    "PLAN athlete=amy goal=SPEED readiness=50 minutes=20",
    "PLAN athlete=bob goal=STRENGTH readiness=50 minutes=20",
    "PLAN athlete=swim goal=RECOVERY readiness=50 minutes=40",
    "COMPLETE athlete=zed session=P0001 effort=100",
    "COMPLETE athlete=amy session=P0002 effort=50",
    "COMPLETE athlete=bob session=P0003 effort=100",
    "COMPLETE athlete=swim session=P0004 effort=100",
    "PLAN athlete=amy goal=ENDURANCE readiness=80 minutes=20",
    "COMPLETE athlete=amy session=P0005 effort=0",
    "LEADERBOARD",
    "LEADERBOARD sport=RUN top=2",
    "LEADERBOARD sport=SWIM top=1",
    "EXIT",
])

add_case("08_func_report", "functional", "Odd/even medians and report after rollback.", [
    "INIT athlete=met sport=RUN equipment=BASIC",
    "PLAN athlete=met goal=ENDURANCE readiness=50 minutes=20",
    "PLAN athlete=met goal=SPEED readiness=70 minutes=30",
    "PLAN athlete=met goal=STRENGTH readiness=90 minutes=40",
    "COMPLETE athlete=met session=P0001 effort=0",
    "COMPLETE athlete=met session=P0002 effort=40",
    "COMPLETE athlete=met session=P0003 effort=70",
    "REPORT athlete=met",
    "PLAN athlete=met goal=RECOVERY readiness=100 minutes=30",
    "COMPLETE athlete=met session=P0004 effort=100",
    "REPORT athlete=met",
    "ROLLBACK athlete=met steps=1",
    "REPORT athlete=met",
    "EXIT",
])

add_case("09_func_inspect", "functional", "Athlete/session inspect branches and validation.", [
    "INIT athlete=ins sport=ROW equipment=ADVANCED",
    "PLAN athlete=ins goal=ENDURANCE readiness=30 minutes=60",
    "PLAN athlete=ins goal=RECOVERY readiness=90 minutes=20",
    "COMPLETE athlete=ins session=P0001 effort=75",
    "INSPECT athlete=ins",
    "INSPECT session=P0001",
    "INSPECT session=P0002",
    "INSPECT athlete=ins session=P0001",
    "INSPECT session=P9999",
    "INSPECT foo=bar",
    "EXIT",
])

add_case("10_func_cross_state", "functional", "Cross-command state with rollback and replay.", [
    "INIT athlete=x sport=RUN equipment=BASIC",
    "INIT athlete=y sport=SWIM equipment=ADVANCED",
    "PLAN athlete=x goal=ENDURANCE readiness=60 minutes=40",
    "PLAN athlete=y goal=SPEED readiness=50 minutes=25",
    "COMPLETE athlete=x session=P0001 effort=70",
    "COMPLETE athlete=y session=P0002 effort=30",
    "PLAN athlete=x goal=STRENGTH readiness=85 minutes=35",
    "COMPLETE athlete=x session=P0003 effort=90",
    "ROLLBACK athlete=x steps=1",
    "REPORT athlete=x",
    "COMPLETE athlete=x session=P0003 effort=60",
    "LEADERBOARD",
    "INSPECT session=P0003",
    "EXIT",
])

add_case("11_edge_empty", "boundary", "Empty store, blank lines and missing lookups.", [
    "",
    "LEADERBOARD",
    "LEADERBOARD top=0",
    "REPORT athlete=ghost",
    "INSPECT session=P9999",
    "ROLLBACK athlete=ghost steps=1",
    "   ",
    "EXIT",
])

add_case("12_edge_thresholds", "boundary", "Exact 100/300/600 band boundaries and min/max loads.",
    build_thresholds())

add_case("13_edge_zero_neg_extremes", "boundary", "Zero, negative, overflow-length and extreme values.", [
    "INIT athlete=edge sport=RUN equipment=NONE",
    "PLAN athlete=edge goal=ENDURANCE readiness=-1 minutes=20",
    "PLAN athlete=edge goal=ENDURANCE readiness=0 minutes=-5",
    "PLAN athlete=edge goal=ENDURANCE readiness=0 minutes=0",
    "PLAN athlete=edge goal=ENDURANCE readiness=101 minutes=20",
    "PLAN athlete=edge goal=ENDURANCE readiness=100 minutes=241",
    "PLAN athlete=edge goal=ENDURANCE readiness=9999999999 minutes=20",
    "PLAN athlete=edge goal=ENDURANCE readiness=0 minutes=10",
    "COMPLETE athlete=edge session=P0001 effort=-1",
    "COMPLETE athlete=edge session=P0001 effort=101",
    "COMPLETE athlete=edge session=P0001 effort=100",
    "LEADERBOARD top=0",
    "LEADERBOARD top=21",
    "LEADERBOARD top=-2",
    "ROLLBACK athlete=edge steps=0",
    "ROLLBACK athlete=edge steps=11",
    "INIT athlete=-edge sport=RUN equipment=NONE",
    "INIT athlete= sport=RUN equipment=NONE",
    "PLAN athlete=edge goal=RECOVERY readiness=00 minutes=010",
    "COMPLETE athlete=edge session=P0002 effort=000",
    "INSPECT athlete=edge session=P0001",
    "LEADERBOARD top=1",
    "EXIT",
])

add_case("14_edge_ties", "boundary", "Single-value leaders and deterministic id ties.", build_ties())

add_case("15_cf_early_exits", "control_flow", "QUIT stops the stream before later commands.", [
    "INIT athlete=e sport=RUN equipment=NONE",
    "PLAN athlete=e goal=SPEED readiness=60 minutes=20",
    "COMPLETE athlete=e session=P0001 effort=80",
    "REPORT athlete=e",
    "LEADERBOARD top=1",
    "QUIT",
    "INIT athlete=after sport=SWIM equipment=NONE",
    "REPORT athlete=after",
])

add_case("16_cf_alternating", "control_flow", "Alternating valid/error branches keep the loop alive.", [
    "INIT athlete=cf sport=RUN equipment=NONE",
    "BOGUS",
    "PLAN athlete=cf goal=ENDURANCE readiness=10 minutes=20",
    "PLAN athlete=cf goal=ENDURANCE readiness=10 minutes=5",
    "LEADERBOARD",
    "INSPECT athlete=cf",
    "COMPLETE athlete=cf session=P0001 effort=50",
    "COMPLETE athlete=cf session=P0001 effort=50",
    "REPORT athlete=cf",
    "INIT athlete=cf sport=SWIM equipment=NONE",
    "PLAN athlete=cf goal=RECOVERY readiness=100 minutes=99",
    "COMPLETE athlete=cf session=P0002 effort=100",
    "ROLLBACK athlete=cf steps=1",
    "REPORT athlete=cf",
    "EXIT",
])

add_case("17_err_syntax", "error_handling", "Malformed tokens, duplicate keys and unknown verbs.", [
    "init athlete=a sport=RUN equipment=NONE",
    "INIT athlete",
    "INIT athlete=a sport=RUN equipment=NONE extra",
    "INIT athlete=a athlete=b sport=RUN equipment=NONE",
    "INIT Athlete=a sport=RUN equipment=NONE",
    "INIT athlete=a sport=RUN equipment=NONE x=1 y=2 z=3 a=4 b=5",
    "FLY athlete=a",
    "EXIT top=1",
    "INIT athlete=ok sport=RUN equipment=NONE",
    "INSPECT athlete=ok",
    "EXIT",
])

add_case("18_err_domain_recovery", "error_handling", "Domain rejects followed by successful recovery.", [
    "INIT athlete=d sport=RUN equipment=NONE",
    "INIT athlete=d sport=SWIM equipment=BASIC",
    "PLAN athlete=ghost goal=ENDURANCE readiness=50 minutes=30",
    "PLAN athlete=d goal=YOGA readiness=50 minutes=30",
    "PLAN athlete=d goal=speed readiness=50 minutes=30",
    "PLAN athlete=d goal=ENDURANCE readiness=50 minutes=30",
    "COMPLETE athlete=ghost session=P0001 effort=20",
    "COMPLETE athlete=d session=P9999 effort=20",
    "COMPLETE athlete=d session=P0001 effort=100",
    "COMPLETE athlete=d session=P0001 effort=100",
    "ROLLBACK athlete=d steps=11",
    "ROLLBACK athlete=d steps=5",
    "ROLLBACK athlete=d steps=1",
    "REPORT athlete=d",
    "INSPECT session=P0001",
    "PLAN athlete=d goal=RECOVERY readiness=60 minutes=45",
    "COMPLETE athlete=d session=P0002 effort=50",
    "LEADERBOARD",
    "EXIT",
])

add_case("19_stress_scale", "stress", "Six hundred seeded scaling operations.", build_stress_scale())
add_case("20_stress_adversarial_churn", "stress", "Five hundred seeded create/rollback churn operations.", build_churn())

manifest = {
    "schema_version": "2.0",
    "task_id": "p400_sportgame_training_planner",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(CASES))
