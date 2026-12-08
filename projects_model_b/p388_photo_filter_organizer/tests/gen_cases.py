"""Deterministic test-case generator for the photo filter organizer CLI."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(7777)
STYLES = ["WARM", "COOL", "MONO", "VINTAGE", "NEON"]
TAGS = ["sky", "portrait", "night", "vivid", "film", "grain", "soft"]
CASES = []


def add(cid, tag, description, lines):
    """Register one case and write its .in file immediately."""
    payload = "\n".join(lines) + "\n"
    path = os.path.join(CASE_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(payload)
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def reg(fid, name, category, style, rating, tags, uses=None):
    """Build a REGISTER line."""
    body = "REGISTER id=%s name=%s category=%s style=%s rating=%d tags=%s" % (
        fid,
        name,
        category,
        style,
        rating,
        tags,
    )
    if uses is not None:
        body += " uses=%d" % uses
    return body


def tag_list(rng, count):
    """Pick a deterministic tag list of the requested size."""
    picked = rng.sample(TAGS, count)
    return ",".join(picked) if picked else "-"


def topology(count, prefix):
    """Yield deterministic register lines for a synthetic collection."""
    lines = []
    for index in range(count):
        lines.append(
            reg(
                "%s%d" % (prefix, index),
                "filter%d" % index,
                ["warm", "cool", "-", "mono", "retro"][index % 5],
                STYLES[index % len(STYLES)],
                (index * 7) % 101,
                tag_list(RNG, 1 + (index % 3)),
                (index * 13) % 97,
            )
        )
    return lines


def build_smoke():
    """Two small end-to-end walkthroughs."""
    add(
        "01_smoke_basic",
        "smoke",
        "Register two filters, filter by style and inspect one record.",
        [
            reg("f1", "Sunset", "warm", "WARM", 80, "vivid,sky"),
            reg("f2", "Glacier", "cool", "COOL", 55, "sky"),
            "FILTER style=COOL",
            "INSPECT id=f1",
            "REPORT",
            "EXIT",
        ],
    )
    add(
        "02_smoke_workflow",
        "smoke",
        "Full create/update/leaderboard/remove/report cycle with blank lines.",
        [
            "",
            reg("a1", "Dusk", "warm", "VINTAGE", 72, "film,grain", 40),
            "",
            reg("a2", "Neon", "retro", "NEON", 91, "vivid", 12),
            "UPDATE id=a1 uses=88 category=mono",
            "LEADERBOARD k=5",
            "REMOVE id=a2",
            "REPORT",
            "",
            "QUIT",
        ],
    )


def build_functional():
    """Cover every command, each style, and each mutation branch."""
    lines = []
    for index, style in enumerate(STYLES):
        lines.append(
            reg(
                "s%d" % index,
                "shape%d" % index,
                ["warm", "cool", "-", "mono", "retro"][index],
                style,
                10 + index * 17,
                tag_list(RNG, index % 3 + 1),
                index * 21,
            )
        )
    lines += ["FILTER", "REPORT", "LEADERBOARD k=2", "EXIT"]
    add("03_func_register", "functional", "Register one filter per style enum value.", lines)

    add(
        "04_func_update",
        "functional",
        "Update every mutable field individually and in combination.",
        [
            reg("u1", "Base", "warm", "WARM", 30, "sky"),
            "UPDATE id=u1 rating=95",
            "UPDATE id=u1 style=NEON",
            "UPDATE id=u1 category=-",
            "UPDATE id=u1 tags=a,b,c",
            "UPDATE id=u1 uses=777",
            "UPDATE id=u1 rating=12 style=MONO tags=- uses=0",
            "INSPECT id=u1",
            "EXIT",
        ],
    )

    add(
        "05_func_remove",
        "functional",
        "Remove members and verify shrinking counts and repeat removal.",
        [
            reg("r1", "One", "warm", "WARM", 50, "sky"),
            reg("r2", "Two", "cool", "COOL", 60, "night"),
            reg("r3", "Three", "retro", "NEON", 70, "vivid"),
            "REMOVE id=r2",
            "REMOVE id=r2",
            "REPORT",
            "LEADERBOARD k=10",
            "EXIT",
        ],
    )

    add(
        "06_func_filter_predicates",
        "functional",
        "Exercise every FILTER predicate alone and combined.",
        topology(7, "p")
        + [
            "FILTER category=warm",
            "FILTER style=MONO",
            "FILTER tag=sky",
            "FILTER min_rating=49",
            "FILTER max_rating=50",
            "FILTER min_rating=20 max_rating=80 style=COOL",
            "FILTER category=- min_rating=1",
            "EXIT",
        ],
    )

    add(
        "07_func_leaderboard",
        "functional",
        "Leaderboard k sweeps with and without a style restriction.",
        topology(9, "l")
        + [
            "LEADERBOARD k=1",
            "LEADERBOARD k=4",
            "LEADERBOARD k=100",
            "LEADERBOARD k=3 style=WARM",
            "LEADERBOARD k=3 style=VINTAGE",
            "EXIT",
        ],
    )

    add(
        "08_func_rollback_chain",
        "functional",
        "Nested rollback chains across update and remove mutations.",
        [
            reg("c1", "Alpha", "warm", "WARM", 40, "sky", 5),
            reg("c2", "Beta", "cool", "COOL", 60, "night", 9),
            "UPDATE id=c1 rating=70",
            "UPDATE id=c2 uses=99",
            "REMOVE id=c1",
            "ROLLBACK steps=1",
            "INSPECT id=c1",
            "ROLLBACK steps=2",
            "REPORT",
            "ROLLBACK steps=9",
            "REPORT",
            "ROLLBACK steps=0",
            "EXIT",
        ],
    )

    lines = ["FILTER"]
    for count in (1, 2, 3, 4, 5, 6):
        for index in range(count):
            lines.append(
                reg(
                    "m%d_%d" % (count, index),
                    "n%d" % index,
                    "cat%d" % (index % 2),
                    STYLES[index % 5],
                    (index * 23 + count * 11) % 101,
                    "sky",
                    index * 4,
                )
            )
        lines.append("REPORT")
    lines.append("EXIT")
    add("09_func_report_metrics", "functional", "Median, p90 and mean across growing counts.", lines)

    add(
        "10_func_inspect_detail",
        "functional",
        "Inspect records with empty tags, empty names and populated metadata.",
        [
            reg("i1", "-", "-", "MONO", 0, "-"),
            reg("i2", "Portrait", "studio", "VINTAGE", 100, "film,grain,soft", 123456),
            "INSPECT id=i1",
            "INSPECT id=i2",
            "INSPECT id=i1",
            "EXIT",
        ],
    )


def build_boundary():
    """Empty state, exact threshold sweeps and single-record tie behaviour."""
    add(
        "11_edge_empty",
        "boundary",
        "Every query verb against a completely empty registry.",
        ["FILTER", "LEADERBOARD k=5", "REPORT", "ROLLBACK steps=3", "REPORT", "EXIT"],
    )
    add(
        "12_edge_thresholds",
        "boundary",
        "Exact < versus <= versus == sweeps around rating 60 and 100.",
        topology(6, "t")
        + [
            "UPDATE id=t0 rating=59",
            "UPDATE id=t1 rating=60",
            "UPDATE id=t2 rating=61",
            "UPDATE id=t3 rating=100",
            "UPDATE id=t4 rating=0",
            "FILTER max_rating=59",
            "FILTER min_rating=60",
            "FILTER min_rating=60 max_rating=60",
            "FILTER min_rating=100",
            "LEADERBOARD k=2",
            "REPORT",
            "EXIT",
        ],
    )
    add(
        "13_edge_zero_neg_extremes",
        "boundary",
        "Zero uses, maximum uses, rejected negative values and recovery.",
        [
            reg("z1", "Zero", "warm", "WARM", 0, "-", 0),
            reg("z2", "Huge", "cool", "COOL", 100, "sky", 1000000),
            reg("z3", "Neg", "warm", "WARM", 10, "sky"),
            "UPDATE id=z3 rating=-1",
            "UPDATE id=z3 uses=-5",
            "UPDATE id=z3 rating=101",
            "FILTER min_rating=-3",
            "LEADERBOARD k=0",
            "REPORT",
            "EXIT",
        ],
    )
    add(
        "14_edge_single_and_ties",
        "boundary",
        "Identical ratings and uses force id-ascending tie breaks.",
        [
            reg("b3", "Bee", "warm", "WARM", 50, "sky", 7),
            reg("b1", "Ay", "warm", "WARM", 50, "sky", 7),
            reg("b2", "Cee", "warm", "WARM", 50, "sky", 7),
            "FILTER style=WARM",
            "LEADERBOARD k=3",
            "REPORT",
            "REMOVE id=b1",
            "LEADERBOARD k=3",
            "EXIT",
        ],
    )


def build_control_flow():
    """Early exits, guard clauses and interleaved skip/stop branches."""
    add(
        "15_cf_early_exits",
        "control_flow",
        "EXIT terminates output immediately; trailing commands never run.",
        [
            reg("e1", "First", "warm", "WARM", 20, "sky"),
            "",
            "REPORT",
            "EXIT",
            reg("e2", "Second", "cool", "COOL", 90, "night"),
            "REPORT",
        ],
    )
    add(
        "16_cf_loop_continue_break",
        "control_flow",
        "Blank and duplicate-guard lines interleaved with valid mutations.",
        [
            "",
            reg("k1", "Keep", "warm", "WARM", 33, "sky"),
            "",
            "   ",
            "UPDATE id=k1 rating=33",
            "UPDATE id=k1 uses=1",
            "",
            "REMOVE id=missing",
            "FILTER min_rating=0 max_rating=100",
            "ROLLBACK steps=1",
            "LEADERBOARD k=2",
            "QUIT",
            "REPORT",
        ],
    )


def build_errors():
    """Syntax failures and domain failures that must recover gracefully."""
    add(
        "17_err_syntax_args",
        "error_handling",
        "Malformed verbs, missing keys, bad separators and unknown commands.",
        [
            "REGISTER id=s1",
            "REGISTER id=s1 name=Bad style=WARM rating=50 tags=sky extra",
            "REGISTER =x style=WARM",
            "REGISTER id=s2 name=Ok category=warm style=WARM rating=abc tags=sky",
            "NOPE id=s2",
            "FILTER rating=50",
            "UPDATE id=s2",
            "LEADERBOARD",
            "EXIT",
        ],
    )
    add(
        "18_err_domain_recovery",
        "error_handling",
        "Bad styles, duplicate ids and missing targets followed by valid work.",
        [
            reg("d1", "Good", "warm", "WARM", 44, "sky"),
            "REGISTER id=d1 name=Dup category=warm style=WARM rating=44 tags=sky",
            "REGISTER id=d2 name=Bad category=warm style=HOT rating=44 tags=sky",
            "REGISTER id=d3 name=Bad category=warm style=WARM rating=250 tags=sky",
            "UPDATE id=d9 rating=10",
            "INSPECT id=d9",
            "ROLLBACK steps=abc",
            reg("d4", "Recovered", "cool", "COOL", 88, "night"),
            "INSPECT id=d1",
            "REPORT",
            "EXIT",
        ],
    )


def build_stress():
    """Large deterministic workloads and adversarial churn cycles."""
    lines = topology(180, "sc")
    for index in range(180):
        lines.append("UPDATE id=sc%d uses=%d" % (index, (index * 31) % 500))
    for index in range(0, 180, 3):
        lines.append("REMOVE id=sc%d" % index)
    lines.append("REPORT")
    lines.append("LEADERBOARD k=20")
    lines.append("FILTER min_rating=50 max_rating=90")
    lines.append("EXIT")
    add("19_stress_scale", "stress", "180 registers, 180 updates, 60 removes and queries.", lines)

    lines = []
    for cycle in range(30):
        lines.append(reg("ch%d" % cycle, "churn%d" % cycle, "cat%d" % (cycle % 4),
                         STYLES[cycle % 5], (cycle * 3) % 101, "sky,film", cycle * 2))
        lines.append("UPDATE id=ch%d rating=%d" % (cycle, (cycle * 9) % 101))
        lines.append("REMOVE id=ch%d" % cycle)
        lines.append("ROLLBACK steps=%d" % (1 + cycle % 3))
        lines.append("FILTER max_rating=%d" % (20 + cycle % 40))
        lines.append("LEADERBOARD k=%d" % (1 + cycle % 4))
        lines.append("REPORT")
    lines.append("EXIT")
    add("20_stress_adversarial_churn", "stress",
        "Thirty interleaved create/update/remove/rollback/query cycles.", lines)


def main():
    """Generate all .in files plus the manifest."""
    os.makedirs(CASE_DIR, exist_ok=True)
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p388_photo_filter_organizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d" % len(CASES))


if __name__ == "__main__":
    main()
