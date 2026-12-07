"""Deterministic generator for the Security Monitor case suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
rng = random.Random(2026)
cases = []

NAMES = ["gw", "ws", "db", "cdn", "vpn", "ids", "edge1", "edge2"]
PORTS = [22, 53, 80, 443, 8080, 3306, 1023, 1024, 65535]


def add_case(case_id, tag, lines, description):
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w") as handle:
        handle.write(text)
    cases.append(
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


def flow(fid, src, dst, port, nbytes, flags):
    return "ADD %d %s %s %d %d %d" % (fid, src, dst, port, nbytes, flags)


def stress_lines(total):
    lines = []
    for _ in range(total):
        pick = rng.randrange(100)
        fid = rng.randrange(1, 61)
        if pick < 42:
            lines.append(
                flow(
                    fid,
                    rng.choice(NAMES),
                    rng.choice(NAMES),
                    rng.choice(PORTS),
                    rng.randrange(0, 4000001),
                    rng.randrange(0, 16),
                )
            )
        elif pick < 62:
            lines.append("UPD %d %d %d" % (fid, rng.randrange(0, 4000001), rng.randrange(0, 16)))
        elif pick < 72:
            lines.append("DEL %d" % fid)
        elif pick < 80:
            lines.append("UNDO")
        elif pick < 88:
            lines.append("TOP %d" % rng.randrange(1, 12))
        elif pick < 96:
            port = rng.choice(["ALL", "22", "443", "1024", "9999", "0"])
            lines.append("Q %s %d" % (port, rng.randrange(0, 2000000)))
        else:
            lines.append("STAT")
    lines.append("STAT")
    return lines


def churn_lines(total):
    lines = []
    live = []
    for step in range(total):
        fid = (step % 17) + 1
        phase = step % 6
        if phase == 0:
            lines.append(flow(fid, NAMES[step % len(NAMES)], NAMES[(step + 3) % len(NAMES)], PORTS[step % len(PORTS)], step * 7919 % 1000000, step % 16))
            live.append(fid)
        elif phase == 1:
            lines.append("UPD %d %d %d" % (fid, (step * 104729) % 1000000000, step % 16))
        elif phase == 2:
            lines.append("DEL %d" % fid)
        elif phase == 3:
            lines.append("UNDO")
        elif phase == 4:
            lines.append("Q ALL %d" % (step * 31 % 500000))
        else:
            lines.append("SHOW %d" % fid)
        if step % 29 == 0:
            lines.append("TOP 4")
        if step % 41 == 0:
            lines.append("STAT")
    lines.append("STAT")
    return lines


add_case(
    "01_smoke_basic",
    "smoke",
    [
        flow(1, "gw", "db", 22, 4096, 2),
        flow(2, "ws", "cdn", 443, 900000, 4),
        flow(3, "ws", "cdn", 443, 100, 0),
        "SHOW 1",
        "SHOW 3",
        "TOP 2",
        "STAT",
        "QUIT",
        "ADD 99 zz zz 80 10 0",
    ],
    "Small add/show/top/stat workflow terminated by QUIT.",
)

add_case(
    "02_smoke_workflow",
    "smoke",
    [
        flow(10, "edge1", "db", 3306, 204800, 13),
        flow(11, "gw", "edge2", 8080, 0, 8),
        "UPD 11 819200 12",
        "SHOW 11",
        "Q ALL 100000",
        "UNDO",
        "STAT",
        "SHOW 10",
    ],
    "Update, filter, undo and stats across a two-record store.",
)

add_case(
    "03_func_add_show",
    "functional",
    [
        flow(1, "a", "b", 1, 0, 0),
        flow(2, "aa", "bb", 65535, 1000000000, 15),
        flow(3, "ab", "cd", 1023, 4095, 1),
        "SHOW 1",
        "SHOW 2",
        "SHOW 3",
        "SHOW 4",
    ],
    "Every ADD field bound is echoed back through SHOW.",
)

add_case(
    "04_func_rank_tiebreak",
    "functional",
    [
        flow(3, "p", "q", 2000, 40960, 0),
        flow(1, "p", "q", 2000, 40960, 0),
        flow(2, "p", "q", 2000, 81920, 0),
        flow(5, "p", "q", 2000, 40960, 3),
        flow(4, "p", "q", 2000, 0, 1),
        "TOP 3",
        "TOP 10",
        "TOP 1",
        "STAT",
    ],
    "Ranking falls back from score to bytes and then to ascending id.",
)

add_case(
    "05_func_update_state",
    "functional",
    [
        flow(7, "ws", "db", 443, 250000, 4),
        "SHOW 7",
        "UPD 7 0 0",
        "SHOW 7",
        "UPD 7 1000000000 15",
        "SHOW 7",
        "TOP 2",
    ],
    "Repeated updates move the record between every risk band.",
)

add_case(
    "06_func_delete_undo",
    "functional",
    [
        flow(1, "gw", "db", 22, 700000, 3),
        flow(2, "cdn", "ws", 80, 4096, 9),
        "DEL 1",
        "TOP 5",
        "SHOW 1",
        "UNDO",
        "SHOW 1",
        "UNDO",
        "DEL 3",
    ],
    "Delete removes the record, undo restores the exact snapshot.",
)

add_case(
    "07_func_filter_port",
    "functional",
    [
        flow(1, "a", "b", 443, 10, 0),
        flow(2, "c", "d", 22, 500, 2),
        flow(3, "a", "b", 443, 500000, 6),
        flow(4, "e", "f", 8080, 70000, 8),
        "Q 443 0",
        "Q 443 400000",
        "Q ALL 70000",
        "Q 22 100000",
        "Q 65535 0",
    ],
    "Port equality combined with a lower byte threshold.",
)

add_case(
    "08_func_stat_aggregate",
    "functional",
    [
        flow(1, "a", "b", 22, 1, 2),
        flow(2, "c", "d", 443, 4097, 4),
        flow(3, "e", "f", 8080, 100000, 8),
        flow(4, "g", "h", 22, 3, 15),
        "STAT",
        "DEL 1",
        "STAT",
        "DEL 3",
        "STAT",
    ],
    "Totals, floor mean, lower median and band counts after deletions.",
)

add_case(
    "09_func_undo_lifo",
    "functional",
    [
        flow(1, "a", "b", 80, 4096, 0),
        flow(2, "c", "d", 80, 8192, 0),
        "UPD 1 900000 2",
        "DEL 2",
        "TOP 5",
        "UNDO",
        "UNDO",
        "UNDO",
        "STAT",
        "UNDO",
        "SHOW 1",
    ],
    "The undo stack unwinds in strict LIFO order and then reports ERR UNDO.",
)

add_case(
    "10_func_cross_command",
    "functional",
    [
        flow(1, "gw", "db", 22, 0, 1),
        flow(2, "ws", "cdn", 443, 1000000, 12),
        "Q ALL 0",
        "TOP 2",
        "UPD 1 3000000 15",
        "Q 22 0",
        "TOP 1",
        "DEL 2",
        "STAT",
        "UNDO",
        "Q ALL 0",
        "STAT",
    ],
    "A long chain where each command reads the state written by the previous one.",
)

add_case(
    "11_edge_empty",
    "boundary",
    ["", "   ", "\t", "  \t  ", ""],
    "Whitespace-only stdin yields an empty report.",
)

add_case(
    "12_edge_thresholds",
    "boundary",
    [
        flow(1, "a", "b", 1023, 4095, 0),
        flow(2, "a", "b", 1024, 4096, 0),
        flow(3, "a", "b", 65535, 0, 2),
        flow(4, "a", "b", 1, 4096, 4),
        flow(5, "a", "b", 80, 0, 8),
        flow(6, "a", "b", 80, 0, 1),
        flow(7, "a", "b", 80, 163840, 2),
        flow(8, "a", "b", 80, 245760, 2),
        "SHOW 1",
        "SHOW 2",
        "SHOW 4",
        "SHOW 6",
        "SHOW 7",
        "SHOW 8",
        "TOP 8",
        "STAT",
        "Q 1023 0",
        "Q 65535 0",
        "Q 1024 4096",
    ],
    "Exact comparisons at port, volume and score-band boundaries.",
)

add_case(
    "13_edge_zero_neg_extremes",
    "boundary",
    [
        flow(1, "a", "b", 1, 0, 0),
        flow(1000000000, "a", "b", 65535, 1000000000, 15),
        "SHOW 1",
        "SHOW 1000000000",
        "TOP 5",
        "STAT",
        "ADD 0 a b 80 1 0",
        "ADD -1 a b 80 1 0",
        "ADD 2 a b -1 1 0",
        "ADD 3 a b 80 -1 0",
        "ADD 4 a b 65536 1 0",
        "ADD 5 a b 80 1000000001 0",
        "ADD 6 a b 80 1 16",
    ],
    "Zero and maximum values are accepted while sign and range violations are rejected.",
)

add_case(
    "14_edge_single_and_ties",
    "boundary",
    [
        flow(9, "solo", "solo", 8080, 0, 0),
        "SHOW 9",
        "TOP 1",
        "TOP 1000000",
        "Q 8080 0",
        "Q 8080 1",
        "STAT",
        "ADD 10 solo solo 8080 0 0",
        "TOP 2",
        "STAT",
    ],
    "Single-record store and a perfect score tie resolved by id.",
)

add_case(
    "15_cf_early_exits",
    "control_flow",
    [
        "ADD 1 a b 80 1000 0",
        "ADD 1 a b 80 bad 0",
        "ADD 1 a b 80 1000 99",
        "ADD 1 a b 80 1000 0",
        "ADD 2 x y 0 10 1",
        "SHOW 3",
        "SHOW x",
        "UPD 9 10 0",
        "UPD 1 1000000 15",
        "Q ALL 0",
        "ADD 3 a b 1023 4096 2",
        "ADD 4 a b 1023 4096 2",
        "UNDO",
        "UNDO",
        "STAT",
    ],
    "Failing guards return before mutating, so recovery commands see clean state.",
)

add_case(
    "16_cf_loop_continue_break",
    "control_flow",
    [
        flow(1, "a", "b", 443, 1, 0),
        flow(2, "a", "b", 443, 700000, 2),
        flow(3, "a", "b", 22, 500000, 4),
        flow(4, "a", "b", 8080, 90000, 8),
        flow(5, "a", "b", 443, 0, 0),
        "Q ALL 90000",
        "Q 443 0",
        "Q 443 100",
        "TOP 5",
        "UPD 5 1000000000 15",
        "Q ALL 1000000000",
        "TOP 6",
        "STAT",
    ],
    "Filter scans skip non-matching rows while ranking consumes the whole store.",
)

add_case(
    "17_err_syntax_args",
    "error_handling",
    [
        "NOPE",
        "add 1 a b 80 1 0",
        "ADD",
        "ADD 1 a b 80 1",
        "ADD 1 a b 80 1 0 extra",
        "UPD 1 5",
        "DEL",
        "DEL 1 2",
        "TOP",
        "TOP 0",
        "Q 80",
        "Q 80 0 7",
        "SHOW",
        "STAT 1",
        "UNDO 1",
        flow(1, "a", "b", 80, 1, 0),
        "STAT",
    ],
    "Malformed commands report precise ERR codes and leave state untouched.",
)

add_case(
    "18_err_domain_recovery",
    "error_handling",
    [
        "UNDO",
        "DEL 5",
        "SHOW 5",
        "UPD 5 1 0",
        flow(1, "a", "b", 80, 10, 0),
        "ADD 1 b c 81 10 0",
        "ADD 2 a b 80 bad 0",
        "ADD 3 a b 80 10 0",
        "DEL 1",
        "DEL 1",
        "ADD 1 a b 80 20 0",
        "SHOW 1",
        "UNDO",
        "TOP 3",
        "STAT",
    ],
    "Duplicate, missing and repeated deletion errors are followed by valid recovery.",
)

add_case(
    "19_stress_scale",
    "stress",
    stress_lines(620),
    "620 deterministic mixed commands over a 60-id key space.",
)

add_case(
    "20_stress_adversarial_churn",
    "stress",
    churn_lines(340),
    "Interleaved add/update/delete/undo cycles with queries between every phase.",
)

add_case(
    "21_func_flag_matrix",
    "functional",
    [
        flow(1, "m", "n", 80, 0, 1),
        flow(2, "m", "n", 80, 0, 2),
        flow(3, "m", "n", 80, 0, 4),
        flow(4, "m", "n", 80, 0, 8),
        flow(5, "m", "n", 80, 0, 5),
        flow(6, "m", "n", 80, 0, 10),
        flow(7, "m", "n", 80, 0, 7),
        flow(8, "m", "n", 80, 0, 15),
        "SHOW 1",
        "SHOW 2",
        "SHOW 3",
        "SHOW 4",
        "SHOW 5",
        "SHOW 6",
        "SHOW 7",
        "SHOW 8",
        "TOP 8",
        "STAT",
    ],
    "Every flag bit contributes its own additive score component.",
)

add_case(
    "22_edge_capacity_churn",
    "boundary",
    churn_lines(200),
    "Two hundred churn commands exercise the bounded undo journal.",
)

manifest = {
    "schema_version": "2.0",
    "task_id": "p201_security_monitor",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
with open(os.path.join(BASE, "manifest.json"), "w") as handle:
    json.dump(manifest, handle, indent=2)
print("generated %d cases" % len(cases))
