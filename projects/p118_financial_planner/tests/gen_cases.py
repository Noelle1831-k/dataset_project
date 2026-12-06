"""Deterministic semantic-preservation corpus for the finance planner."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CATS = ["FOOD", "RENT", "FUN", "TRAVEL", "MED", "UTIL", "EDU", "SHOP"]
CASES.mkdir(exist_ok=True)
records = []


def add(cid, tag, desc, lines):
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    (CASES / (cid + ".in")).write_text(text, encoding="utf-8")
    records.append({
        "id": cid, "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": desc,
    })


add("01_smoke_basic", "smoke", "add, query and report",
    ["ADD 1 IN SALARY 500000 1", "ADD 2 EX FOOD 2000 2",
     "QUERY ALL ALL 0 999999999999 1 31", "REPORT", "QUIT"])
add("02_smoke_workflow", "smoke", "budget, workflow and rollback",
    ["BUDGET FOOD 10000", "ADD 3 EX FOOD 9000 4", "ADD 4 IN BONUS 25000 5",
     "QUERY EX ALL 0 100000 1 31", "REPORT", "UNDO", "REPORT", "QUIT"])
add("03_func_add_update_delete", "functional", "CRUD lifecycle with rollback",
    ["ADD 10 IN PAY 900000 2", "UPDATE 10 950000 3", "QUERY ALL ALL 0 1000000 1 31",
     "DEL 10", "REPORT", "UNDO", "QUERY ALL ALL 0 1000000 1 31", "QUIT"])
add("04_func_query_filters", "functional", "kind, category, amount and day filters",
    ["ADD 21 EX FOOD 1200 1", "ADD 22 EX FOOD 50 8", "ADD 23 IN FOOD 3000 2",
     "ADD 24 EX RENT 70000 3", "QUERY EX FOOD 100 2000 1 9",
     "QUERY IN ALL 0 100000 1 31", "QUERY ALL RENT 0 1000000000000 1 31",
     "QUERY ALL ALL 2000 3000 1 31", "QUIT"])
add("05_func_report_ranking", "functional", "top category ordering",
    ["ADD 31 EX FOOD 10000 1", "ADD 32 EX RENT 40000 2", "ADD 33 EX FUN 10000 3",
     "ADD 34 EX TRAVEL 20000 4", "ADD 35 IN SALARY 100000 5",
     "BUDGET FOOD 9000", "BUDGET RENT 50000", "BUDGET FUN 12000", "REPORT", "QUIT"])
add("06_func_budget_thresholds", "functional", "exact alert boundaries",
    ["BUDGET A 10000", "BUDGET B 10000", "BUDGET C 10000",
     "ADD 41 EX A 9000 1", "ADD 42 EX B 10000 2", "ADD 43 EX C 10001 3",
     "REPORT", "QUIT"])
add("07_func_undo_chain", "functional", "multiple snapshots restore old state",
    ["ADD 51 IN GIG 7000 1", "UPDATE 51 8000 2", "BUDGET MISC 5000",
     "ADD 52 EX MISC 1500 3", "DEL 51", "UNDO", "UNDO", "UNDO",
     "QUERY ALL ALL 0 999999 1 31", "REPORT", "QUIT"])
add("08_func_duplicate_guard", "functional", "duplicate ids and recovery",
    ["ADD 61 EX FOOD 100 1", "ADD 61 IN FOOD 200 2", "UPDATE 62 300 3",
     "DEL 63", "BUDGET FOOD 500", "BUDGET FOOD 600", "REPORT",
     "QUERY ALL ALL 0 1000 1 31", "QUIT"])
add("09_func_cross_state", "functional", "query/report state interaction",
    ["ADD 71 EX SHOP 12345 14", "ADD 72 IN REFUND 500 14", "ADD 73 EX SHOP 0 15",
     "BUDGET SHOP 20000", "UPDATE 71 15000 20", "QUERY EX SHOP 0 20000 1 31",
     "DEL 73", "QUERY ALL SHOP 0 20000 1 31", "REPORT", "QUIT"])
add("10_func_signed_total", "functional", "signed query totals",
    ["ADD 81 IN A 1000 1", "ADD 82 IN B 2000 2", "ADD 83 EX C 3000 3",
     "ADD 84 EX D 4000 4", "QUERY IN ALL 0 5000 1 31", "QUERY EX ALL 0 5000 1 31",
     "QUERY ALL ALL 0 5000 1 31", "REPORT", "QUIT"])

add("11_edge_empty", "boundary", "empty and whitespace input",
    ["", "   ", "\t ", "QUIT"])
add("12_edge_thresholds", "boundary", "inclusive numeric and day limits",
    ["ADD 90 EX ZERO 0 1", "ADD 91 EX MAX 1000000000000 31",
     "BUDGET ZERO 0", "BUDGET MAX 1000000000000",
     "QUERY ALL ALL 0 1000000000000 1 31", "REPORT", "QUIT"])
add("13_edge_zero_negative", "boundary", "zero values and invalid negatives",
    ["ADD 101 IN ZERO 0 31", "ADD 102 EX ZERO 0 31", "UPDATE 101 -1 2",
     "QUERY ALL ALL -1 0 1 31", "QUERY ALL ALL 0 0 1 31", "REPORT", "QUIT"])
add("14_edge_single_ties", "boundary", "one row and equal ranking ties",
    ["ADD 111 EX BETA 100 3", "ADD 112 EX ALPHA 100 3", "ADD 113 EX GAMMA 100 3",
     "BUDGET ALPHA 100", "BUDGET BETA 99", "REPORT",
     "QUERY ALL ALL 0 1000 1 31", "QUIT"])

add("15_cf_early_exits", "control_flow", "guards and short-circuit validation",
    ["ADD 121 EX FOOD 100 1", "ADD 121 IN FOOD 100 1", "UPDATE 999 1 1",
     "DEL 999", "BUDGET FOOD 0", "QUERY EX FOOD 500 0 1 31",
     "QUERY EX FOOD 0 500 1 31", "REPORT", "QUIT"])
add("16_cf_loop_continue", "control_flow", "filter loops and repeated updates",
    ["ADD 131 EX FOOD 100 1", "ADD 132 EX FUN 100 2", "ADD 133 EX FOOD 300 3",
     "ADD 134 IN PAY 500 4", "ADD 135 EX FOOD 0 5", "ADD 136 EX FOOD 700 6",
     "QUERY EX FOOD 100 300 2 6", "UPDATE 132 500 2", "UPDATE 135 200 5",
     "QUERY EX ALL 0 100000 1 31", "REPORT", "UNDO", "REPORT", "QUIT"])
add("17_cf_break_undo", "control_flow", "loop boundaries and repeated undo",
    ["ADD 141 IN A 1000 1", "ADD 142 EX B 200 2", "ADD 143 EX B 300 3",
     "UNDO", "UNDO", "REPORT", "UNDO", "REPORT", "UNDO", "REPORT", "QUIT"])

add("18_err_syntax_args", "error_handling", "bad arity and malformed tokens",
    ["ADD", "ADD 1 IN FOOD 100 1 extra", "UPDATE 1 100", "DEL", "BUDGET FOOD",
     "QUERY ALL ALL 0 100", "REPORT extra", "FROBNICATE", "UNDO extra",
     "ADD 1 IN FOOD 100 1", "REPORT", "QUIT"])
add("19_err_domain_recovery", "error_handling", "domain errors followed by valid work",
    ["ADD 0 IN FOOD 100 1", "ADD 151 XX FOOD 100 1", "ADD 152 IN BAD-CAT 100 1",
     "ADD 153 EX FOOD 100 32", "ADD 154 EX FOOD 100 1", "ADD 154 IN FOOD 2 2",
     "BUDGET BAD-CAT 100", "UPDATE 155 500 3", "DEL 156",
     "QUERY INVALID ALL 0 100 1 31", "QUERY ALL ALL 5 1 1 31",
     "QUERY ALL ALL 0 1000 1 31", "REPORT", "QUIT"])
add("20_err_no_undo", "error_handling", "empty rollback and full recovery",
    ["UNDO", "QUERY ALL ALL 0 0 1 1", "REPORT", "UNDO", "BUDGET FOOD 100",
     "ADD 161 EX FOOD 50 1", "UNDO", "UNDO", "UNDO", "REPORT", "QUIT"])

# Stress: exactly 600 commands tight to the 512-transaction capacity.
stress = []
for i in range(1, 301):
    stress.append("ADD %d %s %s %d %d" % (
        i, "IN" if i % 5 == 0 else "EX", CATS[i % len(CATS)], i * 17 % 90000 + i, i % 31 + 1))
for i in range(1, 81):
    stress.append("UPDATE %d %d %d" % (i, i * 31 % 100000, i % 31 + 1))
for i in range(40):
    stress.append("BUDGET %s %d" % (CATS[i % len(CATS)] if i % 3 else "C%d" % i,
                                     (i + 1) * 2500))
for i in range(100):
    stress.append("QUERY %s %s %d 1000000000000 %d 31" % (
        "EX" if i % 2 else "ALL", CATS[i % len(CATS)] if i % 4 else "ALL",
        i * 11, i % 25 + 1))
stress.extend(["REPORT"] * 60)
stress.extend(["UNDO"] * 20)
add("21_stress_scale", "stress", "600 mixed commands", stress + ["QUIT"])
assert 500 <= len(stress) <= 800

churn = []
for i in range(200, 451):
    churn.append("ADD %d EX %s %d %d" % (i, CATS[i % len(CATS)], i * 13, i % 31 + 1))
churn.append("BUDGET FOOD 10000")
for k in range(1, 241):
    victim = 200 + (k * 7) % 250
    if k % 6 == 0:
        churn.append("DEL %d" % victim)
    elif k % 6 == 1:
        churn.append("UPDATE %d %d %d" % (victim, k * 41, k % 31 + 1))
    elif k % 6 == 2:
        churn.append("UNDO")
    elif k % 6 == 3:
        churn.append("BUDGET %s %d" % (CATS[k % len(CATS)], k * 19))
    elif k % 6 == 4:
        churn.append("QUERY EX %s 0 100000 1 31" % (CATS[k % len(CATS)] if k % 2 else "ALL"))
    else:
        churn.append("REPORT")
for k in range(1, 61):
    churn.append("QUERY ALL ALL 0 100000 %d 31" % (k % 25 + 1))
add("22_stress_churn", "stress", "interleaved churn and rollback", churn + ["QUIT"])
assert 500 <= len(churn) <= 800

manifest = {"schema_version": "2.0", "task_id": "p118_financial_planner",
            "default_timeout_ms": 2000, "float_tol": None, "cases": records}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(records))
