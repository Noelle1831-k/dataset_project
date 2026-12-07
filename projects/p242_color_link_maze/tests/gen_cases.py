"""Deterministic case generator for the Color Link Maze CLI."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(2026)


def case(cid, tag, desc, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / (cid + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    }


def link_row(color, row, cols):
    tokens = ["LINK", str(color), str(len(cols))]
    for c in cols:
        tokens.extend([str(row), str(c)])
    return " ".join(tokens)


def link_col(color, col, rows):
    tokens = ["LINK", str(color), str(len(rows))]
    for r in rows:
        tokens.extend([str(r), str(col)])
    return " ".join(tokens)


def stress_scale():
    lines = []
    for _round in range(25):
        lines.append("INIT 6 6")
        for color in range(1, 6):
            lines.append("NODE %d %d 1" % (color, color))
            lines.append("NODE %d %d 6" % (color, color))
        for color in range(1, 6):
            lines.append(link_row(color, color, list(range(1, 7))))
        lines.append("QUERY BOARD")
        lines.append("QUERY COLOR 1")
        lines.append("QUERY CELL 3 3")
        lines.append("QUERY ANCHORS 2")
        lines.append("STATS")
        lines.append("SCORE")
        lines.append("UNDO")
        lines.append("STATS")
    lines.append("QUIT")
    return lines


def churn_case():
    lines = ["INIT 8 8"]
    for i in range(640):
        pick = RNG.randrange(100)
        if pick < 30:
            color = RNG.randint(0, 10)
            row = RNG.randint(0, 9)
            col = RNG.randint(0, 9)
            lines.append("NODE %d %d %d" % (color, row, col))
        elif pick < 52:
            color = RNG.randint(1, 9)
            count = RNG.randint(0, 7)
            tokens = ["LINK", str(color), str(count)]
            for _ in range(count):
                tokens.extend([str(RNG.randint(0, 9)), str(RNG.randint(0, 9))])
            lines.append(" ".join(tokens))
        elif pick < 70:
            lines.append("UNDO")
        elif pick < 82:
            lines.append("QUERY CELL %d %d" % (RNG.randint(1, 8), RNG.randint(1, 8)))
        elif pick < 90:
            lines.append("QUERY COLOR %d" % RNG.randint(0, 10))
        elif pick < 96:
            lines.append("QUERY ANCHORS %d" % RNG.randint(0, 10))
        elif pick < 99:
            lines.append("SCORE")
        else:
            lines.append("STATS")
    lines.append("INIT 7 7")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def main():
    entries = []
    entries.append(case("01_smoke_basic", "smoke", "minimal init, anchors and stats",
                        ["INIT 3 3", "NODE 1 1 1", "NODE 1 1 3",
                         "QUERY CELL 1 1", "QUERY ANCHORS 1", "STATS", "QUIT"]))
    entries.append(case("02_smoke_workflow", "smoke", "link, board, score, undo",
                        ["INIT 4 4", "NODE 2 2 1", "NODE 2 2 4",
                         link_row(2, 2, [1, 2, 3, 4]), "QUERY BOARD", "SCORE",
                         "STATS", "UNDO", "QUERY CELL 2 2", "QUIT"]))

    entries.append(case("03_func_init_node_query", "functional", "all read queries after anchor placement",
                        ["INIT 5 5", "NODE 3 1 1", "NODE 3 5 1", "NODE 4 3 3",
                         "QUERY CELL 3 3", "QUERY CELL 1 1", "QUERY COLOR 3",
                         "QUERY ANCHORS 3", "QUERY COLOR 4", "QUERY BOARD", "STATS"]))
    entries.append(case("04_func_link_valid", "functional", "valid horizontal link and coverage",
                        ["INIT 5 5", "NODE 1 1 1", "NODE 1 1 5",
                         link_row(1, 1, [1, 2, 3, 4, 5]), "QUERY COLOR 1",
                         "QUERY CELL 3 1", "QUERY BOARD", "SCORE", "STATS"]))
    entries.append(case("05_func_link_reverse", "functional", "endpoint order reversed plus undo replay",
                        ["INIT 6 6", "NODE 2 3 1", "NODE 2 3 5",
                         "LINK 2 7 3 5 3 4 3 3 3 2 2 2 2 1 3 1",
                         "QUERY BOARD", "SCORE", "UNDO", "QUERY BOARD",
                         "LINK 2 7 3 1 2 1 2 2 3 2 3 3 3 4 3 5", "STATS"]))
    entries.append(case("06_func_undo_node", "functional", "repeated node undo restores board and anchors",
                        ["INIT 4 4", "NODE 1 1 1", "NODE 1 1 2", "NODE 2 2 2",
                         "QUERY BOARD", "UNDO", "QUERY BOARD", "UNDO", "STATS",
                         "UNDO", "QUERY CELL 1 1", "STATS"]))
    entries.append(case("07_func_undo_link", "functional", "link undo restores previous empty cells",
                        ["INIT 4 4", "NODE 5 1 2", "NODE 5 1 3",
                         "LINK 5 2 1 2 1 3", "QUERY BOARD", "SCORE", "UNDO",
                         "QUERY BOARD", "QUERY CELL 1 2", "SCORE",
                         "LINK 5 2 1 2 1 3", "STATS"]))
    entries.append(case("08_func_score_bonus", "functional", "full board bonus and two links",
                        ["INIT 2 2", "NODE 1 1 1", "NODE 1 1 2",
                         link_row(1, 1, [1, 2]), "NODE 2 2 1", "NODE 2 2 2",
                         link_row(2, 2, [1, 2]), "SCORE", "STATS", "QUERY BOARD"]))
    entries.append(case("09_func_query_board", "functional", "irregular path and multiple query forms",
                        ["INIT 3 4", "NODE 1 1 1", "NODE 1 3 4",
                         "LINK 1 6 1 1 2 1 2 2 2 3 2 4 3 4",
                         "QUERY BOARD", "QUERY COLOR 1", "QUERY CELL 2 2",
                         "QUERY ANCHORS 1", "QUERY COLOR 2", "STATS"]))
    entries.append(case("10_func_stats_ranking", "functional", "ranking ties and pending penalty",
                        ["INIT 5 5", "NODE 1 1 1", "NODE 1 1 5",
                         link_row(1, 1, [1, 2, 3, 4, 5]),
                         "NODE 2 2 1", "NODE 2 2 3", link_row(2, 2, [1, 2, 3]),
                         "NODE 3 3 1", "NODE 3 3 3", link_row(3, 3, [1, 2, 3]),
                         "NODE 4 4 4", "NODE 5 5 1", "NODE 5 5 2",
                         "STATS", "SCORE", "QUERY COLOR 2", "QUERY COLOR 5"]))

    entries.append(case("11_edge_empty", "boundary", "blank and whitespace-only lines then QUIT",
                        ["", "   ", "\t  ", "QUIT", "SHOULD NOT RUN"]))
    entries.append(case("12_edge_thresholds", "boundary", "dimension, color and path length limits",
                        ["INIT 1 1", "NODE 1 1 1", "NODE 1 1 1", "LINK 1 1 1 1",
                         "INIT 1 2", "NODE 2 1 1", "NODE 2 1 2",
                         "LINK 2 2 1 1 1 2", "STATS", "INIT 20 20",
                         "NODE 9 20 20", "NODE 10 1 1", "NODE 0 2 2",
                         "QUERY CELL 20 20", "QUERY COLOR 9", "STATS"]))
    entries.append(case("13_edge_zero_neg_extremes", "boundary", "zero, negative and huge integer arguments",
                        ["INIT 0 5", "INIT -3 3", "INIT 21 3", "INIT 3 3",
                         "NODE -1 1 1", "NODE 10 1 1", "NODE 1 0 1",
                         "NODE 1 -1 1", "NODE 1 4 1", "LINK 1 0",
                         "LINK 1 -2 1 1", "QUERY CELL 0 0",
                         "QUERY CELL 999999999999999999999 1", "QUERY COLOR -1",
                         "STATS"]))
    entries.append(case("14_edge_single_and_ties", "boundary", "single-cell colors and ascending tie break",
                        ["INIT 4 4", "NODE 9 4 4", "NODE 1 1 1", "NODE 3 1 2",
                         "NODE 5 2 2", "QUERY BOARD", "QUERY ANCHORS 9",
                         "QUERY COLOR 9", "STATS", "SCORE"]))

    entries.append(case("15_cf_early_exits", "control_flow", "early validation exits followed by recovery",
                        ["QUERY BOARD", "INIT 2 2", "LINK 1 3 1 1 1 2 2 2",
                         "NODE 1 1 1", "NODE 1 2 2",
                         "LINK 1 3 1 1 1 2 2 2", "LINK 1 2 1 1 1 2",
                         "QUERY BOARD", "QUIT", "STATS"]))
    entries.append(case("16_cf_loop_continue_break", "control_flow", "path scans hit dup, gap and blocked guards",
                        ["INIT 3 3", "NODE 1 1 1", "NODE 1 1 2",
                         "LINK 1 2 1 1 1 2", "NODE 2 1 2", "NODE 2 3 2",
                         "LINK 2 3 1 2 2 2 3 2",
                         "NODE 3 2 3", "NODE 3 3 3",
                         "LINK 3 3 2 3 2 2 3 2",
                         "LINK 3 4 2 3 2 2 2 3 3 3",
                         "LINK 3 3 2 3 2 2 2 3",
                         "STATS"]))
    entries.append(case("17_err_syntax_args", "error_handling", "syntax, arity and type errors with recovery",
                        ["HELLO", "init 2 2", "INIT", "INIT 2", "INIT 2 2 3",
                         "INIT 2 2", "NODE 1 1", "NODE a 1 1", "NODE 1.5 1 1",
                         "LINK 1", "LINK 1 two 1 1 1 2", "QUERY", "QUERY CELL 1",
                         "QUERY CELL 1 x", "QUERY FOO", "UNDO extra", "SCORE extra",
                         "STATS x", "NODE 1 1 1", "NODE 1 1 2", "LINK 1 2 1 1 1 2",
                         "STATS"]))
    entries.append(case("18_err_domain_recovery", "error_handling", "domain errors in validation order then valid work",
                        ["INIT 3 3", "NODE 1 0 1", "NODE 1 1 1", "NODE 1 1 2",
                         "NODE 1 1 2", "NODE 1 1 3", "NODE 2 2 2",
                         "NODE 3 2 3", "NODE 4 3 3",
                         "LINK 1 3 1 1 1 2 2 2", "LINK 1 3 1 1 1 3 1 2",
                         "LINK 1 2 1 1 1 1", "LINK 1 4 1 1 1 2 2 2 2 1",
                         "LINK 1 2 1 1 1 2", "LINK 1 2 1 1 1 2",
                         "NODE 2 1 1", "UNDO", "UNDO", "QUERY BOARD", "STATS"]))

    entries.append(case("19_stress_scale", "stress", "25 deterministic full-board rounds",
                        stress_scale()))
    entries.append(case("20_stress_adversarial_churn", "stress", "650 interleaved churn commands",
                        churn_case()))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p242_color_link_maze",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("cases=%d" % len(entries))


if __name__ == "__main__":
    main()
