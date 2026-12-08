"""Generate the deterministic Model-B case corpus and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
EXPECTED = []


def add(cid, tag, text, description):
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / f"{cid}.in"
    body = text.strip("\n")
    path.write_text(body + "\n" if body else "", encoding="utf-8")
    EXPECTED.append({
        "id": cid, "tag": tag, "in_file": f"cases/{cid}.in",
        "out_file": f"cases/{cid}.out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


def stress_scale():
    lines = ["INIT capacity=90 oxygen=190"]
    sites = ["reef", "cave", "wreck"]
    for i in range(596):
        pick = RNG.randrange(100)
        if i % 47 == 0:
            lines.append("INIT capacity=%d oxygen=%d" % (70 + i % 31, 150 + i % 51))
        elif pick < 43:
            lines.append("DIVE site=" + sites[RNG.randrange(3)])
        elif pick < 69:
            lines.append("COLLECT id=%d" % (1 + RNG.randrange(18)))
        elif pick < 78:
            lines.append("SURFACE")
        elif pick < 87:
            lines.append("ROLLBACK steps=%d" % (1 + RNG.randrange(2)))
        elif pick < 96:
            lines.append("REPORT top=%d min_value=%d" % (1 + RNG.randrange(5), RNG.randrange(45)))
        else:
            lines.append("REPORT top=10")
    return "\n".join(lines)


def stress_churn():
    lines = ["INIT capacity=44 oxygen=160", "DIVE site=wreck", "COLLECT id=1"]
    for i in range(218):
        phase = i % 11
        if phase == 0:
            lines.append("INIT capacity=%d oxygen=%d" % (30 + i % 21, 90 + i % 31))
            lines.append("DIVE site=reef")
        elif phase == 2:
            lines.append("DIVE site=cave")
        elif phase == 3:
            lines.append("COLLECT id=%d" % (1 + i % 4))
        elif phase == 4:
            lines.append("ROLLBACK steps=1")
        elif phase == 5:
            lines.append("SURFACE")
        elif phase == 7:
            lines.append("REPORT min_value=%d top=2" % (i % 17))
        elif phase == 9:
            lines.append("ROLLBACK steps=2")
        else:
            lines.append("REPORT top=%d" % (1 + i % 3))
    return "\n".join(lines)


add("01_smoke_basic", "smoke",
    "INIT\nDIVE site=reef\nREPORT top=2\nEXIT\n",
    "Initialise, one reef dive and a compact report.")
add("02_smoke_workflow", "smoke",
    "INIT capacity=40 oxygen=120\nDIVE site=cave\nCOLLECT id=1\nSURFACE\nREPORT top=5\nQUIT\n",
    "Full dive-collect-surface-report workflow with QUIT.")
add("03_func_dive_collect_surface", "functional",
    "INIT\nDIVE site=reef\nCOLLECT id=1\nDIVE site=cave\nCOLLECT id=2\nSURFACE\nREPORT top=4\n",
    "Two dives, two collections, scoring and report.")
add("04_func_multisite", "functional",
    "INIT capacity=70 oxygen=140\nDIVE site=reef\nDIVE site=cave\nDIVE site=wreck\nCOLLECT id=1\nCOLLECT id=3\nREPORT min_value=30 top=5\n",
    "All site profiles and value filtering.")
add("05_func_rollback_one", "functional",
    "INIT\nDIVE site=reef\nCOLLECT id=1\nROLLBACK steps=1\nREPORT top=3\n",
    "Single-step rollback restores pre-collect cargo.")
add("06_func_rollback_chain", "functional",
    "INIT\nDIVE site=reef\nCOLLECT id=1\nDIVE site=cave\nCOLLECT id=2\nROLLBACK steps=3\nROLLBACK\nREPORT top=3\n",
    "Chained rollback to earlier snapshots.")
add("07_func_report_filter", "functional",
    "INIT\nDIVE site=reef\nCOLLECT id=1\nDIVE site=cave\nDIVE site=wreck\nCOLLECT id=3\nREPORT min_value=60 top=2\n",
    "Report filter and bounded artifact ordering.")
add("08_func_leaderboard", "functional",
    "INIT\nDIVE site=wreck\nCOLLECT id=1\nSURFACE\nINIT oxygen=150\nDIVE site=cave\nCOLLECT id=1\nSURFACE\nREPORT top=3\n",
    "Archive two runs and rank the leaderboard.")
add("09_func_capacity_recovery", "functional",
    "INIT capacity=4\nDIVE site=wreck\nCOLLECT id=1\nCOLLECT id=1\nSURFACE\nREPORT top=3\n",
    "Capacity rejection followed by a valid surface.")
add("10_func_surfaced_guard", "functional",
    "INIT\nDIVE site=reef\nCOLLECT id=1\nSURFACE\nDIVE site=cave\nCOLLECT id=1\nREPORT top=2\n",
    "Surfaced-state guards still permit reporting.")
add("11_edge_empty", "boundary",
    "\n\nINIT\n\nREPORT top=10\n\nEXIT\n",
    "Blank lines and an empty expedition report.")
add("12_edge_thresholds", "boundary",
    "INIT oxygen=9\nDIVE site=reef\nINIT oxygen=10\nDIVE site=reef\nINIT capacity=3 oxygen=40\nDIVE site=reef\nCOLLECT id=1\nREPORT top=2\n",
    "Exact oxygen and capacity boundaries.")
add("13_edge_zero_neg_extremes", "boundary",
    "INIT capacity=0\nINIT oxygen=-5\nINIT capacity=500 oxygen=200\nCOLLECT id=0\nROLLBACK steps=-2\nREPORT min_value=0 top=1\n",
    "Zero, negative and maximum option sweeps.")
add("14_edge_single_and_ties", "boundary",
    "INIT\nDIVE site=reef\nSURFACE\nINIT\nDIVE site=reef\nSURFACE\nINIT\nDIVE site=reef\nSURFACE\nREPORT top=3\n",
    "Equal zero-cargo scores resolved by run id.")
add("15_cf_early_exits", "control_flow",
    "INIT\nQUIT\nREPORT top=5\nDIVE site=reef\n",
    "QUIT short-circuits all following input.")
add("16_cf_loop_continue_break", "control_flow",
    "INIT\nDIVE site=moon\nDIVE site=reef\nCOLLECT id=9\nCOLLECT id=1\nSURFACE\nROLLBACK steps=9\nREPORT top=2\nEXIT\nREPORT top=1\n",
    "Error recovery, guard return and EXIT break paths.")
add("17_err_syntax_args", "error_handling",
    "INIT capacity=x\nDIVE site=moon\nCOLLECT\nSURFACE extra=1\nROLLBACK steps=0\nREPORT min_value=abc\nINIT\nDIVE site=reef\nCOLLECT id=1\nREPORT top=2\n",
    "Malformed numeric/extra arguments then valid recovery.")
add("18_err_domain_recovery", "error_handling",
    "INIT capacity=2\nDIVE site=wreck\nCOLLECT id=7\nCOLLECT id=1\nCOLLECT id=1\nSURFACE\nINIT\nDIVE site=cave\nCOLLECT id=1\nSURFACE\nREPORT top=2\n",
    "Missing id, capacity and double-collect errors with recovery.")
add("19_stress_scale", "stress", stress_scale(),
    "596 deterministic mixed commands exercising every subsystem.")
add("20_stress_adversarial_churn", "stress", stress_churn(),
    "Interleaved create/collect/rollback/surface/report churn cycles.")

manifest = {
    "schema_version": "2.0", "task_id": "p103_underwater_treasure_hunter",
    "default_timeout_ms": 2000, "float_tol": None, "cases": EXPECTED,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(EXPECTED)} cases")
