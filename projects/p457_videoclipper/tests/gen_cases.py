import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(2026)


def lines(text):
    return [line for line in text.strip("\n").splitlines() if line.strip()]


def collect(case_id, tag, commands, description):
    return {
        "id": case_id,
        "tag": tag,
        "commands": commands,
        "description": description,
    }


def basic_cases():
    return [
        collect("01_smoke_basic", "smoke", lines("""
ADD c1 sourceA 0 1000
TRIM c1 100 900
LIST 700 900
STATS
DELETE c1
UNDO 1
RANK 1
"""), "single clip lifecycle, trim, filter, stats, delete, undo"),
        collect("02_smoke_workflow", "smoke", lines("""
ADD b sourceB 0 500
ADD a sourceA 0 500
ADD c sourceC 100 700
TRIM b 50 250
LIST 0 1000
RANK 3
UNDO 2
LIST 0 1000
STATS
"""), "multi-clip workflow with trim, ordering, undo of two actions"),
    ]


def functional_cases():
    return [
        collect("03_func_create_query", "functional", lines("""
ADD c1 src 0 100
ADD c2 src 100 300
ADD c3 src 300 700
LIST 0 200
LIST 201 500
STATS
RANK 5
"""), "create three clips and exercise inclusive query bands"),
        collect("04_func_range_filter", "functional", lines("""
ADD d10 s 0 10
ADD d20 s 10 30
ADD d40 s 30 70
ADD d90 s 70 160
LIST 0 0
LIST 10 10
LIST 20 40
LIST 41 89
LIST 90 90
"""), "duration filters exercise continue paths and empty results"),
        collect("05_func_rank_ties", "functional", lines("""
ADD zeta s 0 500
ADD alpha s 0 500
ADD mid s 100 600
ADD beta s 0 500
RANK 4
RANK 2
"""), "ranking tie-break by start then ascending id"),
        collect("06_func_undo_stack", "functional", lines("""
ADD a s 0 100
TRIM a 20 80
DELETE a
UNDO 2
STATS
LIST 0 1000
UNDO 2
STATS
"""), "nested undo replays trim and delete in reverse order"),
        collect("07_func_delete_restore", "functional", lines("""
ADD keep s 0 300
ADD gone s 10 220
DELETE gone
STATS
UNDO 1
LIST 0 1000
RANK 2
"""), "delete then restore changes aggregates and listing"),
        collect("08_func_trim_rules", "functional", lines("""
ADD clip s 100 900
TRIM clip 150 400
TRIM clip 120 500
TRIM clip 160 450
TRIM clip 160 160
TRIM clip 160 200
LIST 0 1000
STATS
"""), "trim must remain inside the previous range and be non-empty"),
        collect("09_func_stats_median", "functional", lines("""
ADD a s 0 10
ADD b s 0 20
ADD c s 0 30
ADD d s 0 40
ADD e s 0 100
STATS
ADD f s 0 500
STATS
DELETE e
STATS
"""), "odd and even exact integer medians after mutation"),
        collect("10_func_cross_state", "functional", lines("""
ADD one s 0 50
ADD one s 0 80
TRIM missing 0 10
TRIM one 10 40
ADD two s 40 140
DELETE one
ADD three s 140 340
UNDO 1
UNDO 3
LIST 0 1000
STATS
"""), "invalid and valid commands share state without partial undo"),
    ]


def boundary_cases():
    return [
        collect("11_edge_empty", "boundary", [], "empty stdin produces no output"),
        collect("12_edge_thresholds", "boundary", lines("""
ADD lo s 0 100
ADD mid s 0 200
ADD hi s 0 300
LIST 100 100
LIST 100 200
LIST 0 99
LIST 301 1000
LIST 0 1000000
"""), "inclusive duration boundaries and just-outside thresholds"),
        collect("13_edge_zero_neg_extremes", "boundary", lines("""
ADD z s 0 1
ADD neg s -1 10
ADD zero s 0 0
ADD reverse s 10 5
ADD top s 0 1000000
ADD over s 999999 1000001
ADD negend s 0 -5
LIST 0 1000000
STATS
"""), "zero, negatives, reverse ranges, and absolute time bounds"),
        collect("14_edge_single_and_ties", "boundary", lines("""
ADD only s 7 8
LIST 0 1000000
RANK 1
RANK 99
STATS
UNDO 1
UNDO 1
STATS
"""), "single item, over-large rank request, and exhausted undo"),
    ]


def control_cases():
    return [
        collect("15_cf_early_exits", "control_flow", lines("""
DELETE absent
TRIM absent 1 2
ADD dup s 0 10
ADD dup s 0 20
UNDO 3
ADD ok s 0 10
UNDO 9
ADD next s 20 40
STATS
"""), "guard clauses and early errors followed by successful recovery"),
        collect("16_cf_loop_paths", "control_flow", lines("""
ADD c0 s 0 5
ADD c1 s 0 10
ADD c2 s 0 15
ADD c3 s 0 20
ADD c4 s 0 25
LIST 0 5
LIST 1 9
LIST 16 20
LIST 25 30
LIST 5 5
LIST 21 24
RANK 3
"""), "filter loop continue paths, empty scans, and rank break"),
    ]


def error_cases():
    return [
        collect("17_err_syntax_args", "error_handling", lines("""
ADD
ADD c s 1
ADD c s 1 2 3
ADD c s x 2
TRIM c
TRIM c 1
DELETE
DELETE one two
UNDO
UNDO x
LIST 1
RANK
RANK 2 3
STATS extra
QUIT extra
ADD good src 0 50
STATS
"""), "bad arity, bad integers, bad QUIT, then valid recovery"),
        collect("18_err_domain_recovery", "error_handling", lines("""
ADD a src -1 10
ADD b src 0 0
ADD c src 10 5
ADD d src 1000001 1000002
ADD bad*id src 0 10
ADD e src 0 100
TRIM absent 0 10
TRIM e 0 200
ADD e src 0 200
LIST 100 50
RANK 0
RANK 1001
UNDO 0
LIST 0 1000000
STATS
"""), "domain failures leave state intact and later valid operations succeed"),
    ]


def stress_cases():
    scale = []
    for index in range(240):
        duration = 100 + (index % 50)
        start = (index * 7) % 1000
        scale.append("ADD c%03d src%d %d %d" % (index, index % 9, start, start + duration))
    for index in range(0, 240, 3):
        start = (index * 7) % 1000
        scale.append("TRIM c%03d %d %d" % (index, start + 10, start + 110))
    for index in range(0, 240, 5):
        scale.append("DELETE c%03d" % index)
    for _ in range(12):
        scale.append("UNDO 1")
    for index in range(100):
        low = RNG.randrange(0, 600)
        scale.append("LIST %d %d" % (low, low + RNG.randrange(0, 120)))
    for index in range(120):
        scale.append("RANK %d" % (1 + index % 17))
    for _ in range(100):
        scale.append("STATS")
    churn = []
    for index in range(180):
        start = RNG.randrange(0, 900)
        duration = 10 + index % 50
        churn.append("ADD k%03d pool%d %d %d" % (index, index % 7, start, start + duration))
    for index in range(100):
        target = (index * 13) % 180
        churn.append("TRIM k%03d 1 25" % target)
    for index in range(80):
        target = (index * 17) % 180
        churn.append("DELETE k%03d" % target)
    for index in range(60):
        churn.append("UNDO %d" % (1 + index % 3))
    for index in range(40):
        low = RNG.randrange(0, 100)
        churn.append("LIST %d %d" % (low, low + 30))
    for index in range(40):
        churn.append("RANK %d" % (1 + index % 25))
    return [
        collect("19_stress_scale", "stress", scale, "700 command scale test over 240 clips"),
        collect("20_stress_adversarial_churn", "stress", churn, "500 interleaved add, trim, delete, undo, list, rank"),
    ]


def main():
    cases = basic_cases() + functional_cases() + boundary_cases()
    cases += control_cases() + error_cases() + stress_cases()
    manifest_cases = []
    for case in cases:
        in_name = case["id"] + ".in"
        out_name = case["id"] + ".out"
        source = "\n".join(case["commands"])
        if len(source) > 0:
            source += "\n"
        (CASES / in_name).write_text(source, encoding="utf-8")
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p457_videoclipper",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "tests" / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
