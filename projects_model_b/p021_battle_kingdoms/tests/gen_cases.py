"""Deterministic semantic case generator for the Battle Kingdoms Model-B cohort."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 7777
rng = random.Random(SEED)


def block(*parts):
    """Flatten command fragments into one newline-terminated protocol stream."""
    lines = []
    for part in parts:
        if isinstance(part, (list, tuple)):
            lines.extend(part)
        else:
            lines.append(part)
    return "\n".join(lines) + "\n"


def kingdom(name, gold=999999, wood=999999, stone=999999):
    return f"INIT {name} {gold} {wood} {stone}"


def build(name, kind, count):
    return f"BUILD {name} {kind} {count}"


def recruit(name, unit, count):
    return f"RECRUIT {name} {unit} {count}"


def raid(atk, defense, terrain):
    return f"RAID {atk} {defense} {terrain}"


def inspect(name):
    return f"INSPECT {name}"


def report_filter(key, op, value):
    return f"REPORT FILTER {key} {op} {value}"


def stress_scale():
    commands = [kingdom(f"k{index:02d}") for index in range(12)]
    kinds = ["FARM", "MINE", "BARRACKS", "WALL"]
    units = ["SPEAR", "ARCHER", "KNIGHT"]
    terrains = ["PLAIN", "FOREST", "HILL", "FORTRESS"]
    for index in range(40):
        name = f"k{index % 12:02d}"
        if index % 3 == 0:
            commands.append(build(name, kinds[index % 4], 5 + index % 17))
        else:
            commands.append(recruit(name, units[index % 3], 40 + index * 3 % 180))
    for index in range(560):
        name = f"k{rng.randrange(12):02d}"
        mode = index % 10
        if mode < 4:
            commands.append(build(name, kinds[rng.randrange(4)], 1 + rng.randrange(8)))
        elif mode < 7:
            commands.append(recruit(name, units[rng.randrange(3)], 5 + rng.randrange(90)))
        elif mode == 7:
            foe = f"k{(int(name[1:]) + 1 + rng.randrange(11)) % 12:02d}"
            commands.append(raid(name, foe, terrains[rng.randrange(4)]))
        elif mode == 8:
            commands.append(inspect(name))
        else:
            commands.append(report_filter("POWER", "GE", rng.randrange(0, 5000)))
    commands.extend(["REPORT SUMMARY", "REPORT LEADERBOARD 7", "EXIT"])
    return block(commands)


def stress_churn():
    commands = [kingdom(f"c{index:02d}") for index in range(9)]
    kinds = ["FARM", "MINE", "BARRACKS", "WALL"]
    units = ["SPEAR", "ARCHER", "KNIGHT"]
    terrains = ["PLAIN", "FOREST", "HILL", "FORTRESS"]
    for index in range(40):
        name = f"c{index % 9:02d}"
        commands.append(build(name, kinds[index % 4], 2 + index % 9))
        commands.append(recruit(name, units[index % 3], 80 + index * 7 % 220))
    for index in range(500):
        name = f"c{rng.randrange(9):02d}"
        mode = index % 12
        if mode < 3:
            commands.append(build(name, kinds[rng.randrange(4)], 1 + rng.randrange(6)))
        elif mode < 6:
            commands.append(recruit(name, units[rng.randrange(3)], 10 + rng.randrange(120)))
        elif mode < 9:
            foe = f"c{(int(name[1:]) + 2 + rng.randrange(7)) % 9:02d}"
            commands.append(raid(name, foe, terrains[rng.randrange(4)]))
        elif mode == 9:
            commands.append(f"ROLLBACK {1 + rng.randrange(3)}")
        elif mode == 10:
            commands.append(inspect(name))
        else:
            commands.append("REPORT LEADERBOARD 4")
    commands.extend(["REPORT SUMMARY", "INSPECT ALL", "QUIT"])
    return block(commands)


CASES_DATA = [
    ("01_smoke_basic", "smoke", block(
        kingdom("alpha", 1000, 1000, 500), build("alpha", "FARM", 2),
        recruit("alpha", "SPEAR", 3), inspect("alpha"), "REPORT SUMMARY",
        "REPORT LEADERBOARD 2", "EXIT")),
    ("02_smoke_workflow", "smoke", block(
        kingdom("north", 6000, 6000, 4000), kingdom("south", 5000, 5000, 3000),
        build("north", "BARRACKS", 4), build("south", "WALL", 5),
        recruit("north", "KNIGHT", 40), recruit("south", "ARCHER", 30),
        raid("north", "south", "PLAIN"), "INSPECT ALL", "ROLLBACK 1",
        "REPORT SUMMARY", "QUIT")),
    ("03_func_init_registry", "functional", block(
        kingdom("Alpha_1", 700, 800, 900), kingdom("beta", 0, 0, 0),
        "INIT ALPHA_1 1 1 1", kingdom("gamma", 123, 456, 789),
        inspect("alpha_1"), inspect("gamma"), "INSPECT ALL", "REPORT SUMMARY", "EXIT")),
    ("04_func_build_costs", "functional", block(
        kingdom("builder"), build("builder", "FARM", 10), build("builder", "MINE", 5),
        build("builder", "BARRACKS", 2), build("builder", "WALL", 3),
        inspect("builder"), build("builder", "FARM", 50), inspect("builder"), "EXIT")),
    ("05_func_recruit_units", "functional", block(
        kingdom("host"), recruit("host", "SPEAR", 100), recruit("host", "ARCHER", 80),
        recruit("host", "KNIGHT", 60), inspect("host"),
        recruit("host", "SPEAR", 500), inspect("host"), "REPORT SUMMARY", "EXIT")),
    ("06_func_raid_terrains", "functional", block(
        kingdom("red"), kingdom("blue"), kingdom("green"),
        recruit("red", "KNIGHT", 300), recruit("blue", "ARCHER", 260),
        recruit("green", "SPEAR", 330), build("blue", "WALL", 30),
        raid("red", "blue", "PLAIN"), raid("blue", "red", "FOREST"),
        raid("green", "blue", "HILL"), raid("red", "green", "FORTRESS"),
        "INSPECT ALL", "REPORT SUMMARY", "EXIT")),
    ("07_func_rollback_chains", "functional", block(
        kingdom("keep"), build("keep", "FARM", 4), recruit("keep", "SPEAR", 25),
        kingdom("rival"), recruit("rival", "KNIGHT", 10), raid("keep", "rival", "HILL"),
        inspect("keep"), "ROLLBACK 1", inspect("keep"), "ROLLBACK 2",
        inspect("keep"), "REPORT SUMMARY", "ROLLBACK 1", inspect("keep"), "EXIT")),
    ("08_func_inspect_all", "functional", block(
        kingdom("zeta", 10, 20, 30), kingdom("alpha", 40, 50, 60),
        kingdom("mike", 70, 80, 90), build("alpha", "FARM", 3),
        build("mike", "WALL", 2), "INSPECT ALL", inspect("zeta"),
        "REPORT LEADERBOARD 10", "EXIT")),
    ("09_func_summary_metrics", "functional", block(
        kingdom("a", 100, 200, 300), kingdom("b", 1000, 900, 800),
        kingdom("c", 500, 500, 500), kingdom("d", 0, 0, 0),
        recruit("b", "KNIGHT", 50), build("c", "MINE", 6),
        "REPORT SUMMARY", "REPORT LEADERBOARD 2", "REPORT SUMMARY", "EXIT")),
    ("10_func_filter_predicates", "functional", block(
        kingdom("f1", 900, 100, 0), kingdom("f2", 100, 900, 0),
        kingdom("f3", 500, 500, 500), recruit("f1", "SPEAR", 20),
        recruit("f2", "KNIGHT", 15), report_filter("GOLD", "GE", 500),
        report_filter("POWER", "LT", 1000), report_filter("WOOD", "EQ", 900),
        report_filter("TROOPS", "GT", 0), report_filter("RAIDS", "LE", 10),
        "REPORT LEADERBOARD 3", "EXIT")),
    ("11_func_leaderboard_ties", "functional", block(
        kingdom("tie_a", 5000, 5000, 5000), kingdom("tie_b", 5000, 5000, 5000),
        kingdom("tie_c", 5000, 5000, 5000), kingdom("low", 0, 0, 0),
        "REPORT LEADERBOARD 1", "REPORT LEADERBOARD 4",
        build("tie_c", "WALL", 5), "REPORT LEADERBOARD 3", "EXIT")),
    ("12_func_domain_fallen", "functional", block(
        kingdom("warlord"), kingdom("hamlet", 300, 300, 300),
        recruit("warlord", "KNIGHT", 40), raid("warlord", "hamlet", "PLAIN"),
        inspect("hamlet"), raid("warlord", "hamlet", "HILL"),
        build("hamlet", "FARM", 1), "INSPECT ALL", "REPORT SUMMARY", "EXIT")),
    ("13_edge_empty", "boundary", block("", "", "EXIT")),
    ("14_edge_thresholds", "boundary", block(
        kingdom("e0", 0, 0, 0), kingdom("e1", 1, 1, 1), kingdom("e2", 2, 2, 2),
        kingdom("e3", 999999, 999999, 999999), kingdom("e4", 100, 100, 100),
        report_filter("GOLD", "EQ", 1), report_filter("GOLD", "LE", 100),
        report_filter("GOLD", "LT", 2), report_filter("GOLD", "GE", 999999),
        report_filter("GOLD", "GT", 100), "REPORT LEADERBOARD 0",
        "REPORT LEADERBOARD 1", "REPORT LEADERBOARD 5", "EXIT")),
    ("15_edge_zero_negative", "boundary", block(
        kingdom("zero", 0, 0, 0), build("zero", "FARM", 1),
        recruit("zero", "SPEAR", 1), "INIT neg -1 0 0", inspect("zero"),
        report_filter("POWER", "EQ", 0), "REPORT SUMMARY",
        "REPORT LEADERBOARD 1", "EXIT")),
    ("16_edge_single_ties", "boundary", block(
        kingdom("solo", 999999, 999999, 999999), "INSPECT ALL",
        raid("solo", "solo", "PLAIN"), "REPORT LEADERBOARD 1",
        "REPORT FILTER POWER EQ 0", "REPORT SUMMARY", "EXIT")),
    ("17_cf_early_exits", "control_flow", block(
        kingdom("early", 50, 50, 50), "EXIT extra", "INIT later 1 1 1",
        inspect("early"), "QUIT")),
    ("18_cf_blank_continue", "control_flow", block(
        "", "   ", "\t", kingdom("blank", 100, 100, 100), "", build("blank", "FARM", 2),
        "   ", inspect("blank"), "", "REPORT SUMMARY", "", "EXIT")),
    ("19_cf_alternating_guards", "control_flow", block(
        kingdom("g1"), kingdom("g2"), recruit("g1", "SPEAR", 50),
        recruit("g2", "ARCHER", 50), raid("g1", "g2", "PLAIN"),
        "BOGUS", inspect("g1"), "ROLLBACK 1", raid("g2", "g1", "FOREST"),
        report_filter("POWER", "GT", 100), "REPORT LEADERBOARD 5",
        "INSPECT ALL", "EXIT")),
    ("20_err_syntax_args", "error_handling", block(
        "INIT", "INIT a 1 2", "BUILD a FARM", "BUILD 1a FARM 2",
        "BUILD a CASTLE 2", "RECRUIT a DRAGON 3", "RAID a b SWAMP",
        "INSPECT", "REPORT", "REPORT FILTER GOLD XX 1", "REPORT LEADERBOARD",
        kingdom("valid", 10, 10, 10), inspect("valid"), "EXIT")),
    ("21_err_domain_recovery", "error_handling", block(
        kingdom("recover", 0, 0, 0), build("recover", "FARM", 1),
        inspect("recover"), "INIT recover 10 10 10", recruit("recover", "SPEAR", 1),
        "RAID recover ghost PLAIN", kingdom("ghost", 0, 0, 0),
        "RAID recover ghost PLAIN", inspect("ghost"),
        "ROLLBACK 99", "ROLLBACK 1", inspect("recover"), "EXIT")),
    ("22_err_range_bounds", "error_handling", block(
        kingdom("bounds", 999999, 999999, 999999),
        build("bounds", "FARM", 51), recruit("bounds", "SPEAR", 501),
        "INIT toolongname_abcdefgh 0 0 0", "INIT 9bad 0 0 0",
        "INIT over 1000000 0 0 0", build("bounds", "WALL", 0),
        "REPORT LEADERBOARD 51", report_filter("POWER", "EQ", 1000000),
        build("bounds", "FARM", 50), recruit("bounds", "SPEAR", 500),
        inspect("bounds"), "EXIT")),
    ("23_stress_scale", "stress", stress_scale()),
    ("24_stress_adversarial_churn", "stress", stress_churn()),
]


def main():
    """Write every case input and the deterministic manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    entries = []
    for case_id, tag, content in CASES_DATA:
        path = CASES / f"{case_id}.in"
        path.write_text(content, encoding="utf-8")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": f"{tag} deterministic Battle Kingdoms protocol case",
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p021_battle_kingdoms",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(entries)} cases")


if __name__ == "__main__":
    main()
