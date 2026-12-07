"""Generate the deterministic semantic-preservation test corpus."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(2026)


def block(text):
    return text.strip("\n") + "\n"


def smoke_basic():
    return block("""
INIT 4 DUEL
ADD 1 COWBOY 100 6 60
ADD 2 OUTLAW 80 4 50
RANK 4
STATS
QUIT
""")


def smoke_workflow():
    return block("""
INIT 5 RAID
ADD 10 COWBOY 120 8 55
ADD 20 OUTLAW 90 5 48
TRAIN 10 10 2
SHOOT 10 20 REVOLVER 6
RANK 3
STATS
QUIT
""")


def functional_add():
    return block("""
INIT 6 DUEL
ADD 7 CIVILIAN 60 0 10
ADD 1 COWBOY 140 8 72
ADD 4 OUTLAW 95 6 80
ADD 12 COWBOY 88 3 41
RANK 6
RANK 2 OUTLAW
STATS
QUIT
""")


def functional_train():
    return block("""
INIT 3 RAID
ADD 1 COWBOY 96 2 91
ADD 2 OUTLAW 110 1 44
TRAIN 1 20 12
RANK 3
TRAIN 1 -100 -100
RANK 2
STATS
TRAIN 2 3 5
TRAIN 2 -50 -50
STATS
QUIT
""")


def functional_weapons():
    return block("""
INIT 4 RAID
ADD 1 COWBOY 220 20 76
ADD 2 OUTLAW 180 0 35
ADD 3 OUTLAW 180 0 30
SHOOT 1 2 REVOLVER 5
SHOOT 1 3 SHOTGUN 3
SHOOT 1 2 RIFLE 10
RANK 4
STATS
QUIT
""")


def functional_rank_ties():
    return block("""
INIT 7 DUEL
ADD 5 COWBOY 100 6 40
ADD 3 OUTLAW 1 0 10
ADD 1 OUTLAW 100 6 40
ADD 2 CIVILIAN 100 0 40
SHOOT 5 3 REVOLVER 5
RANK 7
RANK 2 OUTLAW
RANK 3 COWBOY
STATS
QUIT
""")


def functional_undo():
    return block("""
INIT 4 RAID
ADD 1 COWBOY 100 6 50
ADD 2 OUTLAW 100 6 55
UNDO
RANK 4
TRAIN 1 7 2
UNDO
TRAIN 1 0 3
SHOOT 1 2 RIFLE 7
RANK 2
UNDO
STATS
UNDO
UNDO
STATS
QUIT
""")


def functional_stats():
    return block("""
INIT 8 RAID
ADD 1 COWBOY 50 4 30
ADD 2 COWBOY 60 5 40
ADD 3 OUTLAW 70 6 50
ADD 4 CIVILIAN 90 0 5
SHOOT 1 3 SHOTGUN 4
SHOOT 2 3 REVOLVER 6
SHOOT 3 2 RIFLE 13
STATS
RANK 8
STATS
QUIT
""")


def functional_civilian():
    return block("""
INIT 4 DUEL
ADD 1 COWBOY 100 9 80
ADD 2 CIVILIAN 120 0 10
ADD 3 OUTLAW 100 9 80
SHOOT 1 2 REVOLVER 3
RANK 4
STATS
UNDO
SHOOT 1 3 REVOLVER 4
RANK 5
STATS
QUIT
""")


def functional_rollback_chain():
    return block("""
INIT 6 RAID
ADD 1 COWBOY 200 12 65
ADD 2 OUTLAW 150 12 58
ADD 3 CIVILIAN 80 0 12
TRAIN 1 5 2
SHOOT 1 2 SHOTGUN 4
TRAIN 2 -2 3
SHOOT 2 1 RIFLE 9
RANK 4
UNDO
UNDO
RANK 4
STATS
UNDO
UNDO
UNDO
RANK 6
STATS
QUIT
""")


def edge_empty():
    return "\n   \n\t\n"


def edge_thresholds():
    return block("""
INIT 4 RAID
ADD 1 COWBOY 100 12 70
ADD 2 OUTLAW 100 0 40
ADD 3 OUTLAW 100 0 30
SHOOT 1 2 REVOLVER 12
SHOOT 1 2 REVOLVER 13
TRAIN 1 0 12
SHOOT 1 3 SHOTGUN 8
SHOOT 1 3 SHOTGUN 9
TRAIN 1 0 12
SHOOT 1 2 RIFLE 3
SHOOT 1 2 RIFLE 4
SHOOT 1 2 RIFLE 20
RANK 4
STATS
QUIT
""")


def edge_extremes():
    return block("""
INIT 3 DUEL
ADD 1 COWBOY 1 0 0
ADD 2 CIVILIAN 500 0 0
ADD 3 OUTLAW 500 0 0
TRAIN 1 -100 -100
SHOOT 1 2 REVOLVER 1
TRAIN 1 0 1
SHOOT 1 2 REVOLVER 1
TRAIN 1 100 100
SHOOT 1 2 REVOLVER 1
SHOOT 1 3 RIFLE 40
RANK 5
STATS
QUIT
""")


def edge_single_ties():
    return block("""
INIT 1 DUEL
ADD 1 COWBOY 100 5 50
ADD 2 OUTLAW 100 5 50
SHOOT 1 1 REVOLVER 5
RANK 1
STATS
ADD 3 CIVILIAN 50 0 1
UNDO
RANK 2
STATS
QUIT
""")


def control_early_exits():
    return block("""
STATS
RANK 1
ADD 1 COWBOY 100 5 50
INIT 2 DUEL
ADD 1 COWBOY 100 5 50
QUIT
STATS
ADD 2 OUTLAW 90 5 50
RANK 2
""")


def control_flow_mix():
    return block("""
INIT 6 DUEL
ADD 1 COWBOY 150 10 60
ADD 2 OUTLAW 150 10 62
ADD 3 CIVILIAN 70 0 0
ADD 4 OUTLAW 40 1 15
TRAIN 4 0 10
SHOOT 1 2 RIFLE 10
SHOOT 2 1 RIFLE 10
SHOOT 4 3 REVOLVER 2
TRAIN 4 20 0
SHOOT 4 3 REVOLVER 9
RANK 6
SHOOT 3 1 REVOLVER 2
SHOOT 1 4 SHOTGUN 2
RANK 2 OUTLAW
SHOOT 2 4 REVOLVER 3
UNDO
UNDO
RANK 6
STATS
QUIT
""")


def error_syntax():
    return block("""
ADD 1 COWBOY 100 6 50
INIT 4
ADD 1 COWBOY 100 6
ADD x COWBOY 100 6 50
ADD 2 WIZARD 100 6 50
ADD 2 COWBOY ten 6 50
RANK
TRAIN 1 2
SHOOT 1 2 REVOLVER
INIT 4 DUEL extra
INIT 4 DUEL
ADD 2 COWBOY 100 6 50
RANK 2
STATS
QUIT
""")


def error_domain():
    return block("""
INIT 0 DUEL
INIT 2 BATTLE
INIT 3 DUEL
ADD 1 COWBOY 100 6 50
ADD 1 OUTLAW 50 2 30
ADD 2 WIZARD 100 6 50
TRAIN 9 1 1
SHOOT 9 1 REVOLVER 5
SHOOT 1 2 REVOLVER 50
SHOOT 1 2 MUSKET 5
ADD 2 OUTLAW 100 0 40
SHOOT 1 2 SHOTGUN 5
SHOOT 1 1 REVOLVER 5
SHOOT 2 1 REVOLVER 5
TRAIN 1 0 3
RANK 9
RANK 2 CIVILIAN
ADD 3 CIVILIAN 60 0 20
SHOOT 3 1 REVOLVER 5
STATS
QUIT
""")


def stress_scale():
    lines = ["INIT 48 RAID"]
    roles = ["COWBOY", "OUTLAW", "CIVILIAN"]
    for ident in range(1, 25):
        role = roles[ident % 3]
        lines.append("ADD " + str(ident) + " " + role + " 180 12 60")
    operations = 0
    next_id = 100
    while operations < 620:
        choice = RNG.randrange(100)
        if choice < 35:
            attacker = RNG.randint(1, 130)
            target = RNG.randint(1, 130)
            weapon = RNG.choice(["REVOLVER", "SHOTGUN", "RIFLE"])
            distance = RNG.randint(1, 24)
            lines.append("SHOOT " + str(attacker) + " " + str(target) + " " + weapon + " " + str(distance))
        elif choice < 55:
            ident = RNG.randint(1, 130)
            lines.append("TRAIN " + str(ident) + " " + str(RNG.randint(-30, 30)) + " " + str(RNG.randint(-20, 20)))
        elif choice < 68:
            lines.append("UNDO")
        elif choice < 78 and next_id < 150:
            role = RNG.choice(roles)
            lines.append("ADD " + str(next_id) + " " + role + " 120 8 50")
            next_id += 1
        elif choice < 92:
            lines.append("RANK " + str(RNG.randint(1, 12)))
        else:
            lines.append("STATS")
        operations += 1
    while len(lines) < 650:
        lines.append("STATS")
    lines.append("QUIT")
    return block("\n".join(lines))


def stress_churn():
    lines = ["INIT 12 DUEL"]
    next_id = 1
    for ident in range(1, 9):
        role = "OUTLAW" if ident % 2 else "COWBOY"
        lines.append("ADD " + str(ident) + " " + role + " 90 8 55")
        next_id = ident + 1
    for turn in range(360):
        choice = turn % 9
        if choice == 0:
            lines.append("ADD " + str(next_id) + " COWBOY 70 5 40")
            next_id += 1
        elif choice == 1:
            lines.append("TRAIN " + str((turn % 8) + 1) + " 5 -2")
        elif choice == 2:
            target = ((turn * 3) % 8) + 1
            lines.append("SHOOT 1 " + str(target) + " SHOTGUN 4")
        elif choice == 3:
            lines.append("UNDO")
        elif choice == 4:
            lines.append("RANK 5 OUTLAW")
        elif choice == 5:
            lines.append("STATS")
        elif choice == 6:
            lines.append("UNDO")
        elif choice == 7:
            lines.append("RANK 6")
        else:
            lines.append("SHOOT 2 1 RIFLE 12")
    lines.append("STATS")
    lines.append("QUIT")
    return block("\n".join(lines))


def build():
    CASES.mkdir(parents=True, exist_ok=True)
    items = [
        ("01_smoke_basic", "smoke", smoke_basic(), "Basic initialization, roster, rank, and stats."),
        ("02_smoke_workflow", "smoke", smoke_workflow(), "One complete train-shoot-rank workflow."),
        ("03_func_add", "functional", functional_add(), "Create several roles and filtered ranking."),
        ("04_func_train", "functional", functional_train(), "Training updates and clamp boundaries."),
        ("05_func_weapons", "functional", functional_weapons(), "All three weapons produce deterministic shots."),
        ("06_func_rank_ties", "functional", functional_rank_ties(), "Ranking tie-breaks by power and id."),
        ("07_func_undo", "functional", functional_undo(), "Undo add, train, and shoot transitions."),
        ("08_func_stats", "functional", functional_stats(), "Aggregate counters and integer average hp."),
        ("09_func_civilian", "functional", functional_civilian(), "Civilian-hit scoring and rollback."),
        ("10_func_rollback_chain", "functional", functional_rollback_chain(), "Deep chained rollback restores counters."),
        ("11_edge_empty", "boundary", edge_empty(), "Empty stdin with whitespace-only lines."),
        ("12_edge_thresholds", "boundary", edge_thresholds(), "Weapon range and distance threshold sweeps."),
        ("13_edge_zero_neg_extremes", "boundary", edge_extremes(), "Zero power/ammo, negative training, maximum hp."),
        ("14_edge_single_and_ties", "boundary", edge_single_ties(), "Capacity one, self-target rejection, and undo."),
        ("15_cf_early_exits", "control_flow", control_early_exits(), "Pre-init guards and early QUIT termination."),
        ("16_cf_loop_continue_break", "control_flow", control_flow_mix(), "Alternating combat, blanks, and guard-driven branches."),
        ("17_err_syntax_args", "error_handling", error_syntax(), "Malformed arity and tokens followed by recovery."),
        ("18_err_domain_recovery", "error_handling", error_domain(), "Domain errors, missing ids, and valid recovery."),
        ("19_stress_scale", "stress", stress_scale(), "650-line deterministic scale workload."),
        ("20_stress_adversarial_churn", "stress", stress_churn(), "Interleaved add, train, shoot, undo, rank, and stats."),
    ]
    cases = []
    for ident, tag, content, description in items:
        input_path = CASES / (ident + ".in")
        input_path.write_text(content, encoding="utf-8")
        cases.append({
            "id": ident,
            "tag": tag,
            "in_file": "cases/" + ident + ".in",
            "out_file": "cases/" + ident + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p447_wild_west_shootout",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    build()
