"""Deterministic generation of the 20-case cross-language acceptance suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"


def case_inputs():
    """Build the hand-authored semantic cases plus seeded stress streams."""
    lines = {}
    lines["01_smoke_basic"] = """INIT w=5 h=5 start=0,0 exit=4,4
PLACE r=1 c=0
PLACE r=2 c=0
MOVE dir=D
QUERY cell r=2 c=0
REPORT
EXIT
"""
    lines["02_smoke_workflow"] = """INIT w=6 h=6 start=0,0 exit=5,5
PLACE r=1 c=0
PLACE r=2 c=0
MOVE dir=D
MOVE dir=D
QUERY cell r=3 c=0
UNDO n=2
STATE
REPORT
QUIT
"""
    lines["03_func_init_place"] = """INIT w=8 h=8 start=2,2 exit=6,6
PLACE r=3 c=2
PLACE r=4 c=2
PLACE r=2 c=3
PLACE r=2 c=4
STATE
QUERY cell r=3 c=2
QUERY cell r=6 c=6
INIT w=5 h=4 start=4,0 exit=0,3
PLACE r=3 c=0
PLACE r=2 c=0
STATE
REPORT
"""
    lines["04_func_push_chain"] = """INIT w=7 h=7 start=0,3 exit=6,3
PLACE r=1 c=3
PLACE r=2 c=3
PLACE r=3 c=3
MOVE dir=D
STATE
MOVE dir=D
MOVE dir=D
QUERY near r=6 c=3 radius=1 k=3
REPORT
"""
    lines["05_func_escape_report"] = """INIT w=4 h=4 start=0,0 exit=0,3
PLACE r=1 c=0
MOVE dir=R
MOVE dir=R
MOVE dir=R
REPORT
MOVE dir=D
UNDO
MOVE dir=R
REPORT
STATE
"""
    lines["06_func_undo_chain"] = """INIT w=6 h=6 start=0,0 exit=5,5
PLACE r=0 c=1
PLACE r=0 c=2
MOVE dir=R
MOVE dir=R
PLACE r=1 c=2
MOVE dir=D
UNDO n=4
STATE
REPORT
MOVE dir=D
UNDO n=10
REPORT
"""
    lines["07_func_query_cell"] = """INIT w=5 h=5 start=1,1 exit=4,4
PLACE r=2 c=1
QUERY cell r=1 c=1
QUERY cell r=2 c=1
QUERY cell r=4 c=4
QUERY cell r=0 c=0
QUERY cell r=-1 c=0
MOVE dir=D
QUERY cell r=2 c=1
QUERY cell r=3 c=1
"""
    lines["08_func_query_near"] = """INIT w=9 h=9 start=0,0 exit=8,8
PLACE r=4 c=4
PLACE r=2 c=5
PLACE r=7 c=1
PLACE r=4 c=6
PLACE r=6 c=5
QUERY near r=4 c=5 radius=2 k=4
QUERY near r=4 c=5 radius=1 k=9
QUERY near r=8 c=8 radius=5 k=2
QUERY near r=0 c=0 radius=0 k=1
"""
    lines["09_func_query_top"] = """INIT w=7 h=7 start=6,0 exit=0,6
PLACE r=2 c=5
PLACE r=2 c=1
PLACE r=4 c=3
PLACE r=1 c=3
PLACE r=5 c=2
QUERY top k=5 by=row
QUERY top k=3 by=col
QUERY top k=1 by=row
"""
    lines["10_func_sort_ties"] = """INIT w=6 h=6 start=5,5 exit=0,0
PLACE r=3 c=2
PLACE r=1 c=4
PLACE r=3 c=1
PLACE r=2 c=3
PLACE r=1 c=2
STATE
QUERY top k=9 by=col
QUERY near r=2 c=2 radius=2 k=5
REPORT
"""
    lines["11_edge_empty"] = """

REPORT
STATE
QUERY top k=4 by=row
INIT w=3 h=3 start=0,0 exit=2,2
STATE
REPORT
QUERY near r=1 c=1 radius=50 k=20
QUERY top k=3 by=col
UNDO
"""
    lines["12_edge_thresholds"] = """INIT w=2 h=3 start=0,0 exit=2,2
INIT w=3 h=3 start=0,0 exit=2,2
INIT w=25 h=25 start=0,0 exit=24,24
QUERY near r=24 c=24 radius=50 k=20
QUERY near r=24 c=24 radius=51 k=1
QUERY near r=0 c=0 radius=0 k=1
QUERY top k=1 by=row
QUERY top k=20 by=col
QUERY top k=0 by=row
QUERY top k=21 by=col
INIT w=26 h=3 start=0,0 exit=2,2
PLACE r=0 c=0
MOVE dir=R
UNDO n=10
"""
    lines["13_edge_zero_neg_extremes"] = """INIT w=3 h=3 start=0,0 exit=2,2
PLACE r=0 c=0
PLACE r=1 c=1
PLACE r=2147483648 c=1
PLACE r=-1 c=1
MOVE dir=-1
MOVE dir=UP
QUERY cell r=0 c=-1
QUERY cell r=999999 c=1
QUERY near r=0 c=0 radius=0 k=1
QUERY near r=0 c=0 radius=2 k=2147483648
INIT w=3 h=3 start=-1,0 exit=2,2
UNDO n=-2
"""
    lines["14_edge_single_and_ties"] = """INIT w=5 h=5 start=2,2 exit=4,4
PLACE r=1 c=2
PLACE r=2 c=1
PLACE r=3 c=2
PLACE r=2 c=3
QUERY near r=2 c=2 radius=1 k=4
QUERY near r=2 c=2 radius=1 k=1
MOVE dir=UP
MOVE dir=DOWN
QUERY cell r=1 c=2
STATE
REPORT
"""
    lines["15_cf_early_exits"] = """INIT w=4 h=4 start=0,0 exit=0,1
MOVE dir=R
EXIT
THIS LINE IS IGNORED
QUIT
NEVER REACHED
"""
    lines["16_cf_loop_continue_break"] = """

INIT w=5 h=5 start=1,1 exit=4,4
PLACE r=2 c=1

MOVE dir=D
MOVE dir=Q
QUERY cell r=0 c=0
MOVE dir=R
MOVE dir=UP
UNDO
REPORT
QUERY top k=2 by=row
EXIT
"""
    lines["17_err_syntax_args"] = """BOGUS
INIT
INIT w=5 h=5 start=0,0
INIT w=5 h=5 start=0,0 exit=4,4 extra=1
PLACE r=1
MOVE
UNDO n=0
STATE extra
QUERY
QUERY cell r=1
QUERY sideways k=1
REPORT extra
QUIT
"""
    lines["18_err_domain_recovery"] = """PLACE r=0 c=0
UNDO
INIT w=2 h=2 start=1,1 exit=1,1
INIT w=4 h=4 start=1,1 exit=1,2
PLACE r=1 c=1
PLACE r=1 c=2
PLACE r=0 c=0
MOVE dir=L
MOVE dir=R
MOVE dir=R
MOVE dir=R
INIT w=4 h=4 start=0,0 exit=0,3
PLACE r=0 c=1
PLACE r=0 c=2
PLACE r=0 c=3
PLACE r=1 c=0
MOVE dir=R
UNDO
STATE
"""
    lines["19_stress_scale"] = stress_scale()
    lines["20_stress_adversarial_churn"] = stress_churn()
    return lines


def stress_scale():
    """Generate a long deterministic stream of board mutations and scans."""
    rng = random.Random(7777)
    output = ["INIT w=18 h=18 start=0,0 exit=17,17"]
    directions = ["U", "D", "L", "R"]
    for index in range(680):
        pick = rng.randrange(100)
        if pick < 40:
            output.append("PLACE r={0} c={1}".format(rng.randrange(18), rng.randrange(18)))
        elif pick < 72:
            output.append("MOVE dir=" + directions[rng.randrange(4)])
        elif pick < 86:
            output.append("QUERY near r={0} c={1} radius={2} k={3}".format(
                rng.randrange(18), rng.randrange(18), rng.randrange(4), rng.randrange(1, 6)
            ))
        elif pick < 95:
            output.append("QUERY cell r={0} c={1}".format(rng.randrange(18), rng.randrange(18)))
        else:
            output.append("UNDO n={0}".format(rng.randrange(1, 4)))
        if index % 170 == 169:
            output.append("REPORT")
    return "\n".join(output) + "\nQUIT\n"


def stress_churn():
    """Generate adversarial create/push/undo/query cycles with tie-heavy blocks."""
    rng = random.Random(7777)
    output = ["INIT w=12 h=12 start=0,0 exit=11,11"]
    directions = ["U", "D", "L", "R"]
    for cycle in range(58):
        row = rng.randrange(12)
        col = rng.randrange(12)
        output.append("PLACE r={0} c={1}".format(row, col))
        output.append("MOVE dir=" + directions[rng.randrange(4)])
        output.append("MOVE dir=" + directions[rng.randrange(4)])
        output.append("UNDO n={0}".format(rng.randrange(1, 3)))
        output.append("QUERY near r={0} c={1} radius=3 k=4".format(
            rng.randrange(12), rng.randrange(12)
        ))
        output.append("QUERY top k={0} by={1}".format(
            rng.randrange(1, 7), "row" if rng.randrange(2) == 0 else "col"
        ))
        if cycle % 8 == 7:
            output.append("REPORT")
    return "\n".join(output) + "\nQUIT\n"


def main():
    """Write .in files and the schema-compliant manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    streams = case_inputs()
    tags = {
        "01_smoke_basic": "smoke", "02_smoke_workflow": "smoke",
        "03_func_init_place": "functional", "04_func_push_chain": "functional",
        "05_func_escape_report": "functional", "06_func_undo_chain": "functional",
        "07_func_query_cell": "functional", "08_func_query_near": "functional",
        "09_func_query_top": "functional", "10_func_sort_ties": "functional",
        "11_edge_empty": "boundary", "12_edge_thresholds": "boundary",
        "13_edge_zero_neg_extremes": "boundary", "14_edge_single_and_ties": "boundary",
        "15_cf_early_exits": "control_flow", "16_cf_loop_continue_break": "control_flow",
        "17_err_syntax_args": "error_handling", "18_err_domain_recovery": "error_handling",
        "19_stress_scale": "stress", "20_stress_adversarial_churn": "stress",
    }
    cases = []
    for case_id in sorted(streams):
        text = streams[case_id]
        path = CASES / (case_id + ".in")
        path.write_text(text, encoding="utf-8")
        cases.append({
            "id": case_id,
            "tag": tags[case_id],
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": "Deterministic block-slide scenario " + case_id[3:],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p241_block_slide_escape",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "tests" / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
