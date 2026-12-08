"""Deterministic case generator for the Racing Challenge protocol suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = []
RNG = random.Random(7777)


def add_case(case_id, tag, text, description, timeout=2000):
    """Register one case and write its canonical input file."""
    path = ROOT / "cases" / f"{case_id}.in"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text.rstrip("\n") + "\n", encoding="utf-8")
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": timeout,
            "description": description,
        }
    )


add_case(
    "01_smoke_basic",
    "smoke",
    """
REGISTER id=bolt1 track=city vehicle=bolt
REGISTER id=comet1 track=desert vehicle=comet skill=80 fuel=200 boost=2
REPORT
LEADERBOARD top=5
EXIT
""",
    "Two racers, aggregate report, and an ordered leaderboard.",
)

add_case(
    "02_smoke_workflow",
    "smoke",
    """
REGISTER id=r1 track=alpine vehicle=titan skill=60 fuel=80 boost=2
REGISTER id=r2 track=city vehicle=bolt skill=40 fuel=120 boost=1
TUNE id=r1 boost=5
ADVANCE steps=3
LEADERBOARD
REPORT
QUIT
""",
    "Registration, tuning, simulation, query, and quit workflow.",
)

add_case(
    "03_func_setup_tuning",
    "functional",
    """
REGISTER id=alpha track=city vehicle=comet
REGISTER id=beta track=desert vehicle=titan skill=95 fuel=40 boost=4
TUNE id=alpha skill=88 fuel=230 boost=7
TUNE id=beta skill=10
REPORT track=desert
LEADERBOARD vehicle=comet
EXIT
""",
    "Default setup, multi-field tune, scoped report, and vehicle filter.",
)

add_case(
    "04_func_advance_progress",
    "functional",
    """
REGISTER id=fast track=city vehicle=bolt skill=80 fuel=300 boost=3
REGISTER id=steady track=alpine vehicle=titan skill=20 fuel=500 boost=0
ADVANCE steps=1
REPORT
ADVANCE steps=12
LEADERBOARD top=3
REPORT
EXIT
""",
    "Tick progress, status counts, and ranking after repeated advances.",
)

add_case(
    "05_func_finish_rank",
    "functional",
    """
REGISTER id=fin1 track=city vehicle=bolt skill=100 fuel=1000 boost=20
REGISTER id=fin2 track=city vehicle=comet skill=90 fuel=900 boost=12
ADVANCE steps=100
ADVANCE steps=100
ADVANCE steps=100
LEADERBOARD status=finished
REPORT
EXIT
""",
    "Finish-line capping, finish ticks, and finished-only ranking.",
)

add_case(
    "06_func_filters",
    "functional",
    """
REGISTER id=a track=city vehicle=bolt skill=70
REGISTER id=b track=city vehicle=comet skill=40
REGISTER id=c track=desert vehicle=bolt skill=60
REGISTER id=d track=alpine vehicle=titan skill=80
ADVANCE steps=2
LEADERBOARD status=active
LEADERBOARD track=city top=2
LEADERBOARD vehicle=bolt top=100
LEADERBOARD status=finished
EXIT
""",
    "Conjunctive predicates, empty result, and top-K truncation.",
)

add_case(
    "07_func_remove_report",
    "functional",
    """
REGISTER id=one track=desert vehicle=titan skill=55
REGISTER id=two track=city vehicle=bolt skill=75
REGISTER id=three track=alpine vehicle=comet skill=35
REGISTER id=four track=desert vehicle=bolt skill=90
ADVANCE steps=1
REMOVE id=two
REPORT
LEADERBOARD
ROLLBACK steps=2
REPORT
EXIT
""",
    "Removal, counter updates, and restoration of a removed racer.",
)

add_case(
    "08_func_rollback_chain",
    "functional",
    """
REGISTER id=ra track=alpine vehicle=comet skill=20
REGISTER id=rb track=city vehicle=titan skill=50
TUNE id=ra skill=90
ADVANCE steps=4
REMOVE id=rb
REPORT
ROLLBACK steps=3
LEADERBOARD
REPORT
ROLLBACK steps=1
LEADERBOARD
ROLLBACK steps=5
REPORT
EXIT
""",
    "Multi-step rollback chain, popped frames, and over-range recovery.",
)

add_case(
    "09_func_leaderboard_ties",
    "functional",
    """
REGISTER id=aa track=city vehicle=bolt skill=50 fuel=100
REGISTER id=ab track=city vehicle=bolt skill=50 fuel=100
REGISTER id=ba track=city vehicle=bolt skill=50 fuel=100
ADVANCE steps=1
LEADERBOARD top=100
REPORT
EXIT
""",
    "Equal progress with deterministic identifier tie-breaking.",
)

add_case(
    "10_func_cross_state",
    "functional",
    """
REGISTER id=cross track=desert vehicle=comet skill=30 fuel=4 boost=2
ADVANCE steps=1
LEADERBOARD
TUNE id=cross fuel=50
ADVANCE steps=2
TUNE id=cross boost=0
ADVANCE steps=3
REPORT
LEADERBOARD top=1
EXIT
""",
    "Dry tank, boost consumption, refuelling, and cross-command state.",
)

add_case(
    "11_edge_empty",
    "boundary",
    """
REPORT
LEADERBOARD top=4
ADVANCE steps=2
ROLLBACK steps=1
LEADERBOARD track=city
EXIT
""",
    "Queries and mutations against an empty engine.",
)

add_case(
    "12_edge_thresholds",
    "boundary",
    """
REGISTER id=zero track=city vehicle=bolt skill=0 fuel=0 boost=0
REGISTER id=dry track=city vehicle=bolt skill=0 fuel=4 boost=20
REGISTER id=five track=city vehicle=bolt skill=100 fuel=5 boost=20
REGISTER id=full track=city vehicle=bolt skill=100 fuel=1000 boost=20
TUNE id=zero skill=0 fuel=0 boost=0
TUNE id=five fuel=1000
ADVANCE steps=1
LEADERBOARD top=4
REPORT
EXIT
""",
    "Exact skill/fuel/boost bounds and the fuel=5 versus fuel=4 branch.",
)

add_case(
    "13_edge_zero_neg_extremes",
    "boundary",
    """
REGISTER id=neg track=city vehicle=bolt skill=-1
REGISTER id=fuelhigh track=city vehicle=bolt fuel=1001
REGISTER id=boosthigh track=city vehicle=bolt boost=21
REGISTER id=maxed track=city vehicle=bolt skill=100 fuel=1000 boost=20
TUNE id=maxed fuel=-1
ADVANCE steps=0
LEADERBOARD top=0
ADVANCE steps=1
LEADERBOARD top=1
REPORT
EXIT
""",
    "Negative and oversized boundary values followed by valid recovery.",
)

add_case(
    "14_edge_single_and_ties",
    "boundary",
    """
REGISTER id=solo track=alpine vehicle=titan skill=100 fuel=1000 boost=20
ADVANCE steps=100
ADVANCE steps=100
ADVANCE steps=100
LEADERBOARD status=finished top=1
REPORT track=alpine
REPORT vehicle=bolt
LEADERBOARD track=desert
EXIT
""",
    "Single racer saturation, one-row ranking, and zero-row scopes.",
)

add_case(
    "15_cf_early_exits",
    "control_flow",
    """
REGISTER id=early track=city vehicle=bolt

EXIT extra=1
ADVANCE steps=1
LEADERBOARD
QUIT
REGISTER id=ignored track=desert vehicle=comet
"""
    ,
    "Blank-line skip, guarded EXIT arguments, and QUIT short-circuit.",
)

add_case(
    "16_cf_loop_continue_break",
    "control_flow",
    """
REGISTER id=a track=city vehicle=bolt skill=100 fuel=1000 boost=20
REGISTER id=b track=city vehicle=bolt skill=100 fuel=1000 boost=20
REGISTER id=c track=city vehicle=bolt skill=100 fuel=1000 boost=20
ADVANCE steps=100
ADVANCE steps=100
REMOVE id=b
REMOVE id=missing
REGISTER id=a track=city vehicle=bolt
ADVANCE steps=100
TUNE id=c skill=0
ADVANCE steps=100
LEADERBOARD status=finished
REPORT
ADVANCE steps=1
EXIT
""",
    "Continue-after-error guards, early all-finished break, and recovery.",
)

add_case(
    "17_err_syntax_args",
    "error_handling",
    """
REGISTER
REGISTER id=one
REGISTER id=one track=moon vehicle=bolt
REGISTER id=one track=city vehicle=rocket
REGISTER id=one track=city vehicle=bolt skill=ten
REGISTER id=one track=city vehicle=bolt fuel=999999
REGISTER id=one track=city vehicle=bolt extra=9
REGISTER id=one id=two track=city vehicle=bolt
REGISTER id
TUNE id=one
TUNE id=one skill=oonly
BOGUS x=1
LEADERBOARD top=-1
REGISTER id=good track=city vehicle=comet
REPORT
EXIT
""",
    "Syntax, missing argument, invalid choice, range, duplicate key, and recovery.",
)

add_case(
    "18_err_domain_recovery",
    "error_handling",
    """
TUNE id=ghost skill=5
REMOVE id=ghost
ROLLBACK steps=1
REGISTER id=live track=desert vehicle=titan skill=45 fuel=90 boost=1
REGISTER id=live track=city vehicle=bolt
TUNE id=live boost=25
ADVANCE steps=101
ADVANCE steps=2
TUNE id=live fuel=500 boost=6
ADVANCE steps=3
ROLLBACK steps=99
ROLLBACK steps=2
LEADERBOARD
REPORT
EXIT
""",
    "Domain errors and recovery, with rollback after corrective updates.",
)

def scale_case():
    """Build a 600-command deterministic scale workload."""
    lines = []
    ids = []
    for index in range(12):
        ident = f"s{index:02d}"
        track = RNG.choice(["city", "desert", "alpine"])
        vehicle = RNG.choice(["bolt", "comet", "titan"])
        skill = RNG.randint(0, 100)
        fuel = RNG.randint(40, 900)
        boost = RNG.randint(0, 10)
        ids.append(ident)
        lines.append(
            f"REGISTER id={ident} track={track} vehicle={vehicle} "
            f"skill={skill} fuel={fuel} boost={boost}"
        )
    while len(lines) < 600:
        action = RNG.randrange(10)
        if action == 0:
            ident = f"s{len(ids):02d}"
            ids.append(ident)
            lines.append(
                "REGISTER id={} track={} vehicle={} skill={} fuel={} boost={}".format(
                    ident,
                    RNG.choice(["city", "desert", "alpine"]),
                    RNG.choice(["bolt", "comet", "titan"]),
                    RNG.randint(0, 100),
                    RNG.randint(0, 1000),
                    RNG.randint(0, 20),
                )
            )
        elif action == 1 and ids:
            ident = RNG.choice(ids)
            field = RNG.choice(["skill", "fuel", "boost"])
            limit = {"skill": 100, "fuel": 1000, "boost": 20}[field]
            lines.append(f"TUNE id={ident} {field}={RNG.randint(0, limit)}")
        elif action == 2:
            lines.append(f"ADVANCE steps={RNG.randint(1, 25)}")
        elif action == 3:
            lines.append("LEADERBOARD top={}".format(RNG.randint(1, 20)))
        elif action == 4:
            lines.append("REPORT track={}".format(RNG.choice(["city", "desert", "alpine"])))
        elif action == 5 and ids:
            ident = RNG.choice(ids)
            lines.append(f"REMOVE id={ident}")
        elif action == 6:
            lines.append(f"ROLLBACK steps={RNG.randint(1, 3)}")
        elif action == 7:
            lines.append("LEADERBOARD status=active vehicle={}".format(RNG.choice(["bolt", "comet", "titan"])))
        elif action == 8:
            lines.append("REPORT vehicle={}".format(RNG.choice(["bolt", "comet", "titan"])))
        else:
            lines.append(f"ADVANCE steps={RNG.randint(20, 80)}")
    lines.append("EXIT")
    return "\n".join(lines)


add_case(
    "19_stress_scale",
    "stress",
    scale_case(),
    "Six hundred deterministic mixed commands at scale.",
    timeout=3000,
)


def churn_case():
    """Build interleaved create/update/remove/rollback/query cycles."""
    lines = []
    known = []
    for cycle in range(40):
        ident = f"c{cycle:02d}"
        known.append(ident)
        lines.append(
            "REGISTER id={} track={} vehicle={} skill={} fuel={} boost={}".format(
                ident,
                RNG.choice(["city", "desert", "alpine"]),
                RNG.choice(["bolt", "comet", "titan"]),
                RNG.randint(15, 95),
                RNG.randint(50, 600),
                RNG.randint(0, 8),
            )
        )
        lines.append(f"ADVANCE steps={RNG.randint(1, 12)}")
        lines.append(f"TUNE id={RNG.choice(known)} skill={RNG.randint(0, 100)}")
        lines.append("LEADERBOARD top={}".format(RNG.randint(1, 8)))
        lines.append(f"REMOVE id={RNG.choice(known)}")
        lines.append(f"ROLLBACK steps={RNG.randint(1, 4)}")
        lines.append(f"REPORT track={RNG.choice(['city', 'desert', 'alpine'])}")
    lines.append("EXIT")
    return "\n".join(lines)


add_case(
    "20_stress_adversarial_churn",
    "stress",
    churn_case(),
    "Interleaved create, tune, advance, remove, rollback, and query churn.",
    timeout=3000,
)

manifest = {
    "schema_version": "2.0",
    "task_id": "p061_racing_challenge",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(ROOT / "cases").mkdir(parents=True, exist_ok=True)
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
)
print(f"generated {len(CASES)} cases")
