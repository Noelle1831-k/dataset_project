"""Generate the deterministic GraphicBuilder acceptance corpus (seed 7777)."""
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)


def make(case_id, tag, text, description):
    name = case_id + ".in"
    (CASES / name).write_text(text.strip() + "\n", encoding="utf-8")
    return {
        "id": case_id, "tag": tag, "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": description,
    }


cases = []
cases.append(make("01_smoke_basic", "smoke", """
DEFINE 1 rect 10 20 500
INSPECT 1
REPORT
EXIT
""", "One rectangle, inspect and aggregate report."))
cases.append(make("02_smoke_workflow", "smoke", """
DEFINE 10 rect 40 30 900
DEFINE 11 ellipse 8 12 250
UPDATE 10 h 45
FILTER ellipse
LEADERBOARD 3
REPORT
EXIT
""", "Define, update, filter, rank and report."))
cases.append(make("03_func_define_inspect", "functional", """
DEFINE 1 rect 300 200 1000
DEFINE 2 ellipse 25 25 0
DEFINE 3 path 4096 1 10000
INSPECT 2
INSPECT 3
REPORT
EXIT
""", "All three layer kinds and inspection."))
cases.append(make("04_func_update_fields", "functional", """
DEFINE 21 rect 4 5 6
UPDATE 21 w 17
UPDATE 21 h 23
UPDATE 21 fill 9999
INSPECT 21
FILTER rect 1
REPORT
EXIT
""", "Sequential width, height and fill updates."))
cases.append(make("05_func_remove_queries", "functional", """
DEFINE 31 rect 20 20 400
DEFINE 32 path 3 8 40
DEFINE 33 ellipse 9 9 40
REMOVE 32
INSPECT 32
FILTER path
REPORT
EXIT
""", "Removal and subsequent missing-layer queries."))
cases.append(make("06_func_filter_limits", "functional", """
DEFINE 41 ellipse 2 2 1
DEFINE 42 rect 3 3 2
DEFINE 43 ellipse 4 4 3
DEFINE 44 path 5 5 4
DEFINE 45 ellipse 6 6 5
DEFINE 46 path 7 7 6
FILTER ellipse
FILTER ellipse 2
FILTER path 1
EXIT
""", "Filter totals with row limits."))
cases.append(make("07_func_leaderboard_ties", "functional", """
DEFINE 51 rect 10 10 700
DEFINE 52 rect 10 10 900
DEFINE 53 path 20 5 700
DEFINE 54 ellipse 5 20 700
DEFINE 55 rect 1 1 10000
LEADERBOARD 10
EXIT
""", "Area, fill and id multi-key tie breaking."))
cases.append(make("08_func_rollback_chain", "functional", """
DEFINE 61 rect 10 10 10
DEFINE 62 ellipse 20 20 20
UPDATE 61 w 30
REMOVE 62
REPORT
ROLLBACK 3
REPORT
INSPECT 61
INSPECT 62
ROLLBACK 1
REPORT
EXIT
""", "Three-step rollback and journal exhaustion."))
cases.append(make("09_func_report_stats", "functional", """
DEFINE 71 rect 2 1 1
DEFINE 72 rect 2 2 2
DEFINE 73 rect 3 2 3
DEFINE 74 rect 4 2 4
REPORT
REMOVE 72
REPORT
EXIT
""", "Lower-median and mean integer rollups."))
cases.append(make("10_func_cross_state", "functional", """
DEFINE 81 rect 100 100 100
DEFINE 82 path 100 1 200
UPDATE 81 fill 200
LEADERBOARD 2
FILTER rect
REMOVE 81
ROLLBACK 1
FILTER rect 1
UPDATE 82 h 9
ROLLBACK 1
INSPECT 82
REPORT
EXIT
""", "Interleaved mutations, queries and undo."))
cases.append(make("11_edge_empty", "boundary", """
FILTER rect
REPORT
LEADERBOARD 5
ROLLBACK
INSPECT 1
QUIT
REMOVE 1
""", "Queries on an empty registry."))
cases.append(make("12_edge_thresholds", "boundary", """
DEFINE 91 rect 1 1 0
DEFINE 92 rect 4096 2 10000
UPDATE 91 h 4096
UPDATE 92 fill 0
DEFINE 93 path 4097 1 1
DEFINE 94 path 1 4097 1
UPDATE 91 w 0
UPDATE 92 h 4097
UPDATE 91 fill 10001
INSPECT 91
INSPECT 92
REPORT
EXIT
""", "Exact lower and upper boundary sweeps."))
cases.append(make("13_edge_zero_neg_extremes", "boundary", """
DEFINE 0 rect 1 1 1
DEFINE -5 rect 1 1 1
DEFINE 95 rect -1 2 3
DEFINE 96 rect 1 -2 3
DEFINE 97 rect 1 2 -3
DEFINE 98 rect 1 2 -1
DEFINE 99 rect 999999999999 1 1
UPDATE 0 w 5
ROLLBACK -1
ROLLBACK 99
DEFINE 100 rect 1 1 0
UPDATE 100 fill 10000
LEADERBOARD 0
LEADERBOARD 513
FILTER path 0
EXIT
""", "Zero, negative, oversized and out-of-range values."))
cases.append(make("14_edge_single_and_ties", "boundary", """
DEFINE 111 path 7 7 500
LEADERBOARD 8
INSPECT 111
FILTER path 512
ROLLBACK 1
REPORT
DEFINE 112 path 7 7 500
LEADERBOARD 2
EXIT
""", "Single layer, equal-area ties and full limit."))
cases.append(make("15_cf_early_exits", "control_flow", """
DEFINE 121 rect 2 3 4

INSPECT 121
EXIT
DEFINE 122 rect 5 5 5
REMOVE 121
""", "Blank line and exit guard stop the stream early."))
cases.append(make("16_cf_loop_continue_break", "control_flow", """
DEFINE 131 ellipse 5 5 5
DEFINE 132 rect 5 5 5
NOTACOMMAND
FILTER
FILTER ellipse
UPDATE 131
UPDATE 131 w 9
REMOVE 999
FILTER rect 1
REPORT
QUIT
REPORT
""", "Malformed/unknown guards followed by valid clauses."))
cases.append(make("17_err_syntax_args", "error_handling", """
DEFINE
DEFINE 1 rect 2 2
DEFINE x rect 2 2 2
DEFINE 1 rect two 2 2
DEFINE 1 rect 2 2 2 extra
UPDATE 1
UPDATE 1 w x
ROLLBACK nope
FILTER
LEADERBOARD
INSPECT
REPORT extra
FROBNICATE 1
EXIT
""", "Arity and numeric syntax errors."))
cases.append(make("18_err_domain_recovery", "error_handling", """
DEFINE 1 rect 10 10 10
DEFINE 1 path 2 2 2
UPDATE 1 width 20
UPDATE 1 w 0
UPDATE 1 fill 10001
REMOVE 99
ROLLBACK 5
INSPECT 1
DEFINE 2 ellipse 4 5 6
UPDATE 1 w 40
FILTER rect
ROLLBACK 2
REPORT
DEFINE 3 path 8 9 10
REPORT
EXIT
""", "Domain errors followed by successful recovery."))

scale = ["# deterministic scale"]
ids = [1000 + i for i in range(180)]
for sid in ids:
    kind = RNG.choice(["rect", "ellipse", "path"])
    scale.append("DEFINE %d %s %d %d %d" % (sid, kind, RNG.randint(1, 4096), RNG.randint(1, 4096), RNG.randint(0, 10000)))
for i in range(150):
    scale.append("UPDATE %d %s %d" % (ids[i % len(ids)], RNG.choice(["w", "h", "fill"]),
                                      RNG.randint(1 if i % 3 < 2 else 0, 4096 if i % 3 < 2 else 10000)))
for i in range(40):
    scale.append("INSPECT %d" % ids[i * 3])
for i in range(50):
    scale.append("FILTER %s 10" % ("rect" if i % 2 == 0 else "ellipse"))
for i in range(35):
    scale.append("LEADERBOARD %d" % (1 + i % 8))
for i in range(22):
    scale.append("REMOVE %d" % ids[170 - i])
for i in range(12):
    scale.append("ROLLBACK 2")
for i in range(25):
    scale.append("REPORT")
scale.append("EXIT")
cases.append(make("19_stress_scale", "stress", "\n".join(scale), "Deterministic 600-command scale workload."))

churn = ["# deterministic churn"]
for i in range(42):
    sid = 500 + i
    churn.append("DEFINE %d %s %d %d %d" % (sid, ["rect", "ellipse", "path"][i % 3], 10 + i, 20 + i, i * 17 % 10001))
    if i % 2 == 0:
        churn.append("UPDATE %d fill %d" % (sid, (i * 37) % 10001))
    churn.append("LEADERBOARD 3")
    churn.append("FILTER rect 2")
    churn.append("ROLLBACK 1")
    if i % 5 == 0:
        churn.append("REMOVE %d" % (500 + (i - 1 if i else 0)))
        churn.append("REPORT")
    churn.append("INSPECT %d" % sid)
churn.append("REPORT")
churn.append("LEADERBOARD 12")
churn.append("ROLLBACK 8")
churn.append("REPORT")
churn.append("EXIT")
cases.append(make("20_stress_adversarial_churn", "stress", "\n".join(churn), "Interleaved create/update/remove/query/undo churn."))

manifest = {"schema_version": "2.0", "task_id": "p286_graphicbuilder",
            "default_timeout_ms": 2000, "float_tol": None, "cases": cases}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(cases), "cases")
