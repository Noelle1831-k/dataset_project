"""Deterministic case generator for the character development planner."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
TASK_ID = "p048_character_development_planner"
ROLES = ["warrior", "mage", "rogue", "cleric", "ranger"]
PATHS = ["bulwark", "arcana", "hybrid"]
METRICS = ["power", "attr", "skill", "level"]
CASES = []


def add(case_id, tag, lines, description):
    """Register one case body before the files are flushed to disk."""
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "lines": lines,
            "description": description,
        }
    )


def reg(cid, name, role, lvl, xp, attr, skill):
    return (
        f"REGISTER ID={cid} NAME={name} ROLE={role} LVL={lvl} XP={xp} "
        f"ATTR={attr} SKILL={skill}"
    )


def build_smoke():
    add(
        "01_smoke_basic",
        "smoke",
        [
            reg("c01", "Aria", "warrior", 12, 340, 48, 30),
            "INVEST ID=c01 STAT=attr PTS=6",
            "REPORT ID=c01",
            "EXIT",
        ],
        "Single registration, one attribute investment and a character report.",
    )
    add(
        "02_smoke_workflow",
        "smoke",
        [
            reg("a1", "Bram", "mage", 5, 120, 10, 30),
            reg("b2", "Cyra", "rogue", 9, 0, 22, 18),
            "INVEST ID=a1 STAT=skill PTS=4",
            "PLAN ID=a1 PATH=arcana STEPS=2",
            "LEADERBOARD METRIC=power K=2",
            "ROLLBACK ID=a1",
            "REPORT",
            "QUIT",
        ],
        "Two-character workflow covering invest, plan, rank and rollback.",
    )


def build_functional():
    add(
        "03_func_roles",
        "functional",
        [
            reg("w1", "Torvald", "warrior", 1, 0, 10, 0),
            reg("m1", "Selene", "mage", 20, 500, 12, 40),
            reg("r1", "Pip", "rogue", 33, 2750, 30, 22),
            reg("c1", "Odo", "cleric", 44, 9100, 18, 18),
            reg("g1", "Fenn", "ranger", 60, 100000, 300, 300),
            "REPORT",
        ],
        "Every role table row plus the global roster rollup.",
    )
    add(
        "04_func_invest_series",
        "functional",
        [
            reg("i1", "Mira", "cleric", 10, 640, 12, 8),
            "INVEST ID=i1 STAT=attr PTS=3",
            "INVEST ID=i1 STAT=skill PTS=5",
            "INVEST ID=i1 STAT=attr PTS=7",
            "INVEST ID=i1 STAT=skill PTS=2",
            "REPORT ID=i1",
        ],
        "Alternating attribute/skill investments drain the pool in order.",
    )
    add(
        "05_func_plan_paths",
        "functional",
        [
            reg("p1", "Boran", "warrior", 7, 90, 20, 10),
            reg("p2", "Ilex", "mage", 7, 90, 20, 10),
            reg("p3", "Vane", "ranger", 7, 90, 20, 10),
            "PLAN ID=p1 PATH=bulwark STEPS=1",
            "PLAN ID=p2 PATH=arcana STEPS=3",
            "PLAN ID=p3 PATH=hybrid STEPS=6",
        ],
        "All three plan paths across different step counts.",
    )
    add(
        "06_func_rollback_chain",
        "functional",
        [
            reg("r9", "Kesh", "rogue", 15, 1200, 25, 25),
            "INVEST ID=r9 STAT=attr PTS=4",
            "INVEST ID=r9 STAT=attr PTS=6",
            "INVEST ID=r9 STAT=skill PTS=8",
            "INVEST ID=r9 STAT=skill PTS=2",
            "ROLLBACK ID=r9",
            "ROLLBACK ID=r9",
            "REPORT ID=r9",
            "INVEST ID=r9 STAT=attr PTS=9",
            "ROLLBACK ID=r9",
            "ROLLBACK ID=r9",
            "REPORT ID=r9",
        ],
        "LIFO rollback chain interleaved with fresh investments.",
    )
    add(
        "07_func_filter_matrix",
        "functional",
        [
            reg("f1", "Ann", "warrior", 5, 0, 10, 10),
            reg("f2", "Bex", "warrior", 25, 4000, 40, 20),
            reg("f3", "Cid", "mage", 25, 9000, 60, 60),
            reg("f4", "Dot", "rogue", 50, 20000, 80, 40),
            "FILTER",
            "FILTER ROLE=warrior",
            "FILTER ROLE=mage MINLVL=10",
            "FILTER MINLVL=20 MAXLVL=26",
            "FILTER MINPOWER=100",
            "FILTER ROLE=cleric",
        ],
        "Filter combinations over role, level window and power floor.",
    )
    add(
        "08_func_leaderboard_metrics",
        "functional",
        [
            reg("t1", "Alf", "warrior", 30, 0, 60, 10),
            reg("t2", "Gil", "mage", 20, 5000, 10, 60),
            reg("t3", "Hux", "rogue", 40, 100, 40, 40),
            "LEADERBOARD METRIC=power K=3",
            "LEADERBOARD METRIC=attr K=2",
            "LEADERBOARD METRIC=skill",
            "LEADERBOARD METRIC=level K=20",
        ],
        "Leaderboard over all four metrics with tie-broken ids.",
    )
    add(
        "09_func_report_roster",
        "functional",
        [
            reg("q1", "Nyx", "mage", 12, 300, 14, 44),
            reg("q2", "Rook", "warrior", 12, 300, 44, 14),
            reg("q3", "Sable", "rogue", 3, 0, 9, 9),
            "INVEST ID=q3 STAT=attr PTS=5",
            "REPORT",
            "REPORT ID=q1",
        ],
        "Global rollup ordering by role alongside a character detail view.",
    )
    add(
        "10_func_cross_command",
        "functional",
        [
            reg("x1", "Uma", "ranger", 18, 2400, 33, 21),
            "INVEST ID=x1 STAT=skill PTS=9",
            "PLAN ID=x1 PATH=bulwark STEPS=4",
            "FILTER ROLE=ranger MINPOWER=30",
            "LEADERBOARD METRIC=power K=1",
            "ROLLBACK ID=x1",
            "REPORT ID=x1",
            "FILTER MINLVL=18 MAXLVL=18",
        ],
        "Cross-command state sharing: plan reads the same pool that invest drains.",
    )


def build_boundary():
    add(
        "11_edge_empty",
        "boundary",
        [
            "",
            "   ",
            "\t",
            "REPORT",
            "FILTER",
            "LEADERBOARD METRIC=power",
            "REPORT",
            "EXIT",
        ],
        "Blank lines plus empty-roster report, filter and leaderboard.",
    )
    exact = [
        (29, 1700), (30, 1800), (59, 4700), (60, 4800),
        (99, 8700), (100, 8800), (149, 13700), (150, 13800),
    ]
    lines = [reg(f"t{i}", f"T{i}", "warrior", 1, xp, 10, 0)
             for i, (power, xp) in enumerate(exact)]
    lines += [
        "REPORT ID=t0",
        "REPORT ID=t1",
        "REPORT ID=t7",
        "LEADERBOARD METRIC=power K=8",
    ]
    lines.append("REGISTER ID=pool NAME=Pool ROLE=warrior LVL=1 XP=0 ATTR=0 SKILL=0")
    lines.append("INVEST ID=pool STAT=attr PTS=10")
    lines.append("INVEST ID=pool STAT=attr PTS=1")
    lines.append("FILTER MINLVL=1 MAXLVL=1")
    lines.append("FILTER MINLVL=5 MAXLVL=4")
    lines.append("EXIT")
    add(
        "12_edge_thresholds",
        "boundary",
        lines,
        "Exact tier boundaries at 29/30/59/60/99/100/149/150 and pool edges.",
    )
    add(
        "13_edge_zero_neg_extremes",
        "boundary",
        [
            reg("z0", "Zero", "warrior", 1, 0, 0, 0),
            reg("z9", "Maxed", "mage", 60, 100000, 300, 300),
            reg("z3", "Neg", "rogue", 0, -5, -1, 3),
            "INVEST ID=z0 STAT=attr PTS=0",
            "INVEST ID=z0 STAT=attr PTS=-4",
            "INVEST ID=z9 STAT=skill PTS=9999999999999",
            "REPORT ID=z0",
            "REPORT ID=z9",
            "INVEST ID=z0 STAT=attr PTS=10",
            "REPORT ID=z0",
            "EXIT",
        ],
        "Zero attributes, maximum character, and negative/overflowing integers.",
    )
    add(
        "14_edge_single_and_ties",
        "boundary",
        [
            reg("solo", "Solo", "cleric", 1, 0, 3, 3),
            "LEADERBOARD METRIC=power K=20",
            "FILTER",
            "REPORT",
            reg("tie1", "Tie", "warrior", 10, 1000, 20, 20),
            reg("tie2", "Tie", "mage", 10, 1000, 20, 20),
            reg("tie3", "Tie", "rogue", 10, 1000, 20, 20),
            "LEADERBOARD METRIC=power K=2",
            "LEADERBOARD METRIC=attr K=20",
            "EXIT",
        ],
        "Single-row case followed by deliberately tied power values.",
    )


def build_control_flow():
    add(
        "15_cf_early_exits",
        "control_flow",
        [
            reg("e1", "Early", "warrior", 2, 0, 5, 5),
            "INVEST ID=e1 STAT=attr PTS=5",
            "EXIT",
            reg("e2", "Late", "mage", 2, 0, 5, 5),
            "REPORT",
        ],
        "EXIT short-circuits the remaining script lines.",
    )
    lines = []
    for step in range(6):
        if step % 3 == 0:
            lines.append("")
        lines.append(f"INVEST ID=cf STAT={'attr' if step % 2 == 0 else 'skill'} PTS={step + 1}")
        if step == 2:
            lines.append("INVEST ID=cf STAT=attr PTS=500")
        if step == 4:
            lines.append("ROLLBACK ID=cf")
    lines = [reg("cf", "Loop", "ranger", 40, 7000, 20, 20)] + lines
    lines += [
        "INVEST ID=cf STAT=attr PTS=500",
        "FILTER MINPOWER=0 MAXLVL=60",
        "LEADERBOARD METRIC=level K=1",
        "REPORT ID=cf",
        "QUIT",
    ]
    add(
        "16_cf_loop_continue_break",
        "control_flow",
        lines,
        "Alternating guarded branches, failed steps and a rollback mid-loop.",
    )
    add(
        "17_cf_guard_clauses",
        "control_flow",
        [
            reg("g1", "Guard", "warrior", 1, 0, 0, 0),
            "LEADERBOARD METRIC=level K=1",
            "LEADERBOARD METRIC=level K=20",
            "FILTER ROLE=warrior MINPOWER=0",
            "FILTER ROLE=warrior MINPOWER=1000",
            "REPORT",
            "QUIT",
        ],
        "Short-circuit filters that match nothing still emit a clean header.",
    )


def build_errors():
    add(
        "18_err_syntax_args",
        "error_handling",
        [
            "NOPE",
            "REGISTER",
            "REGISTER ID=c1 NAME=Ok ROLE=warrior LVL=1 ATTR=1",
            "REGISTER ID=c1 NAME=Ok ROLE=warrior LVL=x ATTR=1 SKILL=1",
            "REGISTER ID=c1 NAME=Bad! ROLE=warrior LVL=1 ATTR=1 SKILL=1",
            "REGISTER ID=c1 NAME=Ok ROLE=warrior LVL=1 ATTR=1 SKILL=1 EXTRA=1",
            "REGISTER ID=c1 ID=c2 NAME=Ok ROLE=warrior LVL=1 ATTR=1 SKILL=1",
            "FILTER ROLE=warrior BARE",
            "FILTER ROLE=warrior ID=c1",
            "LEADERBOARD",
            "LEADERBOARD METRIC=wisdom",
            "PLAN ID=c1 PATH=bulwark STEPS=0",
            reg("ok1", "Happy", "warrior", 5, 0, 5, 5),
            "REPORT ID=ok1",
            "EXIT",
        ],
        "Bad syntax, missing args, malformed ints, bad enums, then recovery.",
    )
    add(
        "19_err_domain_recovery",
        "error_handling",
        [
            "INVEST ID=ghost STAT=attr PTS=3",
            "ROLLBACK ID=ghost",
            reg("d1", "Dune", "cleric", 3, 50, 4, 4),
            reg("d1", "Dune", "cleric", 3, 50, 4, 4),
            "ROLLBACK ID=d1",
            "INVEST ID=d1 STAT=attr PTS=99",
            "INVEST ID=d1 STAT=mana PTS=1",
            "INVEST ID=d1 STAT=attr PTS=14",
            "INVEST ID=d1 STAT=attr PTS=1",
            "ROLLBACK ID=d1",
            "ROLLBACK ID=d1",
            "REPORT ID=d1",
            "FILTER ROLE=cleric MINPOWER=0",
            "EXIT",
        ],
        "Unknown ids, duplicates, dry journals and pool exhaustion with recovery.",
    )


def build_stress(rng):
    ids = [f"s{i:03d}" for i in range(1, 41)]
    lines = []
    for index, cid in enumerate(ids):
        role = ROLES[index % len(ROLES)]
        lines.append(reg(
            cid,
            f"n{index}",
            role,
            1 + (index * 7) % 60,
            (index * 137) % 5000,
            (index * 3) % 120,
            (index * 5) % 90,
        ))
    while len(lines) < 620:
        pick = rng.randrange(7)
        cid = ids[rng.randrange(len(ids))]
        if pick == 0 or pick == 1:
            lines.append(f"INVEST ID={cid} STAT={'attr' if pick else 'skill'} PTS={1 + rng.randrange(5)}")
        elif pick == 2:
            lines.append(f"PLAN ID={cid} PATH={PATHS[rng.randrange(3)]} STEPS={1 + rng.randrange(6)}")
        elif pick == 3:
            lines.append(f"ROLLBACK ID={cid}")
        elif pick == 4:
            low = rng.randrange(1, 30)
            lines.append(f"FILTER ROLE={ROLES[rng.randrange(5)]} MINLVL={low} MAXLVL={low + rng.randrange(0, 20)} MINPOWER={rng.randrange(0, 60)}")
        elif pick == 5:
            lines.append(f"LEADERBOARD METRIC={METRICS[rng.randrange(4)]} K={1 + rng.randrange(20)}")
        else:
            lines.append("REPORT" if rng.randrange(3) == 0 else f"REPORT ID={cid}")
    lines.append("EXIT")
    add("20_stress_scale", "stress", lines,
        "40 seeded characters and 580 mixed operations for volume coverage.")


def build_churn(rng):
    lines = []
    for round_no in range(12):
        cid = f"k{round_no:02d}"
        role = ROLES[round_no % len(ROLES)]
        lines.append(reg(cid, f"C{round_no}", role, 1 + round_no * 4, round_no * 250, 8 + round_no, 8))
        for phase in range(4):
            stat = "attr" if (phase + round_no) % 2 == 0 else "skill"
            lines.append(f"INVEST ID={cid} STAT={stat} PTS={1 + (phase * round_no) % 5}")
            if phase == 1:
                lines.append(f"PLAN ID={cid} PATH={PATHS[(round_no + phase) % 3]} STEPS={1 + (phase + round_no) % 6}")
            if phase == 3:
                lines.append(f"ROLLBACK ID={cid}")
                lines.append(f"ROLLBACK ID={cid}")
        lines.append(f"ROLLBACK ID={cid}")
        lines.append("REPORT" if round_no % 3 == 0 else f"REPORT ID={cid}")
        lines.append(f"FILTER ROLE={role} MINPOWER={round_no * 3}")
        lines.append(f"LEADERBOARD METRIC={METRICS[round_no % 4]} K={1 + round_no % 8}")
    lines.append("EXIT")
    add("21_stress_churn", "stress", lines,
        "Repeated create/invest/plan/rollback cycles across the roster.")


def flush():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        in_name = f"cases/{case['id']}.in"
        out_name = f"cases/{case['id']}.out"
        with open(os.path.join(HERE, in_name), "w", encoding="utf-8") as handle:
            handle.write("\n".join(case["lines"]) + "\n")
        manifest["cases"].append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": in_name,
                "out_file": out_name,
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")


def main():
    rng = random.Random(7777)
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress(rng)
    build_churn(rng)
    flush()
    print(f"generated {len(CASES)} cases")


if __name__ == "__main__":
    main()
