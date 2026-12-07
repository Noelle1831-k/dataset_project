"""Generate the deterministic 20-case Model-B protocol suite (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"
RNG = random.Random(7777)
MANIFEST_CASES = []


def add_case(case_id, tag, lines, description):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines) + "\n"
    path = CASES / (case_id + ".in")
    path.write_text(text, encoding="utf-8")
    MANIFEST_CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_block(prefix, planet, kinds):
    lines = [prefix, "INIT name=Alpha planet=" + planet]
    for kind in kinds:
        lines.append("BUILD kind=" + kind)
    return lines


add_case("01_smoke_basic", "smoke", [
    "INIT name=Alpha planet=mars",
    "BUILD kind=hab",
    "BUILD kind=solar",
    "STEP ticks=3",
    "REPORT",
    "EXIT",
], "Initialize, construct two facilities, advance and report.")

add_case("02_smoke_workflow", "smoke", [
    "INIT name=Orion planet=europa",
    "BUILD kind=lab",
    "BUILD kind=extractor",
    "BUILD kind=hab",
    "UPGRADE id=S1",
    "STEP ticks=6",
    "FILTER sort=level desc=1",
    "REPORT",
    "EXIT",
], "Complete build-upgrade-step-filter-report workflow.")

add_case("03_func_building_catalog", "functional", [
    "INIT name=TerraPrime planet=terra",
    "BUILD kind=hab",
    "BUILD kind=extractor",
    "BUILD kind=solar",
    "BUILD kind=lab",
    "BUILD kind=hab",
    "BUILD kind=extractor",
    "FILTER sort=kind",
], "Every facility kind plus repeated-kind cost scaling.")

add_case("04_func_upgrade_chain", "functional", [
    "INIT name=LabOne planet=europa",
    "BUILD kind=lab",
    "UPGRADE id=S1",
    "UPGRADE id=S1",
    "UPGRADE id=S1",
    "STEP ticks=2",
    "FILTER kind=lab",
    "REPORT",
], "Four upgrade steps after construction and their costs.")

add_case("05_func_tick_economy", "functional", [
    "INIT name=IceMine planet=europa",
    "BUILD kind=extractor",
    "BUILD kind=extractor",
    "BUILD kind=lab",
    "STEP ticks=1",
    "STEP ticks=3",
    "STEP ticks=8",
    "REPORT",
], "Production, food demand, morale and population across ticks.")

add_case("06_func_filter_order", "functional", [
    "INIT name=SortTest planet=mars",
    "BUILD kind=solar",
    "BUILD kind=extractor",
    "BUILD kind=lab",
    "BUILD kind=hab",
    "BUILD kind=solar",
    "UPGRADE id=S1",
    "UPGRADE id=S4",
    "UPGRADE id=S4",
    "FILTER kind=solar sort=level desc=1 top=2",
    "FILTER min_level=2 max_level=3 sort=kind",
    "FILTER sort=id desc=1 top=3",
], "Kind filtering, level range, multi-key sorting and top-K.")

add_case("07_func_rollback_chain", "functional", [
    "INIT name=Rewind planet=terra",
    "BUILD kind=hab",
    "BUILD kind=extractor",
    "UPGRADE id=S2",
    "STEP ticks=4",
    "ROLLBACK",
    "FILTER",
    "REPORT",
    "ROLLBACK steps=2",
    "REPORT",
    "ROLLBACK steps=99",
    "FILTER kind=hab",
], "Single-step and multi-step rewind followed by recovery.")

add_case("08_func_report_metrics", "functional", [
    "INIT name=Metric planet=mars",
    "BUILD kind=hab",
    "BUILD kind=extractor",
    "BUILD kind=extractor",
    "UPGRADE id=S2",
    "UPGRADE id=S3",
    "STEP ticks=5",
    "REPORT",
    "FILTER top=2",
], "Average-level basis points and top facility tie-break.")

add_case("09_func_reinitialize", "functional", [
    "INIT name=First planet=mars",
    "BUILD kind=solar",
    "STEP ticks=4",
    "REPORT",
    "INIT name=Second planet=europa",
    "BUILD kind=lab",
    "STEP ticks=2",
    "REPORT",
    "FILTER",
], "INIT clears structures, history, resources and counters.")

add_case("10_func_cross_state", "functional", [
    "INIT name=Cross planet=europa",
    "BUILD kind=extractor",
    "BUILD kind=lab",
    "UPGRADE id=S2",
    "STEP ticks=7",
    "FILTER kind=lab",
    "REPORT",
    "ROLLBACK steps=2",
    "FILTER",
    "STEP ticks=1",
    "REPORT",
], "Cross-command state transitions after query and rewind.")

add_case("11_edge_empty", "boundary", [
    "",
    "   ",
    "REPORT",
    "FILTER",
    "UNKNOWN",
    "",
    "EXIT",
], "Blank lines and queries before initialization.")

add_case("12_edge_thresholds", "boundary", [
    "INIT name=Threshold planet=mars",
    "BUILD kind=hab",
    "BUILD kind=hab",
    "BUILD kind=lab",
    "UPGRADE id=S3",
    "STEP ticks=1",
    "FILTER min_level=2 max_level=2",
    "FILTER min_level=5",
    "STEP ticks=50",
    "ROLLBACK steps=1",
    "FILTER top=0",
], "Exact level, tick and top-K threshold sweeps.")

add_case("13_edge_zero_neg", "boundary", [
    "INIT name=Zero planet=terra",
    "STEP ticks=0",
    "STEP ticks=-2",
    "ROLLBACK steps=0",
    "FILTER top=101",
    "FILTER desc=2",
    "FILTER top=0",
    "BUILD kind=hab",
    "STEP ticks=1",
    "FILTER min_level=0",
    "FILTER top=0",
], "Zero, negative and out-of-range numeric arguments.")

add_case("14_edge_single_ties", "boundary", [
    "INIT name=Tie planet=europa",
    "BUILD kind=extractor",
    "UPGRADE id=S1",
    "BUILD kind=extractor",
    "UPGRADE id=S2",
    "FILTER sort=level",
    "FILTER sort=level desc=1",
    "FILTER top=1",
    "REPORT",
], "One-kind ties and deterministic ascending/descending order.")

add_case("15_cf_early_exits", "control_flow", [
    "INIT name=ExitTest planet=mars",
    "BUILD kind=solar",
    "REPORT",
    "EXIT junk=1",
    "REPORT",
    "BUILD kind=hab",
    "QUIT",
    "REPORT",
    "STEP ticks=9",
], "Bad EXIT argument falls through; QUIT stops all later input.")

add_case("16_cf_loop_continue_break", "control_flow", [
    "INIT name=Loop planet=terra",
    "",
    "BUILD kind=hab",
    "COMMAND_THAT_DOES_NOT_EXIST",
    "STEP ticks=1",
    "FILTER kind=hab",
    "BUILD kind=lab",
    "STEP ticks=1",
    "FILTER kind=lab",
    "ROLLBACK steps=1",
    "REPORT",
    "QUIT",
], "Blank/unknown lines do not break the dispatch loop.")

add_case("17_err_syntax_args", "error_handling", [
    "BUILD kind=hab",
    "STEP ticks",
    "BUILD kind=hab extra",
    "BUILD kind=hab kind=solar",
    "INIT name=Bad planet=moon",
    "INIT name=9Bad planet=mars",
    "INIT name=Good planet=mars",
    "BUILD kind=reactor",
    "BUILD kind=hab foo=bar",
    "UPGRADE id=X1",
    "STEP ticks=1.5",
    "STEP ticks=+2",
    "FILTER sort=power",
    "REPORT",
    "FILTER",
], "Syntax, type, duplicate-key, domain and unknown-command errors.")

add_case("18_err_domain_recovery", "error_handling", [
    "INIT name=Recover planet=mars",
    "UPGRADE id=S9",
    "ROLLBACK steps=1",
    "BUILD kind=solar",
    "BUILD kind=lab",
    "UPGRADE id=S1",
    "UPGRADE id=S1",
    "UPGRADE id=S1",
    "UPGRADE id=S1",
    "UPGRADE id=S1",
    "UPGRADE id=S1",
    "ROLLBACK steps=99",
    "STEP ticks=2",
    "BUILD kind=hab",
    "REPORT",
], "Domain failures followed by valid recovery and continuation.")

stress = ["INIT name=Kepler planet=mars"]
while len(stress) < 599:
    choice = RNG.choice(("build", "build", "upgrade", "step", "filter",
                          "report", "rollback"))
    if choice == "build":
        kind = RNG.choice(("hab", "lab", "extractor", "solar"))
        stress.append("BUILD kind=" + kind)
    elif choice == "upgrade":
        stress.append("UPGRADE id=S%d" % RNG.randint(1, 8))
    elif choice == "step":
        stress.append("STEP ticks=%d" % RNG.randint(1, 6))
    elif choice == "filter":
        stress.append("FILTER sort=%s top=%d" %
                      (RNG.choice(("id", "level", "kind")), RNG.randint(1, 5)))
    elif choice == "report":
        stress.append("REPORT")
    else:
        stress.append("ROLLBACK steps=%d" % RNG.randint(1, 2))
stress.append("EXIT")
assert len(stress) == 600
add_case("19_stress_scale", "stress", stress,
         "600 deterministic mixed commands including construction and reports.")

churn = ["INIT name=Churn planet=europa"]
kinds = ("hab", "lab", "extractor", "solar")
while len(churn) < 519:
    pos = len(churn)
    if pos % 9 == 0:
        churn.append("BUILD kind=" + kinds[(pos // 9) % 4])
    elif pos % 9 == 1:
        churn.append("UPGRADE id=S%d" % ((pos // 9) % 5 + 1))
    elif pos % 9 == 2:
        churn.append("STEP ticks=2")
    elif pos % 9 == 3:
        churn.append("FILTER kind=" + kinds[(pos // 9) % 4])
    elif pos % 9 == 4:
        churn.append("ROLLBACK steps=1")
    elif pos % 9 == 5:
        churn.append("BUILD kind=" + kinds[(pos // 9 + 1) % 4])
    elif pos % 9 == 6:
        churn.append("STEP ticks=1")
    elif pos % 9 == 7:
        churn.append("REPORT")
    else:
        churn.append("FILTER sort=level desc=1 top=3")
churn.append("EXIT")
assert len(churn) == 520
add_case("20_stress_adversarial_churn", "stress", churn,
         "520 interleaved create/upgrade/step/remove-by-rollback/query cycles.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p014_space_colony_manager",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST_CASES,
}
(ROOT / "tests" / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(MANIFEST_CASES), "cases")
