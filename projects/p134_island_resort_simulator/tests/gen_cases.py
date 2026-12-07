import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"


def block(lines):
    return "\n".join(lines) + "\n"


def stress_scale():
    lines = ["INIT 10000000"]
    kinds = ["HOTEL", "RESTAURANT", "WATER", "SPA"]
    for i in range(1, 61):
        kind = kinds[(i - 1) % 4]
        lines.append(f"BUILD {i} {kind} {1 + (i - 1) % 9}")
    for i in range(1, 81):
        pref = kinds[(i - 1) % 4] if i % 7 else "ANY"
        lines.append(f"GUEST {100 + i} {1 + i % 30} {1 + i % 20} {pref}")
    for _ in range(400):
        lines.append("STEP 1")
    for _ in range(20):
        lines.append("RANK 10")
    for _ in range(20):
        lines.append("REPORT STATS")
    lines.append("QUIT")
    return block(lines)


def stress_churn():
    rng = random.Random(2026)
    lines = ["INIT 1000000"]
    kinds = ["HOTEL", "RESTAURANT", "WATER", "SPA"]
    facility_ids = []
    guest_ids = []
    for _ in range(698):
        action = rng.randint(1, 10)
        if action <= 2 and len(facility_ids) < 40:
            fid = 1 + len(facility_ids)
            facility_ids.append(fid)
            lines.append(f"BUILD {fid} {kinds[fid % 4]} {1 + fid % 9}")
        elif action <= 4 and len(guest_ids) < 80:
            gid = 1001 + len(guest_ids)
            guest_ids.append(gid)
            pref = "ANY" if gid % 5 == 0 else kinds[gid % 4]
            lines.append(f"GUEST {gid} {1 + gid % 30} {1 + gid % 20} {pref}")
        elif action <= 7:
            lines.append(f"STEP {1 + rng.randint(0, 2)}")
        elif action == 8:
            lines.append(f"UNDO {1 + rng.randint(0, 2)}")
        elif action == 9 and facility_ids:
            lines.append(f"REPORT FAC {rng.choice(facility_ids)}")
        else:
            lines.append(rng.choice(["REPORT STATS", "REPORT GUEST 1001", "RANK 5"]))
    lines.append("QUIT")
    return block(lines)


def all_cases():
    return [
        ("01_smoke_basic", "smoke", "Basic init, build, guest and one step.",
         block(["INIT 5000", "BUILD 1 HOTEL 2", "GUEST 10 2 3 ANY", "STEP 1",
                "REPORT STATS", "QUIT"])),
        ("02_smoke_workflow", "smoke", "Resort workflow with several facility types.",
         block(["INIT 9000", "BUILD 3 HOTEL 1", "BUILD 4 WATER 2", "BUILD 5 SPA 1",
                "GUEST 20 4 2 WATER", "STEP 3", "REPORT FAC 4", "REPORT GUEST 20",
                "RANK 3", "QUIT"])),
        ("03_func_build_economy", "functional", "Build costs and capital checks.",
         block(["INIT 5000", "BUILD 1 HOTEL 1", "BUILD 2 RESTAURANT 2",
                "BUILD 3 WATER 3", "REPORT FAC 1", "REPORT STATS", "STEP 2",
                "REPORT STATS", "QUIT"])),
        ("04_func_guest_prefs", "functional", "Preference bonuses and mismatches.",
         block(["INIT 10000", "BUILD 7 SPA 2", "BUILD 8 HOTEL 1",
                "GUEST 1 3 2 SPA", "GUEST 2 3 2 HOTEL", "GUEST 3 3 2 WATER",
                "GUEST 4 3 2 ANY", "STEP 2", "REPORT GUEST 1", "REPORT GUEST 2",
                "REPORT GUEST 3", "REPORT GUEST 4", "REPORT STATS", "QUIT"])),
        ("05_func_step_aggregate", "functional", "Multi-day revenue and upkeep aggregation.",
         block(["INIT 12000", "BUILD 10 HOTEL 3", "BUILD 11 RESTAURANT 2",
                "GUEST 50 5 4 ANY", "STEP 2", "REPORT FAC 10", "REPORT FAC 11",
                "REPORT GUEST 50", "STEP 3", "REPORT GUEST 50", "REPORT STATS", "QUIT"])),
        ("06_func_undo_chain", "functional", "Undo restores several prior actions.",
         block(["INIT 6000", "BUILD 1 HOTEL 1", "BUILD 2 SPA 1", "GUEST 9 2 2 SPA",
                "STEP 1", "UNDO 2", "REPORT STATS", "UNDO 3", "REPORT STATS",
                "RANK 2", "QUIT"])),
        ("07_func_reports", "functional", "Facility, guest and statistics reports.",
         block(["INIT 8000", "BUILD 21 WATER 4", "BUILD 22 RESTAURANT 1",
                "GUEST 77 6 3 ANY", "STEP 4", "REPORT FAC 21", "REPORT FAC 22",
                "REPORT GUEST 77", "REPORT STATS", "QUIT"])),
        ("08_func_rank_ties", "functional", "Ranking with score and income ties.",
         block(["INIT 10000", "BUILD 5 HOTEL 2", "BUILD 6 HOTEL 2",
                "BUILD 7 SPA 2", "GUEST 30 3 3 ANY", "STEP 2", "RANK 3",
                "RANK 10", "REPORT STATS", "QUIT"])),
        ("09_func_cross_state", "functional", "Checkout, later guests and repeated reports.",
         block(["INIT 9000", "BUILD 1 RESTAURANT 2", "GUEST 1 1 2 RESTAURANT",
                "STEP 2", "REPORT GUEST 1", "GUEST 2 4 3 SPA", "STEP 3",
                "REPORT GUEST 2", "REPORT STATS", "QUIT"])),
        ("10_func_income_split", "functional", "Appeal-weighted integer income distribution.",
         block(["INIT 15000", "BUILD 40 HOTEL 1", "BUILD 41 SPA 3",
                "BUILD 42 WATER 2", "GUEST 60 2 7 ANY", "STEP 2", "REPORT FAC 40",
                "REPORT FAC 41", "REPORT FAC 42", "RANK 3", "QUIT"])),
        ("11_edge_empty", "boundary", "Whitespace-only input then quit.",
         "  \n\n\t\n   \nQUIT\n"),
        ("12_edge_thresholds", "boundary", "Exact argument and economy thresholds.",
         block(["INIT 0", "BUILD 1 HOTEL 1", "GUEST 1 1 1 ANY",
                "INIT 1000000000", "BUILD 1 HOTEL 9", "BUILD 2 SPA 1",
                "BUILD 3 WATER 0", "BUILD 4 WATER 10", "GUEST 10 30 20 ANY",
                "GUEST 11 31 1 ANY", "STEP 30", "UNDO 50", "REPORT STATS", "QUIT"])),
        ("13_edge_zero_neg_extremes", "boundary", "Zero capital, negative net and invalid negatives.",
         block(["INIT 0", "STEP 1", "REPORT STATS", "BUILD 1 HOTEL 1",
                "GUEST 1 -1 2 ANY", "GUEST 2 1 -2 ANY", "UNDO 0", "INIT 100",
                "BUILD 3 SPA 1", "GUEST 3 30 20 SPA", "STEP 30", "REPORT STATS",
                "REPORT GUEST 3", "QUIT"])),
        ("14_edge_single_ties", "boundary", "One facility and two identical ranking candidates.",
         block(["INIT 50000", "BUILD 9 HOTEL 2", "STEP 1", "REPORT STATS", "RANK 1",
                "BUILD 8 HOTEL 2", "GUEST 5 2 2 ANY", "STEP 2", "RANK 5",
                "REPORT FAC 8", "REPORT FAC 9", "QUIT"])),
        ("15_cf_early_exits", "control_flow", "Blank lines, immediate report and early quit.",
         block(["", "INIT 300", "REPORT STATS", "", "QUIT",
                "BUILD 1 HOTEL 1", "STEP 1", "REPORT STATS"])),
        ("16_cf_loop_continue_break", "control_flow", "Long day loops with checkouts and recovery.",
         block(["INIT 12000", "BUILD 1 HOTEL 2", "BUILD 2 WATER 2",
                "GUEST 1 1 3 WATER", "GUEST 2 30 2 ANY", "STEP 2", "REPORT GUEST 1",
                "STEP 28", "REPORT GUEST 2", "REPORT STATS", "GUEST 3 1 1 SPA",
                "STEP 1", "REPORT GUEST 3", "QUIT"])),
        ("17_err_syntax_args", "error_handling", "Malformed commands and argument types.",
         block(["INIT 100", "BOGUS 1", "INIT", "BUILD 1 HOTEL", "BUILD x HOTEL 1",
                "BUILD 2 hotel 1", "GUEST 1 2 3", "GUEST y 2 3 ANY",
                "STEP 0", "STEP 31", "UNDO 0", "UNDO 51", "REPORT FAC",
                "REPORT BAD 1", "REPORT STATS extra", "RANK 0", "RANK 65",
                "QUIT"])),
        ("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery.",
         block(["REPORT STATS", "STEP 1", "INIT 2000", "BUILD 1 HOTEL 1",
                "BUILD 1 SPA 1", "BUILD 2 SPA 1", "BUILD 3 SPA 1",
                "INIT 100", "BUILD 4 WATER 1", "GUEST 1 1 1 ANY",
                "REPORT FAC 99", "REPORT GUEST 99", "STEP 1", "UNDO 9",
                "BUILD 5 RESTAURANT 1", "GUEST 2 2 2 RESTAURANT", "STEP 2",
                "REPORT STATS", "QUIT"])),
        ("19_stress_scale", "stress", "Sixty facilities, eighty guests and 400 ticks.", stress_scale()),
        ("20_stress_adversarial_churn", "stress", "Interleaved add, step, undo, report and rank.", stress_churn()),
    ]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    records = []
    for cid, tag, desc, text in all_cases():
        in_name = f"{cid}.in"
        out_name = f"{cid}.out"
        (CASES / in_name).write_text(text, encoding="utf-8")
        records.append({
            "id": cid,
            "tag": tag,
            "in_file": f"cases/{in_name}",
            "out_file": f"cases/{out_name}",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p134_island_resort_simulator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    (BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"wrote {len(records)} cases")


if __name__ == "__main__":
    main()
