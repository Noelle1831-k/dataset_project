"""Deterministic case generator for the vendor management system."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p205_vendor_management_system"


def add_line(vid, name, tier, score, spend):
    return "ADD %d %s %s %d %d" % (vid, name, tier, score, spend)


def upd_line(vid, field, value):
    return "UPD %d %s %s" % (vid, field, value)


def review_line(vid, delta):
    return "REVIEW %d %d" % (vid, delta)


FUNCTIONAL_03 = "\n".join([
    add_line(101, "alpha", "A", 900, 2500000),
    add_line(102, "bravo", "B", 650, 7800000),
    add_line(103, "charlie", "C", 499, 5000000),
    add_line(104, "delta", "A", 500, 5000001),
    add_line(105, "echo", "B", 0, 0),
    add_line(106, "foxtrot", "C", 1000, 100000000),
    "REPORT",
    "TOP 6",
    "ALERTS",
    "QUIT",
])

FUNCTIONAL_04 = "\n".join([
    add_line(201, "north", "A", 700, 1000000),
    upd_line(201, "name", "north_wind"),
    upd_line(201, "tier", "C"),
    upd_line(201, "score", 950),
    upd_line(201, "spend", 40000000),
    "TOP 1",
    "LIST C",
    "REPORT",
    upd_line(201, "score", 12),
    upd_line(201, "name", "zeta-9"),
    upd_line(201, "tier", "B"),
    upd_line(201, "spend", 1),
    "REPORT",
    "QUIT",
])

FUNCTIONAL_05 = "\n".join([
    add_line(301, "a", "A", 800, 100),
    add_line(302, "b", "B", 700, 200),
    add_line(303, "c", "C", 600, 300),
    "DEL 302",
    "TOP 2",
    "LIST B",
    "REPORT",
    add_line(302, "b2", "B", 720, 250),
    "DEL 301",
    "UNDO",
    "REPORT",
    "UNDO",
    "TOP 3",
])

FUNCTIONAL_06 = "\n".join([
    add_line(401, "clamp_low", "A", 100, 1000),
    add_line(402, "clamp_high", "B", 900, 1000),
    review_line(401, -150),
    review_line(402, 150),
    review_line(402, 500),
    review_line(401, -500),
    "TOP 2",
    "REPORT",
    review_line(401, 500),
    review_line(402, -1000),
    "REPORT",
])

FUNCTIONAL_07 = "\n".join([
    add_line(501, "tie_a", "A", 700, 500),
    add_line(502, "tie_b", "B", 700, 500),
    add_line(503, "tie_c", "C", 700, 900),
    add_line(504, "tie_d", "A", 700, 900),
    add_line(505, "low", "B", 300, 100000000),
    "TOP 5",
    "TOP 2",
    "TOP 99",
])

FUNCTIONAL_08 = "\n".join([
    add_line(601, "a1", "A", 500, 10),
    add_line(602, "b1", "B", 900, 10),
    add_line(603, "a2", "A", 900, 20),
    add_line(604, "c1", "C", 400, 10),
    add_line(605, "a3", "A", 900, 20),
    "TOP 2 A",
    "TOP 3 A",
    "TOP 1 C",
    "TOP 5 B",
    "TOP 2 C",
])

FUNCTIONAL_09 = "\n".join([
    add_line(701, "a", "A", 100, 1),
    add_line(702, "b", "B", 200, 2),
    add_line(703, "c", "C", 300, 3),
    add_line(704, "d", "A", 400, 4),
    "LIST A",
    "LIST B",
    "LIST C",
    "DEL 704",
    "LIST A",
    "DEL 701",
    "DEL 702",
    "DEL 703",
    "LIST A",
    "LIST B",
    "LIST C",
    "REPORT",
])

FUNCTIONAL_10 = "\n".join([
    add_line(801, "chain", "A", 100, 100),
    add_line(802, "chain2", "B", 200, 200),
    upd_line(801, "score", 999),
    review_line(802, -50),
    "UNDO",
    "UNDO",
    "REPORT",
    "UNDO",
    "REPORT",
    "DEL 801",
    "UNDO",
    "TOP 2",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "REPORT",
])

EDGE_11 = "\n   \n\n\t\n \n"

EDGE_12 = "\n".join([
    add_line(901, "z0", "A", 0, 0),
    add_line(902, "z1", "B", 1000, 100000000),
    add_line(903, "z2", "C", 499, 5000001),
    add_line(904, "z3", "A", 500, 5000000),
    review_line(901, -500),
    review_line(902, 500),
    review_line(903, -1),
    review_line(904, 500),
    "REPORT",
    "TOP 4",
    add_line(905, "over", "A", 1001, 0),
    add_line(906, "over", "B", 0, 100000001),
    review_line(901, 501),
    review_line(901, -501),
])

EDGE_13 = "\n".join([
    add_line(0, "zero", "A", 0, 0),
    add_line(-1, "neg", "B", 10, 10),
    add_line(1001, "zeros", "C", 0, 0),
    review_line(1001, -500),
    review_line(1001, 0),
    add_line(1002, "negspend", "A", 500, -5),
    upd_line(1002, "score", -1),
    upd_line(1002, "spend", -100),
    "TOP 0",
    "TOP 1",
    "LIST A",
    "REPORT",
])

EDGE_14 = "\n".join([
    add_line(1101, "solo", "A", 750, 123456),
    "LIST A",
    "TOP 1",
    "REPORT",
    add_line(1102, "twin", "B", 750, 123456),
    add_line(1103, "twin", "A", 750, 123456),
    "TOP 3",
    "REPORT",
    "DEL 1101",
    "TOP 2",
    "DEL 1102",
    "DEL 1103",
    add_line(1110, "m1", "A", 10, 1),
    add_line(1111, "m2", "A", 20, 2),
    add_line(1112, "m3", "A", 30, 3),
    add_line(1113, "m4", "A", 40, 4),
    "REPORT",
])

CF_15 = "\n".join([
    "BADCMD",
    "QUIT extra",
    add_line(2001, "stay", "A", 500, 100),
    "REPORT",
    "TOP 1",
    "QUIT",
    add_line(2002, "ghost", "B", 700, 100),
    "REPORT",
])

CF_16 = "\n".join([
    "",
    add_line(1301, "ctl", "A", 900, 10),
    "   ",
    upd_line(999, "score", 5),
    add_line(1302, "ctl", "B", 900, 10),
    upd_line(1302, "tier", "C"),
    "TOP 2",
    "LIST C",
    "DEL 1301",
    "DEL 1302",
    "ALERTS",
    "REPORT",
    "UNDO",
    "UNDO",
    "REPORT",
])

CF_17 = "\n".join([
    add_line(1401, "ok", "A", 900, 100),
    add_line(1401, "dup", "A", 900, 100),
    add_line(1401, "id_ok", "A", 900, 100),
    add_line(1402, "id_name", "A", 9000, 100),
    add_line(1403, "id_name", "A", 900, 999999999),
    upd_line(1401, "score", 1000),
    upd_line(1401, "score", 1001),
    upd_line(1402, "tier", "A"),
    upd_line(1402, "tier", "D"),
    review_line(1401, 500),
    review_line(1401, 501),
    "DEL 1401",
    "DEL 1401",
    "UNDO",
    "TOP 1",
    "REPORT",
])

ERR_18 = "\n".join([
    "ADD",
    "ADD 1",
    "ADD 1 name",
    "ADD 1 name A",
    "ADD 1 name A 50",
    "ADD 1 name A 50 60 extra",
    "UPD",
    "UPD 1",
    "UPD 1 score",
    "UPD 1 bogus 5",
    "DEL",
    "DEL 1 2",
    "REVIEW",
    "REVIEW 1",
    "TOP",
    "LIST",
    "LIST A B",
    "ALERTS 1",
    "REPORT 1",
    "UNDO 1",
    "XYZ",
    "add 1 name A 50 60",
    "REPORT",
])

ERR_19 = "\n".join([
    add_line(1501, "bad!name", "A", 500, 100),
    add_line(1502, "ok_name", "B", 500, 100),
    add_line(1502, "other", "C", 500, 100),
    add_line(1503, "t9", "X", 500, 100),
    add_line(1504, "name", "A", -1, 100),
    add_line(1505, "name", "A", 500, -1),
    add_line(1506, "name", "A", 500, 1.5),
    add_line(1507, "name", "A", 5000, 100),
    "REPORT",
    "TOP 3",
    upd_line(1502, "name", "new-name"),
    "UPD 1502 name has space",
    "DEL 1501",
    "REPORT",
])

ERR_20 = "\n".join([
    add_line(1601, "real", "A", 700, 100),
    upd_line(1699, "score", 500),
    "DEL 1699",
    review_line(1699, 100),
    "TOP 2",
    "LIST B",
    "UNDO",
    "REPORT",
    "DEL 1601",
    "UNDO",
    "REPORT",
])


def stress_scale_lines():
    rng = random.Random(2026)
    tiers = ["A", "B", "C"]
    lines = []
    live = []
    for index in range(1, 221):
        vid = rng.randint(1, 900000)
        while vid in live:
            vid += 1
        live.append(vid)
        lines.append(add_line(vid, "vendor_%d" % index, tiers[index % 3],
                             rng.randint(0, 1000), rng.randint(0, 100000000)))
    for step in range(300):
        vid = live[rng.randrange(len(live))]
        action = rng.randrange(5)
        if action == 0:
            lines.append(review_line(vid, rng.randint(-500, 500)))
        elif action == 1:
            lines.append("TOP %d" % rng.randint(1, 12))
        elif action == 2:
            lines.append("LIST %s" % tiers[rng.randrange(3)])
        elif action == 3:
            lines.append(upd_line(vid, "score", rng.randint(0, 1000)))
        else:
            lines.append("REPORT")
    lines.append("TOP 500")
    lines.append("QUIT")
    return lines


def stress_churn_lines():
    rng = random.Random(2026)
    tiers = ["A", "B", "C"]
    lines = []
    live = []
    next_id = 1
    for step in range(560):
        pick = rng.randrange(100)
        if pick < 40 or len(live) < 8:
            vid = next_id
            next_id += 1
            live.append(vid)
            lines.append(add_line(vid, "churn_%d" % vid, tiers[vid % 3],
                                  rng.randint(0, 1000), rng.randint(0, 9000000)))
        elif pick < 62:
            vid = live[rng.randrange(len(live))]
            lines.append(review_line(vid, rng.randint(-500, 500)))
        elif pick < 74:
            vid = live[rng.randrange(len(live))]
            lines.append(upd_line(vid, "score", rng.randint(0, 1000)))
        elif pick < 86:
            vid = live.pop(rng.randrange(len(live)))
            lines.append("DEL %d" % vid)
        elif pick < 94:
            lines.append("UNDO")
        else:
            lines.append("TOP %d %s" % (rng.randint(1, 10), tiers[rng.randrange(3)]))
    lines.append("REPORT")
    lines.append("ALERTS")
    lines.append("QUIT")
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "Basic adds then report and ranking.",
     "\n".join(["", add_line(1, "northwind", "A", 900, 2500000),
                add_line(2, "acme_b", "B", 650, 7800000), "",
                "REPORT", "TOP 2", "LIST B", "QUIT"])),
    ("02_smoke_workflow", "smoke", "Create, update, review, delete and undo.",
     "\n".join([add_line(3, "umbrella", "A", 800, 1500000),
                upd_line(3, "name", "umbrella_corp"), review_line(3, -300),
                "TOP 1", "DEL 3", "UNDO", "REPORT"])),
    ("03_func_add_report", "functional", "Every add branch plus report and alerts.", FUNCTIONAL_03),
    ("04_func_update_fields", "functional", "All four updatable fields and re-report.", FUNCTIONAL_04),
    ("05_func_delete_relookup", "functional", "Delete, list, re-add and undo restore.", FUNCTIONAL_05),
    ("06_func_review_clamp", "functional", "Review deltas clamp at 0 and 1000.", FUNCTIONAL_06),
    ("07_func_top_ranking", "functional", "Score and spend tie-breaks, k beyond count.", FUNCTIONAL_07),
    ("08_func_top_tier_filter", "functional", "Top-K within a tier filter.", FUNCTIONAL_08),
    ("09_func_list_tiers", "functional", "Tier listing before and after deletions.", FUNCTIONAL_09),
    ("10_func_undo_chain", "functional", "Chained undo replay and empty-stack errors.", FUNCTIONAL_10),
    ("11_edge_empty", "boundary", "Whitespace-only input produces no output.", EDGE_11),
    ("12_edge_thresholds", "boundary", "Exact inclusive and exclusive numeric bounds.", EDGE_12),
    ("13_edge_zero_neg_extremes", "boundary", "Zero, negative and unsigned extremes.", EDGE_13),
    ("14_edge_single_and_ties", "boundary", "Single vendor, full ties and even median.", EDGE_14),
    ("15_cf_early_exits", "control_flow", "Quit guards and unreachable trailing commands.", CF_15),
    ("16_cf_loop_continue_break", "control_flow", "Blank-line skips and missing-id continue paths.", CF_16),
    ("17_cf_alternating_guards", "control_flow", "Alternating valid and rejected guard branches.", CF_17),
    ("18_err_syntax_args", "error_handling", "Token-count and argument syntax failures.", ERR_18),
    ("19_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery.", ERR_19),
    ("20_err_missing_ids", "error_handling", "Missing-id operations then recovery.", ERR_20),
    ("21_stress_scale", "stress", "Scaled add/review/query workload.", stress_scale_lines()),
    ("22_stress_adversarial_churn", "stress", "Interleaved churn with undo and errors.", stress_churn_lines()),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case_id, tag, description, payload in CASES:
        if isinstance(payload, list):
            text = "\n".join(payload)
        else:
            text = payload
        path = os.path.join(CASES_DIR, case_id + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
            handle.write("\n")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
