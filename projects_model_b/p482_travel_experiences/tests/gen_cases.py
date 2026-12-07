"""Deterministic case generator for the travel-experiences CLI (seed 7777)."""

import json
import os
import random

SEED = 7777
HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
MANIFEST_PATH = os.path.join(HERE, "manifest.json")
THEMES = ("adventure", "culture", "cuisine", "nature", "wellness")


def reg(ident, name, theme, minutes, cents, region, slots):
    """Render one REGISTER command line."""
    return ("REGISTER id=%s name=%s theme=%s duration=%d cost=%d region=%s slots=%d"
            % (ident, name, theme, minutes, cents, region, slots))


def upd(ident, **fields):
    """Render one UPDATE command with optional assignments."""
    parts = ["UPDATE id=%s" % ident]
    for key in sorted(fields):
        parts.append("%s=%s" % (key, fields[key]))
    return " ".join(parts)


def book(ident, guests):
    """Render one BOOK command line."""
    return "BOOK id=%s guests=%d" % (ident, guests)


def rev(ident, rating):
    """Render one REVIEW command line."""
    return "REVIEW id=%s rating=%d" % (ident, rating)


def case(cid, tag, description, lines):
    """Bundle one generated case with its manifest metadata."""
    return {"id": cid, "tag": tag, "description": description, "lines": lines}


def base_cases():
    """Cases 01 through 14: smoke, functional, boundary."""
    cases = []
    cases.append(case("01_smoke_basic", "smoke", "Register three experiences, list them and report", [
        reg("kyoto_tea", "Kyoto_Tea", "culture", 90, 4500, "Kyoto", 12),
        reg("andes", "Andes_Trek", "adventure", 300, 18000, "Peru", 6),
        reg("sahara", "Sahara_Camp", "nature", 600, 9900, "Morocco", 4),
        "FILTER",
        "REPORT",
        "EXIT",
    ]))
    cases.append(case("02_smoke_workflow", "smoke", "Booking, reviews, leaderboard and rollback", [
        reg("harbor", "Harbor_Walk", "culture", 120, 3200, "Lisbon", 20),
        reg("reef", "Reef_Dive", "adventure", 180, 27500, "Okinawa", 8),
        book("reef", 2),
        rev("reef", 5),
        rev("harbor", 4),
        rev("harbor", 3),
        "LEADERBOARD k=2",
        "REPORT",
        "ROLLBACK n=2",
        "REPORT",
        "QUIT",
    ]))
    cases.append(case("03_func_register_update", "functional",
                      "Register, patch fields and reject duplicate or empty updates", [
        reg("a1", "Trail_A", "adventure", 200, 3000, "Alps", 10),
        reg("a2", "Trail_B", "culture", 150, 8000, "Rome", 6),
        reg("a3", "Trail_C", "cuisine", 60, 2500, "Osaka", 14),
        upd("a1", cost=5000),
        upd("a2", slots=3, status="paused"),
        upd("a3", duration=45, cost=0),
        upd("a3", status="active", slots=0),
        upd("a1", status="bogus"),
        upd("missing", cost=1),
        "UPDATE id=a1",
        upd("a1", cost=1, bogus=2),
        reg("a1", "Trail_Dupe", "nature", 100, 100, "Alps", 1),
        "FILTER sort=cost order=desc",
        "REPORT",
    ]))
    cases.append(case("04_func_remove_rollback", "functional",
                      "Removal plus single and multi-step restore", [
        reg("b1", "Bay_Walk", "nature", 90, 1200, "Lisbon", 9),
        reg("b2", "Bay_Dive", "adventure", 240, 6400, "Lisbon", 5),
        reg("b3", "Bay_Cook", "cuisine", 180, 3300, "Lisbon", 7),
        "REMOVE id=b2",
        "FILTER sort=id",
        "REPORT",
        "ROLLBACK",
        "FILTER sort=id",
        "REMOVE id=b3",
        "REMOVE id=b1",
        "ROLLBACK n=2",
        "FILTER sort=id",
        "REPORT",
    ]))
    cases.append(case("05_func_book_capacity", "functional",
                      "Capacity, paused listings and revenue accumulation", [
        reg("cap1", "Cap_Five", "wellness", 100, 2200, "Bali", 5),
        book("cap1", 5),
        book("cap1", 1),
        upd("cap1", status="paused"),
        book("cap1", 1),
        upd("cap1", status="active", slots=10),
        book("cap1", 3),
        rev("cap1", 4),
        "FILTER",
        "REPORT",
        "ROLLBACK n=2",
        "REPORT",
    ]))
    cases.append(case("06_func_review_scoring", "functional",
                      "Basis-point averages with floored integer division", [
        reg("rv1", "Rev_One", "culture", 80, 1500, "Kyoto", 12),
        rev("rv1", 5), rev("rv1", 4), rev("rv1", 3), rev("rv1", 1),
        reg("rv2", "Rev_Two", "culture", 80, 1500, "Nara", 12),
        rev("rv2", 4), rev("rv2", 4), rev("rv2", 5), rev("rv2", 1),
        reg("rv3", "Rev_Three", "culture", 80, 1500, "Osaka", 12),
        "LEADERBOARD k=3",
        "FILTER sort=rating order=desc",
        "REPORT",
        "ROLLBACK n=2",
        "REPORT",
    ]))
    cases.append(case("07_func_filter_ranges", "functional",
                      "Range windows, theme predicates, limits and inverted bounds", [
        reg("f1", "Filter_One", "culture", 30, 100, "R1", 4),
        reg("f2", "Filter_Two", "culture", 45, 250, "R2", 4),
        reg("f3", "Filter_Three", "nature", 60, 700, "R3", 4),
        reg("f4", "Filter_Four", "nature", 90, 1000, "R4", 4),
        reg("f5", "Filter_Five", "cuisine", 120, 1500, "R5", 4),
        "FILTER min_cost=250 max_cost=700",
        "FILTER min_duration=45 max_duration=90",
        "FILTER theme=culture limit=2 sort=cost order=desc",
        "FILTER sort=duration order=desc limit=3",
        "FILTER min_cost=700 max_cost=250",
        "FILTER limit=0",
        "FILTER bogus=1",
        "FILTER theme=unknown",
        "FILTER",
    ]))
    cases.append(case("08_func_sort_tiebreak", "functional",
                      "Every sort key under duplicated values and id tie-breaks", [
        reg("s1", "Sort_One", "nature", 60, 1000, "R1", 10),
        reg("s2", "Sort_Two", "nature", 60, 1000, "R2", 10),
        reg("s3", "Sort_Three", "nature", 45, 500, "R3", 10),
        reg("s4", "Sort_Four", "culture", 45, 500, "R4", 10),
        reg("s5", "Sort_Five", "culture", 120, 250, "R5", 10),
        reg("s6", "Sort_Six", "cuisine", 60, 1000, "R6", 10),
        rev("s1", 4), rev("s2", 4), rev("s3", 5), rev("s5", 3), rev("s6", 3), rev("s6", 4),
        book("s1", 2), book("s6", 1), book("s3", 3), book("s4", 1),
        "FILTER sort=cost order=asc",
        "FILTER sort=cost order=desc",
        "FILTER sort=rating order=desc",
        "FILTER sort=duration order=desc",
        "FILTER sort=revenue order=desc",
        "FILTER sort=id order=desc limit=4",
        "FILTER sort=rating order=asc",
    ]))
    cases.append(case("09_func_leaderboard", "functional",
                      "Top-K ranking, theme slices and review-count tie-breaks", [
        reg("l1", "Lead_One", "culture", 60, 900, "R1", 10),
        reg("l2", "Lead_Two", "culture", 60, 900, "R2", 10),
        reg("l3", "Lead_Three", "culture", 60, 900, "R3", 10),
        reg("l4", "Lead_Four", "adventure", 60, 900, "R4", 10),
        reg("l5", "Lead_Five", "adventure", 60, 900, "R5", 10),
        reg("l6", "Lead_Six", "nature", 60, 900, "R6", 10),
        rev("l1", 4), rev("l1", 4), rev("l2", 4), rev("l3", 5),
        rev("l4", 3), rev("l4", 3), rev("l4", 4),
        "LEADERBOARD k=3",
        "LEADERBOARD k=4 theme=culture",
        "LEADERBOARD k=1 theme=adventure",
        "LEADERBOARD k=50",
        "LEADERBOARD k=5 theme=wellness",
        "LEADERBOARD",
        "LEADERBOARD k=0",
        "LEADERBOARD k=51",
    ]))
    cases.append(case("10_func_report_stats", "functional",
                      "Median, p90, outliers and capacity across odd and even counts", [
        reg("m1", "Stat_Zero", "wellness", 60, 0, "R1", 10),
        reg("m2", "Stat_Hundred", "wellness", 60, 100, "R2", 10),
        reg("m3", "Stat_Mid", "culture", 60, 250, "R3", 10),
        reg("m4", "Stat_High", "culture", 60, 700, "R4", 10),
        reg("m5", "Stat_Top", "adventure", 60, 1000, "R5", 10),
        book("m5", 2), rev("m5", 5), rev("m3", 2),
        "REPORT",
        reg("m6", "Stat_Nine", "adventure", 60, 999, "R6", 10),
        upd("m2", status="paused"),
        "REPORT",
        "ROLLBACK n=2",
        "REPORT",
        "FILTER sort=cost order=desc",
    ]))
    cases.append(case("11_edge_empty", "boundary",
                      "Empty catalog queries and exhausted history", [
        "FILTER",
        "REPORT",
        "LEADERBOARD k=3",
        "FILTER theme=nature limit=5",
        "REMOVE id=ghost",
        "ROLLBACK n=1",
        "ROLLBACK n=100",
        "REPORT",
    ]))
    cases.append(case("12_edge_thresholds", "boundary",
                      "Exact inclusive limits and one-past rejections", [
        reg("t0", "Zero_Cost", "nature", 1, 0, "R0", 0),
        reg("t1", "Max_Cost", "nature", 100000, 10000000, "R1", 10000),
        reg("t2", "Over_Cost", "nature", 10, 10000001, "R2", 1),
        reg("t3", "Over_Duration", "nature", 100001, 10, "R3", 1),
        reg("t4", "Over_Slots", "nature", 10, 10, "R4", 10001),
        book("t0", 1),
        book("t1", 20),
        book("t1", 21),
        book("t1", 0),
        upd("t1", cost=10000000, duration=100000, slots=10000),
        upd("t1", cost=10000001),
        upd("t1", slots=10000),
        upd("t1", slots=10001),
        "FILTER limit=100 sort=cost order=asc",
        "FILTER limit=101",
        "LEADERBOARD k=50",
        "LEADERBOARD k=51",
        "ROLLBACK n=100",
        "ROLLBACK n=0",
        "REPORT",
    ]))
    cases.append(case("13_edge_zero_neg_extremes", "boundary",
                      "Zero values, negatives, negative zero and oversized integers", [
        reg("z0", "Zero_All", "wellness", 1, 0, "R0", 0),
        book("z0", 5),
        book("z0", 20),
        reg("z1", "Neg_Cost", "wellness", 10, -1, "R1", 1),
        reg("z2", "Neg_Duration", "wellness", -5, 10, "R2", 1),
        reg("z3", "Neg_Slots", "wellness", 10, 10, "R3", -2),
        reg("z4", "Neg_Zero", "wellness", 10, -0, "R4", 1),
        rev("z0", 1), rev("z0", 2),
        rev("z0", -1),
        rev("z0", 6),
        "FILTER limit=-1",
        "LEADERBOARD k=-3",
        "ROLLBACK n=-1",
        reg("z5", "Huge_Cost", "wellness", 10, 999999999999, "R5", 1),
        reg("z6", "Huge_Duration", "wellness", 1234567890123, 10, "R6", 1),
        book("z0", -2),
        "REPORT",
        "LEADERBOARD k=3",
    ]))
    cases.append(case("14_edge_single_and_ties", "boundary",
                      "Single entity, limit one and identical metric values", [
        reg("only", "Only_One", "cuisine", 60, 700, "R1", 3),
        "FILTER limit=1",
        "FILTER sort=cost order=desc limit=1",
        "LEADERBOARD k=1",
        "REPORT",
        reg("tie1", "Tie_One", "cuisine", 60, 700, "R2", 3),
        reg("tie2", "Tie_Two", "cuisine", 60, 700, "R3", 3),
        rev("tie1", 4), rev("tie2", 4),
        "FILTER sort=cost order=desc limit=1",
        "FILTER sort=rating order=desc",
        "LEADERBOARD k=2",
        "REPORT",
        "ROLLBACK n=2",
        "FILTER sort=id order=asc limit=2",
    ]))
    cases.append(case("15_cf_early_exits", "control_flow",
                      "EXIT and QUIT stop the session before later commands run", [
        reg("x1", "Exit_One", "nature", 30, 500, "R1", 2),
        "REPORT",
        "EXIT",
        reg("x2", "Never_Seen", "nature", 30, 500, "R2", 2),
        "REPORT",
        "QUIT",
    ]))
    cases.append(case("16_cf_loop_continue_break", "control_flow",
                      "Blank lines, guard-clause errors and alternating valid commands", [
        reg("c1", "Loop_One", "wellness", 40, 800, "R1", 4),
        "",
        "FILTER",
        "   ",
        book("c1", 0),
        "REPORT",
        "REGISTER id=c2",
        "REPORT",
        "\t",
        book("c1", 4),
        book("c1", 1),
        upd("c1", status="paused"),
        "LEADERBOARD k=2",
        "ROLLBACK n=2",
        "",
        "FILTER sort=revenue order=desc",
        "REPORT",
    ]))
    cases.append(case("17_err_syntax_args", "error_handling",
                      "Malformed tokens, duplicate keys, bad types and immediate recovery", [
        "REGISTER id",
        "REGISTER =",
        "REGISTER id= name=N",
        "REGISTER id=a id=b",
        "FLY x=1",
        "123 x=1",
        "REGISTER name=Only",
        reg("a1", "Err_One", "culture", 30, 400, "R1", 2),
        reg("a1", "Err_Two", "culture", 30, 400, "R2", 2),
        "BOOK id=a1",
        "BOOK id=a1 guests=x",
        "REVIEW id=a1 rating=5.5",
        "REGISTER id=UP name=Upper theme=culture duration=10 cost=10 region=R slots=1",
        "REGISTER id=a2 name=Bad!Name theme=culture duration=10 cost=10 region=R slots=1",
        "REGISTER id=a3 name=Three theme=food duration=10 cost=10 region=R slots=1",
        "FILTER order=sideways",
        "FILTER sort=price",
        "REPORT extra=1",
        "FILTER theme=culture",
        "REPORT",
    ]))
    cases.append(case("18_err_domain_recovery", "error_handling",
                      "Duplicate, missing, paused and capacity failures followed by recovery", [
        reg("d1", "Dom_One", "adventure", 60, 900, "R1", 5),
        reg("d1", "Dom_Dupe", "adventure", 60, 900, "R2", 5),
        upd("d2", cost=100),
        book("d2", 1),
        rev("d2", 3),
        "REMOVE id=d2",
        upd("d1", status="paused"),
        book("d1", 1),
        upd("d1", status="active"),
        book("d1", 6),
        book("d1", 5),
        rev("d1", 5),
        reg("d3", "Dom_Three", "adventure", 60, 900, "R3", 2),
        "ROLLBACK n=2",
        "FILTER sort=id",
        "REPORT",
    ]))
    rng = random.Random(SEED)
    scale = []
    for i in range(90):
        scale.append(reg("e%03d" % i, "Spot_%03d" % i, THEMES[i % 5],
                         15 + (i * 7) % 400, (i * 137) % 9000,
                         "Reg_%02d" % (i % 9), 40 + i % 30))
    scale.append("REPORT")
    for step in range(220):
        target = "e%03d" % rng.randrange(90)
        mode = step % 4
        if mode == 0:
            scale.append(book(target, 1 + step % 5))
        elif mode == 1:
            scale.append(rev(target, 1 + step % 5))
        elif mode == 2:
            scale.append(upd(target, cost=(step * 211) % 9000, duration=15 + (step * 13) % 400))
        else:
            scale.append("FILTER min_cost=%d max_cost=%d sort=cost order=desc limit=%d"
                         % (step % 3000, 3000 + step % 6000, 1 + step % 5))
    scale.append("LEADERBOARD k=10")
    scale.append("REPORT")
    cases.append(case("19_stress_scale", "stress",
                      "Ninety listings with 220 mixed mutations and queries", scale))
    churn = []
    live = []
    for cycle in range(160):
        for turn in range(3):
            action = rng.randrange(6)
            if action == 0 or not live:
                ident = "n%03d" % (cycle * 3 + turn)
                churn.append(reg(ident, "Churn_%03d" % len(live), THEMES[action % 5],
                                 20 + (cycle * 11) % 300, (cycle * 97) % 8000,
                                 "Reg_%02d" % (cycle % 7), 20 + cycle % 25))
                live.append(ident)
            else:
                pick = live[rng.randrange(len(live))]
                if action == 1:
                    churn.append(book(pick, 1 + rng.randrange(5)))
                elif action == 2:
                    churn.append(rev(pick, 1 + rng.randrange(5)))
                elif action == 3:
                    churn.append(upd(pick, cost=rng.randrange(8000), slots=rng.randrange(30)))
                elif action == 4:
                    churn.append("REMOVE id=%s" % pick)
                    live.remove(pick)
                else:
                    churn.append("ROLLBACK n=%d" % (1 + rng.randrange(3)))
        if cycle % 5 == 0:
            churn.append("FILTER sort=cost order=desc limit=4")
        if cycle % 9 == 0:
            churn.append("REPORT")
        if cycle % 11 == 0:
            churn.append("LEADERBOARD k=3")
    for step in range(60):
        churn.append("FILTER sort=%s order=%s limit=%d"
                     % (("cost", "rating", "duration", "revenue", "id")[step % 5],
                        ("asc", "desc")[step % 2], 1 + step % 6))
    churn.append("REPORT")
    cases.append(case("20_stress_adversarial_churn", "stress",
                      "Interleaved create, update, remove, rollback and query cycles", churn))
    cases.append(case("21_func_rollback_chain", "functional",
                      "Deep rollback chains restore deletions, updates and bookings", [
        reg("r1", "Roll_One", "adventure", 60, 900, "R1", 8),
        reg("r2", "Roll_Two", "culture", 60, 900, "R2", 8),
        reg("r3", "Roll_Three", "cuisine", 60, 900, "R3", 8),
        book("r1", 2),
        rev("r1", 5),
        upd("r2", cost=500),
        "REMOVE id=r3",
        "REPORT",
        "ROLLBACK n=1",
        "FILTER sort=id",
        "ROLLBACK n=2",
        "REPORT",
        "ROLLBACK n=1",
        "FILTER",
        "ROLLBACK n=100",
        "ROLLBACK n=2",
        "REPORT",
    ]))
    cases.append(case("22_func_revenue_mix", "functional",
                      "Revenue rollups across listings and rollback of a sale", [
        reg("p1", "Pay_One", "cuisine", 45, 1200, "R1", 6),
        reg("p2", "Pay_Two", "cuisine", 45, 1500, "R2", 6),
        reg("p3", "Pay_Three", "nature", 45, 700, "R3", 5),
        book("p1", 2), book("p1", 3), book("p2", 1), rev("p1", 5),
        upd("p2", cost=1000), book("p2", 2),
        "FILTER sort=revenue order=desc",
        "REPORT",
        "ROLLBACK n=2",
        "FILTER sort=revenue order=desc",
        book("p3", 4),
        "REPORT",
    ]))
    return cases


def build_cases():
    """Assemble every tagged case in deterministic order."""
    cases = base_cases()
    return cases


def main():
    """Write .in files and the manifest for the full case suite."""
    os.makedirs(CASE_DIR, exist_ok=True)
    entries = []
    for item in build_cases():
        in_name = item["id"] + ".in"
        with open(os.path.join(CASE_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write("\n".join(item["lines"]) + "\n")
        entries.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p482_travel_experiences",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(MANIFEST_PATH, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
