"""Deterministically build the 20-case Game Frenzy conformance suite."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)
ROLES = ("STRIKER", "GUARDIAN", "RAVAGER")
ITEMS = ("BLADE", "AEGIS", "CORE", "AMP")
SPECS = []


def add(case_id, tag, description, lines):
    SPECS.append((case_id, tag, description, list(lines)))


def register(pid, role="STRIKER"):
    return "REGISTER id=%s role=%s" % (pid, role)


def strike(attacker, target):
    return "STRIKE attacker=%s target=%s" % (attacker, target)


add("01_smoke_basic", "smoke", "Registers two fighters and resolves a basic strike.",
    ["INIT", register("NOVA"), register("BRUTE", "GUARDIAN"),
     "EQUIP id=NOVA item=BLADE", strike("NOVA", "BRUTE"),
     strike("BRUTE", "NOVA"), "REPORT id=NOVA", "REPORT", "EXIT"])

add("02_smoke_workflow", "smoke", "Full loadout, strike, step and ranked report workflow.",
    ["INIT", register("NOVA"), register("BRUTE", "GUARDIAN"),
     register("ECHO", "RAVAGER"), "EQUIP id=NOVA item=BLADE",
     "EQUIP id=BRUTE item=AEGIS", "EQUIP id=ECHO item=AMP",
     strike("NOVA", "BRUTE"), strike("BRUTE", "NOVA"),
     strike("ECHO", "NOVA"), "STEP n=3",
     "REPORT mode=filter sort=score top=3",
     "REPORT mode=leaderboard top=2", "EXIT"])

add("03_func_roles_gear", "functional", "Every role and every gear slot recomputation.",
    ["INIT", register("S1"), register("G1", "GUARDIAN"),
     register("R1", "RAVAGER"), "EQUIP id=S1 item=BLADE",
     "EQUIP id=G1 item=AEGIS", "EQUIP id=R1 item=CORE",
     "EQUIP id=S1 item=AMP", "EQUIP id=G1 item=CORE",
     "EQUIP id=R1 item=AEGIS", "REPORT id=S1", "REPORT id=G1",
     "REPORT id=R1", "REPORT mode=filter sort=id", "EXIT"])

add("04_func_strike_ko", "functional", "Damage accumulation, knockout awards and post-KO guard.",
    ["INIT", register("ACE"), register("RUSH", "RAVAGER"),
     "EQUIP id=ACE item=BLADE"]
    + [strike("ACE", "RUSH") for _ in range(5)]
    + ["STEP n=1", "REPORT id=ACE", "REPORT id=RUSH",
       strike("ACE", "RUSH"), "REPORT mode=stats",
       "REPORT mode=leaderboard top=2", "EXIT"])

add("05_func_equip_swap", "functional", "Gear swaps, maximum hp changes and clamp behavior.",
    ["INIT", register("A"), register("B", "RAVAGER"),
     "EQUIP id=A item=CORE", strike("A", "B"), strike("B", "A"),
     strike("B", "A"), "STEP n=25", "REPORT id=A",
     "EQUIP id=A item=BLADE", "REPORT id=A",
     "EQUIP id=A item=CORE", "REPORT id=A",
     "EQUIP id=A item=AEGIS", "REPORT id=A", "EXIT"])

add("06_func_step_regen", "functional", "Tick advancement and capped regeneration for living fighters.",
    ["INIT", register("TANK", "GUARDIAN"), register("RUSH", "RAVAGER"),
     "EQUIP id=TANK item=CORE"]
    + [strike("RUSH", "TANK") for _ in range(4)]
    + [strike("TANK", "RUSH"), "STEP n=10", "STEP n=20",
       "REPORT id=TANK", "REPORT id=RUSH", "STEP n=50",
       "REPORT mode=summary", "EXIT"])

add("07_func_rollback_chain", "functional", "Nested rollback frames followed by fresh mutations.",
    ["INIT", register("A"), register("B"), "EQUIP id=A item=BLADE",
     strike("A", "B"), "STEP n=3", "ROLLBACK n=1", "REPORT id=A",
     "ROLLBACK n=2", "REPORT id=A", "REPORT id=B", register("C"),
     "ROLLBACK n=1", "REPORT", "EXIT"])

add("08_func_filter_ranges", "functional", "Range filters, KO status, role predicates and sort modes.",
    ["INIT", register("A"), register("B", "GUARDIAN"),
     register("C", "RAVAGER"), register("D"),
     "EQUIP id=A item=BLADE", "EQUIP id=B item=CORE",
     "EQUIP id=C item=AEGIS", strike("B", "C"), strike("D", "A")]
    + [strike("A", "C") for _ in range(7)]
    + ["REPORT mode=filter status=ko sort=kos",
       "REPORT mode=filter role=RAVAGER",
       "REPORT mode=filter min_score=100 sort=score top=2",
       "REPORT mode=filter min_hp=80 max_hp=90 sort=hp top=3",
       "REPORT mode=filter sort=id", "EXIT"])

add("09_func_leaderboard_ties", "functional", "Equal scores use deterministic id tie-breaking.",
    ["INIT", register("ZULU"), register("ALPHA"), register("MIKE"),
     register("BAG", "GUARDIAN"), strike("ALPHA", "BAG"),
     strike("MIKE", "BAG"), strike("ZULU", "BAG"),
     "STEP n=1", "REPORT mode=leaderboard top=4",
     "REPORT mode=filter sort=id", "REPORT mode=stats", "EXIT"])

add("10_func_state_reset", "functional", "INIT discards fighters, scores, ticks and journal frames.",
    ["INIT", register("OLD"), register("TARGET", "RAVAGER"),
     strike("OLD", "TARGET"), "STEP n=4", "REPORT id=OLD", "INIT",
     "REPORT", "REPORT mode=stats", register("NEW", "RAVAGER"),
     "REPORT id=NEW", "REPORT mode=leaderboard top=1", "EXIT"])

add("11_edge_empty", "boundary", "Empty registry reports, no-history rollback and empty step.",
    ["", "INIT", "", "REPORT", "REPORT mode=stats",
     "REPORT mode=leaderboard", "REPORT mode=filter",
     "ROLLBACK n=1", "STEP n=1", "REPORT", "ROLLBACK n=1",
     "REPORT", "", "EXIT"])

add("12_edge_thresholds", "boundary", "Exact bounds for step, top-K, hp filters and minimum damage.",
    ["INIT", register("G1", "GUARDIAN"), register("G2", "GUARDIAN"),
     "EQUIP id=G2 item=AEGIS", strike("G1", "G2"), "STEP n=1",
     "STEP n=50", "STEP n=0", "STEP n=51", "STEP n=-1",
     "REPORT mode=leaderboard top=1", "REPORT mode=leaderboard top=20",
     "REPORT mode=leaderboard top=0", "REPORT mode=leaderboard top=21",
     "REPORT mode=filter max_hp=0", "REPORT mode=filter min_hp=0 min_score=0",
     "STEP n=2", "EXIT"])

add("13_edge_zero_neg_extremes", "boundary", "Malformed identifiers, zero/negative counters and huge integers.",
    ["INIT", register("1BAD"), "REGISTER id=A role=",
     "REGISTER id=A role=DRAGON", "REGISTER id=-X role=STRIKER",
     register("A"), "EQUIP id=A item=NUKE", "STRIKE attacker=A target=A",
     "STEP n=0", "STEP n=-999", "STEP n=999999999999999999999",
     "ROLLBACK n=0", "ROLLBACK n=-5",
     "REPORT mode=leaderboard top=999999999999999999999",
     "REPORT mode=filter min_score=-1",
     "REPORT mode=filter top=0", register("B", "RAVAGER"),
     "REPORT mode=leaderboard top=2", "EXIT"])

add("14_edge_single_ties", "boundary", "Single-value median arithmetic and complete score ties.",
    ["INIT", register("ALPHA"), register("ZULU"), register("MIKE"),
     register("BAG", "GUARDIAN"), strike("ALPHA", "BAG"),
     strike("MIKE", "BAG"), strike("ZULU", "BAG"),
     "REPORT mode=leaderboard top=3", "REPORT mode=stats",
     "REPORT id=ALPHA", "REPORT mode=filter top=1", "STEP n=1", "EXIT"])

add("15_cf_early_exits", "control_flow", "QUIT ends the stream immediately and trailing input is ignored.",
    ["INIT", register("A"), register("B", "GUARDIAN"),
     strike("A", "MISSING"), strike("A", "B"),
     "REPORT mode=filter status=ko", "QUIT",
     register("IGNORED"), "EXIT"])

add("16_cf_loop_continue_break", "control_flow", "Blank-line continuation, guard errors and alternating filters.",
    ["", "INIT", "", register("A"), register("B", "RAVAGER"),
     "", "STRIKE attacker=A target=Z", "", strike("A", "B"),
     "REPORT mode=filter status=alive top=2", "", "STEP n=3",
     "REPORT mode=filter status=ko top=2", register("B", "RAVAGER"),
     "REPORT mode=filter role=GUARDIAN", "EQUIP id=A item=BLADE",
     "\t", "REPORT mode=filter role=STRIKER sort=score",
     "EXIT", register("LATE")])

add("17_err_syntax_args", "error_handling", "Syntax, duplicate key and argument-domain failures with recovery.",
    ["INIT", "FLY", "REGISTER id=A", "REGISTER id=A role=STRIKER id=B",
     "REGISTER id=A role=STRIKER extra=1", "INIT x=1",
     "STEP n=abc", "STEP n=1.5", "REPORT id=A extra=1",
     "REPORT mode=weird", "REPORT mode=filter sort=mana",
     "REPORT mode=filter status=zombie", "REPORT mode=filter role=WIZARD",
     "REPORT mode=filter top=0", "REPORT mode=filter min_hp=10 max_hp=5",
     "STRIKE attacker=A", "REGISTER id=A role=STRIKER",
     "REPORT mode=filter min_hp=0 max_hp=100", "EXIT"])

add("18_err_domain_recovery", "error_handling", "Duplicate, missing entity, unknown gear, KO and rollback recovery.",
    ["INIT", "ROLLBACK n=1", register("A"), register("B", "RAVAGER"),
     register("A"), "EQUIP id=A item=BLADE", "EQUIP id=C item=BLADE",
     "EQUIP id=B item=NUKE", "ROLLBACK n=99", strike("A", "A"),
     strike("A", "Z")]
    + [strike("A", "B") for _ in range(5)]
    + [strike("A", "B"), "REPORT id=A", "REPORT id=B",
       "ROLLBACK n=3", "REPORT id=B", register("C"),
       "REPORT mode=leaderboard top=3", "EXIT"])

stress_lines = ["INIT"]
for index in range(18):
    stress_lines.append(register("P%02d" % index, ROLES[index % 3]))
for index in range(575):
    opcode = RNG.randrange(11)
    pid = "P%02d" % RNG.randrange(18)
    if opcode <= 2:
        stress_lines.append("EQUIP id=%s item=%s" % (pid, RNG.choice(ITEMS)))
    elif opcode <= 5:
        target = "P%02d" % RNG.randrange(18)
        stress_lines.append(strike(pid, target))
    elif opcode == 6:
        stress_lines.append("STEP n=%d" % (RNG.randrange(1, 6)))
    elif opcode == 7:
        stress_lines.append("REPORT")
    elif opcode == 8:
        stress_lines.append("REPORT mode=filter sort=%s top=5"
                            % RNG.choice(("score", "kos", "hp", "id")))
    elif opcode == 9:
        stress_lines.append("REPORT mode=leaderboard top=3")
    else:
        stress_lines.append("ROLLBACK n=%d" % RNG.randrange(1, 3))
stress_lines.append("EXIT")
add("19_stress_scale", "stress", "595-command mixed workload with reports, gear, strikes and rewinds.",
    stress_lines)

churn_lines = ["INIT"]
for index in range(36):
    pid = "C%02d" % index
    rival = "C%02d" % max(0, index - 1)
    churn_lines.extend([
        register(pid, ROLES[index % 3]),
        "EQUIP id=%s item=%s" % (pid, RNG.choice(ITEMS)),
        strike(pid, rival),
        "STEP n=%d" % (index % 5 + 1),
        "ROLLBACK n=1",
        "REPORT id=%s" % pid,
        "ROLLBACK n=1",
        register("D%02d" % index, ROLES[(index + 1) % 3]),
        "EQUIP id=D%02d item=%s" % (index, RNG.choice(ITEMS)),
        strike("D%02d" % index, "C00"),
        "REPORT mode=filter top=3",
        "ROLLBACK n=2",
        "REPORT mode=leaderboard top=2",
    ])
churn_lines.append("EXIT")
add("20_stress_adversarial_churn", "stress", "470 interleaved create, equip, strike, step, query and rollback cycles.",
    churn_lines)


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    for old in CASES.glob("*.in"):
        old.unlink()
    manifest = {"schema_version": "2.0", "task_id": "p312_game_frenzy",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case_id, tag, description, lines in SPECS:
        filename = case_id + ".in"
        content = "\n".join(lines) + "\n"
        (CASES / filename).write_text(content, encoding="utf-8")
        manifest["cases"].append({
            "id": case_id, "tag": tag,
            "in_file": "cases/" + filename,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": description,
        })
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(SPECS))


if __name__ == "__main__":
    main()
