#!/usr/bin/env python3
"""Generate deterministic SafeGuard semantic-preservation cases."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
CASE_ROWS = []


def add(case_id, tag, text, description):
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    body = text.strip("\n")
    path.write_text(body + ("\n" if body else ""), encoding="utf-8")
    CASE_ROWS.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def main():
    add(
        "01_smoke_basic",
        "smoke",
        """
DEVICE alpha 800
DEVICE beta 200
SCAN alpha 20 500
PATCH beta 50
LIST 0
TOP 1
STATS
UNDO
STATS
""",
        "Basic create, scan, patch, list, top, stats and undo path.",
    )
    add(
        "02_smoke_workflow",
        "smoke",
        """
DEVICE host-1 620
DEVICE host_2 410
SCAN host-1 65 2200
SCAN host_2 12 0
PATCH host-2 -200
LIST 200
TOP 3
STATS
""",
        "Two-device security workflow across all update commands.",
    )
    add(
        "03_func_device_crud",
        "functional",
        """
DEVICE d1 500
DEVICE d2 500
DEVICE d1 900
DEVICE d3 0
LIST 0
UNDO
LIST 0
DEVICE d4 1000
STATS
""",
        "Create, duplicate rejection, zero/edge trust and undo of create.",
    )
    add(
        "04_func_scan_math",
        "functional",
        """
DEVICE s1 900
SCAN s1 10 75
SCAN s1 100 2500
SCAN s1 1 9999
LIST 0
TOP 1
STATS
""",
        "Integer scan gain, trust loss, clamping and repeated scans.",
    )
    add(
        "05_func_patch_status",
        "functional",
        """
DEVICE p1 151
PATCH p1 -1
PATCH p1 400
PATCH p1 -700
PATCH p1 500
LIST 0
STATS
UNDO
LIST 0
""",
        "Patch clamping, quarantine threshold crossing and undo recovery.",
    )
    add(
        "06_func_list_filter",
        "functional",
        """
DEVICE a 300
DEVICE b 700
DEVICE c 500
DEVICE d 900
SCAN b 100 5000
SCAN c 40 1500
SCAN d 80 2500
LIST 100
LIST 400
LIST 700
""",
        "Filtered listings at several risk thresholds with deterministic order.",
    )
    add(
        "07_func_top_ties",
        "functional",
        """
DEVICE zeta 400
DEVICE alpha 400
DEVICE mid 600
DEVICE beta 600
DEVICE tie 600
SCAN beta 80 0
SCAN mid 80 0
SCAN tie 80 500
TOP 5
TOP 2
TOP 1
""",
        "Risk/trust/id tie-breaking in top-K selection.",
    )
    add(
        "08_func_undo_chain",
        "functional",
        """
DEVICE u1 700
SCAN u1 30 100
SCAN u1 70 10000
PATCH u1 -200
STATS
UNDO
STATS
UNDO
STATS
UNDO
STATS
UNDO
STATS
""",
        "Repeated rollback restores exact pre-mutation snapshots.",
    )
    add(
        "09_func_stats_median",
        "functional",
        """
DEVICE a 100
DEVICE b 250
DEVICE c 500
DEVICE d 750
DEVICE e 1000
SCAN a 20 0
SCAN b 50 0
SCAN c 1 50
SCAN d 90 100
LIST 0
STATS
""",
        "Aggregate totals, integer averages and lower median on five risks.",
    )
    add(
        "10_func_cross_state",
        "functional",
        """
DEVICE x 800
DEVICE y 900
SCAN x 60 3000
SCAN y 30 1200
PATCH x -250
SCAN y 55 700
PATCH y -400
TOP 2
LIST 300
STATS
UNDO
LIST 300
""",
        "Interleaved multi-device state changes, ranking and rollback.",
    )

    add(
        "11_edge_empty",
        "boundary",
        "   \n\t\n \r\n\nQUIT\nDEVICE ignored 100\n",
        "Whitespace-only input and QUIT with unreachable trailing command.",
    )
    add(
        "12_edge_thresholds",
        "boundary",
        """
DEVICE t1 216
SCAN t1 100 5000
SCAN t1 100 10000
DEVICE t2 151
PATCH t2 -1
PATCH t2 1
LIST 650
LIST 699
LIST 700
TOP 1
STATS
""",
        "Exact risk 700 and trust 150 boundaries plus filter cuts.",
    )
    add(
        "13_edge_zero_neg_extremes",
        "boundary",
        """
DEVICE zero 0
PATCH zero 500
PATCH zero -500
DEVICE full 1000
PATCH full 500
PATCH full -500
SCAN zero 100 10000
SCAN full 1 0
SCAN full 100 0
LIST 0
STATS
""",
        "Zero/1000 trust clamping, -500/+500 deltas and severity extremes.",
    )
    add(
        "14_edge_single_and_ties",
        "boundary",
        """
DEVICE one 1000
STATS
LIST 0
TOP 1
TOP 256
DEVICE aa 500
DEVICE ab 500
DEVICE ba 500
PATCH aa -350
PATCH ab -350
PATCH ba -350
TOP 4
STATS
""",
        "Single device and equal-key ties with oversized top request.",
    )

    add(
        "15_cf_early_exits",
        "control_flow",
        """
DEVICE q1 400
SCAN missing 50 1000
DEVICE q1 900
PATCH missing 10
LIST 0
QUIT
DEVICE never 700
SCAN never 100 10000
""",
        "Early error exits, duplicate guard and QUIT terminating the loop.",
    )
    add(
        "16_cf_loop_continue_break",
        "control_flow",
        """
DEVICE a 800
DEVICE b 300
DEVICE c 100
DEVICE d 600
DEVICE e 1000
SCAN c 100 10000
PATCH b 500
PATCH d -450
LIST 0
LIST 350
TOP 2
STATS
UNDO
TOP 4
STATS
""",
        "Mixed filters, limits, status changes and bounded scans.",
    )

    add(
        "17_err_syntax_args",
        "error_handling",
        """
DEVICE
DEVICE only-id
DEVICE bad!id 100
DEVICE okay 100
DEVICE okay 1000 extra
SCAN okay -5 100
SCAN okay 101 100
SCAN okay 10 -1
PATCH okay abc
PATCH okay 501
LIST
LIST -1
LIST 1001
TOP 0
TOP 257
STATS extra
UNDO extra
NOPE
DEVICE recover 500
STATS
""",
        "Every syntax/argument/range error followed by valid recovery.",
    )
    add(
        "18_err_domain_recovery",
        "error_handling",
        """
UNDO
PATCH ghost 50
SCAN ghost 20 100
DEVICE dup 100
DEVICE dup 900
PATCH other 100
SCAN other 20 100
LIST 0
UNDO
DEVICE fresh 300
STATS
TOP 2
""",
        "Missing IDs, duplicate create, empty undo and domain recovery.",
    )

    rng = random.Random(2026)
    lines = []
    for i in range(50):
        lines.append("DEVICE d%02d %d" % (i, rng.randint(120, 980)))
    for step in range(470):
        device_id = "d%02d" % rng.randrange(50)
        choice = step % 10
        if choice < 6:
            lines.append(
                "SCAN %s %d %d"
                % (device_id, rng.randint(1, 100), rng.randint(0, 10000))
            )
        elif choice < 8:
            lines.append("PATCH %s %d" % (device_id, rng.randint(-500, 500)))
        elif choice == 8:
            lines.append("LIST %d" % rng.randint(0, 900))
        else:
            lines.append("TOP %d" % rng.randint(1, 80))
        if step % 47 == 0:
            lines.append("STATS")
        if step % 89 == 0:
            lines.append("UNDO")
    add(
        "19_stress_scale",
        "stress",
        "\n".join(lines) + "\nSTATS\nTOP 25\nSTATS\n",
        "Fifty devices, hundreds of scans/patches and periodic reports.",
    )

    lines = []
    for i in range(24):
        lines.append("DEVICE c%02d %d" % (i, rng.randint(100, 900)))
    for step in range(300):
        device_id = "c%02d" % rng.randrange(28)
        choice = step % 12
        if choice in (0, 1, 2):
            lines.append("DEVICE %s %d" % (device_id, rng.randint(0, 1000)))
        elif choice in (3, 4, 5):
            lines.append(
                "SCAN %s %d %d"
                % (device_id, rng.randint(1, 100), rng.randint(0, 10000))
            )
        elif choice in (6, 7):
            lines.append("PATCH %s %d" % (device_id, rng.randint(-500, 500)))
        elif choice == 8:
            lines.append("UNDO")
        elif choice == 9:
            lines.append("LIST %d" % rng.randint(0, 1000))
        elif choice == 10:
            lines.append("TOP %d" % rng.randint(1, 40))
        else:
            lines.append("STATS")
    add(
        "20_stress_adversarial_churn",
        "stress",
        "\n".join(lines) + "\nSTATS\nLIST 700\nSTATS\n",
        "Interleaved add/update/undo/query churn over a crowded history.",
    )

    manifest = {
        "schema_version": "2.0",
        "task_id": "p081_safeguard",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASE_ROWS,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated %d cases" % len(CASE_ROWS))


if __name__ == "__main__":
    main()
