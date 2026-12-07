"""Generate deterministic semantic-preservation cases and their manifest."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
METRICS = ("speed", "agility", "accuracy", "total")
COMPONENTS = ("speed", "agility", "accuracy")


def text_of(lines):
    return "\n".join(lines) + ("\n" if lines else "")


def add_lines(lines, start, stop, prefix="P"):
    for athlete_id in range(start, stop + 1):
        lines.append(
            f"ADD {athlete_id} {prefix}{athlete_id:03d} "
            f"{(athlete_id * 7) % 101} {(athlete_id * 13) % 101} {(athlete_id * 29) % 101}"
        )


def stress_scale():
    rng = random.Random(2026)
    lines = []
    add_lines(lines, 1, 220, "S")
    for _ in range(200):
        athlete_id = rng.randint(1, 220)
        metric = rng.choice(COMPONENTS)
        lines.append(f"SET {athlete_id} {metric} {rng.randint(0, 100)}")
    for _ in range(40):
        lines.append(f"TOP {rng.randint(1, 9)} {rng.choice(METRICS)}")
    for _ in range(40):
        lines.append(f"LIST {rng.choice(METRICS)} {rng.randint(40, 260)}")
    for _ in range(20):
        lines.append(f"STATS {rng.choice(METRICS)}")
    for _ in range(30):
        lines.append(f"DEL {rng.randint(1, 220)}")
    for _ in range(50):
        lines.append("UNDO")
    for _ in range(20):
        lines.append(f"SET {rng.randint(1, 300)} {rng.choice(COMPONENTS)} 101")
    lines.append("QUIT")
    return text_of(lines)


def adversarial_churn():
    rng = random.Random(2026)
    lines = []
    live = set()
    for athlete_id in range(1, 91):
        lines.append(
            f"ADD {athlete_id} C{athlete_id:03d} "
            f"{(athlete_id * 5) % 101} {(athlete_id * 17) % 101} {(athlete_id * 31) % 101}"
        )
        live.add(athlete_id)
    for step in range(510):
        if step % 23 == 0:
            lines.append(f"LIST {rng.choice(METRICS)} {rng.randint(30, 180)}")
        elif step % 17 == 0:
            lines.append(f"TOP {rng.randint(1, 7)} {rng.choice(METRICS)}")
        elif step % 12 == 0:
            lines.append(f"STATS {rng.choice(METRICS)}")
        elif step % 9 == 0:
            lines.append("UNDO")
        elif step % 7 == 0:
            candidate = 100 + step
            lines.append(
                f"ADD {candidate} X{candidate:03d} {rng.randint(0, 100)} "
                f"{rng.randint(0, 100)} {rng.randint(0, 100)}"
            )
            live.add(candidate)
        elif step % 5 == 0 and live:
            athlete_id = rng.choice(sorted(live))
            lines.append(f"DEL {athlete_id}")
            live.discard(athlete_id)
        elif step % 3 == 0:
            athlete_id = rng.choice(sorted(live))
            metric = rng.choice(COMPONENTS)
            lines.append(f"SET {athlete_id} {metric} {rng.randint(0, 100)}")
        elif step % 11 == 0:
            lines.append(f"DEL {rng.randint(1, 200)}")
        else:
            athlete_id = rng.randint(1, 90)
            metric = rng.choice(COMPONENTS)
            lines.append(f"SET {athlete_id} {metric} {rng.randint(0, 100)}")
    lines.append("QUIT")
    return text_of(lines)


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = []

    def add_case(case_id, tag, description, content):
        path = f"cases/{case_id}.in"
        (BASE / path).write_text(content, encoding="utf-8")
        cases.append(
            {
                "id": case_id,
                "tag": tag,
                "in_file": path,
                "out_file": f"cases/{case_id}.out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": description,
            }
        )

    add_case(
        "01_smoke_basic",
        "smoke",
        "Create three athletes, list, rank, and summarize.",
        text_of(
            [
                "ADD 7 Ada 88 76 92",
                "ADD 3 Bo 70 81 65",
                "ADD 5 Cy 95 60 88",
                "LIST",
                "TOP 2",
                "STATS speed",
                "TOP 3 agility",
                "UNDO",
                "LIST",
                "QUIT",
            ]
        ),
    )
    add_case(
        "02_smoke_workflow",
        "smoke",
        "Update, filter, delete, undo, and rank in one workflow.",
        text_of(
            [
                "ADD 10 Kim 60 70 80",
                "ADD 12 Lee 75 65 85",
                "SET 10 speed 90",
                "LIST speed 80",
                "STATS total",
                "DEL 12",
                "UNDO",
                "TOP 2 total",
                "QUIT",
            ]
        ),
    )
    add_case(
        "03_func_add_inventory",
        "functional",
        "Out-of-order insertion is normalized by ascending identifier.",
        text_of(
            [
                "ADD 4 Dara 40 55 62",
                "ADD 1 Amir 70 80 90",
                "ADD 3 Chen 55 60 75",
                "ADD 2 Bea 90 45 58",
                "LIST",
                "LIST accuracy 70",
                "STATS agility",
                "STATS total",
                "QUIT",
            ]
        ),
    )
    add_case(
        "04_func_metric_updates",
        "functional",
        "Every component accepts a state transition and old values are restored by undo.",
        text_of(
            [
                "ADD 9 Nova 50 50 50",
                "SET 9 speed 80",
                "SET 9 agility 65",
                "SET 9 accuracy 90",
                "LIST",
                "STATS total",
                "UNDO",
                "UNDO",
                "LIST speed 75",
                "STATS accuracy",
                "QUIT",
            ]
        ),
    )
    add_case(
        "05_func_delete_restore",
        "functional",
        "Deletion removes rows, undo restores a complete snapshot.",
        text_of(
            [
                "ADD 6 Eli 60 70 80",
                "ADD 8 Fay 80 75 70",
                "DEL 6",
                "LIST",
                "STATS speed",
                "UNDO",
                "LIST total 200",
                "TOP 2 accuracy",
                "QUIT",
            ]
        ),
    )
    add_case(
        "06_func_undo_chain",
        "functional",
        "A mixed add, set, and delete chain unwinds exactly in reverse order.",
        text_of(
            [
                "ADD 11 Gia 45 55 65",
                "SET 11 speed 77",
                "ADD 13 Hal 82 64 73",
                "DEL 11",
                "LIST",
                "UNDO",
                "UNDO",
                "UNDO",
                "UNDO",
                "LIST",
                "STATS total",
                "QUIT",
            ]
        ),
    )
    add_case(
        "07_func_filter_scan",
        "functional",
        "Metric filters use inclusive lower thresholds across all metrics.",
        text_of(
            [
                "ADD 20 Ivo 80 70 60",
                "ADD 21 Jun 70 80 60",
                "ADD 22 Kai 60 70 80",
                "LIST speed 70",
                "LIST agility 71",
                "LIST accuracy 60",
                "LIST total 210",
                "LIST total 201",
                "QUIT",
            ]
        ),
    )
    add_case(
        "08_func_top_ties",
        "functional",
        "Equal values break ties by ascending numeric identifier.",
        text_of(
            [
                "ADD 31 Mia 50 50 50",
                "ADD 27 Ned 80 40 30",
                "ADD 35 Oli 40 80 30",
                "ADD 29 Pia 30 30 90",
                "TOP 5 total",
                "TOP 3 accuracy",
                "TOP 2 speed",
                "STATS total",
                "QUIT",
            ]
        ),
    )
    add_case(
        "09_func_stats_distribution",
        "functional",
        "Even-count median, floor mean, extrema, and above-75 count are exact.",
        text_of(
            [
                "ADD 41 Quinn 90 80 75",
                "ADD 42 Rae 60 100 0",
                "ADD 43 Sol 75 75 75",
                "ADD 44 Tia 100 100 100",
                "STATS speed",
                "STATS agility",
                "STATS accuracy",
                "STATS total",
                "QUIT",
            ]
        ),
    )
    add_case(
        "10_func_cross_command",
        "functional",
        "Interleaved mutations and read commands observe one shared state.",
        text_of(
            [
                "ADD 50 Uma 20 40 60",
                "LIST total 110",
                "SET 50 accuracy 95",
                "TOP 1 total",
                "DEL 50",
                "STATS total",
                "UNDO",
                "SET 50 speed 85",
                "LIST",
                "UNDO",
                "LIST",
                "QUIT",
            ]
        ),
    )
    add_case(
        "11_edge_empty",
        "boundary",
        "Whitespace-only input produces no output and a clean exit.",
        "\n   \n\t\n\n",
    )
    add_case(
        "12_edge_thresholds",
        "boundary",
        "Exact 75 and 76 values, inclusive filters, and strict threshold counts.",
        text_of(
            [
                "ADD 60 Val 75 75 75",
                "ADD 61 Wes 76 74 76",
                "ADD 62 Xan 0 100 0",
                "LIST speed 75",
                "LIST speed 76",
                "LIST total 75",
                "LIST total 225",
                "STATS speed",
                "STATS total",
                "QUIT",
            ]
        ),
    )
    add_case(
        "13_edge_zero_negative_extremes",
        "boundary",
        "Zeros are valid, negative identifiers and values fail, and recovery continues.",
        text_of(
            [
                "ADD 0 Zero 0 0 0",
                "ADD 70 Yuri 0 0 0",
                "ADD 71 Zed 100 100 100",
                "SET 70 speed -1",
                "LIST total 0",
                "STATS accuracy",
                "TOP 1 accuracy",
                "SET 9999999 speed 1",
                "ADD 1000001 Big 10 10 10",
                "LIST",
                "QUIT",
            ]
        ),
    )
    add_case(
        "14_edge_single_ties",
        "boundary",
        "A single perfect athlete then empty-state statistics after undo.",
        text_of(
            [
                "ADD 80 Aya 100 100 100",
                "LIST",
                "TOP 4",
                "STATS",
                "DEL 80",
                "STATS speed",
                "TOP 1",
                "UNDO",
                "TOP 1",
                "LIST",
                "QUIT",
            ]
        ),
    )
    add_case(
        "15_cf_early_exits",
        "control_flow",
        "QUIT terminates before queued trailing commands.",
        text_of(
            [
                "ADD 90 Ben 60 70 80",
                "TOP 2 total",
                "STATS",
                "QUIT",
                "ADD 91 Cat 90 90 90",
                "DEL 90",
                "LIST",
            ]
        ),
    )
    add_case(
        "16_cf_loop_recovery",
        "control_flow",
        "Blank lines, unknown commands, errors, and valid work alternate in the loop.",
        text_of(
            [
                "",
                "BOGUS one two",
                "ADD 1 Ana 10 20 30",
                "   ",
                "SET 1 speed 99",
                "SET 9 speed 50",
                "DEL 1",
                "LIST",
                "UNDO",
                "LIST",
                "STATS",
                "TOP 1",
                "NOPE",
                "UNDO",
                "STATS total",
                "QUIT",
            ]
        ),
    )
    add_case(
        "17_err_syntax_args",
        "error_handling",
        "Malformed arity, tokens, identifiers, names, and numbers recover in place.",
        text_of(
            [
                "ADD 1",
                "ADD 1 Zoe 50 60",
                "ADD 1 Zoe 50 60 70 80",
                "ADD x1 Zoe 50 60 70",
                "ADD 1 bad! 50 60 70",
                "SET 1 speed",
                "SET 1 speed 70 extra",
                "DEL 1 2",
                "LIST speed 70 1",
                "TOP 0",
                "TOP 2 mystery",
                "STATS speed extra",
                "XYZ",
                "QUIT now",
                "ADD 1 Zoe 50 60 70",
                "LIST",
                "QUIT",
            ]
        ),
    )
    add_case(
        "18_err_domain_recovery",
        "error_handling",
        "Duplicates, missing IDs, ranges, and invalid metrics do not corrupt later state.",
        text_of(
            [
                "ADD 1 A 50 60 70",
                "ADD 1 B 80 80 80",
                "SET 1 power 90",
                "SET 2 speed 70",
                "SET 1 speed 101",
                "ADD 2 D 100 100 100",
                "DEL 1",
                "DEL 1",
                "UNDO",
                "STATS accuracy",
                "LIST total 250",
                "TOP 1",
                "QUIT",
            ]
        ),
    )
    add_case(
        "19_stress_scale",
        "stress",
        "Six hundred plus commands exercise capacity-safe bulk mutations and scans.",
        stress_scale(),
    )
    add_case(
        "20_stress_adversarial_churn",
        "stress",
        "Six hundred commands interleave creation, churn, undo, ranking, and stats.",
        adversarial_churn(),
    )

    manifest = {
        "schema_version": "2.0",
        "task_id": "p398_performance_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print(f"generated {len(cases)} cases")


if __name__ == "__main__":
    main()
