"""Deterministic test corpus generator (seed 7777) for the Model-B battle CLI."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 7777

SETUP = [
    "INIT teamA=BLUE teamB=RED",
    "REGISTER id=a1 side=A role=warrior hp=120 atk=30 def=12 spd=30",
    "REGISTER id=a2 side=A role=mage hp=90 atk=34 def=6 spd=24",
    "REGISTER id=a3 side=A role=cleric hp=100 atk=16 def=8 spd=18",
    "REGISTER id=b1 side=B role=rogue hp=95 atk=28 def=9 spd=32",
    "REGISTER id=b2 side=B role=warrior hp=130 atk=26 def=16 spd=20",
    "REGISTER id=b3 side=B role=mage hp=85 atk=36 def=5 spd=22",
]


def battle_lines(extra):
    """Join shared setup with targeted commands."""
    return SETUP + extra + ["EXIT"]


def stress_scale(rng):
    """Build a 560+ command scale scenario with survivable integer combat."""
    lines = ["INIT teamA=SCALE_A teamB=SCALE_B"]
    for side in ("A", "B"):
        for index in range(4):
            lines.append(f"REGISTER id={side.lower()}{index} side={side} role=warrior hp=9999 atk=1 def=999 spd=50")
    ids = [f"{side}{i}" for side in ("a", "b") for i in range(4)]
    for turn in range(552):
        if turn % 37 == 0:
            lines.append("UNDO")
        else:
            actor = ids[rng.randrange(8)]
            target = ids[(ids.index(actor) + 4) % 8]
            lines.append(f"ACT actor={actor} target={target} skill=strike")
    lines.extend(["STATE", "REPORT sort=energy top=4", "EXIT"])
    return lines


def stress_churn(rng):
    """Interleave creation, combat, rollback, state, and ranking queries."""
    lines = ["INIT teamA=CHURN_A teamB=CHURN_B"]
    for index in range(10):
        side = "A" if index % 2 == 0 else "B"
        role = ("warrior", "mage", "rogue", "cleric")[index % 4]
        lines.append(f"REGISTER id=c{index} side={side} role={role} hp=300 atk={20 + index} def=10 spd={40 - index}")
    for turn in range(470):
        mode = turn % 11
        if mode == 0:
            lines.append("STATE")
        elif mode == 1:
            lines.append(f"REPORT side={'A' if turn % 2 else 'B'} sort=spd top=3")
        elif mode == 2:
            lines.append("UNDO")
        elif mode == 3:
            lines.append("REGISTER id=tmp side=A role=cleric hp=40 atk=9 def=2 spd=99")
        else:
            actor = f"c{rng.randrange(10)}"
            target = f"c{rng.randrange(10)}"
            skill = ("strike", "strike", "heavy", "guard", "heal")[rng.randrange(5)]
            if skill == "guard":
                target = actor
            lines.append(f"ACT actor={actor} target={target} skill={skill}")
    lines.extend(["REPORT sort=hp top=5", "EXIT"])
    return lines


def main():
    """Write all 20 protocol inputs and the matching manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    rng = random.Random(SEED)
    specs = []
    specs.append(("01_smoke_basic", "smoke", "Minimal INIT/REGISTER/ACT/EXIT path.", battle_lines(["ACT actor=a1 target=b1 skill=strike"])))
    specs.append(("02_smoke_workflow", "smoke", "Happy-path workflow with STATE, REPORT, and UNDO.", battle_lines([
        "ACT actor=b1 target=a2 skill=strike", "STATE", "REPORT sort=hp top=4", "UNDO", "STATE"])))
    funcs = [
        ("03_func_init_register", "INIT resets state and registers every role.",
         ["INIT teamA=ALPHA teamB=OMEGA"] + SETUP[1:] + ["REGISTER id=aa side=A role=rogue hp=70 atk=22 def=4 spd=44", "STATE", "EXIT"]),
        ("04_func_strike", "Strike damage, energy gain, and target HP.", battle_lines([
            "ACT actor=a1 target=b1 skill=strike", "ACT actor=a2 target=b2 skill=strike", "STATE", "EXIT"])),
        ("05_func_heavy_guard", "Heavy threshold, guard mitigation, and energy cycles.", battle_lines([
            "ACT actor=a1 target=b1 skill=strike", "ACT actor=a1 target=b1 skill=strike",
            "ACT actor=a1 target=b1 skill=heavy", "ACT actor=b2 target=a1 skill=guard",
            "ACT actor=b1 target=a1 skill=strike", "STATE", "EXIT"])),
        ("06_func_heal_policy", "Same-side healing, overheal cap, and cross-side rejection.", battle_lines([
            "ACT actor=b1 target=a2 skill=strike", "ACT actor=a3 target=a2 skill=heal",
            "ACT actor=a3 target=a2 skill=heal", "ACT actor=a3 target=b1 skill=heal",
            "ACT actor=a2 target=b1 skill=heavy", "STATE", "EXIT"])),
        ("07_func_undo_chain", "Nested snapshots restore tick, energy, HP, and guard.", battle_lines([
            "ACT actor=a1 target=b1 skill=strike", "ACT actor=b1 target=a1 skill=strike",
            "ACT actor=a2 target=b2 skill=strike", "UNDO", "UNDO", "UNDO", "UNDO", "STATE", "REPORT sort=atk top=3", "EXIT"])),
        ("08_func_report_filters", "Side/role filters combine with ranking.", battle_lines([
            "ACT actor=b3 target=a2 skill=strike", "REPORT side=B sort=def top=2",
            "REPORT role=mage sort=energy top=3", "REPORT side=A role=warrior sort=spd top=1", "EXIT"])),
        ("09_func_state_aggregates", "STATE and REPORT aggregate after mixed actions.", battle_lines([
            "ACT actor=a2 target=b3 skill=heavy", "ACT actor=b3 target=a2 skill=heal",
            "ACT actor=a1 target=b2 skill=guard", "STATE", "REPORT sort=hp top=20", "EXIT"])),
        ("10_func_sorting_ties", "Equal keys break ties by ascending identifier.", [
            "INIT", "REGISTER id=z9 side=A role=rogue hp=50 atk=10 def=1 spd=10",
            "REGISTER id=a1 side=B role=rogue hp=50 atk=10 def=1 spd=10",
            "REGISTER id=m5 side=A role=warrior hp=50 atk=10 def=1 spd=10",
            "REPORT sort=hp top=3", "REPORT sort=atk top=2", "REPORT sort=def top=3", "EXIT"]),
    ]
    specs.extend((cid, "functional", desc, lines) for cid, desc, lines in funcs)
    specs.append(("11_edge_empty", "boundary", "Empty battle queries and undo exhaustion.", [
        "STATE", "REPORT sort=hp top=3", "UNDO", "INIT teamA=EMPTY teamB=VOID", "STATE", "EXIT"]))
    specs.append(("12_edge_thresholds", "boundary", "Exact 40-energy, guard, heal-cap, and zero-HP boundaries.", battle_lines([
        "ACT actor=a1 target=b1 skill=strike", "ACT actor=a1 target=b1 skill=strike",
        "ACT actor=a1 target=b1 skill=heavy", "ACT actor=a1 target=b1 skill=heavy",
        "ACT actor=b2 target=a1 skill=guard", "ACT actor=b1 target=a1 skill=heavy",
        "ACT actor=a3 target=a3 skill=guard", "ACT actor=a3 target=a3 skill=heal",
        "REPORT sort=energy top=2", "STATE", "EXIT"])))
    specs.append(("13_edge_zero_neg_extremes", "boundary", "Reject zero, negatives, signs, and overflows then recover.", [
        "INIT", "REGISTER id=neg side=A role=warrior hp=-1 atk=10 def=0 spd=5",
        "REGISTER id=zero side=A role=warrior hp=0 atk=10 def=0 spd=5",
        "REGISTER id=huge side=A role=warrior hp=10000 atk=10 def=0 spd=5",
        "REGISTER id=ints side=A role=warrior hp=+50 atk=10 def=0 spd=5",
        "REGISTER id=ok side=A role=warrior hp=9999 atk=999 def=999 spd=999",
        "REGISTER id=ok side=B role=mage hp=1 atk=1 def=0 spd=1",
        "ACT actor=ok target=ok skill=strike", "REPORT sort=spd top=1", "EXIT"]))
    specs.append(("14_edge_single_and_ties", "boundary", "Single-unit reports, median/p90, and three-way ties.", [
        "INIT", "REGISTER id=solo side=A role=cleric hp=1 atk=1 def=0 spd=1",
        "REPORT sort=hp top=1", "STATE", "REGISTER id=b1 side=B role=warrior hp=1 atk=1 def=0 spd=1",
        "REGISTER id=b2 side=B role=warrior hp=1 atk=1 def=0 spd=1",
        "REPORT sort=spd top=20", "ACT actor=solo target=b1 skill=strike", "STATE", "EXIT"]))
    specs.append(("15_cf_early_exits", "control_flow", "EXIT short-circuits remaining commands; QUIT and EOF are safe.", [
        "INIT", "REGISTER id=a1 side=A role=warrior hp=10 atk=5 def=0 spd=1",
        "ACT actor=a1 target=a1 skill=guard", "EXIT", "STATE", "REPORT"]))
    specs.append(("16_cf_loop_continue_break", "control_flow", "Blank lines, guard clauses, alternating branches, and QUIT.", [
        "", "INIT", "   ", "BOGUS x=1", "REGISTER id=a1 side=A role=mage hp=80 atk=20 def=2 spd=7",
        "REGISTER id=b1 side=B role=rogue hp=80 atk=20 def=2 spd=7", "ACT actor=a1 target=b1 skill=heal",
        "ACT actor=a1 target=b1 skill=strike", "\t", "ACT actor=b1 target=a1 skill=guard",
        "ACT actor=b1 target=a1 skill=strike", "STATE", "QUIT", "STATE"]))
    specs.append(("17_err_syntax_args", "error_handling", "Malformed tokens, missing keys, unknown commands, then recovery.", [
        "INIT", "REGISTER id=a1 side=A role=warrior hp=10", "REGISTER id=a1 side=A role=warrior hp=10 atk=2 def=0 spd=2 extra=1",
        "ACT actor=a1 target=b1", "REPORT side=C", "REPORT sort=nope", "STATE", "UNDO", "EXIT"]))
    specs.append(("18_err_domain_recovery", "error_handling", "Duplicate/unknown IDs, policy and target failures followed by valid actions.", battle_lines([
        "REGISTER id=a1 side=A role=warrior hp=10 atk=2 def=0 spd=2",
        "ACT actor=a1 target=missing skill=strike", "ACT actor=a1 target=a3 skill=heal",
        "ACT actor=a3 target=a1 skill=heal", "ACT actor=a1 target=a1 skill=guard",
        "ACT actor=a1 target=b1 skill=heavy", "ACT actor=a1 target=b1 skill=strike",
        "ACT actor=a1 target=b1 skill=strike", "ACT actor=a1 target=b1 skill=heavy",
        "REPORT sort=hp top=2", "STATE", "EXIT"])))
    specs.append(("19_stress_scale", "stress", "560+ commands exercise scale, counters, energy, and reporting.", stress_scale(rng)))
    specs.append(("20_stress_adversarial_churn", "stress", "470+ interleaved mutation, rollback, and query cycles.", stress_churn(rng)))
    manifest = []
    for cid, tag, desc, lines in specs:
        text = "\n".join(lines) + "\n"
        (CASES / f"{cid}.in").write_text(text)
        manifest.append({"id": cid, "tag": tag, "in_file": f"cases/{cid}.in",
                         "out_file": f"cases/{cid}.out", "expected_exit_code": 0,
                         "timeout_ms": 2000, "description": desc})
    payload = {"schema_version": "2.0", "task_id": "p395_role_playing_battle_simulator",
               "default_timeout_ms": 2000, "float_tol": None, "cases": manifest}
    (ROOT / "manifest.json").write_text(json.dumps(payload, indent=2) + "\n")
    print(f"generated {len(manifest)} cases")


if __name__ == "__main__":
    main()
