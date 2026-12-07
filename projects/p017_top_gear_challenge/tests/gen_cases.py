import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(2026)


def block(text):
    return "\n".join(line for line in text.strip().splitlines() if line.strip()) + "\n"


def case(case_id, tag, text, description):
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


cases = []

cases.append(case("01_smoke_basic", "smoke", block("""
INIT 120 60 80
ADD comet 120 12
ADD flash 180 8
STATUS comet
STATUS flash
RANK
STATS
"""), "Initialize, add two cars, inspect and rank them."))

cases.append(case("02_smoke_workflow", "smoke", block("""
INIT 80 30 40
ADD roadster 80 10
DRIVE roadster 3
TUNE roadster 120 15
STATUS roadster
RANK
UNDO
STATUS roadster
STATS
"""), "A complete tune-drive-inspect-undo workflow."))

cases.append(case("03_func_add_status", "functional", block("""
INIT 100 50 60
ADD alpha 10 100
ADD beta 500 1
STATUS alpha
STATUS beta
ADD gamma 11 99
STATUS gamma
"""), "Register boundary-valued cars and query their fields."))

cases.append(case("04_func_drive_gates", "functional", block("""
INIT 60 40 50
ADD bolt 100 10
DRIVE bolt 1
STATUS bolt
DRIVE bolt 2
STATUS bolt
DRIVE bolt 1
RANK
STATS
"""), "Pass many bonus and hazard gates with mixed gears."))

cases.append(case("05_func_tune_undo", "functional", block("""
INIT 300 80 90
ADD comet 50 5
DRIVE comet 2
TUNE comet 500 50
STATUS comet
DRIVE comet 4
STATUS comet
UNDO
STATUS comet
UNDO
STATUS comet
"""), "Tune changes persist, and undo reverses drive and tune."))

cases.append(case("06_func_retire_undo", "functional", block("""
INIT 200 50 70
ADD one 40 8
ADD two 60 12
ADD three 80 16
RETIRE two
RANK
STATS
UNDO
STATUS two
RANK
STATS
"""), "Retire updates ordering/counters and undo restores it."))

cases.append(case("07_func_rank_ties", "functional", block("""
INIT 40 30 40
ADD zeta 100 10
ADD alpha 100 10
ADD beta 100 10
DRIVE zeta 1
DRIVE alpha 1
DRIVE beta 1
RANK
ADD omega 200 20
ADD kappa 200 20
DRIVE omega 1
DRIVE omega 1
DRIVE kappa 1
DRIVE kappa 1
RANK
"""), "Lexicographic tie breaks for identical progress and finish times."))

cases.append(case("08_func_stats_median", "functional", block("""
INIT 100 60 50
ADD a 10 10
ADD b 20 10
ADD c 30 10
ADD d 40 10
DRIVE a 1
DRIVE b 1
DRIVE c 1
DRIVE d 1
STATS
RETIRE b
STATS
RETIRE c
STATS
"""), "Odd and even median values plus best-score selection."))

cases.append(case("09_func_cross_state", "functional", block("""
INIT 500 120 100
ADD long 70 7
ADD short 200 20
DRIVE long 2
TUNE short 300 15
DRIVE short 5
DRIVE long 1
UNDO
STATUS long
UNDO
STATUS short
RETIRE long
STATS
UNDO
RANK
"""), "Interleaved cars, undo rollback, and cross-command state."))

cases.append(case("10_func_finish_order", "functional", block("""
INIT 20 20 30
ADD slow 50 10
ADD quick 200 20
DRIVE slow 2
DRIVE quick 1
RANK
DRIVE slow 2
RANK
DRIVE quick 1
"""), "Finish ordering and rejection after a car is finished."))

cases.append(case("21_func_gate_scan", "functional", block("""
INIT 110 90 45
ADD scout 90 9
DRIVE scout 1
DRIVE scout 3
DRIVE scout 5
DRIVE scout 2
STATUS scout
RANK
"""), "A long drive crossing many divisible cells exercises gate scanning."))

cases.append(case("11_edge_empty", "boundary", "   \n\n\t\n \n", "Whitespace-only input exits cleanly with no output."))

cases.append(case("12_edge_thresholds", "boundary", block("""
INIT 10 1 1
ADD min 10 100
ADD max 500 1
STATUS min
DRIVE min 5
STATUS min
INIT 100000 100000 100000
ADD huge 500 1
STATUS huge
"""), "Exact lower and upper accepted boundaries."))

cases.append(case("13_edge_zero_neg_extremes", "boundary", block("""
INIT 10 10 10
ADD plus +10 +99
STATUS plus
ADD zero -0 0
ADD neg -1 5
ADD too 501 1
ADD tiny 9 101
ADD okay 10 100
DRIVE okay -0
DRIVE okay -1
DRIVE okay +1
STATUS okay
"""), "Signed zero, negative values, and just-outside domains."))

cases.append(case("14_edge_single_and_ties", "boundary", block("""
INIT 12 12 12
ADD only 100 10
STATUS only
RANK
STATS
DRIVE only 1
STATS
ADD twin 100 10
DRIVE twin 1
STATS
"""), "Empty garage, one car, and equal-score best selection."))

cases.append(case("15_cf_early_exits", "control_flow", block("""
STATUS ghost
RANK
ADD ghost 50 10
INIT 100 5 10
ADD race 500 1
DRIVE race 5
DRIVE race 5
DRIVE race 1
STATUS race
DRIVE race 5
UNDO
UNDO
"""), "Pre-init guards, fuel/time failures, and repeated undo guards."))

cases.append(case("16_cf_loop_continue_break", "control_flow", block("""
INIT 72 50 30
ADD a 100 10
ADD b 100 10
ADD c 100 10
DRIVE a 3
DRIVE b 3
DRIVE c 3
STATUS a
STATUS b
STATUS c
DRIVE a 2
DRIVE a 2
DRIVE a 2
RANK
"""), "Gear alternation and gate loops exercise continue-style skipping."))

cases.append(case("22_cf_short_circuit", "control_flow", block("""
INIT 40 20 15
ADD a 30 5
ADD b 30 5
DRIVE a 5
DRIVE b 1
DRIVE b 5
DRIVE a 1
RANK
UNDO
UNDO
STATUS b
STATS
"""), "Guard checks stop before later fuel/time conditions where applicable."))

cases.append(case("17_err_syntax_args", "error_handling", block("""
BOGUS
INIT
INIT 10 10
INIT 10 10 10 extra
ADD only
ADD way_too_long_identifier 100 10
TUNE x 100
DRIVE x
UNDO extra
RANK extra
STATS extra
QUIT now
"""), "Unknown commands, wrong arity, bad ids, and recovery continue."))

cases.append(case("18_err_domain_recovery", "error_handling", block("""
INIT 15 5 6
ADD car 100 10
ADD car 50 10
TUNE missing 100 10
DRIVE car 0
DRIVE car 6
DRIVE other 2
STATUS missing
DRIVE car 1
DRIVE car 1
DRIVE car 1
TUNE car 200 20
STATUS car
STATS
"""), "Duplicate/missing ids, gears, and post-error valid recovery."))

stress = ["INIT 2000 5000 700"]
ids = [f"c{i:02d}" for i in range(30)]
for index, cid in enumerate(ids):
    speed = RNG.randint(20, 220)
    eff = RNG.randint(4, 40)
    stress.append(f"ADD {cid} {speed} {eff}")
for _ in range(566):
    action = RNG.choices(
        ["DRIVE", "STATUS", "TUNE", "UNDO", "RANK", "STATS", "RETIRE", "ADD"],
        weights=[55, 14, 10, 5, 5, 5, 3, 3],
    )[0]
    cid = RNG.choice(ids)
    if action == "DRIVE":
        stress.append(f"DRIVE {cid} {RNG.randint(1, 5)}")
    elif action == "STATUS":
        stress.append(f"STATUS {cid}")
    elif action == "TUNE":
        stress.append(f"TUNE {cid} {RNG.randint(10, 300)} {RNG.randint(1, 50)}")
    elif action == "RETIRE":
        stress.append(f"RETIRE {cid}")
    elif action == "ADD":
        stress.append(f"ADD n{RNG.randint(0, 99)} {RNG.randint(10, 400)} {RNG.randint(1, 50)}")
    else:
        stress.append(action)
stress.extend(["RANK", "STATS", "QUIT"])
cases.append(case("19_stress_scale", "stress", "\n".join(stress) + "\n",
                 "600-command deterministic mixed race workload."))

churn = ["INIT 450 100 120"]
for i in range(8):
    churn.append(f"ADD s{i} {40 + i * 17} {3 + i}")
for step in range(300):
    slot = step % 9
    if slot == 0:
        churn.append(f"ADD s{step % 12} {40 + step % 200} {2 + step % 30}")
    elif slot == 1:
        churn.append(f"TUNE s{step % 8} {60 + step % 150} {4 + step % 30}")
    elif slot == 2:
        churn.append(f"DRIVE s{step % 8} {1 + step % 5}")
    elif slot == 3:
        churn.append("UNDO")
    elif slot == 4:
        churn.append(f"STATUS s{step % 8}")
    elif slot == 5:
        churn.append(f"RETIRE s{step % 8}")
    elif slot == 6:
        churn.append("UNDO")
    elif slot == 7:
        churn.append("RANK")
    else:
        churn.append("STATS")
churn.extend(["RANK", "STATS", "QUIT"])
cases.append(case("20_stress_adversarial_churn", "stress", "\n".join(churn) + "\n",
                 "Interleaved add/tune/drive/retire/undo/query churn."))

manifest = {
    "schema_version": "2.0",
    "task_id": "p017_top_gear_challenge",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(cases)} cases")
