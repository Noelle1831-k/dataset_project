"""Deterministic semantic-preservation case generator."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
rng = random.Random(2026)
records = []


def add(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = CASES / (case_id + ".in")
    path.write_text(text, encoding="utf-8")
    records.append({
        "id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


add("01_smoke_basic", "smoke", "Create, observe, query, and report", [
    "SERIES room 3 5000", "OBSERVE room 10 42", "OBSERVE room 20 43",
    "QUERY room 10 20", "STATS", "QUIT"])

add("02_smoke_workflow", "smoke", "Detection, acknowledgement, ranking, undo", [
    "SERIES cpu 4 3000", "OBSERVE cpu 1 10", "OBSERVE cpu 2 10",
    "OBSERVE cpu 3 10", "OBSERVE cpu 4 20", "ANALYZE cpu", "ACK A1",
    "RANK 3", "STATS", "UNDO", "STATS", "QUIT"])

add("03_func_series_upsert", "functional", "Create and update series settings", [
    "SERIES a 2 1000", "SERIES a 5 20", "SERIES b 3 99", "SERIES a 5 20",
    "STATS", "RANK 2", "QUIT"])

add("04_func_observe_order", "functional", "Out-of-order insert and replacement", [
    "SERIES t 4 1000", "OBSERVE t 30 5", "OBSERVE t 10 1",
    "OBSERVE t 20 2", "QUERY t 0 99", "OBSERVE t 20 -7",
    "QUERY t 0 99", "STATS", "QUIT"])

add("05_func_anomaly_detection", "functional", "Mean/MAD score and repeat analyze", [
    "SERIES m 4 5000", "OBSERVE m 1 10", "OBSERVE m 2 11", "OBSERVE m 3 12",
    "OBSERVE m 4 100", "ANALYZE m", "ANALYZE m", "STATS", "QUIT"])

add("06_func_ack_rank", "functional", "Acknowledgement changes ranking keys", [
    "SERIES a 3 3000", "SERIES b 3 3000", "OBSERVE a 1 10",
    "OBSERVE a 2 10", "OBSERVE a 3 50", "ANALYZE a",
    "OBSERVE b 1 10", "OBSERVE b 2 10", "OBSERVE b 3 60", "ANALYZE b",
    "RANK 2", "ACK A1", "RANK 2", "QUIT"])

add("07_func_undo_replay", "functional", "Undo nested state transitions", [
    "SERIES u 2 2000", "OBSERVE u 1 5", "OBSERVE u 2 6", "ANALYZE u",
    "ACK A1", "UNDO", "UNDO", "STATS", "UNDO", "UNDO", "UNDO", "QUIT"])

add("08_func_query_ranges", "functional", "Inclusive range and empty query", [
    "SERIES q 3 1000", "OBSERVE q 0 -5", "OBSERVE q 5 0",
    "OBSERVE q 10 5", "QUERY q 0 10", "QUERY q 1 9", "QUERY q 100 200",
    "QUIT"])

add("09_func_tie_break", "functional", "Identical anomalies rank by id", [
    "SERIES zed 4 5000", "SERIES alpha 4 5000", "SERIES mid 4 5000",
    "OBSERVE zed 1 10", "OBSERVE zed 2 10", "OBSERVE zed 3 10",
    "OBSERVE zed 4 20", "ANALYZE zed", "OBSERVE alpha 1 10",
    "OBSERVE alpha 2 10", "OBSERVE alpha 3 10", "OBSERVE alpha 4 20",
    "ANALYZE alpha", "OBSERVE mid 1 10", "OBSERVE mid 2 10",
    "OBSERVE mid 3 10", "OBSERVE mid 4 20", "ANALYZE mid", "RANK 3", "QUIT"])

add("10_func_delete", "functional", "Delete removes anomalies and undo restores", [
    "SERIES d 3 2000", "OBSERVE d 1 10", "OBSERVE d 2 10",
    "OBSERVE d 3 40", "ANALYZE d", "STATS", "DELETE d", "STATS",
    "DELETE d", "UNDO", "STATS", "QUIT"])

add("11_edge_empty", "boundary", "Whitespace-only stream", ["", "   ", "\t", ""])

add("12_edge_thresholds", "boundary", "Strict inequality at exact threshold", [
    "SERIES eq 4 30000", "OBSERVE eq 1 10", "OBSERVE eq 2 10",
    "OBSERVE eq 3 10", "OBSERVE eq 4 14", "ANALYZE eq",
    "SERIES gt 4 29999", "OBSERVE gt 1 10", "OBSERVE gt 2 10",
    "OBSERVE gt 3 10", "OBSERVE gt 4 14", "ANALYZE gt", "QUIT"])

add("13_edge_zero_neg_extremes", "boundary", "Signed extremes and truncation", [
    "SERIES neg 2 1", "OBSERVE neg 0 -1000000",
    "OBSERVE neg 1 -999999", "ANALYZE neg", "QUERY neg 0 1",
    "SERIES zero 2 0", "OBSERVE zero 5 0", "OBSERVE zero 6 0",
    "ANALYZE zero", "QUERY zero 5 6", "STATS", "QUIT"])

add("14_edge_single_and_ties", "boundary", "Single point, empty rank, duplicates", [
    "SERIES one 2 0", "OBSERVE one 4 0", "ANALYZE one", "RANK 1",
    "QUERY one 4 4", "STATS", "UNDO", "RANK 1", "QUIT"])

add("15_cf_early_exits", "control_flow", "Guarded exits before valid recovery", [
    "SERIES   ", "SERIES ok 2 100", "OBSERVE missing 1 1",
    "QUERY ok 9 2", "SERIES ok 99 100", "OBSERVE ok 1 4",
    "OBSERVE ok 2 8", "ANALYZE ok", "ACK A9", "STATS", "QUIT"])

add("16_cf_loop_bounds", "control_flow", "Scan continuation and break boundaries", [
    "SERIES scan 6 5000"]
    + ["OBSERVE scan {} {}".format(i, (i * 7) % 23) for i in range(1, 21)]
    + ["QUERY scan 0 5", "QUERY scan 4 17", "QUERY scan 19 25",
       "ANALYZE scan", "STATS", "QUIT"])

add("17_err_syntax_args", "error_handling", "Bad arity and token types", [
    "SERIES", "SERIES x 2", "SERIES x 2 3 4", "OBSERVE x 1",
    "ANALYZE x y", "ACK", "QUERY x 4", "RANK", "STATS extra",
    "UNDO extra", "NOPE a b", "SERIES x 2 3", "STATS", "QUIT"])

add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid work", [
    "SERIES bad! 2 3", "SERIES bad 1 3", "SERIES bad 2 -1",
    "SERIES bad 2 100001", "OBSERVE none 1 2", "SERIES ok 3 500",
    "OBSERVE ok -1 5", "OBSERVE ok 1 1000001", "OBSERVE ok 1 5",
    "OBSERVE ok 2 6", "OBSERVE ok 3 99", "ACK A404", "ANALYZE ok",
    "RANK 0", "QUERY ok 1 2", "STATS", "QUIT"])

def stress_scale():
    lines = []
    for i in range(8):
        lines.append("SERIES s{} 6 4000".format(i))
    stamps = [1] * 8
    while len(lines) < 640:
        sid = rng.randrange(8)
        action = rng.randrange(10)
        key = "s" + str(sid)
        if action < 6:
            value = rng.randrange(40, 61)
            if rng.randrange(12) == 0:
                value = rng.choice([-80, 140, 155])
            lines.append("OBSERVE {} {} {}".format(key, stamps[sid], value))
            stamps[sid] += 1
        elif action < 8:
            lines.append("ANALYZE " + key)
        elif action == 8:
            lines.append("QUERY {} {} {}".format(key, 0, stamps[sid] + 5))
        else:
            lines.append(rng.choice(["STATS", "RANK 4", "UNDO"]))
    lines.append("QUIT")
    return lines


def adversarial():
    lines = []
    for i in range(6):
        lines.append("SERIES c{} 4 {}".format(i, 2000 + i * 100))
    stamps = [1] * 6
    anomaly_id = 1
    while len(lines) < 460:
        sid = rng.randrange(6)
        key = "c" + str(sid)
        action = rng.randrange(12)
        if action <= 3:
            value = rng.choice([10, 11, 12, 40, 90, -30])
            lines.append("OBSERVE {} {} {}".format(key, stamps[sid], value))
            stamps[sid] += 1
        elif action == 4:
            lines.append("ANALYZE " + key)
        elif action == 5:
            lines.append("ACK A{}".format(anomaly_id))
            anomaly_id += 1
        elif action == 6:
            lines.append("DELETE " + key)
        elif action == 7:
            lines.append("UNDO")
        elif action == 8:
            lines.append("QUERY {} {} {}".format(key, 0, stamps[sid]))
        elif action == 9:
            lines.append("RANK 6")
        elif action == 10:
            lines.append("STATS")
        else:
            lines.append("SERIES {} 4 {}".format(key, 2100 + sid * 50))
    lines.append("QUIT")
    return lines


add("19_stress_scale", "stress", "640 deterministic mixed operations", stress_scale())
add("20_stress_adversarial_churn", "stress", "Interleaved mutations, delete, undo, queries", adversarial())

manifest = {
    "schema_version": "2.0", "task_id": "p176_data_anomaly_tracker",
    "default_timeout_ms": 2000, "float_tol": None, "cases": records,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(records), "cases")
