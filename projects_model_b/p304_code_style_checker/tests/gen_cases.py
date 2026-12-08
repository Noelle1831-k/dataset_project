#!/usr/bin/env python3
"""Generate deterministic protocol cases and the Model-B test manifest."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
SEED = 7777


def basic_cases():
    """Build the hand-authored smoke, functional, and edge cases."""
    return {
        "01_smoke_basic": """REGISTER F001 src/app.py PY 100
AUDIT F001 2 1 3 0
FILTER id=F001
REPORT F001
EXIT
""",
        "02_smoke_workflow": """REGISTER F001 src/main.py PY 200
REGISTER F002 lib/util.js JS 80
AUDIT F001 1 1 2 1
AUDIT F002 0 2 0 0
LEADERBOARD 2
REPORT
REMOVE F001
ROLLBACK S5
REPORT
EXIT
""",
        "03_func_register_audit": """REGISTER F010 src/a.py PY 40
REGISTER F011 src/b.js JS 80
REGISTER F012 src/c.cpp CPP 160
REGISTER F013 src/d.c C 320
REPORT F010
AUDIT F010 2 1 0 0
AUDIT F011 4 2 2 1
AUDIT F012 0 0 0 0
REPORT F013
FILTER lang=PY
""",
        "04_func_scoring_grade": """REGISTER F020 src/one.py PY 100
REGISTER F021 src/two.py PY 50
REGISTER F022 src/three.cpp CPP 25
AUDIT F020 0 0 0 0
AUDIT F021 30 10 10 1
AUDIT F022 1 1 1 1
AUDIT F020 2 1 0 0
REPORT F020
REPORT F021
REPORT F022
LEADERBOARD 10
""",
        "05_func_filter": """REGISTER F030 src/z.py PY 60
REGISTER F031 src/y.js JS 50
REGISTER F032 src/x.cpp CPP 100
REGISTER F033 src/w.c C 20
AUDIT F030 0 0 0 0
AUDIT F031 1 0 0 0
AUDIT F032 10 5 2 1
AUDIT F033 50 20 10 4
FILTER status=CLEAN
FILTER lang=PY grade=A
FILTER min_score=6000 max_score=9000 sort=score order=desc limit=2
FILTER sort=path order=asc
FILTER path=src/missing.py
""",
        "06_func_leaderboard": """REGISTER F040 src/alpha.py PY 100
REGISTER F041 src/beta.js JS 100
REGISTER F042 src/bravo.cpp CPP 100
REGISTER F043 src/charlie.c C 100
AUDIT F040 0 0 1 0
AUDIT F041 0 0 1 0
AUDIT F042 1 0 1 0
AUDIT F043 0 0 0 1
LEADERBOARD
LEADERBOARD 2
LEADERBOARD 10 lang=PY
""",
        "07_func_remove_rollback": """REGISTER F050 src/a.py PY 100
REGISTER F051 src/b.py PY 80
AUDIT F050 2 1 1 0
AUDIT F051 1 0 0 0
REMOVE F050
REPORT
ROLLBACK S5
REPORT
ROLLBACK S4
REPORT
ROLLBACK S6
REPORT
""",
        "08_func_reaudit": """REGISTER F060 src/repeat.py PY 60
AUDIT F060 9 8 7 6
REPORT F060
AUDIT F060 0 0 0 0
REPORT F060
AUDIT F060 1 1 1 1
AUDIT F060 2 2 2 2
FILTER id=F060
""",
        "09_func_report": """REGISTER F070 src/pending.py PY 30
REGISTER F071 src/clean.js JS 30
REGISTER F072 src/review.cpp CPP 30
REGISTER F073 src/blocked.c C 30
AUDIT F071 0 0 0 0
AUDIT F072 3 2 1 0
AUDIT F073 60 40 20 8
REPORT
FILTER status=PENDING
FILTER status=REVIEW min_score=7500
""",
        "10_func_sort_ties": """REGISTER F080 src/q.py PY 100
REGISTER F081 src/b.py PY 100
REGISTER F082 src/a.py PY 100
AUDIT F080 1 0 0 0
AUDIT F081 1 0 0 0
AUDIT F082 1 0 0 0
FILTER sort=score order=desc
FILTER sort=score order=asc limit=2
FILTER sort=path order=desc limit=2
LEADERBOARD 3
""",
        "11_edge_empty": """

FILTER
FILTER status=CLEAN
REPORT
LEADERBOARD
LEADERBOARD 1
""",
        "12_edge_thresholds": """REGISTER F100 src/t9300.py PY 100
REGISTER F101 src/t9250.py PY 100
REGISTER F102 src/t9050.py PY 100
REGISTER F103 src/t8500.py PY 50
REGISTER F104 src/t7500.py PY 50
REGISTER F105 src/t6000.py PY 50
REGISTER F106 src/t7000.py PY 50
REGISTER F107 src/clean.py PY 100
AUDIT F100 0 0 28 0
AUDIT F101 0 0 30 0
AUDIT F102 0 0 38 0
AUDIT F103 0 0 30 0
AUDIT F104 0 0 50 0
AUDIT F105 0 0 80 0
AUDIT F106 0 0 60 0
AUDIT F107 0 0 0 0
FILTER min_score=7000 status=BLOCK
FILTER min_score=7500 max_score=7500
FILTER max_score=6000
REPORT F106
""",
        "13_edge_zero_neg_extremes": """REGISTER F110 src/tiny.c C 1
REGISTER F111 src/huge.py PY 1000000
AUDIT F111 0 0 0 0
AUDIT F110 1000000 1000000 1000000 1000000
REPORT F110
REPORT F111
AUDIT F111 -1 0 0 0
AUDIT F111 0 1000001 0 0
AUDIT F111 0 0 0 0
AUDIT F111 0002 0 0 0
""",
        "14_edge_single_and_ties": """REGISTER F120 src/z.py PY 50
REGISTER F121 src/y.py PY 50
REGISTER F122 src/x.py PY 50
AUDIT F120 2 0 0 0
AUDIT F121 2 0 0 0
AUDIT F122 2 0 0 0
LEADERBOARD 3
FILTER sort=score order=desc
FILTER sort=score order=asc
FILTER grade=A status=CLEAN
""",
        "15_cf_early_exits": """REGISTER F130 src/early.py PY 10
FILTER id=F130
EXIT
AUDIT F130 9 9 9 9
REPORT
""",
        "16_cf_loop_continue_break": """

FILTER id=F130
REGISTER F131 src/loop.js JS 20

AUDIT F131 0 0 0 0
FILTER lang=JS
QUIT
REMOVE F131
REPORT
""",
        "17_err_syntax_args": """NOPE
REGISTER
REGISTER F! src/a.py PY 10
REGISTER F140 src/a.py ruby 10
REGISTER F141 src/a.py PY 0
AUDIT F141 bad 0 0 0
FILTER nope=value
FILTER min_score=9000 max_score=100
REGISTER F142 src/good.py PY 10
AUDIT F142 0 0 0 0
FILTER id=F142
""",
        "18_err_domain_recovery": """REGISTER F150 src/a.py PY 10
REGISTER F150 src/a.py PY 10
AUDIT F999 0 0 0 0
REMOVE F999
ROLLBACK S999
AUDIT F150 0 0 5 0
REPORT F150
REGISTER F151 src/b.js JS 10
ROLLBACK S1
FILTER
REPORT
""",
    }


def stress_cases():
    """Build seeded scale and churn streams with fixed command counts."""
    rng = random.Random(SEED)
    lang_values = ["PY", "JS", "CPP", "C"]
    scale = []
    files = [f"F{200 + i:03d}" for i in range(60)]
    for index, file_id in enumerate(files):
        scale.append(f"REGISTER {file_id} src/s{index}.py {lang_values[index % 4]} {rng.randint(10, 500)}")
    for file_id in files:
        scale.append(
            f"AUDIT {file_id} {rng.randint(0, 30)} {rng.randint(0, 20)} "
            f"{rng.randint(0, 10)} {rng.randint(0, 5)}"
        )
    while len(scale) < 600:
        choice = rng.randint(0, 7)
        file_id = rng.choice(files)
        if choice == 0:
            scale.append(f"FILTER lang={rng.choice(lang_values)} limit=5")
        elif choice == 1:
            scale.append(f"LEADERBOARD {rng.randint(1, 20)}")
        elif choice == 2:
            scale.append("REPORT")
        elif choice == 3:
            scale.append(f"AUDIT {file_id} {rng.randint(0, 5)} {rng.randint(0, 5)} {rng.randint(0, 5)} {rng.randint(0, 2)}")
        elif choice == 4:
            scale.append(f"FILTER min_score={rng.randint(0, 9000)} max_score=10000 sort=score order=desc limit=10")
        elif choice == 5:
            scale.append(f"ROLLBACK S{rng.randint(1, 60)}")
        elif choice == 6:
            scale.append(f"REMOVE {rng.choice(files)}")
        else:
            scale.append(f"REPORT F{200 + rng.randint(0, 59):03d}")
    scale = scale[:600]
    scale.append("EXIT")

    churn = []
    small = [f"F{300 + i:03d}" for i in range(30)]
    for _ in range(400):
        file_id = rng.choice(small)
        action = rng.randint(0, 5)
        if action == 0:
            churn.append(f"REGISTER {file_id} src/c{int(file_id[1:])}.js JS {rng.randint(1, 120)}")
        elif action == 1:
            churn.append(f"AUDIT {file_id} {rng.randint(0, 40)} {rng.randint(0, 25)} {rng.randint(0, 15)} {rng.randint(0, 8)}")
        elif action == 2:
            churn.append(f"REMOVE {file_id}")
        elif action == 3:
            churn.append(f"ROLLBACK S{rng.randint(1, 100)}")
        elif action == 4:
            churn.append(f"FILTER id={file_id} sort=path")
        else:
            churn.append("REPORT")
    churn.append("LEADERBOARD 10 lang=JS")
    churn.append("EXIT")
    return {
        "19_stress_scale": "\n".join(scale) + "\n",
        "20_stress_adversarial_churn": "\n".join(churn) + "\n",
    }


MANIFEST_NOTES = {
    "01_smoke_basic": "register, audit, filter, and detail report",
    "02_smoke_workflow": "multi-file workflow with undo of removal",
    "03_func_register_audit": "entity registration plus pending/audited inspection",
    "04_func_scoring_grade": "weighted scoring, regrade, and repeat audit",
    "05_func_filter": "all filter predicates, range checks, and limits",
    "06_func_leaderboard": "default, explicit, and language-limited rankings",
    "07_func_remove_rollback": "remove, restore, and chained snapshot replay",
    "08_func_reaudit": "audit history count and score replacement",
    "09_func_report": "aggregate status counts with score statistics",
    "10_func_sort_ties": "multi-key tie-breaking under both orders",
    "11_edge_empty": "blank stream and empty result sets",
    "12_edge_thresholds": "exact grade and status cutovers",
    "13_edge_zero_neg_extremes": "zero, maximum counts, negative, and overflow guards",
    "14_edge_single_and_ties": "single population and deterministic ties",
    "15_cf_early_exits": "EXIT short-circuits trailing commands",
    "16_cf_loop_continue_break": "blank-line continuation and QUIT termination",
    "17_err_syntax_args": "syntax, argument, and generic filter failures with recovery",
    "18_err_domain_recovery": "domain errors followed by valid mutations",
    "19_stress_scale": "seeded 600-command scale stream",
    "20_stress_adversarial_churn": "seeded create/audit/remove/rollback churn",
}

TAGS = {
    "01": "smoke", "02": "smoke",
    "03": "functional", "04": "functional", "05": "functional", "06": "functional",
    "07": "functional", "08": "functional", "09": "functional", "10": "functional",
    "11": "boundary", "12": "boundary", "13": "boundary", "14": "boundary",
    "15": "control_flow", "16": "control_flow",
    "17": "error_handling", "18": "error_handling",
    "19": "stress", "20": "stress",
}


def main():
    """Write every .in stream and the schema-2 manifest atomically."""
    CASES.mkdir(parents=True, exist_ok=True)
    cases = {}
    cases.update(basic_cases())
    cases.update(stress_cases())
    entries = []
    for name, content in cases.items():
        (CASES / f"{name}.in").write_text(content, encoding="utf-8")
        entries.append({
            "id": name,
            "tag": TAGS[name[:2]],
            "in_file": f"cases/{name}.in",
            "out_file": f"cases/{name}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": MANIFEST_NOTES[name],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p304_code_style_checker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(entries)} cases")


if __name__ == "__main__":
    main()
