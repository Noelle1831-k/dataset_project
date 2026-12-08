"""Generate deterministic Street Brawler cases and the oracle manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
RECORDS = []


def add(case_id, tag, description, lines):
    """Write one input case and queue its manifest record."""
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    RECORDS.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 5000 if tag == "stress" else 2000,
        "description": description,
    })


def arena(rounds=3, maxhp=100, combo=2):
    return [f"INIT rounds={rounds} maxhp={maxhp} combo={combo}"]


def spawn(fid, attack, hp=None):
    extra = f" hp={hp}" if hp is not None else ""
    return f"SPAWN id={fid} atk={attack}{extra}"


def strike(attacker, target, power, combo):
    return f"STRIKE attacker={attacker} target={target} power={power} combo={combo}"


def smoke_cases():
    add("01_smoke_basic", "smoke",
        "Initialize two fighters and land one combo strike.",
        arena() + [spawn("ryu", 18), spawn("ken", 16),
                   strike("ryu", "ken", 20, 2), "REPORT sort=id", "EXIT"])
    lines = arena(4, 150, 2) + [spawn("a", 14), spawn("b", 12), spawn("c", 11),
                                strike("a", "b", 18, 1), "GUARD id=b mode=hold",
                                strike("c", "b", 22, 2), strike("a", "c", 30, 3),
                                "GUARD id=c mode=dodge", "REPORT sort=hp limit=2",
                                "UNDO steps=2", "REPORT scope=active", "QUIT"]
    add("02_smoke_workflow", "smoke",
        "Cross-command patrol with guard, report and rollback.", lines)


def functional_cases():
    add("03_func_strike_basics", "functional",
        "Spawn validation and escalating combo damage.",
        arena(3, 300) + [spawn("rookie", 20), spawn("brute", 15),
                         strike("rookie", "brute", 40, 1),
                         strike("rookie", "brute", 60, 2),
                         strike("brute", "rookie", 25, 4),
                         "REPORT sort=score", "EXIT"])
    add("04_func_guard_layers", "functional",
        "Hold and dodge stances alter and consume damage.",
        arena(3, 300) + [spawn("boxer", 19), spawn("wall", 10, 300),
                         "GUARD id=wall mode=hold", strike("boxer", "wall", 40, 2),
                         strike("boxer", "wall", 40, 2),
                         "GUARD id=wall mode=dodge", strike("boxer", "wall", 40, 2),
                         "GUARD id=wall mode=none", strike("boxer", "wall", 60, 3),
                         "REPORT id=wall", "EXIT"])
    add("05_func_special_meter", "functional",
        "Meter charges over five strikes and powers a finisher.",
        arena(3, 500, 3) + [spawn("ninja", 10), spawn("tank", 5, 500),
                            *[strike("ninja", "tank", 1, 2) for _ in range(5)],
                            "SPECIAL attacker=ninja target=tank",
                            "SPECIAL attacker=ninja target=tank",
                            "REPORT sort=score", "EXIT"])
    add("06_func_report_filters", "functional",
        "Leaderboard sorting, active filtering and result limits.",
        arena(3, 80) + [spawn("alpha", 11), spawn("beta", 9), spawn("gamma", 13),
                        spawn("delta", 7),
                        strike("gamma", "beta", 35, 4), strike("alpha", "beta", 14, 2),
                        strike("delta", "alpha", 50, 5),
                        "REPORT scope=active sort=score limit=2",
                        "REPORT sort=hp limit=1", "REPORT scope=ko", "EXIT"])
    add("07_func_rollback_chain", "functional",
        "Three committed attacks followed by nested undo restoration.",
        arena(3, 200) + [spawn("a", 12), spawn("b", 12), spawn("c", 9),
                         strike("a", "b", 22, 2), strike("b", "c", 18, 3),
                         "GUARD id=c mode=hold", strike("a", "c", 25, 1),
                         "REPORT sort=score", "UNDO steps=2", "REPORT sort=id",
                         strike("c", "a", 16, 1), "UNDO steps=1", "REPORT", "EXIT"])
    add("08_func_leaderboard_ties", "functional",
        "Equal scores resolve by fighter identifier.",
        arena(2, 250) + [spawn("zeta", 10), spawn("eta", 10),
                         spawn("theta", 10), spawn("iota", 10),
                         strike("zeta", "eta", 10, 1), strike("eta", "zeta", 10, 1),
                         strike("iota", "theta", 10, 1), strike("theta", "iota", 10, 1),
                         "REPORT sort=score limit=4", "REPORT sort=hp", "EXIT"])
    add("09_func_combo_threshold", "functional",
        "Combo alerts respect the configured inclusive threshold.",
        arena(2, 300, 3) + [spawn("p", 15), spawn("q", 5, 300),
                            strike("p", "q", 12, 2), strike("p", "q", 12, 3),
                            strike("p", "q", 12, 5), "REPORT id=p", "EXIT"])
    add("10_func_knockout_state", "functional",
        "A zero-HP target becomes KO and is excluded from active play.",
        arena(2, 10, 2) + [spawn("closer", 8), spawn("glass", 2, 10),
                           strike("closer", "glass", 100, 5),
                           strike("closer", "glass", 1, 1),
                           "REPORT scope=ko", "REPORT scope=active", "EXIT"])


def boundary_cases():
    add("11_edge_empty", "boundary",
        "Empty arena reports, filters and limits remain total.",
        arena(1, 50) + ["REPORT", "REPORT scope=active", "REPORT scope=ko",
                        "REPORT sort=score limit=1", "EXIT"])
    add("12_edge_thresholds", "boundary",
        "Minimum and maximum combos, zero power and guard boundaries.",
        arena(1, 10, 5) + [spawn("low", 1), spawn("edge", 1, 10),
                           strike("low", "edge", 0, 1),
                           "GUARD id=edge mode=hold", strike("low", "edge", 10, 1),
                           "GUARD id=edge mode=dodge", strike("low", "edge", 10, 5),
                           strike("low", "edge", 200, 5),
                           "REPORT scope=ko", "EXIT"])
    add("13_edge_zero_neg_extremes", "boundary",
        "Negative and out-of-range scalars fail then valid zero survives.",
        arena(1, 10, 1) + [spawn("zero", 1, 10),
                           strike("zero", "zero", -1, 1),
                           strike("zero", "zero", 0, 0),
                           strike("zero", "zero", 201, 1),
                           "SPAWN id=zero atk=1 hp=0",
                           "SPAWN id=zero atk=0 hp=10",
                           "GUARD id=zero mode=block",
                           "UNDO steps=0", "REPORT limit=0",
                           "REPORT id=zero", "EXIT"])
    add("14_edge_single_and_ties", "boundary",
        "A lone fighter, self-target rejection and repeated rolls.",
        arena(1, 100) + [spawn("solo", 7),
                         strike("solo", "solo", 5, 1),
                         "GUARD id=solo mode=hold",
                         "UNDO steps=2", "UNDO steps=1",
                         "REPORT sort=score", "REPORT sort=id limit=1", "EXIT"])


def control_cases():
    add("15_cf_early_exits", "control_flow",
        "Exit guards stop the loop and reject trailing arguments.",
        arena() + [spawn("one", 2), "QUIT now", "REPORT", "EXIT",
                   "SPAWN id=ignored atk=1", "STRIKE attacker=one target=one power=1 combo=1"])
    lines = arena(5, 300, 2) + [spawn("loop_a", 5), spawn("loop_b", 4), spawn("loop_c", 3)]
    for index in range(9):
        target = ("loop_b", "loop_c", "loop_a")[index % 3]
        attacker = ("loop_a", "loop_b", "loop_c")[(index + 1) % 3]
        if index % 4 == 0:
            lines.append("")
        if index % 3 == 1:
            lines.append("# alternating stance")
            lines.append(f"GUARD id={target} mode={'hold' if index % 2 else 'dodge'}")
        elif index % 3 == 2:
            lines.append("REPORT sort=hp limit=2")
        else:
            lines.append(strike(attacker, target, 3 + index, 1 + index % 3))
    lines += ["UNDO steps=3", "REPORT scope=active", "EXIT"]
    add("16_cf_loop_continue_break", "control_flow",
        "Ignored blanks/comments, alternating branches and a bounded loop.", lines)


def error_cases():
    add("17_err_syntax_args", "error_handling",
        "Syntax, type, missing-key and duplicate argument failures recover.",
        ["REPORT", "INIT rounds=0 maxhp=100 combo=2", "INIT rounds=3 maxhp=100 combo=2",
         "BOGUS flag=1", "SPAWN id=bad! atk=1", "SPAWN id=f1 atk=abc",
         "SPAWN id=f1", "SPAWN id=f1 atk=1 extra=2", "SPAWN id=f1 id=f2 atk=3",
         "STRIKE attacker=f1 target=f1 power=1 pulse=2",
         "SPAWN id=f1 atk=9", "REPORT id=f1", "EXIT trailing"])
    add("18_err_domain_recovery", "error_handling",
        "Duplicate, missing IDs, meter and undo guards followed by recovery.",
        arena(2, 100) + [spawn("hero", 10), spawn("rival", 8),
                         "SPAWN id=hero atk=10", "STRIKE attacker=hero target=ghost power=5 combo=1",
                         "GUARD id=ghost mode=hold", "SPECIAL attacker=hero target=rival",
                         "UNDO steps=99", "REPORT id=ghost",
                         strike("hero", "rival", 15, 2),
                         "GUARD id=rival mode=dodge", "REPORT sort=score",
                         "UNDO steps=1", "REPORT id=rival", "EXIT"])


def stress_cases():
    ids = [f"f{i}" for i in range(1, 17)]
    lines = arena(8, 500, 2)
    for index, fid in enumerate(ids):
        lines.append(spawn(fid, 5 + index, 500))
    for index in range(520):
        attacker = ids[index % 16]
        target = ids[(index * 5 + 3) % 16]
        if attacker == target:
            target = ids[(index + 1) % 16]
        if index % 11 == 0:
            lines.append(f"GUARD id={target} mode={'hold' if index % 2 else 'dodge'}")
        lines.append(strike(attacker, target, 1 + RNG.randrange(6), 1 + RNG.randrange(5)))
        if index % 37 == 0:
            lines.append("REPORT scope=active sort=score limit=3")
        if index % 53 == 0:
            lines.append("UNDO steps=2")
    lines += ["REPORT scope=ko sort=score limit=5", "REPORT sort=hp limit=4", "EXIT"]
    add("19_stress_scale", "stress",
        "Sixteen fighters and more than five hundred deterministic combat steps.", lines)
    churn = arena(6, 40, 2)
    roster = [f"c{i}" for i in range(12)]
    for index in range(90):
        attacker = roster[index % 12]
        target = roster[(index + 5) % 12]
        churn.append(spawn(attacker, 3 + index % 9, 40))
        churn.append(strike(attacker, target, 2 + index % 18, 1 + index % 5))
        churn.append(f"GUARD id={target} mode={'hold' if index % 2 else 'dodge'}")
        if index % 4 == 1:
            churn.append(f"SPECIAL attacker={attacker} target={target}")
        if index % 7 == 0:
            churn.append("UNDO steps=3")
        elif index % 5 == 0:
            churn.append("UNDO steps=1")
        churn.append("REPORT scope=active sort=score limit=2")
    churn += ["REPORT", "REPORT scope=ko", "EXIT"]
    add("20_stress_adversarial_churn", "stress",
        "Interleaved spawn, strike, guard, special, rollback and report cycles.", churn)


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p450_street_brawler",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": RECORDS,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(RECORDS)} cases")


if __name__ == "__main__":
    main()
