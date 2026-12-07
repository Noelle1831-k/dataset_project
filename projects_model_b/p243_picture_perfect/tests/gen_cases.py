"""Deterministic case generator for the Picture Perfect Model-B cohort."""
import json
import random
from pathlib import Path

SEED = 7777
ROOT = Path(__file__).resolve().parent


def lines_for_case(case_id, tag):
    """Build one stdin transcript; only the stress cases use the seeded RNG."""
    rng = random.Random(SEED)
    if case_id == "01_smoke_basic":
        return [
            "REGISTER id=1 row=0 col=0 edges=0,1,2,3",
            "REGISTER id=2 row=0 col=1 edges=3,4,5,6",
            "PLACE id=1 rot=0",
            "PLACE id=2 rot=0",
            "ROTATE id=1 steps=1",
            "REPORT",
            "FILTER sort=id",
            "QUIT",
        ]
    if case_id == "02_smoke_workflow":
        return [
            "REGISTER id=7 row=5 col=5 edges=1,2,3,4",
            "REGISTER id=8 row=5 col=6 edges=4,8,8,8",
            "REGISTER id=9 row=6 col=5 edges=1,8,9,8",
            "PLACE id=7",
            "PLACE id=8 rot=0",
            "PLACE id=9 rot=3",
            "FILTER state=placed sort=fit order=desc limit=5",
            "REMOVE id=9",
            "ROLLBACK k=1",
            "REPORT",
            "EXIT",
        ]
    if case_id == "03_func_register":
        return [
            "REGISTER id=10 row=1 col=1 edges=1,2,3,4",
            "REGISTER id=10 row=2 col=2 edges=1,1,1,1",
            "REGISTER id=11 row=1 col=1 edges=2,2,2,2",
            "REGISTER id=9999 row=49 col=49 edges=9,9,9,9",
            "REGISTER id=12 row=0 col=49 edges=0,0,0,0",
            "FILTER sort=slot order=asc",
            "REPORT",
            "QUIT",
        ]
    if case_id == "04_func_place_score":
        return [
            "REGISTER id=1 row=1 col=1 edges=1,2,3,4",
            "REGISTER id=2 row=0 col=1 edges=7,7,1,7",
            "REGISTER id=3 row=1 col=2 edges=2,7,7,7",
            "REGISTER id=4 row=2 col=1 edges=7,7,7,3",
            "REGISTER id=5 row=1 col=0 edges=7,4,7,7",
            "PLACE id=1",
            "PLACE id=2",
            "PLACE id=3",
            "PLACE id=4",
            "PLACE id=5",
            "FILTER sort=id",
            "REPORT",
        ]
    if case_id == "05_func_rotate":
        return [
            "REGISTER id=20 row=0 col=1 edges=1,2,3,4",
            "REGISTER id=21 row=1 col=1 edges=4,3,2,1",
            "PLACE id=20",
            "PLACE id=21",
            "ROTATE id=21 steps=1",
            "ROTATE id=21 steps=2",
            "ROTATE id=20 steps=3",
            "FILTER state=placed sort=rot order=desc",
            "REPORT",
        ]
    if case_id == "06_func_remove":
        return [
            "REGISTER id=30 row=2 col=2 edges=0,1,2,3",
            "REGISTER id=31 row=2 col=3 edges=3,9,9,9",
            "REGISTER id=32 row=3 col=2 edges=0,9,9,9",
            "PLACE id=30",
            "PLACE id=31",
            "PLACE id=32 rot=2",
            "REMOVE id=31",
            "REMOVE id=32",
            "REMOVE id=30",
            "REPORT",
            "FILTER state=idle sort=id",
            "ROLLBACK k=3",
            "FILTER state=placed sort=id",
        ]
    if case_id == "07_func_rollback":
        return [
            "REGISTER id=40 row=4 col=4 edges=1,1,1,1",
            "REGISTER id=41 row=4 col=5 edges=1,2,3,4",
            "REGISTER id=42 row=5 col=4 edges=1,2,3,4",
            "PLACE id=40",
            "PLACE id=41",
            "ROTATE id=41 steps=1",
            "PLACE id=42",
            "REMOVE id=40",
            "ROLLBACK k=2",
            "FILTER sort=id",
            "ROLLBACK k=99",
            "ROLLBACK k=1",
            "REPORT",
        ]
    if case_id == "08_func_filter_sort":
        return [
            "REGISTER id=50 row=0 col=0 edges=0,0,0,0",
            "REGISTER id=51 row=0 col=0 edges=0,0,0,0",
            "REGISTER id=52 row=0 col=1 edges=0,1,0,0",
            "REGISTER id=53 row=1 col=0 edges=0,0,1,0",
            "REGISTER id=54 row=1 col=1 edges=0,0,0,1",
            "PLACE id=50",
            "PLACE id=52",
            "PLACE id=54 rot=2",
            "PLACE id=53 rot=1",
            "FILTER state=idle sort=fit order=desc",
            "FILTER state=placed sort=slot order=desc limit=2",
            "FILTER sort=id order=desc minfit=0",
            "FILTER sort=rot order=asc",
        ]
    if case_id == "09_func_filter_range":
        return [
            "REGISTER id=60 row=3 col=3 edges=1,2,3,4",
            "REGISTER id=61 row=3 col=4 edges=4,0,0,0",
            "REGISTER id=62 row=4 col=3 edges=1,0,0,0",
            "REGISTER id=63 row=5 col=5 edges=0,0,0,0",
            "PLACE id=60",
            "PLACE id=61",
            "PLACE id=62",
            "FILTER row=3 sort=id",
            "FILTER col=3 sort=fit order=desc",
            "FILTER minfit=25 sort=fit limit=2",
            "FILTER state=idle row=5",
            "FILTER limit=0 sort=slot",
        ]
    if case_id == "10_func_report":
        return [
            "REGISTER id=70 row=1 col=1 edges=1,2,3,4",
            "REGISTER id=71 row=0 col=1 edges=0,0,1,0",
            "REGISTER id=72 row=1 col=2 edges=0,0,0,2",
            "REGISTER id=73 row=2 col=1 edges=3,0,0,0",
            "REGISTER id=74 row=1 col=0 edges=0,4,0,0",
            "PLACE id=71",
            "PLACE id=72",
            "PLACE id=73",
            "PLACE id=74",
            "PLACE id=70",
            "FILTER state=placed sort=fit order=desc",
            "REPORT",
        ]
    if case_id == "11_edge_empty":
        return [
            "",
            "   ",
            "REPORT",
            "FILTER sort=id",
            "FILTER state=any limit=0 sort=fit order=asc",
            "REPORT",
            "QUIT",
            "REGISTER id=1 row=0 col=0 edges=0,0,0,0",
        ]
    if case_id == "12_edge_thresholds":
        return [
            "REGISTER id=80 row=0 col=0 edges=1,2,3,4",
            "REGISTER id=81 row=0 col=1 edges=4,4,4,4",
            "PLACE id=80",
            "PLACE id=81 rot=0",
            "ROTATE id=81 steps=3",
            "FILTER minfit=0 sort=id",
            "FILTER minfit=25 sort=id",
            "FILTER minfit=26 sort=id",
            "FILTER minfit=100 sort=id",
            "REPORT",
            "REGISTER id=82 row=1 col=1 edges=1,3,2,4",
            "REGISTER id=83 row=1 col=2 edges=0,0,2,0",
            "PLACE id=83",
            "PLACE id=82",
            "FILTER minfit=50 sort=id",
            "REPORT",
        ]
    if case_id == "13_edge_zero_neg":
        return [
            "REGISTER id=0 row=0 col=0 edges=0,0,0,0",
            "REGISTER id=90 row=-1 col=0 edges=0,0,0,0",
            "REGISTER id=91 row=0 col=50 edges=0,0,0,0",
            "REGISTER id=92 row=0 col=0 edges=-1,0,0,0",
            "REGISTER id=93 row=0 col=0 edges=0,0,0",
            "REGISTER id=94 row=0 col=0 edges=10,0,0,0",
            "REGISTER id=95 row=0 col=0 edges=0,0,0,0",
            "PLACE id=95 rot=4",
            "PLACE id=95 rot=0",
            "ROTATE id=95 steps=0",
            "ROTATE id=95 steps=4",
            "ROTATE id=95 steps=1",
            "REMOVE id=95",
            "ROLLBACK k=256",
            "FILTER row=0 col=0 sort=id",
        ]
    if case_id == "14_edge_single_ties":
        return [
            "REGISTER id=100 row=0 col=0 edges=0,0,0,0",
            "REGISTER id=101 row=0 col=1 edges=1,1,1,1",
            "REGISTER id=102 row=0 col=2 edges=2,2,2,2",
            "REGISTER id=103 row=0 col=3 edges=3,3,3,3",
            "PLACE id=100",
            "PLACE id=101 rot=3 steps=0",
            "PLACE id=102",
            "PLACE id=103",
            "ROTATE id=103 steps=1",
            "FILTER sort=fit order=asc limit=2",
            "FILTER sort=fit order=desc limit=2",
            "FILTER sort=slot order=desc limit=3",
            "REPORT",
        ]
    if case_id == "15_cf_early_exits":
        return [
            "REPORT",
            "EXIT",
            "REGISTER id=1 row=0 col=0 edges=0,0,0,0",
            "THIS_WILL_NOT_RUN",
        ]
    if case_id == "16_cf_loop_continue":
        return [
            "register id=110 row=6 col=6 edges=1,2,3,4",
            "REGISTER id=111 row=6 col=7 edges=4,5,6,7",
            "PLACE id=110",
            "",
            "bogus",
            "ROTATE id=111 steps=1",
            "PLACE id=111 rot=2",
            "FILTER state=placed sort=id",
            "REPORT",
            "remove id=111",
            "report",
            "QUIT",
        ]
    if case_id == "17_err_syntax_args":
        return [
            "REGISTER",
            "REGISTER id=1 row=0 col=0",
            "REGISTER id=1 row=0 col=0 edges=1,2,3",
            "REGISTER id=1 row=0 col=0 edges=1,2,3,4 extra=9",
            "PLACE id=1 id=2",
            "PLACE id=1 rot=9",
            "ROTATE id=1 steps=0",
            "REMOVE id=abc",
            "ROLLBACK k=-1",
            "FILTER sort=color",
            "FILTER order=sideways",
            "FILTER limit=10000",
            "FILTER row=1 row=2",
            "REPORT extra=1",
            "REGISTER id=1 row=0 col=0 edges=1,2,3,4",
            "PLACE id=1 rot=0",
        ]
    if case_id == "18_err_domain_recovery":
        return [
            "PLACE id=999",
            "ROTATE id=999 steps=1",
            "REMOVE id=999",
            "ROLLBACK k=1",
            "REGISTER id=120 row=0 col=0 edges=1,2,3,4",
            "PLACE id=120",
            "PLACE id=120",
            "ROTATE id=120 steps=1",
            "REMOVE id=120",
            "REMOVE id=120",
            "REGISTER id=121 row=0 col=0 edges=0,0,0,0",
            "REGISTER id=120 row=2 col=2 edges=0,0,0,0",
            "ROLLBACK k=2",
            "PLACE id=120",
            "FILTER state=placed sort=id",
            "REPORT",
        ]
    if case_id == "19_stress_scale":
        out = []
        for i in range(180):
            row, col = divmod(i, 20)
            edges = f"{i % 10},{(i + 1) % 10},{(i + 2) % 10},{(i + 3) % 10}"
            out.append(f"REGISTER id={i + 200} row={row} col={col} edges={edges}")
        for i in range(180):
            out.append(f"PLACE id={i + 200} rot={i % 4}")
        for j in range(65):
            pid = 200 + rng.randrange(180)
            choice = j % 5
            if choice == 0:
                out.append(f"ROTATE id={pid} steps={1 + j % 3}")
            elif choice == 1:
                out.append(f"REMOVE id={pid}")
            elif choice == 2:
                out.append(f"FILTER minfit={j % 76} sort=fit limit=5")
            elif choice == 3:
                out.append("REPORT")
            else:
                out.append(f"ROLLBACK k={1 + j % 4}")
        out.append("REPORT")
        out.append("QUIT")
        return out

    # 20_stress_adversarial_churn
    out = []
    for cycle in range(90):
        pid = 500 + cycle
        row, col = divmod(cycle, 10)
        out.append(f"REGISTER id={pid} row={row} col={col} edges={cycle % 10},{cycle % 9},{(cycle + 2) % 10},{(cycle + 3) % 10}")
        out.append(f"PLACE id={pid} rot={cycle % 4}")
        if cycle % 2 == 0:
            out.append(f"ROTATE id={pid} steps={1 + cycle % 3}")
        if cycle % 3 == 0:
            out.append(f"REMOVE id={pid}")
        if cycle % 4 == 0:
            out.append(f"ROLLBACK k={1 + cycle % 3}")
        if cycle % 5 == 0:
            out.append(f"FILTER row={row} sort=id limit=3")
        if cycle % 7 == 0:
            out.append("REPORT")
    out.append("REPORT")
    out.append("QUIT")
    return out


CASES = [
    ("01_smoke_basic", "smoke", "Register, place, rotate and inspect a two-tile picture"),
    ("02_smoke_workflow", "smoke", "Complete workflow with filter, remove and rollback"),
    ("03_func_register", "functional", "Registration bounds, duplicate id and slot collision"),
    ("04_func_place_score", "functional", "Four-neighbour match scoring and placement order"),
    ("05_func_rotate", "functional", "Incremental quarter-turn rotation and grade changes"),
    ("06_func_remove", "functional", "Removal, idle history and rollback of removals"),
    ("07_func_rollback", "functional", "Nested place/rotate/remove rollback chains"),
    ("08_func_filter_sort", "functional", "State filters and every sort/order combination"),
    ("09_func_filter_range", "functional", "Row, column, minfit and limit range scanning"),
    ("10_func_report", "functional", "Mean, median, p90 and perfect-score aggregation"),
    ("11_edge_empty", "boundary", "Blank input and aggregates over an empty repository"),
    ("12_edge_thresholds", "boundary", "Exact 0/25/50/100 fit threshold sweeps"),
    ("13_edge_zero_neg", "boundary", "Zero, negative and out-of-range scalar arguments"),
    ("14_edge_single_ties", "boundary", "Single pieces, equal fits and deterministic tie breaks"),
    ("15_cf_early_exits", "control_flow", "EXIT short-circuits the remaining stdin lines"),
    ("16_cf_loop_continue", "control_flow", "Case folding, blanks, unknown commands and recovery"),
    ("17_err_syntax_args", "error_handling", "Malformed tokens, duplicate keys and stray arguments"),
    ("18_err_domain_recovery", "error_handling", "Unknown ids and invalid states followed by valid recovery"),
    ("19_stress_scale", "stress", "620 deterministic commands over a 180-piece scale board"),
    ("20_stress_adversarial_churn", "stress", "Interleaved create, place, rotate, remove and rollback churn"),
]


def main():
    """Write all .in files plus the schema-2.0 manifest."""
    cases_dir = ROOT / "cases"
    cases_dir.mkdir(parents=True, exist_ok=True)
    records = []
    for index, (case_id, tag, description) in enumerate(CASES):
        transcript = lines_for_case(case_id, tag)
        payload = "\n".join(transcript)
        if payload:
            payload += "\n"
        in_file = f"cases/{case_id}.in"
        (ROOT / in_file).write_text(payload, encoding="utf-8")
        records.append({
            "id": case_id,
            "tag": tag,
            "in_file": in_file,
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
        if index == 0:
            assert len(transcript) > 0
    manifest = {
        "schema_version": "2.0",
        "task_id": "p243_picture_perfect",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(records)} cases")


if __name__ == "__main__":
    main()
