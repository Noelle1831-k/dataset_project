"""Generate 20 deterministic Racing Showdown integration cases and manifest."""
import json
import os
import random

TASK_ID = "p046_racing_showdown"
BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(7777)


def render(name, lines):
    """Write one newline-terminated input file and return its relative path."""
    path = os.path.join(CASES, name + ".in")
    with open(path, "w", encoding="utf-8", newline="\n") as handle:
        handle.write("\n".join(lines).rstrip("\n") + "\n")
    return "cases/" + name + ".in"


def case(cid, tag, lines, description):
    """Create a manifest record after materializing the input."""
    return {
        "id": cid,
        "tag": tag,
        "in_file": render(cid, lines),
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 4000 if tag == "stress" else 2000,
        "description": description,
    }


def build_stress_scale():
    """Exactly 600 commands: registration, steps, queries, strategy and undo."""
    lines = ["INIT track=5000 laps=8 grip=90"]
    for i in range(30):
        lines.append(
            "REGISTER id=car_%d team=t%d speed=%d grip=%d boost=%d mode=%s aggression=%d"
            % (
                i, i % 5, RNG.randint(60, 100), RNG.randint(50, 100),
                RNG.randint(40, 100), RNG.choice(("PACE", "ATTACK", "CONSERVE")),
                RNG.randint(0, 100),
            )
        )
    for j in range(420):
        slot = j % 10
        if slot < 5:
            lines.append("STEP n=1")
        elif slot == 5:
            lines.append("INSPECT id=car_%d" % RNG.randrange(30))
        elif slot == 6:
            lines.append(
                "STRATEGY id=car_%d mode=%s aggression=%d"
                % (RNG.randrange(30), RNG.choice(("PACE", "ATTACK", "CONSERVE")), RNG.randint(0, 100))
            )
        elif slot == 7:
            lines.append("STANDINGS team=t%d top=5 sort=%s" % (RNG.randrange(5), RNG.choice(("score", "dist", "energy"))))
        elif slot == 8:
            lines.append("UNDO steps=1")
        else:
            lines.append("STEP n=2")
    for q in range(149):
        if q % 3 == 0:
            lines.append("STANDINGS top=5 sort=%s" % RNG.choice(("score", "dist", "energy")))
        elif q % 3 == 1:
            lines.append("INSPECT id=car_%d" % RNG.randrange(30))
        else:
            lines.append("UNDO steps=1")
    lines.append("EXIT")
    return lines[:-1] if len(lines) == 601 else lines


def build_stress_churn():
    """Exactly 560 commands with repeated INIT, duplicate churn and rollback."""
    lines = []
    for cycle in range(8):
        lines.append(
            "INIT track=%d laps=%d grip=%d"
            % (RNG.randint(1000, 5000), RNG.randint(1, 6), RNG.randint(20, 100))
        )
        for i in range(8):
            lines.append(
                "REGISTER id=c%d_%d team=crew%d speed=%d grip=%d boost=%d mode=%s aggression=%d"
                % (
                    cycle, i, i % 3, RNG.randint(30, 100), RNG.randint(20, 100),
                    RNG.randint(20, 100), RNG.choice(("PACE", "ATTACK", "CONSERVE")),
                    RNG.randint(0, 100),
                )
            )
        for j in range(55):
            slot = j % 7
            racer = "c%d_%d" % (cycle, RNG.randrange(8))
            if slot == 0:
                action = "STRATEGY id=%s mode=%s aggression=%d" % (
                    racer, RNG.choice(("PACE", "ATTACK", "CONSERVE")), RNG.randint(0, 100))
            elif slot == 1:
                action = "STEP n=1"
            elif slot == 2:
                action = "UNDO steps=1"
            elif slot == 3:
                action = "STANDINGS top=3 sort=%s" % RNG.choice(("score", "dist", "energy"))
            elif slot == 4:
                action = "INSPECT id=%s" % racer
            elif slot == 5:
                action = (
                    "REGISTER id=c%d_%d team=crew1 speed=60 grip=60 boost=60"
                    % (cycle, RNG.randrange(8))
                )
            else:
                action = "STEP n=3"
            lines.append(action)
    for q in range(48):
        if q % 3 == 0:
            lines.append("STANDINGS top=4")
        elif q % 3 == 1:
            lines.append("INSPECT id=c%d_%d" % (RNG.randrange(8), RNG.randrange(8)))
        else:
            lines.append("UNDO steps=1")
    lines.append("QUIT")
    return lines[:-1] if len(lines) == 561 else lines


def main():
    """Materialize all cases and the schema-2.0 manifest."""
    os.makedirs(CASES, exist_ok=True)
    records = []
    records.append(case(
        "01_smoke_basic", "smoke",
        [
            "INIT track=1200 laps=3 grip=80",
            "REGISTER id=comet team=red speed=88 grip=70 boost=55 mode=ATTACK aggression=65",
            "REGISTER id=bolt team=blue speed=80 grip=85 boost=45",
            "STRATEGY id=comet mode=PACE aggression=30",
            "STEP n=2",
            "INSPECT id=bolt",
            "STANDINGS top=2 sort=score",
            "EXIT",
        ],
        "Two racers, strategy change, two ticks, inspection and leaderboard.",
    ))
    records.append(case(
        "02_smoke_workflow", "smoke",
        [
            "INIT track=1000 laps=2 grip=60",
            "REGISTER id=arrow team=red speed=92 grip=65 boost=70 mode=ATTACK aggression=55",
            "REGISTER id=brick team=blue speed=78 grip=90 boost=40 mode=CONSERVE aggression=10",
            "REGISTER id=cinder team=red speed=84 grip=72 boost=50 mode=PACE aggression=20",
            "STEP n=4",
            "STANDINGS team=red sort=dist top=3",
            "INSPECT id=cinder",
            "UNDO steps=2",
            "STEP n=1",
            "QUIT",
        ],
        "Multi-command workflow with filtered standings and two-step rollback.",
    ))
    records.append(case(
        "03_func_init_reset", "functional",
        [
            "INIT track=1000 laps=1 grip=50",
            "REGISTER id=ghost team=old speed=70 grip=70 boost=70",
            "STEP n=1",
            "INIT track=1500 laps=2 grip=90",
            "STANDINGS top=2",
            "REGISTER id=ghost team=new speed=90 grip=80 boost=60",
            "INSPECT id=ghost",
            "UNDO steps=1",
            "INSPECT id=ghost",
            "EXIT",
        ],
        "INIT clears cars and journal, then a fresh registration is rolled back.",
    ))
    records.append(case(
        "04_func_register_modes", "functional",
        [
            "INIT track=1100 laps=2 grip=75",
            "REGISTER id=apex team=red speed=90 grip=60 boost=80 mode=ATTACK aggression=75",
            "REGISTER id=bravo team=blue speed=70 grip=95 boost=55 mode=CONSERVE",
            "REGISTER id=cedar team=red speed=85 grip=75 boost=65 mode=PACE aggression=40",
            "REGISTER id=apex team=red speed=90 grip=60 boost=80",
            "INSPECT id=apex",
            "INSPECT id=bravo",
            "STANDINGS top=3",
            "EXIT",
        ],
        "Exercises every drive mode, optional fields and duplicate rejection.",
    ))
    records.append(case(
        "05_func_strategy_sweep", "functional",
        [
            "INIT track=1400 laps=2 grip=70",
            "REGISTER id=one team=x speed=80 grip=80 boost=80",
            "REGISTER id=two team=y speed=80 grip=80 boost=80",
            "STRATEGY id=one mode=PACE aggression=0",
            "STRATEGY id=two mode=ATTACK aggression=100",
            "STEP n=3",
            "STRATEGY id=one mode=ATTACK aggression=100",
            "STRATEGY id=two mode=CONSERVE aggression=0",
            "STEP n=2",
            "INSPECT id=one",
            "INSPECT id=two",
            "STANDINGS top=2 sort=score",
            "EXIT",
        ],
        "Mode and aggression polarity checked across two simulation phases.",
    ))
    records.append(case(
        "06_func_energy_laps", "functional",
        [
            "INIT track=1000 laps=2 grip=40",
            "REGISTER id=diesel team=gray speed=60 grip=50 boost=10 mode=ATTACK aggression=90",
            "REGISTER id=glider team=white speed=58 grip=80 boost=30 mode=CONSERVE aggression=0",
            "STEP n=20",
            "INSPECT id=diesel",
            "INSPECT id=glider",
            "STANDINGS sort=energy top=2",
            "EXIT",
        ],
        "Long run triggers stalls, lap bonuses and eventual finish placement.",
    ))
    records.append(case(
        "07_func_standings_sorts", "functional",
        [
            "INIT track=1000 laps=2 grip=80",
            "REGISTER id=zeta team=t speed=80 grip=80 boost=80 mode=PACE aggression=0",
            "REGISTER id=alpha team=t speed=80 grip=80 boost=80 mode=PACE aggression=0",
            "REGISTER id=mid team=u speed=90 grip=55 boost=65 mode=ATTACK aggression=70",
            "STEP n=3",
            "STANDINGS sort=score top=2",
            "STANDINGS sort=dist top=5 team=t",
            "STANDINGS sort=energy min_score=0 top=1",
            "EXIT",
        ],
        "All three sort keys, id tie-break, team filter and top-K truncation.",
    ))
    records.append(case(
        "08_func_filters", "functional",
        [
            "INIT track=1200 laps=2 grip=70",
            "REGISTER id=red1 team=red speed=90 grip=75 boost=70 mode=ATTACK aggression=80",
            "REGISTER id=red2 team=red speed=70 grip=85 boost=50 mode=PACE aggression=10",
            "REGISTER id=blue1 team=blue speed=85 grip=80 boost=60 mode=CONSERVE aggression=30",
            "REGISTER id=blue2 team=blue speed=60 grip=95 boost=40 mode=PACE aggression=0",
            "STEP n=4",
            "STANDINGS team=red sort=score top=5",
            "STANDINGS team=blue sort=dist top=1",
            "STANDINGS min_score=1000000",
            "EXIT",
        ],
        "Team predicates, a large score floor yielding EMPTY, and top-1 search.",
    ))
    records.append(case(
        "09_func_undo_chain", "functional",
        [
            "INIT track=1000 laps=2 grip=60",
            "REGISTER id=a team=x speed=80 grip=70 boost=60",
            "REGISTER id=b team=y speed=75 grip=80 boost=50",
            "REGISTER id=c team=z speed=85 grip=60 boost=70",
            "STEP n=2",
            "STRATEGY id=a mode=ATTACK aggression=90",
            "STEP n=1",
            "UNDO steps=1",
            "INSPECT id=a",
            "STANDINGS top=3",
            "UNDO steps=2",
            "STANDINGS top=3",
            "UNDO steps=10",
            "EXIT",
        ],
        "Layered rollback across step and strategy transactions plus exhaustion.",
    ))
    records.append(case(
        "10_func_cross_state", "functional",
        [
            "INIT track=1600 laps=2 grip=85",
            "REGISTER id=r1 team=red speed=95 grip=65 boost=85 mode=ATTACK aggression=60",
            "REGISTER id=r2 team=blue speed=82 grip=90 boost=55 mode=CONSERVE aggression=20",
            "REGISTER id=r3 team=green speed=88 grip=75 boost=70 mode=PACE aggression=40",
            "STEP n=3",
            "STRATEGY id=r2 mode=ATTACK aggression=100",
            "STEP n=2",
            "STANDINGS top=3 sort=dist",
            "UNDO steps=1",
            "STEP n=1",
            "INSPECT id=r2",
            "STANDINGS top=3 sort=energy",
            "EXIT",
        ],
        "Cross-command state is preserved and replayed after a targeted undo.",
    ))
    records.append(case(
        "11_edge_empty", "boundary",
        [
            "",
            "   ",
            "INIT track=1000 laps=1 grip=50",
            "STEP n=1",
            "STANDINGS",
            "UNDO",
            "INSPECT id=none",
            "STANDINGS team=none",
            "EXIT",
        ],
        "Blank lines, empty registry, empty filter and absent rollback history.",
    ))
    records.append(case(
        "12_edge_thresholds", "boundary",
        [
            "INIT track=1000 laps=1 grip=20",
            "REGISTER id=floor team=a speed=1 grip=1 boost=1 mode=CONSERVE aggression=0",
            "REGISTER id=ceil team=a speed=100 grip=100 boost=100 mode=ATTACK aggression=100",
            "STRATEGY id=ceil mode=CONSERVE aggression=0",
            "STEP n=1",
            "STANDINGS top=1 min_score=0",
            "INIT track=5000 laps=20 grip=100",
            "REGISTER id=maxcar team=b speed=100 grip=100 boost=100 mode=ATTACK aggression=100",
            "STEP n=1",
            "INSPECT id=maxcar",
            "STANDINGS top=1 sort=energy",
            "EXIT",
        ],
        "Exact minimum and maximum legal configuration, attribute and top bounds.",
    ))
    records.append(case(
        "13_edge_zero_neg", "boundary",
        [
            "INIT track=999 laps=3 grip=80",
            "INIT track=5001 laps=3 grip=80",
            "INIT track=1000 laps=0 grip=80",
            "INIT track=1000 laps=3 grip=-1",
            "INIT track=1000 laps=3 grip=80",
            "REGISTER id=zero team=a speed=0 grip=50 boost=50",
            "REGISTER id=neg team=a speed=50 grip=50 boost=-2",
            "REGISTER id=good team=a speed=50 grip=50 boost=50",
            "STEP n=0",
            "STEP n=21",
            "STEP n=-1",
            "STANDINGS top=0",
            "STANDINGS min_score=-5",
            "UNDO steps=0",
            "STEP n=1",
            "INSPECT id=good",
            "EXIT",
        ],
        "Zero, negative and out-of-range integers all recover into valid execution.",
    ))
    records.append(case(
        "14_edge_ties_single", "boundary",
        [
            "INIT track=1000 laps=1 grip=100",
            "REGISTER id=beta team=t speed=100 grip=100 boost=100 mode=ATTACK aggression=100",
            "REGISTER id=alpha team=t speed=100 grip=100 boost=100 mode=ATTACK aggression=100",
            "STEP n=10",
            "STANDINGS top=3 sort=score",
            "INSPECT id=alpha",
            "STEP n=1",
            "STANDINGS top=3 sort=energy",
            "EXIT",
        ],
        "Equal racers finish together; id ascending resolves placement and ranking ties.",
    ))
    records.append(case(
        "15_cf_early_exit", "control_flow",
        [
            "EXIT extra=1",
            "INIT track=1200 laps=2 grip=75",
            "REGISTER id=last team=red speed=77 grip=88 boost=66",
            "STEP n=1",
            "EXIT",
            "REGISTER id=ignored team=red speed=50 grip=50 boost=50",
            "STEP n=5",
        ],
        "Malformed exit is rejected, then a clean EXIT stops before trailing commands.",
    ))
    records.append(case(
        "16_cf_guards_loops", "control_flow",
        [
            "",
            "STEP n=1",
            "INIT track=1300 laps=2 grip=65",
            "REGISTER id=guard team=g speed=81 grip=72 boost=63",
            "STANDINGS sort=SCORE top=02",
            "REGISTER id=other team=g speed=79 grip=74 boost=61 mode=attack aggression=100",
            "STEP n=01",
            "INSPECT id=guard",
            "UNDO",
            "STANDINGS sort=dist top=1",
            "QUIT",
        ],
        "Guard clauses, case normalization, leading-zero integers and QUIT termination.",
    ))
    records.append(case(
        "17_err_syntax_args", "error_handling",
        [
            "BOGUS",
            "INIT track=1200 laps=3 grip",
            "INIT track=1200 laps=3 grip=80 extra=1",
            "INIT track=1200 laps=3 grip=80 grip=90",
            "REGISTER id=car1 team=red speed=80 grip=70",
            "REGISTER id=car2 team=blue speed=80 grip=70 boost=abc",
            "INSPECT",
            "STEP n=1.5",
            "INIT track=1200 laps=3 grip=80",
            "REGISTER id=car2 team=blue speed=80 grip=70 boost=60",
            "STEP n=2",
            "INSPECT id=car2",
            "EXIT",
        ],
        "Malformed syntax, duplicate keys, missing args and bad types precede recovery.",
    ))
    records.append(case(
        "18_err_domain_recovery", "error_handling",
        [
            "INIT track=1000 laps=1 grip=70",
            "REGISTER id=racer team=red speed=100 grip=90 boost=80 mode=ATTACK aggression=90",
            "REGISTER id=racer team=blue speed=80 grip=80 boost=80",
            "STRATEGY id=missing mode=PACE aggression=0",
            "STRATEGY id=racer mode=SPRINT aggression=0",
            "STRATEGY id=racer mode=PACE aggression=101",
            "INSPECT id=missing",
            "STEP n=20",
            "STEP n=1",
            "STANDINGS top=1",
            "UNDO steps=1",
            "STEP n=1",
            "UNDO steps=99",
            "EXIT",
        ],
        "Duplicate, absent-id, bad-enum, range and COMPLETE errors all recover.",
    ))
    records.append(case(
        "19_stress_scale", "stress", build_stress_scale(),
        "600 commands over 30 racers with 420 mixed operations and 149 tail queries.",
    ))
    records.append(case(
        "20_stress_churn", "stress", build_stress_churn(),
        "560 commands of repeated INIT, duplicate churn, strategy, rollback and query cycles.",
    ))
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    main()
