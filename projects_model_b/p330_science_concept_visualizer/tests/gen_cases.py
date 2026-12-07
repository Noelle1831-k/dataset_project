"""Deterministic 20-case protocol suite for the Model-B visualizer cohort."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
FIELDS = ["PHYSICS", "CHEMISTRY", "BIOLOGY", "ASTRONOMY", "ECOLOGY", "NEUROSCIENCE"]
CASES = []


def add_case(case_id, tag, lines, description, timeout_ms=2000):
    """Register one case and normalize its newline-terminated input."""
    CASES.append({
        "id": case_id, "tag": tag, "lines": lines,
        "description": description, "timeout_ms": timeout_ms,
    })


def smoke_cases():
    add_case("01_smoke_basic", "smoke", [
        "REGISTER P001 PHYSICS 60 4 Atomic_Orbit",
        "REGISTER P002 CHEMISTRY 20 7 Reaction_Flow",
        "REGISTER P003 BIOLOGY 85 2 Cell_Map",
        "FILTER sort=score",
        "REPORT",
        "EXIT",
    ], "Register three concepts, filter, and report.")
    add_case("02_smoke_workflow", "smoke", [
        "REGISTER W1 ASTRONOMY 70 5 Star_Birth",
        "REGISTER W2 ECOLOGY 35 3 Food_Web",
        "UPDATE W1 depth=8 title=Star_Nursery",
        "FILTER sort=id limit=2",
        "ROLLBACK 1",
        "LEADERBOARD 2",
        "REPORT",
        "QUIT",
    ], "End-to-end workflow across update, filter, history, ranking, and report.")


def functional_cases():
    add_case("03_func_register_fields", "functional", [
        "REGISTER F1 PHYSICS 10 1 Atom",
        "REGISTER F2 CHEMISTRY 20 2 Molecule",
        "REGISTER F3 BIOLOGY 30 3 Ecosystem",
        "REGISTER F4 ASTRONOMY 40 4 Galaxy",
        "REGISTER F5 ECOLOGY 50 5 Biome",
        "REGISTER F6 NEUROSCIENCE 60 6 Synapse",
        "FILTER sort=id",
        "REPORT",
    ], "Exercise all scientific fields and stable id ordering.")
    add_case("04_func_update_keys", "functional", [
        "REGISTER U1 PHYSICS 40 3 Magnetism",
        "REGISTER U2 BIOLOGY 70 5 Mitosis",
        "REGISTER U3 CHEMISTRY 15 8 Catalysis",
        "UPDATE U1 field=NEUROSCIENCE difficulty=88 depth=7 title=Brain_Maps",
        "UPDATE U2 title=Cell_Cycle",
        "UPDATE U3 difficulty=99 depth=1",
        "FILTER sort=score",
        "REPORT",
    ], "Apply every mutable key and verify recomputed scores.")
    add_case("05_func_remove", "functional", [
        "REGISTER R1 PHYSICS 55 4 Optics",
        "REGISTER R2 ASTRONOMY 25 6 Orbit",
        "REGISTER R3 ECOLOGY 80 2 Habitat",
        "REMOVE R2",
        "FILTER sort=id",
        "REMOVE R2",
        "FILTER field=ASTRONOMY",
        "REPORT",
    ], "Remove an entity, query the gap, and recover from a missing removal.")
    add_case("06_func_rollback_chains", "functional", [
        "REGISTER H1 CHEMISTRY 30 4 Bonding",
        "REGISTER H2 PHYSICS 90 2 Gravity",
        "UPDATE H1 difficulty=12 depth=8",
        "REMOVE H2",
        "ROLLBACK 2",
        "FILTER sort=id",
        "ROLLBACK 1",
        "REPORT",
        "ROLLBACK 1",
        "FILTER",
        "ROLLBACK 1",
        "REPORT",
    ], "Rollback update and removal snapshots, then unwind registrations.")
    add_case("07_func_filter_predicates", "functional", [
        "REGISTER Q1 PHYSICS 30 3 Waves",
        "REGISTER Q2 CHEMISTRY 80 6 Reaction",
        "REGISTER Q3 CHEMISTRY 45 4 Titration",
        "REGISTER Q4 BIOLOGY 95 1 Cell",
        "REGISTER Q5 PHYSICS 20 8 Fields",
        "REGISTER Q6 ASTRONOMY 60 5 Nebula",
        "FILTER field=CHEMISTRY sort=depth",
        "FILTER minDepth=3 maxDepth=5 sort=depth limit=3",
        "FILTER minDifficulty=80 maxDifficulty=100 sort=difficulty",
        "FILTER id=Q4",
    ], "Combine field, depth, difficulty, identity, and limit predicates.")
    add_case("08_func_sort_ties", "functional", [
        "REGISTER Z009 PHYSICS 60 4 Light",
        "REGISTER A001 CHEMISTRY 90 6 Crystal",
        "REGISTER M005 BIOLOGY 30 2 DNA",
        "FILTER sort=score",
        "FILTER sort=id",
        "FILTER sort=depth",
        "FILTER sort=difficulty",
        "FILTER sort=score limit=2",
        "LEADERBOARD 3",
    ], "Force equal scores and verify each multi-key tie-break mode.")
    add_case("09_func_leaderboard", "functional", [
        "REGISTER L1 PHYSICS 100 8 Relativity",
        "REGISTER L2 CHEMISTRY 1 1 Hydrogen",
        "REGISTER L3 BIOLOGY 50 5 Evolution",
        "REGISTER L4 ASTRONOMY 75 7 Pulsar",
        "REGISTER L5 ECOLOGY 15 3 Web",
        "LEADERBOARD 3",
        "LEADERBOARD 100",
        "LEADERBOARD 0",
        "REMOVE L1",
        "LEADERBOARD 2",
        "REPORT",
    ], "Rank top-K, over-ask, reject zero, and refresh after removal.")
    add_case("10_func_report_stats", "functional", [
        "REGISTER M1 PHYSICS 10 2 A",
        "REGISTER M2 CHEMISTRY 20 3 B",
        "REGISTER M3 BIOLOGY 30 4 C",
        "REGISTER M4 ASTRONOMY 40 5 D",
        "REGISTER M5 ECOLOGY 50 6 E",
        "REPORT",
        "UPDATE M5 difficulty=1 depth=8",
        "REPORT",
        "REMOVE M1",
        "REMOVE M2",
        "REPORT",
    ], "Check floor mean, odd/even median, p90, and extrema across mutations.")


def boundary_cases():
    add_case("11_edge_empty", "boundary", [
        "",
        "  ",
        "REPORT",
        "FILTER",
        "LEADERBOARD 2",
        "FILTER field=PHYSICS",
        "EXIT",
    ], "Query empty state with blank lines and no concepts.")
    add_case("12_edge_thresholds", "boundary", [
        "REGISTER T1 PHYSICS 1 1 Minimum",
        "REGISTER T2 CHEMISTRY 100 8 Maximum",
        "REGISTER T3 BIOLOGY 50 4 Middle",
        "FILTER minDepth=1 maxDepth=1",
        "FILTER minDepth=2",
        "FILTER maxDepth=8",
        "FILTER minDifficulty=100 maxDifficulty=100",
        "FILTER maxDifficulty=99",
        "FILTER minDifficulty=2 maxDifficulty=99",
        "FILTER minDepth=8 maxDepth=8",
        "REPORT",
    ], "Sweep inclusive lower and upper threshold boundaries.")
    add_case("13_edge_zero_neg_extremes", "boundary", [
        "REGISTER E1 PHYSICS 0 4 Zero_Difficulty",
        "REGISTER E2 PHYSICS 43 -1 Negative_Depth",
        "REGISTER E3 PHYSICS 101 4 Too_Hard",
        "REGISTER E4 PHYSICS 43 9 Too_Deep",
        "REGISTER E5 PHYSICS 1 8 Floor_Max",
        "REGISTER E6 PHYSICS 100 1 Ceiling_Min",
        "UPDATE E5 difficulty=0",
        "UPDATE E5 depth=-3",
        "ROLLBACK 0",
        "ROLLBACK -2",
        "FILTER sort=score",
        "REPORT",
    ], "Reject zero/negative/overflow values, then recover with extremes.")
    add_case("14_edge_single_ties", "boundary", [
        "REGISTER A1 PHYSICS 60 4 Solo",
        "LEADERBOARD 1",
        "FILTER sort=score",
        "REPORT",
        "REGISTER A2 CHEMISTRY 60 4 Duplicate_Score",
        "LEADERBOARD 2",
        "UPDATE A2 difficulty=59",
        "LEADERBOARD 2",
        "REPORT",
    ], "One-record statistics and exact score ties.")


def control_cases():
    add_case("15_cf_early_exits", "control_flow", [
        "REGISTER X1 PHYSICS 20 2 First",
        "FILTER sort=id",
        "REPORT",
        "EXIT",
        "REMOVE X1",
        "REGISTER X2 BIOLOGY 30 3 Ignored",
        "REPORT",
    ], "EXIT must stop immediately and ignore trailing commands.")
    add_case("16_cf_loop_continue_break", "control_flow", [
        "",
        "REGISTER Y1 CHEMISTRY 10 2 Alpha",
        "NOT_A_COMMAND",
        "FILTER id=missing",
        "UPDATE Y1 difficulty=40",
        "",
        "LEADERBOARD 2",
        "REMOVE Y1",
        "ROLLBACK 1",
        "REPORT",
        "QUIT",
        "REGISTER Y2 PHYSICS 1 1 Ignored",
    ], "Continue after errors on blank/error lines and stop at QUIT.")


def error_cases():
    add_case("17_err_syntax_args", "error_handling", [
        "BOGUS",
        "REGISTER",
        "REGISTER C1 PHYSICS 5 5",
        "REGISTER C2 UNKNOWN 5 5 Title",
        "REGISTER C3 PHYSICS x 5 Title",
        "REGISTER C4 PHYSICS 5 9 Title",
        "UPDATE C4",
        "UPDATE C4 difficulty",
        "UPDATE C4 difficulty=5 difficulty=6",
        "FILTER wat=1",
        "FILTER minDepth=9",
        "FILTER minDepth=5 maxDepth=2",
        "LEADERBOARD",
        "LEADERBOARD 0",
        "REPORT extra",
        "ROLLBACK",
        "ROLLBACK x",
        "EXIT extra",
        "FILTER sort=id",
        "REPORT",
    ], "Malformed syntax and arguments must not terminate the engine.")
    add_case("18_err_domain_recovery", "error_handling", [
        "REGISTER D1 PHYSICS 50 4 Valid",
        "REGISTER D1 PHYSICS 51 4 Duplicate",
        "UPDATE D9 difficulty=1",
        "REMOVE D9",
        "UPDATE D1 field=UNKNOWN",
        "UPDATE D1 title=bad*title",
        "UPDATE D1 difficulty=0",
        "UPDATE D1 difficulty=55 depth=6 title=Recovered",
        "FILTER sort=id",
        "ROLLBACK 9",
        "ROLLBACK 1",
        "FILTER",
        "REGISTER D2 BIOLOGY 40 4 Second",
        "REMOVE D2",
        "REPORT",
    ], "Domain errors are recoverable and failed mutations never enter history.")


def make_register(index):
    return (
        f"REGISTER S{index:03d} {RNG.choice(FIELDS)} "
        f"{RNG.randint(1, 100)} {RNG.randint(1, 8)} Topic_{index:03d}"
    )


def make_update(concept_id):
    choice = RNG.randint(0, 4)
    if choice == 0:
        return f"UPDATE {concept_id} difficulty={RNG.randint(1, 100)}"
    if choice == 1:
        return f"UPDATE {concept_id} depth={RNG.randint(1, 8)}"
    if choice == 2:
        return f"UPDATE {concept_id} title=Rev_{RNG.randint(1, 999)}"
    if choice == 3:
        return f"UPDATE {concept_id} field={RNG.choice(FIELDS)}"
    return (
        f"UPDATE {concept_id} difficulty={RNG.randint(1, 100)} "
        f"depth={RNG.randint(1, 8)}"
    )


def make_filter():
    choice = RNG.randint(0, 3)
    if choice == 0:
        return f"FILTER field={RNG.choice(FIELDS)} sort=score limit=10"
    if choice == 1:
        return f"FILTER minDepth={RNG.randint(1, 8)} sort=depth limit=15"
    if choice == 2:
        return f"FILTER maxDifficulty={RNG.randint(1, 100)} sort=difficulty"
    return f"FILTER sort=id limit={RNG.randint(1, 20)}"


def stress_scale():
    lines = []
    active = []
    for index in range(220):
        lines.append(make_register(index))
        active.append(f"S{index:03d}")
    for _ in range(200):
        lines.append(make_update(RNG.choice(active)))
    for _ in range(80):
        choice = RNG.randint(0, 2)
        if choice == 0:
            lines.append(make_filter())
        elif choice == 1:
            lines.append(f"LEADERBOARD {RNG.randint(1, 50)}")
        else:
            lines.append("REPORT")
    for _ in range(80):
        if RNG.random() < 0.35:
            victim = RNG.choice(active)
            lines.append(f"REMOVE {victim}")
            active.remove(victim)
        else:
            lines.append(make_update(RNG.choice(active)))
    for _ in range(30):
        lines.append(f"ROLLBACK {RNG.randint(1, 8)}")
    lines.append("EXIT")
    add_case(
        "19_stress_scale", "stress", lines,
        "Six hundred deterministic register/update/query/rollback commands.",
        timeout_ms=4000,
    )


def stress_churn():
    lines = []
    active = []
    for cycle in range(110):
        concept_id = f"C{cycle:03d}"
        lines.append(
            f"REGISTER {concept_id} {RNG.choice(FIELDS)} "
            f"{RNG.randint(1, 100)} {RNG.randint(1, 8)} Churn_{cycle:03d}"
        )
        active.append(concept_id)
        lines.append(make_update(RNG.choice(active)))
        lines.append(make_filter())
        victim = RNG.choice(active)
        lines.append(f"REMOVE {victim}")
        active.remove(victim)
        if cycle % 3 == 0:
            lines.append("ROLLBACK 2")
        else:
            lines.append(f"ROLLBACK {RNG.randint(1, 3)}")
    lines.append("EXIT")
    add_case(
        "20_stress_adversarial_churn", "stress", lines,
        "Interleaved create/update/filter/remove/rollback cycles.",
        timeout_ms=4000,
    )


def write_suite():
    """Write every input file and the exact schema-2.0 manifest."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_scale()
    stress_churn()
    manifest_cases = []
    for case in CASES:
        in_name = f"{case['id']}.in"
        out_name = f"{case['id']}.out"
        content = "\n".join(case["lines"])
        if not content.endswith("\n"):
            content += "\n"
        (CASES_DIR / in_name).write_text(content, encoding="utf-8")
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": f"cases/{in_name}",
            "out_file": f"cases/{out_name}",
            "expected_exit_code": 0,
            "timeout_ms": case["timeout_ms"],
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p330_science_concept_visualizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print(f"generated {len(CASES)} cases")


if __name__ == "__main__":
    write_suite()
