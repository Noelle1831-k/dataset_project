"""Deterministic 20-case semantic test corpus for the Monster Hunter engine."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, description, lines):
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "description": description,
            "lines": list(lines),
        }
    )


def blank_case(case_id, tag, description, commands):
    add(case_id, tag, description, commands + [""])


blank_case(
    "01_smoke_basic",
    "smoke",
    "Register one hunter, win a hunt and inspect the report.",
    [
        "REGISTER id=H1 weapon=bone armor=leather rank=0",
        "HUNT id=H1 monster=M001 tactic=strike",
        "REPORT id=H1",
        "EXIT",
    ],
)

blank_case(
    "02_smoke_workflow",
    "smoke",
    "Roster, craft, two hunts, target filter and leaderboard.",
    [
        "REGISTER id=H1 weapon=iron armor=chain rank=1",
        "REGISTER id=H2 weapon=steel armor=leather rank=0",
        "CRAFT id=H1 slot=weapon tier=3",
        "HUNT id=H1 monster=M002 tactic=trap",
        "HUNT id=H1 monster=M003 tactic=ambush",
        "FILTER zone=forest sort=threat",
        "LEADERBOARD top=2",
        "REPORT",
        "EXIT",
    ],
)

blank_case(
    "03_func_register_hunt",
    "functional",
    "All three tactics and both deterministic battle outcomes.",
    [
        "REGISTER id=H1 weapon=bone armor=leather rank=0",
        "REGISTER id=H2 weapon=iron armor=chain rank=0",
        "REGISTER id=H3 weapon=steel armor=plate rank=0",
        "HUNT id=H1 monster=M001 tactic=strike",
        "HUNT id=H2 monster=M002 tactic=trap",
        "HUNT id=H3 monster=M004 tactic=ambush",
        "REPORT",
        "EXIT",
    ],
)

blank_case(
    "04_func_craft_rollback",
    "functional",
    "Craft and hunt then replay one and two snapshot steps.",
    [
        "REGISTER id=H1 weapon=bone armor=leather rank=0",
        "CRAFT id=H1 slot=armor tier=2",
        "HUNT id=H1 monster=M001 tactic=ambush",
        "CRAFT id=H1 slot=weapon tier=2",
        "ROLLBACK id=H1 steps=1",
        "REPORT id=H1",
        "ROLLBACK id=H1 steps=2",
        "REPORT id=H1",
        "EXIT",
    ],
)

blank_case(
    "05_func_filter_sort",
    "functional",
    "Every filter sort mode, limits, zones and min-threat boundaries.",
    [
        "FILTER",
        "FILTER zone=desert sort=threat limit=2",
        "FILTER sort=reward limit=3",
        "FILTER zone=volcano min_threat=211",
        "FILTER min_threat=0 limit=10",
        "FILTER zone=forest sort=reward",
        "FILTER sort=id limit=1",
        "EXIT",
    ],
)

blank_case(
    "06_func_leaderboard_ties",
    "functional",
    "Leaderboard tie-breaks by hunts then ascending id.",
    [
        "REGISTER id=H1 weapon=bone armor=leather rank=0",
        "REGISTER id=H2 weapon=iron armor=leather rank=0",
        "REGISTER id=H3 weapon=bone armor=chain rank=0",
        "HUNT id=H1 monster=M001 tactic=strike",
        "HUNT id=H2 monster=M001 tactic=strike",
        "HUNT id=H3 monster=M001 tactic=strike",
        "LEADERBOARD",
        "LEADERBOARD top=2",
        "HUNT id=H2 monster=M002 tactic=trap",
        "LEADERBOARD top=3",
        "EXIT",
    ],
)

blank_case(
    "07_func_report_metrics",
    "functional",
    "Global and per-hunter mean, median, p90 and outlier rollups.",
    [
        "REGISTER id=H1 weapon=bone armor=leather rank=0",
        "REGISTER id=H2 weapon=bone armor=leather rank=0",
        "HUNT id=H1 monster=M001 tactic=strike",
        "HUNT id=H1 monster=M002 tactic=strike",
        "HUNT id=H1 monster=M001 tactic=trap",
        "HUNT id=H1 monster=M003 tactic=strike",
        "HUNT id=H2 monster=M005 tactic=strike",
        "HUNT id=H2 monster=M006 tactic=strike",
        "REPORT",
        "REPORT id=H1",
        "REPORT id=MISSING",
        "REPORT",
        "EXIT",
    ],
)

blank_case(
    "08_func_rank_promotion",
    "functional",
    "Third hunt promotion, rank cap, and rank replay restoration.",
    [
        "REGISTER id=H1 weapon=bone armor=leather rank=4",
        "HUNT id=H1 monster=M001 tactic=strike",
        "HUNT id=H1 monster=M001 tactic=trap",
        "HUNT id=H1 monster=M001 tactic=ambush",
        "HUNT id=H1 monster=M001 tactic=strike",
        "REPORT id=H1",
        "ROLLBACK id=H1 steps=1",
        "REPORT id=H1",
        "ROLLBACK id=H1 steps=3",
        "REPORT id=H1",
        "EXIT",
    ],
)

blank_case(
    "09_func_cross_command",
    "functional",
    "Craft, hunt, query, replay and query again across shared state.",
    [
        "REGISTER id=A1 weapon=iron armor=chain rank=2",
        "REGISTER id=B2 weapon=steel armor=plate rank=1",
        "CRAFT id=A1 slot=weapon tier=4",
        "HUNT id=A1 monster=M003 tactic=trap",
        "HUNT id=B2 monster=M005 tactic=ambush",
        "FILTER sort=threat limit=2",
        "LEADERBOARD top=2",
        "REPORT",
        "ROLLBACK id=A1 steps=1",
        "LEADERBOARD top=2",
        "REPORT",
        "EXIT",
    ],
)

blank_case(
    "10_func_rollback_chain",
    "functional",
    "Interleaved journals retain another hunter's history during replay.",
    [
        "REGISTER id=H1 weapon=bone armor=leather rank=0",
        "REGISTER id=H2 weapon=iron armor=chain rank=0",
        "HUNT id=H1 monster=M001 tactic=strike",
        "HUNT id=H2 monster=M002 tactic=trap",
        "CRAFT id=H1 slot=weapon tier=2",
        "CRAFT id=H2 slot=armor tier=3",
        "HUNT id=H1 monster=M002 tactic=strike",
        "HUNT id=H2 monster=M003 tactic=trap",
        "REPORT",
        "ROLLBACK id=H1 steps=2",
        "REPORT id=H1",
        "REPORT id=H2",
        "HUNT id=H1 monster=M001 tactic=ambush",
        "ROLLBACK id=H2 steps=2",
        "REPORT",
        "LEADERBOARD top=2",
        "EXIT",
    ],
)

blank_case(
    "11_edge_empty",
    "boundary",
    "Empty registry queries plus blank and comment lines.",
    [
        "",
        "# no entities yet",
        "FILTER",
        "LEADERBOARD",
        "REPORT",
        "FILTER min_threat=1000",
        "QUIT",
    ],
)

blank_case(
    "12_edge_thresholds",
    "boundary",
    "Exact >= battle thresholds, min-threat inclusion, tier and coin edges.",
    [
        "REGISTER id=H1 weapon=iron armor=leather rank=2",
        "REGISTER id=H2 weapon=iron armor=leather rank=3",
        "HUNT id=H1 monster=M003 tactic=ambush",
        "HUNT id=H2 monster=M003 tactic=ambush",
        "FILTER min_threat=40",
        "FILTER min_threat=41",
        "FILTER min_threat=75",
        "FILTER min_threat=76",
        "REGISTER id=H3 weapon=bone armor=leather rank=0",
        "CRAFT id=H3 slot=weapon tier=2",
        "CRAFT id=H3 slot=weapon tier=3",
        "CRAFT id=H3 slot=armor tier=2",
        "CRAFT id=H2 slot=weapon tier=3",
        "LEADERBOARD top=1",
        "EXIT",
    ],
)

blank_case(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Zero and negative bounds, oversized integers, and missing entities.",
    [
        "REGISTER id=H1 weapon=bone armor=leather rank=-1",
        "REGISTER id=H1 weapon=bone armor=leather rank=1000000001",
        "REGISTER id=H1 weapon=bone armor=leather rank=0",
        "ROLLBACK id=H1 steps=0",
        "LEADERBOARD top=0",
        "LEADERBOARD top=11",
        "FILTER min_threat=-1",
        "FILTER limit=0",
        "HUNT id=H1 monster=M999 tactic=strike",
        "REPORT id=NOPE",
        "FILTER min_threat=270",
        "LEADERBOARD top=1",
        "EXIT",
    ],
)

blank_case(
    "14_edge_single_and_ties",
    "boundary",
    "Single-entry limits, equal score/hunt ties, and top truncation.",
    [
        "REGISTER id=H1 weapon=bone armor=leather rank=0",
        "REGISTER id=H2 weapon=iron armor=leather rank=0",
        "REGISTER id=H3 weapon=bone armor=chain rank=0",
        "HUNT id=H1 monster=M001 tactic=strike",
        "HUNT id=H2 monster=M001 tactic=strike",
        "HUNT id=H3 monster=M001 tactic=strike",
        "LEADERBOARD top=1",
        "LEADERBOARD top=10",
        "HUNT id=H2 monster=M002 tactic=trap",
        "LEADERBOARD top=2",
        "REPORT",
        "EXIT",
    ],
)

blank_case(
    "15_cf_early_exits",
    "control_flow",
    "Invalid EXIT attribute is recoverable, then a clean EXIT stops input.",
    [
        "",
        "EXIT noise=1",
        "REPORT",
        "LEADERBOARD top=2",
        "EXIT",
        "REGISTER id=LATE weapon=bone armor=leather rank=0",
        "REPORT",
    ],
)

blank_case(
    "16_cf_loop_continue_break",
    "control_flow",
    "Alternating valid and invalid lines, comments, blanks, and EOF break.",
    [
        "",
        "REGISTER id=H1 weapon=steel armor=plate rank=1",
        "# alternating guards",
        "HUNT id=H1 monster=M004 tactic=ambush",
        "HUNT id=H1 monster=M004 tactic=slash",
        "CRAFT id=H1 slot=armor tier=2",
        "CRAFT id=H1 slot=armor tier=4",
        "",
        "FILTER zone=desert sort=reward limit=2",
        "REPORT",
        "LEADERBOARD top=1",
        "HUNT id=H1 monster=M003 tactic=trap",
        "REPORT id=H1",
    ],
)

blank_case(
    "17_err_syntax_args",
    "error_handling",
    "Bad token grammar, types, duplicate keys, unknown command, then recovery.",
    [
        "lowercase",
        "REGISTER id=H1 weapon=iron armor=leather rank=0 extra=x",
        "REGISTER id=H1 weapon=iron armor=leather rank=oops",
        "REGISTER id=H1 weapon=iron armor=leather rank=0 rank=1",
        "REGISTER id=H1 weapon=iron armor=leather",
        "REGISTER id=H1 weapon=iron armor=leather rank=0",
        "HUNT id=H1",
        "HUNT id=H1 monster=M001 tactic=slash",
        "HUNT id=H1 monster=M001 tactic=strike extra=1",
        "EXIT noise=1",
        "REPORT",
        "QUIT",
    ],
)

blank_case(
    "18_err_domain_recovery",
    "error_handling",
    "Duplicate, missing, tier, coin and history failures followed by valid state.",
    [
        "REGISTER id=H1 weapon=bone armor=leather rank=0",
        "REGISTER id=H1 weapon=iron armor=chain rank=1",
        "HUNT id=NOPE monster=M001 tactic=strike",
        "HUNT id=H1 monster=M999 tactic=strike",
        "CRAFT id=NOPE slot=weapon tier=2",
        "CRAFT id=H1 slot=weapon tier=1",
        "CRAFT id=H1 slot=weapon tier=6",
        "CRAFT id=H1 slot=weapon tier=5",
        "ROLLBACK id=H1 steps=1",
        "HUNT id=H1 monster=M001 tactic=strike",
        "ROLLBACK id=H1 steps=1",
        "CRAFT id=H1 slot=weapon tier=2",
        "HUNT id=H1 monster=M002 tactic=ambush",
        "REPORT id=H1",
        "EXIT",
    ],
)

hunters = [f"H{index:02d}" for index in range(1, 61)]
weapons = ["bone", "iron", "steel", "crystal", "dragon"]
armors = ["leather", "chain", "plate", "rune", "mythic"]
tactics = ["strike", "trap", "ambush"]
monsters = [f"M{index:03d}" for index in range(1, 7)]

scale = []
for hunter_id in hunters:
    scale.append(
        f"REGISTER id={hunter_id} weapon={RNG.choice(weapons)} "
        f"armor={RNG.choice(armors)} rank={RNG.randrange(0, 6)}"
    )
for _ in range(538):
    roll = RNG.randrange(100)
    hunter_id = RNG.choice(hunters)
    if roll < 45:
        scale.append(
            f"HUNT id={hunter_id} monster={RNG.choice(monsters)} "
            f"tactic={RNG.choice(tactics)}"
        )
    elif roll < 55:
        slot = RNG.choice(["weapon", "armor"])
        scale.append(f"CRAFT id={hunter_id} slot={slot} tier={RNG.randrange(1, 6)}")
    elif roll < 65:
        scale.append(f"ROLLBACK id={hunter_id} steps={RNG.randrange(1, 4)}")
    elif roll < 75:
        zone = RNG.choice(["forest", "desert", "volcano"])
        scale.append(
            f"FILTER zone={zone} min_threat={RNG.randrange(0, 250)} "
            f"sort={RNG.choice(['threat', 'reward', 'id'])} limit={RNG.randrange(1, 7)}"
        )
    elif roll < 85:
        scale.append(f"LEADERBOARD top={RNG.randrange(1, 11)}")
    else:
        scale.append(f"REPORT id={hunter_id}")
scale.extend(["REPORT", "EXIT"])
blank_case("19_stress_scale", "stress", "600-command deterministic scale run.", scale)

churn = []
churners = [f"C{index:02d}" for index in range(1, 15)]
for hunter_id in churners:
    churn.append(
        f"REGISTER id={hunter_id} weapon={RNG.choice(weapons)} "
        f"armor={RNG.choice(armors)} rank={RNG.randrange(0, 6)}"
    )
next_hunter = 15
for index in range(584):
    roll = RNG.randrange(100)
    hunter_id = RNG.choice(churners)
    if roll < 8 and next_hunter < 90:
        new_id = f"C{next_hunter:02d}"
        next_hunter += 1
        churn.append(
            f"REGISTER id={new_id} weapon={RNG.choice(weapons)} "
            f"armor={RNG.choice(armors)} rank={RNG.randrange(0, 6)}"
        )
        churners.append(new_id)
    elif roll < 40:
        churn.append(
            f"HUNT id={hunter_id} monster={RNG.choice(monsters)} "
            f"tactic={RNG.choice(tactics)}"
        )
    elif roll < 52:
        churn.append(
            f"CRAFT id={hunter_id} slot={RNG.choice(['weapon', 'armor'])} "
            f"tier={RNG.randrange(1, 6)}"
        )
    elif roll < 66:
        churn.append(f"ROLLBACK id={hunter_id} steps={RNG.randrange(1, 4)}")
    elif roll < 76:
        churn.append(f"REPORT id={hunter_id}")
    elif roll < 86:
        churn.append(
            f"FILTER sort={RNG.choice(['threat', 'reward', 'id'])} "
            f"limit={RNG.randrange(1, 7)}"
        )
    else:
        churn.append(f"LEADERBOARD top={RNG.randrange(1, 11)}")
churn.extend(["REPORT", "EXIT"])
blank_case("20_stress_adversarial_churn", "stress", "600-command interleaved churn run.", churn)


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    entries = []
    for case in CASES:
        in_path = CASES_DIR / f"{case['id']}.in"
        out_path = CASES_DIR / f"{case['id']}.out"
        in_path.write_text("\n".join(case["lines"]) + "\n", encoding="utf-8")
        out_path.write_text("", encoding="utf-8")
        entries.append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": f"cases/{case['id']}.in",
                "out_file": f"cases/{case['id']}.out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p300_monster_hunter",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print(f"generated {len(entries)} cases with seed 7777")


if __name__ == "__main__":
    main()
