#!/usr/bin/env python3
"""Generate deterministic semantic-preservation cases for the CLI."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(2026)


def stress_scale():
    lines = []
    for ident in range(1, 151):
        parent = "-" if ident <= 3 else str(max(1, ident // 2))
        lines.append("ADD %d %s n%d %d %d %d" % (
            ident, parent, ident, 10 + RNG.randrange(90),
            1 + RNG.randrange(14), RNG.randrange(5000)))
    for ident in range(1, 151):
        lines.append("UPDATE %d %d %d %d" % (
            ident, 10 + RNG.randrange(90), 1 + RNG.randrange(20),
            RNG.randrange(5000)))
    for step in range(60):
        lines.append("TOP %d" % (1 + step % 9))
    for _ in range(40):
        lines.append("STATS")
    for step in range(40):
        lines.append("SHOW %d" % (1 + step * 3))
    for ident in range(150, 110, -1):
        lines.append("DELETE %d" % ident)
    for _ in range(80):
        lines.append("UNDO")
    return "\n".join(lines) + "\n"


def stress_churn():
    lines = []
    for ident in range(1, 101):
        lines.append("ADD %d - c%d %d %d %d" % (
            ident, ident, 5 + ident, 1 + ident % 18, ident * 41 % 7000))
    for step in range(80):
        ident = step + 1
        lines.append("UPDATE %d %d %d %d" % (
            ident, 20 + step, 2 + step % 17, step * 53 % 5000))
        lines.append("DELETE %d" % ident)
        lines.append("UNDO")
        lines.append("ADD %d - fresh%d %d %d %d" % (
            1000 + step, 1000 + step, 7 + step, 3 + step % 12,
            step * 29 % 4000))
        lines.append("TOP 3")
        if step % 10 == 0:
            lines.append("STATS")
    lines.extend(["SHOW 1000", "STATS", "QUIT"])
    return "\n".join(lines) + "\n"


def build_cases():
    cases = []

    def add(ident, tag, text, description):
        cleaned = []
        for line in text.splitlines():
            parts = line.split()
            if len(parts) == 8 and parts[0] == "ADD":
                del parts[4]
            cleaned.append(" ".join(parts))
        text = "\n".join(cleaned) + ("\n" if cleaned else "")
        cases.append((ident, tag, text, description))

    add("01_smoke_basic", "smoke",
        "ADD 1 - core main.go 40 3 0\nADD 2 1 parse main.go 12 2 100\n"
        "TOP 5\nSHOW 1\nSTATS\n", "basic create, rank, show, stats")
    add("02_smoke_workflow", "smoke",
        "ADD 10 - engine engine 100 12 500\n"
        "ADD 20 10 lexer lexer 30 4 1000\n"
        "ADD 30 10 parser parser 45 9 2500\n"
        "UPDATE 20 55 5 1200\nSHOW 10\nTOP 2\nUNDO\nSTATS\n",
        "full workflow with an undo")
    add("03_func_hierarchy", "functional",
        "ADD 1 - app app 50 2 0\nADD 2 1 api api 60 5 100\n"
        "ADD 3 2 handler handler 70 7 300\nADD 4 3 deep deep 80 11 700\n"
        "ADD 5 4 leaf leaf 90 13 900\nSHOW 1\nSHOW 4\nTOP 10\nSTATS\n",
        "deep hierarchy and child lookup")
    add("04_func_update", "functional",
        "ADD 1 - a a 10 1 0\nADD 2 1 b b 20 2 0\nADD 3 1 c c 30 3 0\n"
        "UPDATE 2 200 10 5000\nUPDATE 3 40 1 0\nSHOW 1\nSTATS\n"
        "UPDATE 99 1 1 0\nTOP 3\n", "metric updates alter ranking and alerts")
    add("05_func_delete_guard", "functional",
        "ADD 1 - root root 20 2 0\nADD 2 1 child child 10 1 0\n"
        "ADD 3 2 leaf leaf 11 2 100\nDELETE 1\nDELETE 3\nDELETE 3\n"
        "ADD 4 1 sibling sibling 15 3 200\nDELETE 2\nSHOW 1\nTOP 4\n"
        "STATS\nUNDO\n", "leaf deletion, guards, and inverse operations")
    add("06_func_undo", "functional",
        "ADD 5 - z z 10 2 0\nADD 6 5 y y 20 4 100\n"
        "UPDATE 5 50 8 1500\nDELETE 6\nUNDO\nUNDO\nUNDO\nUNDO\n"
        "SHOW 5\nSTATS\n", "undo stack replays update and delete snapshots")
    add("07_func_show_children", "functional",
        "ADD 1 - root root 10 1 0\nADD 2 1 b b 30 2 0\n"
        "ADD 3 1 c c 30 2 0\nADD 4 1 d d 30 2 0\n"
        "ADD 5 2 deep deep 40 1 0\nSHOW 1\nSHOW 2\nSHOW 99\n",
        "child listing with deterministic score and id ties")
    add("08_func_top_ties", "functional",
        "ADD 9 - nine nine 30 2 0\nADD 2 - two two 30 2 0\n"
        "ADD 7 - seven seven 30 2 0\nADD 4 - high high 20 20 4000\n"
        "TOP 1\nTOP 10\nTOP 0\nTOP -1\nTOP x\n",
        "global ranking, tie break, and top-k bounds")
    add("09_func_stats_alerts", "functional",
        "ADD 1 - base base 10 2 0\nADD 2 1 nested nested 20 4 0\n"
        "ADD 3 2 deep deep 30 6 0\nADD 4 3 deeper deeper 40 8 0\n"
        "ADD 5 - clone clone 50 16 2000\nADD 6 - copy copy 60 5 4000\n"
        "STATS\nTOP 6\nSHOW 4\n", "aggregate report and recommendation reasons")
    add("10_func_cross_state", "functional",
        "ADD 20 - one one 25 3 100\nADD 21 20 two two 25 3 100\n"
        "UPDATE 20 100 14 2999\nSTATS\nDELETE 21\nUNDO\n"
        "TOP 2\nSHOW 20\nUPDATE 21 1 1 0\nSTATS\n",
        "cross-command state and ordering after restore")
    add("11_edge_empty", "boundary", "   \n\t\n\n",
        "empty and whitespace-only stdin")
    add("12_edge_thresholds", "boundary",
        "ADD 1 - low low 10 7 0\nADD 2 - medium_cc med 10 8 0\n"
        "ADD 3 - almost almost 10 14 0\nADD 4 - high_cc high 10 15 0\n"
        "ADD 5 - dup_med dm 10 1 1500\nADD 6 - dup_high dh 10 1 3000\n"
        "ADD 7 1 depth2 d2 10 1 0\nADD 8 7 depth3 d3 10 1 0\n"
        "ADD 9 8 depth4 d4 10 1 0\nTOP 10\nSTATS\nSHOW 9\n",
        "inclusive risk and depth threshold sweeps")
    add("13_edge_zero_neg_extremes", "boundary",
        "ADD 1 - zero zero 1 1 0\n"
        "ADD 2 - max max 1000000 1000000 10000\n"
        "UPDATE 1 0 0 0\nADD 3 - bad bad -1 2 0\n"
        "ADD 4 - neg neg 1 -2 0\nADD 5 - dup dup 1 1 -1\n"
        "ADD 6 - over over 1000001 1 0\nADD 7 - dupover dup 1 1 10001\n"
        "SHOW 2\nTOP 5\nSTATS\nUNDO\n", "minimum, maximum, and rejected extremes")
    add("14_edge_single_and_ties", "boundary",
        "ADD 1 - only only 1 1 0\nSHOW 1\nTOP 1\nSTATS\n"
        "UPDATE 1 1 1 0\nUPDATE 1 1 1 0\nTOP 3\nSHOW 1\n",
        "singleton state and repeated equal updates")
    add("15_cf_early_exits", "control_flow",
        "UNKNOWN arg\nADD 1 - kept kept 10 1 0\nQUIT\n"
        "ADD 2 - ignored ignored 1 1 0\nSHOW 99\nSTATS\n",
        "unknown command recovery and QUIT early exit")
    add("16_cf_loop_continue_break", "control_flow",
        "\nADD 1 - a a 9 1 0\n\nBAD\nADD 2 1 b b 19 2 100\n"
        "UPDATE 2 25 3 200\n\nTOP 2\nSHOW 1\nQUIT trailing words\n"
        "ADD 3 - never never 1 1 0\n", "blank-line skips and loop termination")
    add("17_err_syntax_args", "error_handling",
        "ADD\nADD 1 - x\nADD a - name 1 1 0\nADD 1 - bad!name 1 1 0\n"
        "UPDATE 1 2 3\nDELETE\nSHOW\nTOP\nTOP x\nTOP 0\nUNDO x\n"
        "ADD 1 - valid v 5 2 100\nTOP 1\n",
        "arity, integer, and token syntax failures")
    add("18_err_domain_recovery", "error_handling",
        "ADD 1 - root root 10 2 0\nADD 1 - dup dup 1 1 0\n"
        "ADD 2 99 orphan orphan 2 2 0\nDELETE 1\nADD 3 1 leaf leaf 3 3 0\n"
        "UPDATE 3 0 0 0\nDELETE 9\nUNDO\nUNDO\nSHOW 3\n"
        "DELETE 3\nDELETE 3\nADD 4 1 fresh fresh 8 4 0\n",
        "domain errors followed by valid recovery commands")
    add("19_stress_scale", "stress", stress_scale(), "large deterministic workload")
    add("20_stress_adversarial_churn", "stress", stress_churn(),
        "interleaved add, update, delete, undo, and queries")
    return cases


def main():
    cases = build_cases()
    for ident, tag, text, description in cases:
        (CASES / (ident + ".in")).write_text(text, encoding="utf-8")
    manifest = {
        "schema_version": "2.0",
        "task_id": "p032_code_complexity_visualization",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for ident, tag, text, description in cases:
        manifest["cases"].append({
            "id": ident, "tag": tag, "in_file": "cases/" + ident + ".in",
            "out_file": "cases/" + ident + ".out", "expected_exit_code": 0,
            "timeout_ms": 2000, "description": description,
        })
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
