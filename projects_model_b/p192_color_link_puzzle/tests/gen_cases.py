"""Generate the deterministic 22-case Color Link test manifest.""" 

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = []


def add(case_id, tag, description, text):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "text": text.strip() + "\n",
    })


add("01_smoke_basic", "smoke", "Initialize, inspect, link, query and exit.", """
INIT rows=4 cols=4 level=1 colors=2
STATE
LINK r1=1 c1=1 r2=1 c2=2
QUERY
EXIT
""")
add("02_smoke_workflow", "smoke", "Link, state, undo and evaluate one board.", """
INIT rows=8 cols=8 level=1 colors=2
LINK r1=1 c1=1 r2=1 c2=2
STATE
UNDO n=1
EVAL
QUIT
""")
add("03_func_init_state", "functional", "Cover INIT defaults, explicit dimensions and STATE rows.", """
INIT rows=4 cols=6 level=2 colors=2
STATE
INIT
STATE
""")
add("04_func_link_score", "functional", "Exercise two distinct colour components and scoring.", """
INIT rows=8 cols=8 level=1 colors=2
LINK r1=1 c1=1 r2=1 c2=2
LINK r1=1 c1=3 r2=1 c2=4
EVAL
QUERY sort=score
""")
add("05_func_combo_chain", "functional", "Three same-colour clears raise combo and cross target.", """
INIT rows=8 cols=8 level=1 colors=2
LINK r1=1 c1=1 r2=1 c2=2
LINK r1=5 c1=1 r2=5 c2=2
LINK r1=1 c1=5 r2=1 c2=6
EVAL
STATE
""")
add("06_func_undo_one", "functional", "A single undo restores grid, score, combo and moves.", """
INIT rows=8 cols=8 level=1 colors=2
LINK r1=1 c1=1 r2=1 c2=2
STATE
UNDO
STATE
""")
add("07_func_undo_deep", "functional", "Replay two journal entries out of three.", """
INIT rows=8 cols=8 level=1 colors=2
LINK r1=1 c1=1 r2=1 c2=2
LINK r1=5 c1=1 r2=5 c2=2
LINK r1=1 c1=5 r2=1 c2=6
UNDO n=2
QUERY sort=id
STATE
""")
add("08_func_query_filters", "functional", "Filter the registry by id, colour and minimum size.", """
INIT rows=8 cols=8 level=1 colors=2
LINK r1=1 c1=1 r2=1 c2=2
LINK r1=5 c1=1 r2=5 c2=2
LINK r1=1 c1=5 r2=1 c2=6
LINK r1=1 c1=3 r2=1 c2=4
QUERY color=2 min_size=4 limit=2 sort=score
QUERY id=C4
QUERY min_size=5
QUERY color=1
""")
add("09_func_query_sort_limit", "functional", "Four tied chains sweep score, size, colour and id sorts.", """
INIT rows=8 cols=8 level=1 colors=2
LINK r1=1 c1=1 r2=1 c2=2
LINK r1=1 c1=3 r2=1 c2=4
LINK r1=3 c1=3 r2=3 c2=4
LINK r1=3 c1=1 r2=3 c2=2
QUERY sort=score
QUERY sort=size limit=2
QUERY sort=color
QUERY sort=id limit=3
""")
add("10_func_eval_metrics", "functional", "Evaluate four varied chain scores with integer statistics.", """
INIT rows=8 cols=8 level=1 colors=2
LINK r1=1 c1=1 r2=1 c2=2
LINK r1=5 c1=1 r2=5 c2=2
LINK r1=1 c1=5 r2=1 c2=6
LINK r1=1 c1=3 r2=1 c2=4
EVAL
""")
add("11_func_reinit_cross", "functional", "Reinitialize and prove the old journal and registry are gone.", """
INIT rows=8 cols=8 level=1 colors=2
LINK r1=1 c1=1 r2=1 c2=2
QUERY
INIT rows=4 cols=4 level=2 colors=3
STATE
QUERY
EVAL
UNDO
""")
add("12_edge_empty", "boundary", "Commands on no board and on an empty chain registry.", """
QUERY
EVAL
UNDO
INIT rows=4 cols=4 level=1 colors=2
EVAL
QUERY
UNDO
UNDO n=2
STATE
""")
add("13_edge_thresholds", "boundary", "Exact move exhaustion, target crossing and filter limits.", """
INIT rows=8 cols=8 level=1 colors=2
LINK r1=1 c1=1 r2=1 c2=2
LINK r1=1 c1=3 r2=1 c2=4
LINK r1=3 c1=3 r2=3 c2=4
LINK r1=3 c1=1 r2=3 c2=2
LINK r1=5 c1=1 r2=5 c2=2
LINK r1=5 c1=3 r2=5 c2=4
LINK r1=7 c1=3 r2=7 c2=4
LINK r1=7 c1=1 r2=7 c2=2
LINK r1=1 c1=1 r2=1 c2=2
QUERY limit=8
QUERY limit=7
QUERY min_size=4
EVAL
""")
add("14_edge_zero_neg_extremes", "boundary", "Zero, negative and large integers across every numeric command.", """
INIT rows=-1 cols=4
INIT rows=0
INIT rows=99
INIT level=0
INIT colors=5
INIT rows=4 cols=4 level=1 colors=3
LINK r1=-1 c1=1 r2=1 c2=1
LINK r1=1 c1=1 r2=1 c2=2
LINK r1=2147483647 c1=1 r2=1 c2=1
UNDO n=-2147483647
UNDO n=0
QUERY color=99
QUERY limit=0
QUERY min_size=-3
STATE
""")
add("15_edge_single_and_ties", "boundary", "Single-record lookup, score ties and one-entry undo.", """
INIT rows=8 cols=8 level=1 colors=2
LINK r1=1 c1=1 r2=1 c2=2
LINK r1=1 c1=3 r2=1 c2=4
LINK r1=3 c1=3 r2=3 c2=4
LINK r1=3 c1=1 r2=3 c2=2
QUERY id=C2
QUERY sort=score limit=1
UNDO n=1
QUERY
""")
add("16_cf_early_exits", "control_flow", "Argument-guarded exits followed by a clean EXIT.", """
INIT rows=4 cols=4 level=1 colors=2
EXIT trailing=1
STATE
QUIT extra=1
STATE
EXIT
""")
add("17_cf_loop_continue", "control_flow", "Blank lines, repeated cycles and recovery after errors.", """
INIT rows=4 cols=4 level=1 colors=2

LINK r1=1 c1=1 r2=1 c2=2
UNDO

LINK r1=1 c1=1 r2=1 c2=2
LINK r1=1 c1=1 r2=1 c2=3
EVAL

QUERY
LINK r1=1 c1=1 r2=1 c2=2
UNDO n=1
LINK r1=1 c1=1 r2=1 c2=2
STATE
""")
add("18_cf_guard_recovery", "control_flow", "Guard clauses reject work before INIT then recover.", """
STATE
LINK r1=1 c1=1 r2=1 c2=2
EVAL
INIT rows=4 cols=4 level=1 colors=2
LINK r1=1 c1=1 r2=1 c2=2
UNDO n=1
LINK r1=1 c1=1 r2=1 c2=2
EVAL
""")
add("19_err_syntax_args", "error_handling", "Malformed tokens, duplicate keys and invalid option values.", """
LINK r1=1 c1
INIT foo=1
INIT rows=6 rows=7
INIT rows=x
INIT
LINK r1= c1=1 r2=1 c2=2
LINK r1=1 c1=1
BOGUS x=1
QUERY sort=oops
QUERY id=C99
QUERY color=9
""")
add("20_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.", """
INIT rows=6 cols=6 level=1 colors=3
LINK r1=1 c1=1 r2=2 c2=2
LINK r1=1 c1=1 r2=1 c2=2
LINK r1=1 c1=1 r2=1 c2=2
LINK r1=9 c1=1 r2=1 c2=2
UNDO n=99
QUERY color=9
QUERY sort=id
STATE
EVAL
""")

SCALE_ROOTS = [
    (1, 1, 1, 2), (1, 3, 1, 4), (3, 3, 3, 4), (3, 1, 3, 2),
    (5, 1, 5, 2), (5, 3, 5, 4), (7, 3, 7, 4), (7, 1, 7, 2),
]


def stress_scale(rng):
    lines = ["INIT rows=8 cols=8 level=1 colors=2"]
    for cycle in range(40):
        for r1, c1, r2, c2 in SCALE_ROOTS:
            lines.append("LINK r1={} c1={} r2={} c2={}".format(r1, c1, r2, c2))
        lines.append("LINK r1=1 c1=1 r2=8 c2=8")
        lines.append("QUERY sort=score limit=5")
        lines.append("EVAL")
        lines.append("UNDO n=8")
        extra = rng.randrange(8)
        if extra == 0:
            lines.append("STATE")
        elif extra == 1:
            lines.append("QUERY color=2 min_size=4")
        elif extra == 2:
            lines.append("LINK r1=1 c1=1 r2=1 c2=3")
        elif extra == 3:
            lines.append("")
        elif extra == 4:
            lines.append("EVAL")
        elif extra == 5:
            lines.append("QUERY sort=id limit=3")
        elif extra == 6:
            lines.append("UNDO n=9")
        else:
            lines.append("QUERY limit=1")
    return "\n".join(lines) + "\n"


def stress_churn(rng):
    lines = ["INIT rows=8 cols=8 level=2 colors=2"]
    for cycle in range(42):
        lines.append("LINK r1=1 c1=1 r2=1 c2=2")
        lines.append("LINK r1=5 c1=1 r2=5 c2=2")
        lines.append("LINK r1=1 c1=5 r2=1 c2=6")
        lines.append("QUERY sort=score limit=3")
        lines.append("UNDO n=1")
        lines.append("QUERY id=C3")
        lines.append("LINK r1=1 c1=5 r2=1 c2=6")
        lines.append("EVAL")
        lines.append("UNDO n=3")
        choice = rng.randrange(6)
        if choice == 0:
            lines.append("STATE")
        elif choice == 1:
            lines.append("QUERY sort=color")
        elif choice == 2:
            lines.append("LINK r1=2 c1=2 r2=1 c2=2")
        elif choice == 3 and cycle % 7 == 0:
            lines.append("INIT rows=8 cols=8 level=2 colors=2")
        elif choice == 4:
            lines.append("QUERY limit=2")
        else:
            lines.append("")
    return "\n".join(lines) + "\n"


add("21_stress_scale", "stress", "Forty full clear-and-undo cycles with 520 deterministic commands.", stress_scale(random.Random(7777)))
add("22_stress_adversarial_churn", "stress", "Interleaved create, query, rollback and reinitialize churn.", stress_churn(random.Random(7777)))


def main():
    cases_dir = ROOT / "cases"
    cases_dir.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        in_path = cases_dir / (case["id"] + ".in")
        out_path = cases_dir / (case["id"] + ".out")
        in_path.write_text(case["text"], encoding="utf-8")
        out_path.write_text("", encoding="utf-8")
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + case["id"] + ".in",
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 3000 if case["tag"] == "stress" else 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p192_color_link_puzzle",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(CASES)))


if __name__ == "__main__":
    main()
