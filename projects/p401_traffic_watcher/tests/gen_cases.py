"""Deterministic generator for the Traffic Watcher semantic test suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TEST_DIR = ROOT / "tests"
CASES_DIR = TEST_DIR / "cases"
RNG = random.Random(2026)


def input_lines(text):
    if text is None:
        return ""
    return text.strip("\n") + "\n"


def add_case(cases, cid, tag, text, description):
    path = CASES_DIR / (cid + ".in")
    path.write_text(input_lines(text), encoding="utf-8")
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_smoke(cases):
    add_case(cases, "01_smoke_basic", "smoke", """
ADD A1 Main 2 1200 60
ADD B2 Side 1 800 40
OBS A1 1800 4000 0
OBS B2 900 7500 1
TOP 2
STATS
QUIT
""", "Create two segments, observe traffic, rank, and summarize.")

    add_case(cases, "02_smoke_workflow", "smoke", """
ADD N1 North 3 5000 80
ADD N2 South 2 3200 50
ADD N3 Yard 1 900 30
OBS N1 4200 2200 0
OBS N2 2600 6800 1
OBS N3 700 9400 2
UPD N2 3 3200 45
TOP 5
STATS
DEL N1
TOP 2
UNDO
TOP 3
STATS
QUIT
""", "Exercise add, observe, update, delete, undo, rank, and stats.")


def build_functional(cases):
    add_case(cases, "03_func_crud", "functional", """
ADD f1 Alpha 2 4000 70
OBS f1 2400 3200 1
UPD f1 4 4100 75
TOP 1
DEL f1
STATS
UNDO
STATS
QUIT
""", "CRUD round trip with one undo of the deletion.")

    add_case(cases, "04_func_status_filters", "functional", """
ADD s1 Free 1 1000 50
ADD s2 Mod 1 1000 50
ADD s3 Heavy 1 1000 50
ADD s4 Severe 1 1000 50
OBS s1 0 0 0
OBS s2 0 5000 0
OBS s3 0 10000 2
OBS s4 0 10000 3
TOP 2 FREE
TOP 2 MODERATE
TOP 2 HEAVY
TOP 2 SEVERE
TOP 4 ANY
STATS
QUIT
""", "Every status bucket plus unfiltered ranking.")

    add_case(cases, "05_func_tie_break", "functional", """
ADD zz Zebra 1 1500 55
ADD aa Apple 1 1500 55
ADD mm Mango 1 1500 55
OBS zz 0 5000 0
OBS aa 0 5000 0
OBS mm 0 5000 0
TOP 10
TOP 2
STATS
QUIT
""", "Equal scores must rank by ascending identifier.")

    add_case(cases, "06_func_undo_chain", "functional", """
ADD u1 First 1 900 30
OBS u1 180 2500 1
UPD u1 2 950 35
DEL u1
UNDO
UNDO
UNDO
UNDO
STATS
UNDO
TOP 3
QUIT
""", "Four-step rollback then an empty-history error.")

    add_case(cases, "07_func_stats_median", "functional", """
ADD v1 A 1 1000 50
ADD v2 B 1 1000 50
ADD v3 C 1 1000 50
OBS v1 0 0 0
OBS v2 0 5000 0
OBS v3 0 10000 1
STATS
ADD v4 D 1 1000 50
OBS v4 0 10000 4
STATS
QUIT
""", "Odd and even median aggregation with floor division.")

    add_case(cases, "08_func_delete_restore", "functional", """
ADD d1 One 1 600 30
ADD d2 Two 2 900 45
ADD d3 Three 3 1200 60
OBS d1 500 2000 0
OBS d2 1900 6000 1
OBS d3 4000 9000 2
DEL d2
DEL d1
TOP 3
STATS
UNDO
UNDO
TOP 3
STATS
QUIT
""", "Cross-command delete and restore of two distinct records.")

    add_case(cases, "09_func_empty_filter", "functional", """
ADD q1 Quiet 1 700 40
ADD q2 Busy 2 1500 60
OBS q1 100 800 0
OBS q2 2800 9000 2
TOP 3 SEVERE
TOP 2 MODERATE
TOP 1 ANY
STATS
QUIT
""", "Top-K filtering that can legitimately return NONE.")

    add_case(cases, "10_func_cross_command", "functional", """
ADD x1 Ridge 2 2000 65
ADD x2 Creek 1 1100 35
OBS x1 2000 3300 0
OBS x2 980 7200 1
UPD x2 2 1150 40
TOP 2 ANY
UNDO
TOP 2 ANY
OBS x1 2800 8700 2
STATS
DEL x2
UNDO
TOP 3 SEVERE
STATS
QUIT
""", "Interleaved mutations where geometry and observations interact.")


def build_boundary(cases):
    add_case(cases, "11_edge_empty", "boundary", "\n   \n\t\n", "Whitespace-only input and EOF with no commands.")
    add_case(cases, "12_edge_thresholds", "boundary", """
ADD t1 A 1 1000 60
ADD t2 B 1 1000 60
ADD t3 C 1 1000 60
ADD t4 D 1 1000 60
ADD t5 E 1 1000 60
ADD t6 F 1 1000 60
ADD t7 G 8 1000 60
OBS t1 0 4165 0
OBS t2 0 4167 0
OBS t3 0 8332 0
OBS t4 0 8334 0
OBS t5 0 10000 2
OBS t6 0 10000 3
OBS t7 5 10000 3
TOP 8 ANY
STATS
QUIT
""", "Exact 2499/2500, 4999/5000, 7499/7500 score boundaries.")
    add_case(cases, "13_edge_zero_neg_extremes", "boundary", """
ADD z1 Zero 1 10 10
ADD z2 Max 8 100000 160
OBS z1 0 0 0
OBS z2 120000 10000 5
UPD z1 -1 10 10
OBS z2 -5 0 0
OBS z2 0 10001 0
OBS z2 0 10000 6
TOP 10 ANY
STATS
QUIT
""", "Zero and maximum fields next to negative and over-range rejection.")
    add_case(cases, "14_edge_single_ties", "boundary", """
ADD one Solo 1 1000 60
OBS one 1800 5000 2
TOP 100
TOP 1
ADD two Twin 1 1000 60
OBS two 1800 5000 2
TOP 5 ANY
STATS
QUIT
""", "Single-record ranking, oversized K, and a two-way tie.")


def build_control(cases):
    add_case(cases, "15_cf_early_exits", "control_flow", """
FOO bar
TOP
TOP 0
STATS extra
UNDO extra
ADD bad!id Name 1 100 50
ADD good Early 1 100 50
TOP 1 ANY
QUIT
ADD late Ignored 1 100 50
STATS
""", "Guard exits for malformed commands and an early QUIT.")
    add_case(cases, "16_cf_loop_continue_break", "control_flow", """
ADD c1 A 1 1000 40
ADD c2 B 1 1000 40
ADD c3 C 1 1000 40
OBS c1 0 0 0
OBS c2 0 4000 0
OBS c3 0 9000 1
UPD missing 1 1000 40
OBS c1 -1 0 0
OBS c1 0 10001 0
TOP 1 FREE
TOP 2 ANY
TOP 1 SEVERE
STATS
UNDO
TOP 3 ANY
QUIT
""", "Alternating valid and invalid branches with flow-control recovery.")


def build_errors(cases):
    add_case(cases, "17_err_syntax_args", "error_handling", """
NOPE
ADD
ADD e1 OnlyName
ADD e1 Name 1 100
ADD e2 Name x 100 50
ADD e3 Name 1 100 50 extra
ADD e4 Bad!Name 1 100 50
ADD e5 Good 1 100 50
ADD e5 Again 1 100 50
TOP 1001
TOP x
TOP 2 UNKNOWN
UPD ghost 1 100 50
OBS ghost 1 2 3
DEL ghost
UNDO
STATS
QUIT
""", "Malformed arity, tokens, duplicates, missing IDs, and invalid enums.")
    add_case(cases, "18_err_domain_recovery", "error_handling", """
ADD r1 Road 1 1000 60
UPD r1 0 1000 60
UPD r1 1 9 60
UPD r1 1 1000 161
OBS r1 120001 0 0
OBS r1 0 10001 0
OBS r1 0 0 6
TOP 0
TOP 1001
STATS
OBS r1 1800 10000 5
UPD r1 8 2500 25
TOP 3 ANY
STATS
UNDO
STATS
QUIT
""", "Domain-range failures followed by valid recovery and undo.")


def build_stress(cases):
    lines = []
    for i in range(40):
        sid = "S%d" % i
        lanes = 1 + (i % 4)
        length = 500 + i * 73
        speed = 25 + (i * 5) % 90
        lines.append("ADD %s Seg_%d %d %d %d" % (sid, i, lanes, length, speed))
        lines.append("OBS %s %d %d %d" % (sid, (i * 137) % 5000,
                                          (i * 211) % 10000, i % 4))
    for i in range(400):
        sid = "S%d" % (i % 40)
        volume = RNG.randint(0, 12000)
        occupancy = RNG.randint(0, 10000)
        incidents = RNG.randint(0, 5)
        lines.append("OBS %s %d %d %d" % (sid, volume, occupancy, incidents))
        if i % 15 == 0:
            status = ("ANY", "FREE", "MODERATE", "HEAVY", "SEVERE")[i // 15 % 5]
            lines.append("TOP 5 %s" % status)
        if i % 27 == 0:
            lines.append("STATS")
        if i % 31 == 0:
            lines.append("UNDO")
        if i % 43 == 0:
            lanes = 1 + (i // 43) % 8
            lines.append("UPD %s %d %d %d" % (sid, lanes, 1000 + i, 30 + i % 100))
    lines.append("STATS")
    lines.append("TOP 10 ANY")
    lines.append("QUIT")
    add_case(cases, "19_stress_scale", "stress", "\n".join(lines),
             "Over 500 deterministic interleaved commands at scale.")

    lines = []
    for i in range(50):
        sid = "B%d" % i
        lines.append("ADD %s Base_%d %d %d %d" % (sid, i, 1 + i % 3,
                                                    700 + i * 31, 35 + i % 50))
        lines.append("OBS %s %d %d %d" % (sid, i * 91, i * 173 % 10000, i % 4))
    for i in range(100):
        base = "B%d" % (i % 50)
        temp = "T%d" % i
        lines.append("UPD %s %d %d %d" % (base, 1 + i % 8, 900 + i, 20 + i % 70))
        lines.append("OBS %s %d %d %d" % (base, i * 97 % 12000,
                                           i * 199 % 10000, i % 6))
        lines.append("ADD %s Temp_%d 2 400 50" % (temp, i))
        lines.append("OBS %s %d %d %d" % (temp, i * 53, i * 211 % 10000, i % 3))
        lines.append("TOP 5 HEAVY")
        lines.append("DEL %s" % temp)
        lines.append("UNDO")
        lines.append("DEL %s" % temp)
    lines.append("STATS")
    lines.append("TOP 4 ANY")
    lines.append("UNDO")
    lines.append("STATS")
    lines.append("QUIT")
    add_case(cases, "20_stress_adversarial_churn", "stress", "\n".join(lines),
             "Adversarial add/update/delete/undo churn with repeated restores.")


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    cases = []
    build_smoke(cases)
    build_functional(cases)
    build_boundary(cases)
    build_control(cases)
    build_errors(cases)
    build_stress(cases)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p401_traffic_watcher",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    TEST_DIR.mkdir(parents=True, exist_ok=True)
    (TEST_DIR / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))
    for case in cases:
        print(case["id"] + " " + case["tag"])


if __name__ == "__main__":
    main()
