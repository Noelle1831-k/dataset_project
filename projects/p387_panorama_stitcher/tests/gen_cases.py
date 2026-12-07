"""Generate deterministic semantic-preservation cases for the panorama engine."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")


def frame_cmd(rng, fid, max_x=120, max_y=40):
    x = rng.randint(-20, max_x)
    y = rng.randint(-10, max_y)
    w = rng.randint(1, 30)
    h = rng.randint(1, 20)
    lum = rng.randint(0, 10000)
    return "ADD %s %d %d %d %d %d" % (fid, x, y, w, h, lum)


def build_stress_scale(rng):
    lines = []
    ids = []
    for i in range(48):
        fid = "s%03d" % i
        ids.append(fid)
        lines.append(frame_cmd(rng, fid))
    for step in range(552):
        mode = rng.randrange(10)
        fid = ids[rng.randrange(len(ids))]
        if mode == 0:
            x = rng.randint(-50, 160)
            y = rng.randint(-30, 70)
            lines.append("MOVE %s %d %d" % (fid, x, y))
        elif mode == 1:
            lines.append("EXPOSE %s %d" % (fid, rng.randint(-10000, 10000)))
        elif mode == 2:
            lines.append("ALIGN %d" % rng.randint(0, 12))
        elif mode == 3:
            x0 = rng.randint(-40, 100)
            y0 = rng.randint(-20, 40)
            lines.append("QUERY %d %d %d %d" % (x0, y0, x0 + rng.randint(0, 90),
                                                y0 + rng.randint(0, 60)))
        elif mode == 4:
            lines.append("RANK %d" % rng.randint(1, 48))
        elif mode == 5:
            lines.append("STATS")
        elif mode == 6:
            lines.append("UNDO")
        elif mode == 7:
            lines.append("ADD t%03d %d %d %d %d %d" % (
                step, rng.randint(0, 180), rng.randint(0, 60),
                rng.randint(1, 25), rng.randint(1, 18), rng.randint(0, 10000)))
        elif mode == 8:
            lines.append("MOVE nope 1 2")
        else:
            lines.append("RANK 0")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def build_churn(rng):
    lines = []
    ids = []
    for i in range(16):
        fid = "c%03d" % i
        ids.append(fid)
        lines.append(frame_cmd(rng, fid, 70, 30))
    for step in range(584):
        mode = rng.randrange(9)
        fid = ids[rng.randrange(len(ids))]
        if mode == 0 and step < 520:
            fid = "c%03d" % step
            ids.append(fid)
            lines.append(frame_cmd(rng, fid, 90, 35))
        elif mode == 1:
            lines.append("MOVE %s %d %d" % (fid, rng.randint(-30, 60),
                                           rng.randint(-20, 40)))
        elif mode == 2:
            lines.append("EXPOSE %s %d" % (fid, rng.choice([-9000, -1000, -1,
                                                            0, 1, 1000, 9000])))
        elif mode == 3:
            lines.append("UNDO")
        elif mode == 4:
            lines.append("QUERY %d %d %d %d" % (-10, -10, rng.randint(0, 90),
                                                rng.randint(0, 50)))
        elif mode == 5:
            lines.append("ALIGN %d" % rng.randint(0, 20))
        elif mode == 6:
            lines.append("RANK %d" % rng.randint(1, 256))
        elif mode == 7:
            lines.append("STATS")
        else:
            lines.append("BADCOMMAND %d" % step)
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def build_cases():
    rng = random.Random(2026)
    cases = []

    cases.append(("01_smoke_basic", "smoke", "Basic add, query, rank and undo",
        "ADD A 0 0 10 8 5000\n"
        "ADD B 8 0 12 8 6000\n"
        "STATS\n"
        "QUERY 0 0 5 5\n"
        "RANK 2\n"
        "UNDO\n"
        "STATS\n"
        "QUIT\n"))

    cases.append(("02_smoke_workflow", "smoke", "Three-frame panorama workflow",
        "add base 0 0 20 10 4000\n"
        "ADD left -18 0 15 10 3000\n"
        "ADD right 30 0 18 12 7000\n"
        "\n"
        "ALIGN 2\n"
        "QUERY -20 0 40 10\n"
        "RANK 3\n"
        "STATS\n"
        "UNDO\n"
        "STATS\n"
        "QUIT\n"))

    cases.append(("03_func_add_move", "functional", "Translation and absolute origins",
        "ADD a 0 0 10 10 100\n"
        "ADD b 10 0 10 10 200\n"
        "MOVE a 5 -3\n"
        "MOVE b -12 4\n"
        "QUERY -10 -5 20 20\n"
        "UNDO\n"
        "QUERY -10 -5 20 20\n"
        "UNDO\n"
        "QUERY -10 -5 20 20\n"
        "QUIT\n"))

    cases.append(("04_func_expose_clamp", "functional", "Luminance clamping and journaling",
        "ADD p 1 1 2 2 9000\n"
        "ADD q 5 5 3 3 100\n"
        "ADD r 9 1 4 4 5000\n"
        "EXPOSE p 5000\n"
        "EXPOSE q -500\n"
        "EXPOSE r 0\n"
        "STATS\n"
        "UNDO\n"
        "UNDO\n"
        "UNDO\n"
        "STATS\n"
        "QUIT\n"))

    cases.append(("05_func_align_overlap", "functional", "Overlap snapping and total shift",
        "ADD one 0 0 20 10 1000\n"
        "ADD two 12 0 20 10 2000\n"
        "ADD three 42 0 20 10 3000\n"
        "ADD four 50 5 20 10 4000\n"
        "ALIGN 0\n"
        "ALIGN 100\n"
        "STATS\n"
        "UNDO\n"
        "STATS\n"
        "QUIT\n"))

    cases.append(("06_func_align_gaps", "functional", "Seam counting at tolerance boundaries",
        "ADD g1 0 0 5 5 10\n"
        "ADD g2 8 0 5 5 20\n"
        "ADD g3 15 0 5 5 30\n"
        "ADD g4 21 0 5 5 40\n"
        "ALIGN 3\n"
        "ALIGN 2\n"
        "UNDO\n"
        "ALIGN 100\n"
        "QUIT\n"))

    cases.append(("07_func_query_regions", "functional", "Half-open intersection scans",
        "ADD qa 0 0 10 10 1\n"
        "ADD qb 10 0 10 10 2\n"
        "ADD qc 0 10 10 10 3\n"
        "ADD qd 10 10 10 10 4\n"
        "QUERY 0 0 10 10\n"
        "QUERY 0 0 0 0\n"
        "QUERY 5 5 15 15\n"
        "QUERY -5 -5 10 10\n"
        "QUIT\n"))

    cases.append(("08_func_rank_ties", "functional", "Area and luminance tie breaks",
        "ADD z 0 0 4 3 500\n"
        "ADD a 20 0 3 4 500\n"
        "ADD m 0 20 6 2 700\n"
        "ADD k 20 20 4 3 900\n"
        "ADD b 30 30 4 3 900\n"
        "RANK 5\n"
        "RANK 3\n"
        "RANK 1\n"
        "QUIT\n"))

    cases.append(("09_func_undo_stack", "functional", "Nested mutation groups replay",
        "ADD u1 0 0 8 8 100\n"
        "MOVE u1 2 3\n"
        "EXPOSE u1 500\n"
        "MOVE u1 -1 4\n"
        "UNDO\n"
        "UNDO\n"
        "UNDO\n"
        "QUERY 0 0 20 20\n"
        "UNDO\n"
        "UNDO\n"
        "QUIT\n"))

    cases.append(("10_func_cross_state", "functional", "State changes shared by commands",
        "ADD x1 0 0 10 10 2000\n"
        "ADD x2 10 0 10 10 8000\n"
        "ADD x3 25 0 10 10 4000\n"
        "MOVE x2 1 1\n"
        "EXPOSE x3 -3000\n"
        "ALIGN 0\n"
        "RANK 3\n"
        "QUERY 0 0 40 20\n"
        "STATS\n"
        "UNDO\n"
        "QUERY 0 0 40 20\n"
        "QUIT\n"))

    cases.append(("11_edge_empty", "boundary", "Empty and whitespace-only input",
        "   \n\n\t\n"))

    cases.append(("12_edge_thresholds", "boundary", "Exact argument and gap boundaries",
        "ADD edge -1000000 -1000000 100000 100000 0\n"
        "ADD max 1000000 1000000 1 1 10000\n"
        "MOVE edge 0 0\n"
        "EXPOSE edge 10000\n"
        "ALIGN 0\n"
        "QUERY -1000000 -1000000 1000000 1000000\n"
        "RANK 1\n"
        "QUIT\n"))

    cases.append(("13_edge_zero_neg_extremes", "boundary", "Zero-sized queries and negative origins",
        "ADD n1 -999999 -999999 1 1 0\n"
        "ADD n2 -500000 -500000 2 2 10000\n"
        "ADD n3 999999 999999 1 1 5000\n"
        "QUERY 0 0 0 0\n"
        "QUERY -999999 -999999 -999999 -999999\n"
        "QUERY -1000000 -1000000 1000000 1000000\n"
        "STATS\n"
        "QUIT\n"))

    cases.append(("14_edge_single_and_ties", "boundary", "Single frame and exact duplicate keys",
        "ADD solo 7 -3 1 1 10000\n"
        "STATS\n"
        "RANK 1\n"
        "UNDO\n"
        "STATS\n"
        "QUIT\n"))

    cases.append(("15_cf_early_exits", "control_flow", "QUIT stops processing; blank lines skip",
        "ADD a 0 0 5 5 1\n"
        "\n"
        "STATS\n"
        "QUIT\n"
        "ADD b 0 0 5 5 2\n"
        "STATS\n"))

    cases.append(("16_cf_loop_continue_break", "control_flow", "Many filtered scans and early stop",
        "ADD a0 0 0 2 2 10\nADD a1 4 0 2 2 20\nADD a2 8 0 2 2 30\n"
        "ADD a3 12 0 2 2 40\nADD a4 16 0 2 2 50\nADD a5 20 0 2 2 60\n"
        "QUERY 1 0 3 1\nQUERY 3 0 6 3\nQUERY 20 0 22 2\n"
        "RANK 0\nRANK 3\nSTATS\nUNDO\nQUIT\n"))

    cases.append(("17_err_syntax_args", "error_handling", "Syntax, type and argument failures",
        "ADD\n"
        "ADD onlyid 1 2 3 4\n"
        "ADD bad! 0 0 1 1 0\n"
        "ADD a +1 -2 3 4 5\n"
        "MOVE a 1\n"
        "NOPE 1 2\n"
        "QUERY 0 0 1\n"
        "RANK -1\n"
        "STATS extra\n"
        "UNDO extra\n"
        "QUIT\n"))

    cases.append(("18_err_domain_recovery", "error_handling", "Domain errors followed by valid work",
        "ADD d 0 0 10 10 500\n"
        "ADD d 1 1 2 2 3\n"
        "MOVE missing 1 2\n"
        "EXPOSE missing 4\n"
        "MOVE d 1000000 1000000\n"
        "QUERY 4 4 3 3\n"
        "ADD e 100 100 4 4 600\n"
        "MOVE d 2 2\n"
        "QUERY 0 0 20 20\n"
        "UNDO\n"
        "UNDO\n"
        "STATS\n"
        "QUIT\n"))

    cases.append(("19_stress_scale", "stress", "Deterministic 600-command workload",
        build_stress_scale(rng)))

    cases.append(("20_stress_adversarial_churn", "stress", "Interleaved creates, updates, undo and scans",
        build_churn(rng)))

    cases.append(("21_func_stats_checksum", "functional", "Aggregate median, checksum and span",
        "ADD s1 -5 -5 4 5 10\n"
        "ADD s2 0 0 6 3 90\n"
        "ADD s3 4 -2 2 7 5000\n"
        "ADD s4 20 3 2 2 9999\n"
        "STATS\n"
        "EXPOSE s2 1000\n"
        "STATS\n"
        "UNDO\n"
        "STATS\n"
        "QUIT\n"))

    cases.append(("22_cf_case_and_quit", "control_flow", "Case-insensitive routing and midstream quit",
        "add lower 1 1 3 3 25\n"
        "query 0 0 9 9\n"
        "QuIt\n"
        "ADD ignored 0 0 1 1 1\n"
        "QUIT\n"))

    cases.append(("23_err_numeric_edges", "error_handling", "Sign, digit and range validation",
        "ADD n1 -1000001 0 1 1 0\n"
        "ADD n2 0 0 0 1 0\n"
        "ADD n3 0 0 1 0 0\n"
        "ADD n4 0 0 1 1 10001\n"
        "ADD n5 0 0 1 1 -1\n"
        "ADD ok 0 0 1 1 0\n"
        "EXPOSE ok -\n"
        "MOVE ok +2 -3\n"
        "QUERY -1000001 0 1 1\n"
        "QUIT\n"))

    lines = ["ADD cap%03d %d 0 1 1 %d" % (i, i, i % 10001) for i in range(257)]
    lines.append("STATS")
    lines.append("ADD overflow 0 0 1 1 0")
    lines.append("UNDO")
    lines.append("STATS")
    lines.append("QUIT")
    cases.append(("24_edge_capacity_full", "boundary", "Capacity refusal at 256 live frames",
                 "\n".join(lines) + "\n"))

    return cases


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = build_cases()
    manifest_cases = []
    for case_id, tag, description, text in cases:
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        in_path = os.path.join(CASES_DIR, in_name)
        with open(in_path, "w", encoding="utf-8", newline="\n") as handle:
            handle.write(text)
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p387_panorama_stitcher",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(MANIFEST, "w", encoding="utf-8", newline="\n") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
