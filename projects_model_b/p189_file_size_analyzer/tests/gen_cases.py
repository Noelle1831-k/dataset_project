import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
CASES = []


def add(case_id, tag, description, lines):
    CASES.append({"id": case_id, "tag": tag, "description": description,
                  "lines": list(lines)})


add("01_smoke_basic", "smoke", "register, inspect and report", [
    "REGISTER 1 /docs/a.txt 1200 docs",
    "REGISTER 2 /media/b.mkv 90000 media",
    "FILTER * 0 2147483647",
    "REPORT", "EXIT"])
add("02_smoke_workflow", "smoke", "update, rank and rollback workflow", [
    "REGISTER 10 /a 100 docs", "REGISTER 11 /b 700 media",
    "UPDATE 10 5000 docs", "LEADERBOARD 2", "REPORT",
    "ROLLBACK 1", "FILTER docs 0 9999", "EXIT"])
add("03_func_register", "functional", "registration plus indexed duplicate check", [
    "REGISTER 1 /src/one.c 410 code", "REGISTER 2 /data/two.csv 920 data",
    "REGISTER 2 /data/copy.csv 1 data", "REGISTER 999999 /big 2147483647 archive",
    "FILTER archive 0 2147483647", "REPORT", "EXIT"])
add("04_func_update", "functional", "full replacement update and category move", [
    "REGISTER 4 /logs/x.log 50 logs", "REGISTER 5 /logs/y.log 80 logs",
    "UPDATE 4 9000 media", "UPDATE 5 0 code", "FILTER media 0 2147483647",
    "REPORT", "EXIT"])
add("05_func_remove", "functional", "removal, missing id and journal replay", [
    "REGISTER 7 /tmp/a 70 tmp", "REGISTER 8 /tmp/b 80 tmp",
    "REMOVE 7", "REMOVE 7", "FILTER tmp 0 2147483647",
    "ROLLBACK 1", "REMOVE 8", "REPORT", "EXIT"])
add("06_func_filter", "functional", "category and inclusive range combinations", [
    "REGISTER 1 /a 10 docs", "REGISTER 2 /b 20 docs", "REGISTER 3 /c 30 media",
    "REGISTER 4 /d 40 code", "FILTER * 20 30", "FILTER docs 10 20",
    "FILTER media 0 19", "FILTER nope 0 100", "EXIT"])
add("07_func_leaderboard", "functional", "top-k truncation and descending ordering", [
    "REGISTER 1 /a 100 docs", "REGISTER 2 /b 900 media",
    "REGISTER 3 /c 500 code", "REGISTER 4 /d 900 archive",
    "LEADERBOARD 2", "LEADERBOARD 100", "EXIT"])
add("08_func_report", "functional", "odd and even integer statistics", [
    "REGISTER 1 /a 1 docs", "REGISTER 2 /b 2 docs",
    "REGISTER 3 /c 3 docs", "REGISTER 4 /d 10 docs",
    "REPORT", "REMOVE 4", "REPORT", "EXIT"])
add("09_func_rollback", "functional", "chained undo across all mutation kinds", [
    "REGISTER 1 /a 10 a", "REGISTER 2 /b 20 b", "UPDATE 1 100 c",
    "REMOVE 2", "ROLLBACK 1", "REPORT", "ROLLBACK 2", "FILTER * 0 1000", "EXIT"])
add("10_func_tiebreak", "functional", "equal sizes break by ascending id", [
    "REGISTER 9 /i 400 z", "REGISTER 3 /c 400 a", "REGISTER 6 /f 400 m",
    "REGISTER 1 /a 900 q", "FILTER * 400 400", "LEADERBOARD 3", "EXIT"])
add("11_func_state", "functional", "cross-command state and category transitions", [
    "REGISTER 1 /x 10 old", "REGISTER 2 /y 20 old", "UPDATE 1 300 new",
    "FILTER old 0 9999", "FILTER new 0 9999", "ROLLBACK 1",
    "LEADERBOARD 2", "REPORT", "EXIT"])
add("12_edge_empty", "boundary", "empty repository projections", [
    "REPORT", "FILTER * 0 2147483647", "LEADERBOARD 1",
    "ROLLBACK 5", "FILTER docs 0 0", "EXIT"])
add("13_edge_thresholds", "boundary", "exact min/max and zero-size boundaries", [
    "REGISTER 1 /a 0 docs", "REGISTER 2 /b 100 docs",
    "REGISTER 3 /c 200 docs", "FILTER docs 100 100",
    "FILTER docs 0 99", "FILTER docs 101 200",
    "UPDATE 1 100 docs", "FILTER docs 100 100", "REPORT", "EXIT"])
add("14_edge_zero_neg_extremes", "boundary", "maximum integer sizes and identifiers", [
    "REGISTER 1 /zero 0 tiny", "REGISTER 999999 /huge 2147483647 huge",
    "UPDATE 1 2147483647 tiny", "REPORT", "LEADERBOARD 100",
    "ROLLBACK 1", "REPORT", "EXIT"])
add("15_edge_single_and_ties", "boundary", "single record and duplicate-size ordering", [
    "REGISTER 42 /only 777 only", "REPORT", "LEADERBOARD 1",
    "REGISTER 2 /t2 777 tie", "REGISTER 1 /t1 777 tie",
    "FILTER tie 777 777", "LEADERBOARD 3", "EXIT"])
add("16_cf_early_exits", "control_flow", "EXIT and QUIT terminate immediately", [
    "REGISTER 1 /a 10 a", "REPORT", "EXIT",
    "REGISTER 2 /after 99 ignored", "REPORT"])
add("17_cf_loop_continue_break", "control_flow", "guards, continue and error recovery", [
    "", "   ", "REMOVE 99", "FILTER docs 10 5", "FILTER docs 0 10",
    "LEADERBOARD 0", "REGISTER 1 /a 5 docs", "REGISTER 2 /b 20 docs",
    "FILTER docs 0 10", "REMOVE 1", "REMOVE 1", "REPORT", "QUIT",
    "REPORT"])
add("18_cf_alternating", "control_flow", "alternating query and mutation branches", [
    "REGISTER 1 /a 10 a", "FILTER * 0 100", "UPDATE 1 200 b",
    "LEADERBOARD 2", "ROLLBACK 1", "REPORT", "REMOVE 1",
    "FILTER * 0 100", "ROLLBACK 1", "REPORT", "EXIT"])
add("19_err_syntax_args", "error_handling", "syntax, type and bound rejection", [
    "NOPE", "REGISTER 1 /a", "REGISTER x /a 1 a", "REGISTER 1 /a -1 a",
    "REGISTER 1 /a 1 BAD", "UPDATE 2 5 a", "UPDATE 1 5",
    "REMOVE 1 2", "FILTER * 10 1", "FILTER * 0 x",
    "LEADERBOARD 0", "LEADERBOARD 101", "ROLLBACK -1",
    "REPORT extra", "EXIT"])
add("20_err_domain_recovery", "error_handling", "domain errors followed by valid recovery", [
    "UPDATE 9 1 a", "REMOVE 9", "REGISTER 1 /a 10 docs",
    "REGISTER 1 /dup 20 docs", "UPDATE 1 30 media",
    "FILTER media 0 100", "ROLLBACK 1", "ROLLBACK 2",
    "UPDATE 1 40 media", "REPORT", "EXIT"])

rng = random.Random(7777)
cats = ["docs", "media", "code", "data", "archive"]
stress = []
for i in range(1, 41):
    stress.append("REGISTER {} /data/f{}.bin {} {}".format(
        i, i, rng.randrange(0, 1000000), cats[i % 5]))
for _ in range(560):
    roll = rng.randrange(100)
    rid = rng.randrange(1, 91)
    if roll < 28:
        stress.append("REGISTER {} /data/new{}.tmp {} {}".format(
            rid, rid, rng.randrange(0, 2147483647), rng.choice(cats)))
    elif roll < 58:
        stress.append("UPDATE {} {} {}".format(
            rid, rng.randrange(0, 2147483647), rng.choice(cats)))
    elif roll < 78:
        stress.append("REMOVE {}".format(rid))
    elif roll < 91:
        lo = rng.randrange(0, 1000000)
        stress.append("FILTER {} {} {}".format(
            rng.choice(cats + ["*"]), lo, lo + rng.randrange(0, 1000000)))
    elif roll < 97:
        stress.append("LEADERBOARD {}".format(rng.randrange(1, 11)))
    elif roll < 99:
        stress.append("REPORT")
    else:
        stress.append("ROLLBACK {}".format(rng.randrange(0, 4)))
add("21_stress_scale", "stress", "600 deterministic mixed operations", stress)
add("22_stress_churn", "stress", "interleaved create/update/remove/rollback cycles",
    stress[:30] + [
        "REGISTER 91 /churn/a 10 docs", "UPDATE 91 55 media", "REMOVE 91",
        "ROLLBACK 1", "FILTER * 0 100", "ROLLBACK 2", "REPORT"] * 95 + ["EXIT"])

os.makedirs(CASES_DIR, exist_ok=True)
manifest_cases = []
for case in CASES:
    in_name = case["id"] + ".in"
    with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
        for line in case["lines"]:
            handle.write(line + "\n")
    manifest_cases.append({
        "id": case["id"], "tag": case["tag"],
        "in_file": "cases/" + in_name,
        "out_file": "cases/" + case["id"] + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 5000 if case["tag"] == "stress" else 2000,
        "description": case["description"]})
manifest = {"schema_version": "2.0",
            "task_id": "p189_file_size_analyzer",
            "default_timeout_ms": 2000, "float_tol": None,
            "cases": manifest_cases}
with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated", len(CASES), "cases")
