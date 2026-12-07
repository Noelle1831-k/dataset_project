"""Generate deterministic semantic-preservation cases for the trend engine."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(2026)


def case(case_id, tag, description, lines):
    return {
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": lines,
    }


def make_cases():
    cases = []
    cases.append(case("01_smoke_basic", "smoke", "Create, load, describe one series",
        ["CREATE alpha sales", "ADD alpha 1 10", "ADD alpha 2 12",
         "ADD alpha 3 15", "TREND alpha", "STATS alpha", "LIST"]))
    cases.append(case("02_smoke_workflow", "smoke", "Forecast, rank, range, and rollback",
        ["CREATE beta demand", "ADD beta 0 4", "ADD beta 2 10", "ADD beta 4 18",
         "RANGE beta 1 4", "FORECAST beta 3", "CREATE gamma base", "ADD gamma 0 7",
         "ADD gamma 3 7", "RANK 5", "UNDO", "LIST", "QUIT"]))
    cases.append(case("03_func_create_add", "functional", "Growth series and aggregate summary",
        ["CREATE a alpha", "CREATE b beta", "ADD a 0 3", "ADD a 2 7", "ADD a 4 11",
         "ADD a 6 18", "STATS a", "LIST"]))
    cases.append(case("04_func_upsert_delete", "functional", "Replacement and deletion across undo",
        ["CREATE a alpha", "ADD a 1 10", "ADD a 1 99", "ADD a 2 20", "DEL a 1",
         "RANGE a 0 9", "UNDO", "RANGE a 0 9", "DEL a 2", "LIST", "UNDO", "LIST"]))
    cases.append(case("05_func_stats", "functional", "Median, mean, and deviation on even counts",
        ["CREATE a alpha", "ADD a 0 -5", "ADD a 1 4", "ADD a 2 9", "ADD a 3 12",
         "ADD a 4 20", "STATS a", "CREATE b beta", "ADD b 0 100", "ADD b 10 -100",
         "STATS b"]))
    cases.append(case("06_func_trend", "functional", "Positive, negative, and nonlinear slopes",
        ["CREATE a up", "ADD a 10 5", "ADD a 20 15", "ADD a 30 30", "TREND a",
         "CREATE b down", "ADD b 0 90", "ADD b 4 70", "ADD b 8 42", "TREND b",
         "CREATE c wave", "ADD c 0 0", "ADD c 1 10", "ADD c 2 0", "TREND c"]))
    cases.append(case("07_func_forecast", "functional", "Truncated multi-step extrapolation",
        ["CREATE a alpha", "ADD a 0 0", "ADD a 1 7", "ADD a 2 15",
         "TREND a", "FORECAST a 1", "FORECAST a 6",
         "CREATE b beta", "ADD b 5 50", "ADD b 9 30", "FORECAST b 4"]))
    cases.append(case("08_func_rank_ties", "functional", "Slope descending with ascending id tie-break",
        ["CREATE zeta z", "ADD zeta 0 0", "ADD zeta 1 10",
         "CREATE beta b", "ADD beta 0 0", "ADD beta 1 10",
         "CREATE alpha a", "ADD alpha 0 0", "ADD alpha 1 10",
         "CREATE neg n", "ADD neg 0 10", "ADD neg 1 0",
         "CREATE flat f", "ADD flat 1 5", "ADD flat 2 5",
         "RANK 10", "RANK 3", "RANK 0"]))
    cases.append(case("09_func_range_list", "functional", "Inclusive binary-search range boundaries",
        ["CREATE a alpha", "ADD a 0 0", "ADD a 2 20", "ADD a 4 40", "ADD a 6 60",
         "ADD a 8 80", "RANGE a 2 6", "RANGE a 3 5", "RANGE a 0 8",
         "RANGE a 8 8", "LIST"]))
    cases.append(case("10_func_undo_chain", "functional", "Three snapshots restored in reverse order",
        ["CREATE a alpha", "ADD a 1 10", "ADD a 2 20", "DEL a 1", "ADD a 3 45",
         "TREND a", "UNDO", "UNDO", "LIST", "UNDO", "LIST", "UNDO", "LIST", "UNDO"]))
    cases.append(case("11_func_cross_state", "functional", "Updates propagate into ranking and reports",
        ["CREATE a alpha", "CREATE b beta", "CREATE c gamma",
         "ADD a 0 0", "ADD a 1 1", "ADD b 0 0", "ADD b 1 2",
         "ADD c 0 5", "ADD c 1 4", "RANK 3", "ADD b 1 1",
         "ADD a 2 8", "RANK 3", "STATS a", "TREND b", "LIST"]))
    cases.append(case("12_edge_empty", "boundary", "Empty and whitespace-only stdin", ["", "   ", "\t"]))
    cases.append(case("13_edge_thresholds", "boundary", "Coordinate, count, and limit thresholds",
        ["CREATE lo lo", "CREATE hi hi", "ADD lo 0 -1000000", "ADD lo 10000 1000000",
         "ADD hi 10000 0", "ADD hi 0 1", "RANGE lo 0 10000", "STATS lo",
         "RANGE hi 1 9999", "RANK 100", "FORECAST lo 100", "TREND lo"]))
    cases.append(case("14_edge_zero_neg_extremes", "boundary", "Signed zero, negative medians, and truncation",
        ["CREATE n neg", "ADD n 1 -1", "ADD n 2 -2", "ADD n 3 -8", "ADD n 4 -9",
         "STATS n", "TREND n", "CREATE m mix", "ADD m 0 -4", "ADD m 1 3",
         "ADD m 2 -7", "STATS m", "FORECAST m 5"]))
    cases.append(case("15_edge_single_and_ties", "boundary", "One-point series and zero slopes",
        ["CREATE one only", "ADD one 7 -3", "STATS one", "TREND one", "FORECAST one 4",
         "CREATE aaa a", "ADD aaa 0 2", "ADD aaa 5 2",
         "CREATE bbb b", "ADD bbb 0 2", "ADD bbb 5 2",
         "RANK 9", "CREATE empty e", "STATS empty", "TREND empty"]))
    cases.append(case("16_cf_early_exits", "control_flow", "Guard failures, QUIT short-circuit, and EOF",
        ["BADCOMMAND x", "CREATE a alpha", "ADD a 1 11", "QUIT",
         "ADD a 2 22", "STATS a", "CREATE b beta", "TREND b"]))
    cases.append(case("17_cf_loop_continue_break", "control_flow", "Dense windows, skipped rows, and alternating branches",
        ["CREATE a alpha", "ADD a 0 0", "ADD a 1 4", "ADD a 2 8", "ADD a 3 12",
         "ADD a 4 16", "ADD a 5 20", "RANGE a 1 4", "RANGE a 2 2",
         "ADD a 2 9", "RANGE a 2 3", "DEL a 3", "TREND a", "UNDO",
         "ADD a 6 25", "TREND a", "FORECAST a 3"]))
    cases.append(case("18_err_syntax_args", "error_handling", "Arity, type, range, id, and label failures",
        ["CREATE", "CREATE a", "CREATE a alpha extra", "CREATE a alpha",
         "CREATE a alpha", "ADD a x 1", "ADD a 1 1.5", "ADD a 1 1000001",
         "ADD missing 1 2", "DEL a 10001", "RANGE a 9 2", "FORECAST a 0",
         "RANK 101", "CREATE ! bad", "NOPE"]))
    cases.append(case("19_err_domain_recovery", "error_handling", "Domain errors recover into valid work",
        ["CREATE a alpha", "ADD a 1 5", "DEL a 5", "DEL no 1", "STATS no",
         "TREND no", "FORECAST no 2", "RANGE no 0 1", "ADD a 2 15",
         "STATS a", "CREATE b beta", "ADD b 0 9", "RANK 5", "DEL a 1",
         "STATS a", "UNDO", "STATS a"]))
    cases.append(case("20_err_history_recovery", "error_handling", "Failed mutations do not consume undo depth",
        ["UNDO", "CREATE a alpha", "UNDO", "UNDO", "CREATE a alpha",
         "ADD nope 1 1", "ADD a 1 10", "ADD a 1 20", "UNDO", "STATS a",
         "DEL a 99", "UNDO", "STATS a"]))
    cases.append(case("21_stress_scale", "stress", "Six hundred plus deterministic operations",
        stress_scale()))
    cases.append(case("22_stress_adversarial_churn", "stress", "Interleaved add, update, delete, undo, and queries",
        churn()))
    return cases


def stress_scale():
    lines = []
    for index in range(10):
        lines.append(f"CREATE s{index:02d} series{index}")
    for index in range(500):
        sid = f"s{(index * 3 // 7) % 10:02d}"
        x = (index * 7 + index // 10) % 101
        y = RNG.randint(-1000, 1000)
        lines.append(f"ADD {sid} {x} {y}")
    for index in range(50):
        sid = f"s{index % 10:02d}"
        if index % 2 == 0:
            lines.append(f"STATS {sid}")
        else:
            lines.append(f"TREND {sid}")
    for index in range(40):
        sid = f"s{index % 10:02d}"
        low = (index * 9) % 80
        lines.append(f"RANGE {sid} {low} {low + 20}")
    lines.append("RANK 10")
    lines.append("FORECAST s00 10")
    lines.append("LIST")
    return lines


def churn():
    lines = []
    for index in range(6):
        lines.append(f"CREATE c{index} churn{index}")
    for step in range(90):
        sid = f"c{step % 6}"
        x = (step * 3) % 40
        y = (step * 17) % 401 - 200
        lines.append(f"ADD {sid} {x} {y}")
        if step % 3 == 0:
            lines.append(f"DEL {sid} {x}")
            lines.append("UNDO")
        elif step % 5 == 0:
            y2 = y + 11
            lines.append(f"ADD {sid} {x} {y2}")
            lines.append("UNDO")
        if step % 3 == 0:
            lines.append(f"RANGE {sid} {x} 40")
        if step % 7 == 0:
            lines.append(f"STATS {sid}")
        if step % 11 == 0:
            lines.append("RANK 3")
    lines.append("LIST")
    return lines


def main():
    cases = make_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p352_data_trend_analyzer_plus",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for item in cases:
        in_file = f"cases/{item['id']}.in"
        out_file = f"cases/{item['id']}.out"
        body = "\n".join(item["lines"])
        if len(item["lines"]) > 0:
            body += "\n"
        (ROOT / in_file).write_text(body, encoding="utf-8")
        manifest["cases"].append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": in_file,
            "out_file": out_file,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    return len(cases)


if __name__ == "__main__":
    print(main())
