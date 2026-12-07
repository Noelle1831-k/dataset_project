import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"
TASK_ID = "p393_number_connect"
CASES = []


def add(case_id, tag, lines, description):
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "lines": lines,
            "description": description,
        }
    )


def write_manifest():
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        manifest["cases"].append(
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
    text = json.dumps(manifest, indent=2)
    (BASE / "manifest.json").write_text(text + "\n", encoding="utf-8")


add(
    "01_smoke_basic",
    "smoke",
    [
        "INIT 3 3 3",
        "SET 1 1 1",
        "SET 1 2 2",
        "SET 1 3 3",
        "STEP 1 1",
        "STEP 1 2",
        "STEP 1 3",
        "STATS",
    ],
    "Minimal three-cell straight path and completion score.",
)
add(
    "02_smoke_workflow",
    "smoke",
    [
        "INIT 4 4 5",
        "SET 1 1 1",
        "SET 1 2 2",
        "SET 2 2 3",
        "SET 2 3 4",
        "SET 3 3 5",
        "TOP 2",
        "STEP 1 1",
        "STEP 1 2",
        "STEP 2 2",
        "STEP 2 3",
        "STEP 3 3",
        "QUERY 1 1 4 4",
        "STATS",
        "UNDO",
        "TOP 1",
        "STATS",
    ],
    "Full setup, ranking, path, query, statistics and undo workflow.",
)

add(
    "03_func_board_crud",
    "functional",
    [
        "INIT 3 4 6",
        "SET 3 4 6",
        "QUERY 1 1 3 4",
        "SET 3 4 0",
        "QUERY 1 1 3 4",
        "SET 1 1 1",
        "SET 1 1 2",
        "QUERY 1 1 1 1",
        "UNDO",
        "QUERY 1 1 1 1",
        "SET 2 2 3",
        "SET 2 2 0",
        "UNDO",
        "STATS",
    ],
    "Create, overwrite, delete and restore cells through undo.",
)
add(
    "04_func_sequence_path",
    "functional",
    [
        "INIT 4 4 4",
        "SET 2 2 1",
        "SET 2 3 2",
        "SET 3 3 3",
        "SET 3 2 4",
        "STEP 2 2",
        "STEP 2 3",
        "STEP 3 3",
        "STEP 3 2",
        "TOP 1",
        "STATS",
    ],
    "Four-step orthogonal consecutive path reaching completion.",
)
add(
    "05_func_ranking_ties",
    "functional",
    [
        "INIT 5 5 3",
        "SET 2 3 1",
        "SET 3 2 1",
        "SET 3 4 1",
        "SET 4 3 1",
        "SET 3 3 2",
        "TOP 10",
        "STEP 2 3",
        "STEP 3 3",
        "SET 3 2 0",
        "SET 3 4 0",
        "SET 4 3 0",
        "SET 3 2 3",
        "STEP 3 2",
        "TOP 3",
        "STATS",
    ],
    "Equal-mobility candidates resolved by centre and row-column ties.",
)
add(
    "06_func_range_queries",
    "functional",
    [
        "INIT 4 5 8",
        "SET 1 1 2",
        "SET 1 5 7",
        "SET 2 2 3",
        "SET 3 4 8",
        "SET 4 1 1",
        "QUERY 1 1 4 5",
        "QUERY 1 5 4 1",
        "QUERY 2 2 2 2",
        "QUERY 2 3 3 4",
        "QUERY 4 4 1 1",
        "STATS",
    ],
    "Inclusive normalized rectangle scans with empty-range cases.",
)
add(
    "07_func_undo_replay",
    "functional",
    [
        "INIT 4 4 6",
        "SET 1 1 1",
        "SET 1 2 2",
        "SET 2 2 3",
        "STEP 1 1",
        "STEP 1 2",
        "UNDO",
        "UNDO",
        "UNDO",
        "SET 2 2 3",
        "STEP 1 1",
        "STEP 1 2",
        "STEP 2 2",
        "STATS",
        "UNDO",
        "TOP 3",
    ],
    "Repeated undo across path and cell operations, then replay.",
)
add(
    "08_func_stats_aggregation",
    "functional",
    [
        "INIT 3 3 5",
        "SET 1 1 1",
        "SET 1 2 2",
        "SET 2 1 3",
        "SET 3 3 4",
        "SET 3 1 5",
        "QUERY 1 1 3 3",
        "STATS",
        "STEP 1 1",
        "STEP 1 2",
        "STATS",
        "UNDO",
        "SET 3 1 0",
        "STATS",
    ],
    "Integer sum, floor mean, occupancy and score statistics.",
)
add(
    "09_func_complete_and_overflow",
    "functional",
    [
        "INIT 2 2 2",
        "SET 1 1 1",
        "SET 1 2 2",
        "STEP 1 1",
        "STEP 1 2",
        "STEP 2 2",
        "TOP 2",
        "UNDO",
        "STEP 1 2",
        "STEP 1 2",
        "STATS",
    ],
    "Completion guard, redundant step, ranking at completion and reopen.",
)
add(
    "10_func_cross_state",
    "functional",
    [
        "INIT 3 3 4",
        "SET 2 2 1",
        "SET 2 3 2",
        "STEP 2 2",
        "STEP 2 3",
        "QUERY 1 1 3 3",
        "TOP 2",
        "INIT 2 3 4",
        "SET 1 1 1",
        "SET 1 2 2",
        "SET 1 3 3",
        "SET 2 3 4",
        "STEP 1 1",
        "STEP 1 2",
        "TOP 5",
        "UNDO",
        "STATS",
        "UNDO",
    ],
    "Reinitialization clears board and history before a new scenario.",
)

add(
    "21_func_ranking_mobility",
    "functional",
    [
        "INIT 5 5 4",
        "SET 3 1 1",
        "SET 3 5 1",
        "SET 3 2 2",
        "SET 3 3 3",
        "SET 3 4 4",
        "TOP 5",
        "STEP 3 1",
        "TOP 3",
        "STEP 3 2",
        "STEP 3 3",
        "STEP 3 4",
        "STATS",
    ],
    "Look-ahead mobility outranks an equally central dead-end branch.",
)
add(
    "22_func_delete_restore",
    "functional",
    [
        "INIT 2 3 5",
        "SET 1 1 1",
        "SET 1 2 2",
        "STEP 1 1",
        "SET 1 1 0",
        "UNDO",
        "SET 1 2 0",
        "QUERY 1 1 2 3",
        "SET 2 2 4",
        "SET 2 2 0",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
    ],
    "Path protection, empty deletion and inverse restoration.",
)

add(
    "11_edge_empty",
    "boundary",
    ["   ", "", "\t", "  ", ""],
    "Whitespace-only input produces no output.",
)
add(
    "12_edge_thresholds",
    "boundary",
    [
        "INIT 20 20 400",
        "SET 1 1 1",
        "SET 20 20 400",
        "QUERY 1 1 20 20",
        "TOP 1",
        "SET 20 20 0",
        "UNDO",
        "SET 20 20 400",
        "INIT 1 1 1",
        "SET 1 1 1",
        "TOP 1",
        "STEP 1 1",
        "STEP 1 1",
        "TOP 1",
        "STATS",
        "UNDO",
        "STATS",
        "QUERY 1 1 1 1",
    ],
    "Maximum dimensions, target, coordinate edges and exact equality guards.",
)
add(
    "13_edge_zero_neg_extremes",
    "boundary",
    [
        "SET 0 0 0",
        "INIT 0 3 3",
        "INIT 3 0 3",
        "INIT 3 3 0",
        "INIT 3 3 10",
        "INIT 2 2 2",
        "SET 0 1 1",
        "SET 1 1 -1",
        "SET 1 1 0",
        "SET 1 1 3",
        "QUERY -1 1 2 2",
        "QUERY 1 1 3 2",
        "TOP 0",
        "TOP -2",
        "SET 1 1 1",
        "SET 2 2 2",
        "STEP 2 2",
        "STEP 1 1",
        "STEP 2 2",
        "QUERY 1 1 2 2",
    ],
    "Zeros, negatives, out-of-range dimensions and extreme arguments.",
)
add(
    "14_edge_single_and_ties",
    "boundary",
    [
        "INIT 1 1 1",
        "SET 1 1 1",
        "TOP 1",
        "STEP 1 1",
        "TOP 1",
        "QUERY 1 1 1 1",
        "UNDO",
        "TOP 1",
        "INIT 2 1 2",
        "SET 1 1 1",
        "SET 2 1 1",
        "TOP 1",
        "STEP 1 1",
        "STEP 1 1",
        "STATS",
    ],
    "Single-cell board, completed top-k and duplicate-value tie breaks.",
)

add(
    "15_cf_early_exits",
    "control_flow",
    [
        "INIT 3 3 3",
        "SET 1 1 1",
        "TOP 2",
        "QUIT",
        "STEP 1 1",
        "STATS",
        "THIS_IS_IGNORED",
    ],
    "QUIT terminates before later commands are executed.",
)
add(
    "16_cf_loop_continue_break",
    "control_flow",
    [
        "",
        "INIT 3 3 3",
        "SET 1 1 1",
        "STEP 2 1",
        "SET 1 2 2",
        "STEP 1 1",
        "STEP 1 2",
        "SET 2 2 3",
        "STEP 2 2",
        "STEP 2 2",
        "",
        "TOP 4",
        "QUERY 1 1 3 3",
        "UNDO",
        "TOP 1",
        "STATS",
        "QUIT",
        "STEP 1 1",
    ],
    "Blank-skipping loop with failed guards, break on QUIT and retries.",
)

add(
    "17_err_syntax_args",
    "error_handling",
    [
        "STATS extra",
        "INIT",
        "INIT 3 3",
        "INIT 3 x 3",
        "SET 1 2",
        "SET 1 2 3 4",
        "SET 1.5 2 3",
        "STEP 1",
        "STEP a b",
        "UNDO now",
        "QUERY 1 2 3",
        "QUERY 1 2 3 x",
        "TOP",
        "TOP 2 3",
        "BOGUS 1 2",
        "INIT 3 3 3",
        "STATS",
    ],
    "Malformed arities, floats and token types followed by recovery.",
)
add(
    "18_err_domain_recovery",
    "error_handling",
    [
        "INIT 3 3 3",
        "SET 9 9 1",
        "SET 1 1 4",
        "SET 2 2 0",
        "STEP 1 1",
        "STEP 1 2",
        "UNDO",
        "UNDO",
        "SET 1 1 1",
        "SET 1 2 2",
        "STEP 1 1",
        "STEP 1 2",
        "STEP 1 2",
        "SET 1 1 0",
        "TOP 2",
        "STATS",
    ],
    "Domain failures leave state stable and valid commands recover.",
)

add(
    "19_stress_scale",
    "stress",
    [f"INIT 20 20 300"],
    "Large snake path with interleaved range and ranking queries.",
)
scale = CASES[-1]["lines"]
positions = []
for row in range(1, 16):
    columns = range(1, 21) if row % 2 == 1 else range(20, 0, -1)
    for col in columns:
        positions.append((row, col))
positions = positions[:300]
for index, (row, col) in enumerate(positions, 1):
    scale.append(f"SET {row} {col} {index}")
for index, (row, col) in enumerate(positions, 1):
    scale.append(f"STEP {row} {col}")
    if index % 20 == 0:
        scale.append("QUERY 1 1 20 20")
    if index % 45 == 0:
        scale.append("TOP 3")
scale.append("STATS")

add(
    "20_stress_adversarial_churn",
    "stress",
    [
        "INIT 3 4 6",
        "SET 1 1 1",
        "SET 1 2 2",
        "SET 2 2 3",
        "SET 2 3 4",
        "SET 3 3 5",
        "SET 3 4 6",
    ],
    "Deterministic churn of set, step, undo, query, top and stats.",
)
rng = random.Random(2026)
churn = CASES[-1]["lines"]
for index in range(560):
    choice = rng.randint(0, 99)
    if choice < 38:
        churn.append(f"SET {rng.randint(1, 3)} {rng.randint(1, 4)} {rng.randint(-1, 7)}")
    elif choice < 55:
        churn.append(f"STEP {rng.randint(1, 3)} {rng.randint(1, 4)}")
    elif choice < 70:
        churn.append("UNDO")
    elif choice < 87:
        churn.append(
            f"QUERY {rng.randint(0, 4)} {rng.randint(0, 5)} "
            f"{rng.randint(1, 3)} {rng.randint(1, 4)}"
        )
    else:
        churn.append(f"TOP {rng.randint(1, 5)}")
churn.append("STATS")
churn.append("QUERY 1 1 3 4")
churn.append("STATS")

CASES_DIR.mkdir(parents=True, exist_ok=True)
for case in CASES:
    text = "\n".join(case["lines"])
    if text != "":
        text += "\n"
    (CASES_DIR / f"{case['id']}.in").write_text(text, encoding="utf-8")
write_manifest()
print(f"generated {len(CASES)} cases")
