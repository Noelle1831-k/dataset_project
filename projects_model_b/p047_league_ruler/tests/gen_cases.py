#!/usr/bin/env python3
"""Generate deterministic Model-B league test inputs and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
MANIFEST = []


def add_case(case_id, tag, lines, description):
    """Write one input file and append its manifest entry."""
    body = list(lines)
    if not body or body[-1].strip().upper() not in ("EXIT", "QUIT"):
        body.append("EXIT")
    name = case_id + ".in"
    (CASES / name).write_text("\n".join(body) + "\n", encoding="utf-8")
    MANIFEST.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def base_teams():
    """Return a reusable four-club registration block."""
    return [
        "REGISTER id=t1 name=Titan budget=120000 rating=700",
        "REGISTER id=t2 name=Tide budget=100000 rating=650",
        "REGISTER id=t3 name=Torch budget=90000 rating=600",
        "REGISTER id=t4 name=Talon budget=80000 rating=550",
    ]


def stress_scale():
    """Build a six-hundred-command valid-season workload."""
    lines = []
    teams = ["s{:02d}".format(i) for i in range(1, 25)]
    for index, team_id in enumerate(teams):
        lines.append(
            "REGISTER id={} name=Side{} budget=150000 rating={}".format(
                team_id, index, 300 + index * 20
            )
        )
    player_number = 1
    for team_id in teams:
        for slot in range(6):
            lines.append(
                "CONTRACT team={} player=p{:03d} salary={} impact={}".format(
                    team_id, player_number, 400 + slot * 50, 5 + slot
                )
            )
            player_number += 1
    for _ in range(420):
        home = RNG.choice(teams)
        away = RNG.choice(teams)
        if home == away:
            away = teams[(teams.index(home) + 1) % len(teams)]
        lines.append(
            "PLAY home={} away={} hg={} ag={}".format(
                home, away, RNG.randint(0, 4), RNG.randint(0, 4)
            )
        )
    for index in range(30):
        if index % 3 == 0:
            lines.append("REPORT")
        elif index % 3 == 1:
            lines.append("LEADERBOARD limit=12")
        else:
            lines.append("FILTER min_points={} max_budget=300000".format(index % 12))
    return lines


def stress_churn():
    """Build interleaved play, rollback and query cycles."""
    lines = []
    teams = ["c{}".format(i) for i in range(1, 9)]
    for index, team_id in enumerate(teams):
        lines.append(
            "REGISTER id={} name=Churn{} budget=90000 rating={}".format(
                team_id, index, 450 + index * 30
            )
        )
    depth = len(teams)
    player_number = 1
    for _ in range(16):
        team_id = teams[(player_number - 1) % len(teams)]
        lines.append(
            "CONTRACT team={} player=q{:02d} salary=1200 impact=12".format(
                team_id, player_number
            )
        )
        player_number += 1
        depth += 1
    for cycle in range(70):
        if depth > 6 and RNG.random() < 0.30:
            steps = RNG.randint(1, min(4, depth - 4))
            lines.append("ROLLBACK steps={}".format(steps))
            depth -= steps
        else:
            home = RNG.choice(teams)
            away = RNG.choice(teams)
            if home == away:
                away = teams[(teams.index(home) + 1) % len(teams)]
            lines.append(
                "PLAY home={} away={} hg={} ag={}".format(
                    home, away, RNG.randint(0, 3), RNG.randint(0, 3)
                )
            )
            depth += 1
        if cycle % 4 == 0:
            lines.append("FILTER min_points={} max_budget=100000".format(cycle % 9))
        elif cycle % 4 == 1:
            lines.append("LEADERBOARD limit=8")
        elif cycle % 4 == 2:
            lines.append("REPORT")
        else:
            lines.append("REPORT id=" + RNG.choice(teams))
    return lines


def main():
    """Generate every case and the schema-compliant manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    for old in list(CASES.glob("*.in")) + list(CASES.glob("*.out")):
        old.unlink()
    add_case(
        "01_smoke_basic", "smoke",
        [
            "REGISTER id=a name=Atlas budget=50000 rating=500",
            "REGISTER id=b name=Borealis budget=40000 rating=480",
            "",
            "REPORT",
        ],
        "Two clubs and a league-wide report.",
    )
    add_case(
        "02_smoke_workflow", "smoke",
        [
            "REGISTER id=red name=Red budget=80000 rating=600",
            "REGISTER id=blue name=Blue budget=70000 rating=580",
            "CONTRACT team=red player=star salary=9000 impact=35",
            "PLAY home=red away=blue hg=2 ag=1",
            "REPORT",
            "LEADERBOARD limit=2",
        ],
        "Register, sign, play and rank in one session.",
    )
    add_case(
        "03_func_register_contract", "functional",
        [
            "REGISTER id=ars name=Arsenal budget=200000 rating=720",
            "REGISTER id=che name=Chelsea budget=180000 rating=690",
            "REGISTER id=ars name=Arsenal2 budget=100000 rating=500",
            "CONTRACT team=ars player=p1 salary=25000 impact=40",
            "CONTRACT team=ars player=p2 salary=15000 impact=25",
            "CONTRACT team=che player=p3 salary=30000 impact=10",
            "CONTRACT team=ars player=p1 salary=1000 impact=5",
            "CONTRACT team=xyz player=p4 salary=1000 impact=5",
            "REPORT id=ars",
        ],
        "Contract accounting, roster lookup and duplicate protection.",
    )
    add_case(
        "04_func_match_standings", "functional",
        [
            *base_teams(),
            "PLAY home=t1 away=t2 hg=2 ag=0",
            "PLAY home=t3 away=t4 hg=1 ag=1",
            "PLAY home=t1 away=t3 hg=0 ag=3",
            "PLAY home=t2 away=t4 hg=2 ag=2",
            "LEADERBOARD limit=4",
            "REPORT",
        ],
        "Win, draw, loss standings and deterministic tie ordering.",
    )
    add_case(
        "05_func_filter_window", "functional",
        [
            "REGISTER id=a name=Ash budget=100000 rating=510",
            "REGISTER id=b name=Birch budget=70000 rating=500",
            "REGISTER id=c name=Cedar budget=55000 rating=490",
            "REGISTER id=d name=Dogwood budget=40000 rating=480",
            "PLAY home=a away=b hg=2 ag=0",
            "PLAY home=c away=d hg=1 ag=1",
            "PLAY home=a away=c hg=0 ag=1",
            "FILTER min_points=0 max_budget=75000",
            "FILTER min_points=3 max_budget=200000",
            "FILTER min_points=10 max_budget=200000",
        ],
        "Predicate filtering across points and post-match budgets.",
    )
    add_case(
        "06_func_leaderboard_ties", "functional",
        [
            "REGISTER id=t1 name=T1 budget=90000 rating=500",
            "REGISTER id=t2 name=T2 budget=90000 rating=500",
            "REGISTER id=t3 name=T3 budget=90000 rating=500",
            "REGISTER id=t4 name=T4 budget=90000 rating=500",
            "PLAY home=t1 away=t2 hg=1 ag=0",
            "PLAY home=t3 away=t4 hg=1 ag=0",
            "PLAY home=t2 away=t4 hg=0 ag=0",
            "LEADERBOARD limit=4",
            "FILTER min_points=3 max_budget=120000",
        ],
        "Points, goal-difference and identifier tie-breaks.",
    )
    add_case(
        "07_func_rollback_chain", "functional",
        [
            "REGISTER id=ra name=Rain budget=60000 rating=500",
            "REGISTER id=rb name=River budget=50000 rating=480",
            "REGISTER id=rc name=Ridge budget=40000 rating=460",
            "CONTRACT team=ra player=rp salary=3000 impact=20",
            "PLAY home=ra away=rb hg=2 ag=1",
            "ROLLBACK steps=1",
            "REPORT id=ra",
            "ROLLBACK steps=2",
            "REPORT",
            "LEADERBOARD limit=3",
            "ROLLBACK steps=2",
            "REPORT",
        ],
        "Chained snapshot restores and truncated replay history.",
    )
    add_case(
        "08_func_report_summary", "functional",
        [
            *base_teams(),
            "CONTRACT team=t1 player=m1 salary=4000 impact=10",
            "CONTRACT team=t2 player=m2 salary=2500 impact=6",
            "PLAY home=t1 away=t3 hg=1 ag=0",
            "PLAY home=t2 away=t4 hg=2 ag=2",
            "REPORT",
        ],
        "Aggregate mean rating, median points and league leader.",
    )
    add_case(
        "09_func_report_detail", "functional",
        [
            "REGISTER id=solo name=Solo budget=75000 rating=610",
            "CONTRACT team=solo player=ace salary=5000 impact=22",
            "CONTRACT team=solo player=wing salary=2500 impact=9",
            "PLAY home=solo away=solo2 hg=3 ag=1",
            "REGISTER id=solo2 name=SoloTwo budget=60000 rating=540",
            "PLAY home=solo away=solo2 hg=3 ag=1",
            "REPORT id=solo",
            "REPORT id=ghost",
        ],
        "Detailed club report, position, payroll and missing-id recovery.",
    )
    add_case(
        "10_func_cross_state", "functional",
        [
            "REGISTER id=cf name=Capital budget=50000 rating=560",
            "REGISTER id=un name=Union budget=45000 rating=530",
            "CONTRACT team=cf player=cf1 salary=8000 impact=15",
            "PLAY home=cf away=un hg=1 ag=1",
            "FILTER min_points=1 max_budget=52000",
            "REPORT id=cf",
            "REPORT id=un",
            "REPORT",
        ],
        "Contracts, match income, filtering and reports share live state.",
    )
    add_case(
        "11_edge_empty", "boundary",
        [
            "",
            "REPORT",
            "LEADERBOARD limit=5",
            "FILTER min_points=0 max_budget=1000000",
            "ROLLBACK steps=1",
            "REPORT",
        ],
        "Empty league queries and rollback on an empty journal.",
    )
    add_case(
        "12_edge_thresholds", "boundary",
        [
            "REGISTER id=min name=Min budget=1000 rating=0",
            "REGISTER id=max name=Max budget=1000000 rating=1000",
            "REGISTER id=low name=Low budget=999 rating=500",
            "REGISTER id=high name=High budget=1000000 rating=1001",
            "CONTRACT team=min player=p0 salary=0 impact=0",
            "CONTRACT team=min player=p1 salary=1000 impact=100",
            "CONTRACT team=min player=p2 salary=1 impact=0",
            "PLAY home=min away=max hg=30 ag=0",
            "PLAY home=min away=max hg=31 ag=0",
            "FILTER min_points=0 max_budget=1000000",
            "LEADERBOARD limit=24",
            "ROLLBACK steps=0",
            "ROLLBACK steps=1",
            "REPORT",
        ],
        "Exact inclusive bounds for budget, rating, goals and steps.",
    )
    add_case(
        "13_edge_zero_neg_extremes", "boundary",
        [
            "REGISTER id=neg name=Neg budget=-1 rating=-1",
            "REGISTER id=z name=Z budget=1000 rating=0",
            "CONTRACT team=z player=neg salary=-5 impact=-1",
            "CONTRACT team=z player=q salary=0 impact=0",
            "PLAY home=z away=z hg=0 ag=0",
            "PLAY home=z away=z hg=-1 ag=31",
            "PLAY home=z away=missing hg=0 ag=0",
            "LEADERBOARD limit=0",
            "FILTER min_points=-1 max_budget=-1",
            "REPORT id=missing",
            "REPORT",
        ],
        "Negative, zero and oversized arguments stay recoverable.",
    )
    add_case(
        "14_edge_single_and_ties", "boundary",
        [
            "REGISTER id=solo name=Solo budget=12000 rating=333",
            "REPORT id=solo",
            "REPORT",
            "LEADERBOARD limit=24",
            "FILTER min_points=0 max_budget=12000",
            "REGISTER id=aa name=AA budget=10000 rating=500",
            "REGISTER id=bb name=BB budget=10000 rating=500",
            "PLAY home=aa away=bb hg=1 ag=1",
            "LEADERBOARD limit=3",
            "REPORT",
        ],
        "Single-club state followed by an exact points tie.",
    )
    add_case(
        "15_cf_early_exits", "control_flow",
        [
            "EXIT junk=1",
            "REGISTER id=cf name=Control budget=9000 rating=500",
            "",
            "REPORT",
            "EXIT",
            "REPORT",
        ],
        "Guarded EXIT rejects arguments and keeps the loop alive.",
    )
    add_case(
        "16_cf_loop_continue_break", "control_flow",
        [
            "REGISTER id=loop name=Loop budget=10000 rating=500",
            "FILTER min_points=999 max_budget=10000",
            "LEADERBOARD limit=25",
            "REPORT id=ghost",
            "FILTER min_points=0 max_budget=10000",
            "CONTRACT team=loop player=lp1 salary=100 impact=1",
            "PLAY home=loop away=loop hg=1 ag=0",
            "LEADERBOARD limit=1",
            "EXIT",
        ],
        "Continue-on-error guards, empty result paths and break on EXIT.",
    )
    add_case(
        "17_err_syntax_args", "error_handling",
        [
            "register id=x name=X budget=1000 rating=0",
            "REGISTER id=x name=X budget",
            "REGISTER id=x name=X budget=1000 rating=0 extra=9",
            "REGISTER id=x id=x name=X budget=1000 rating=0",
            "REGISTER id=ok name=Okay budget=10000 rating=500",
            "REGISTER id=bad! name=Bad budget=1000 rating=0",
            "REGISTER id=longname123 name=Long budget=1000 rating=0",
            "REPORT id=ok",
            "REPORT bogus=1",
            "FOO bar=1",
        ],
        "Malformed syntax, duplicate keys, bad identifiers and recovery.",
    )
    add_case(
        "18_err_domain_recovery", "error_handling",
        [
            "REGISTER id=t name=Team budget=5000 rating=400",
            "REGISTER id=t name=Clone budget=1000 rating=0",
            "CONTRACT team=none player=p salary=100 impact=5",
            "CONTRACT team=t player=p salary=6000 impact=10",
            "CONTRACT team=t player=p salary=1000 impact=10",
            "CONTRACT team=t player=p salary=500 impact=5",
            "REGISTER id=u name=United budget=4000 rating=380",
            "PLAY home=t away=u hg=1 ag=0",
            "PLAY home=t away=t hg=1 ag=2",
            "ROLLBACK steps=99",
            "ROLLBACK steps=2",
            "REPORT id=t",
            "REPORT",
        ],
        "Domain errors do not mutate state and valid recovery follows.",
    )
    add_case(
        "19_stress_scale", "stress", stress_scale(),
        "Twenty-four clubs, one hundred forty-four contracts and 420 matches.",
    )
    add_case(
        "20_stress_adversarial_churn", "stress", stress_churn(),
        "Interleaved match, rollback and query churn with tracked depth.",
    )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p047_league_ruler",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated {} cases".format(len(MANIFEST)))


if __name__ == "__main__":
    main()
