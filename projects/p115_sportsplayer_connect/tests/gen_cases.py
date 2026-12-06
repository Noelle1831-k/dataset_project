"""Deterministic generator for the SportsPlayer_Connect semantic test corpus."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
TIMEOUT = 2000

CASES = []


def add_case(cid, tag, description, lines):
    CASES.append({
        "id": cid,
        "tag": tag,
        "description": description,
        "lines": list(lines),
    })


add_case("01_smoke_basic", "smoke", "Create three profiles and read a first match report", [
    "# smoke: profile creation and one search",
    "ADD maya RUN 5 480 600",
    "ADD noah RUN 7 540 660",
    "ADD lia SWIM 4 600 720",
    "FIND maya 2",
    "STATS",
    "QUIT",
])

add_case("02_smoke_workflow", "smoke", "Add, book two sessions, search and roll one booking back", [
    "ADD ana TENNIS 6 540 720",
    "ADD ben TENNIS 8 600 780",
    "ADD cai TENNIS 6 660 840",
    "BOOK ana ben 600 660",
    "BOOK ana cai 660 720",
    "FIND cai 2",
    "STATS",
    "UNDO",
    "STATS",
    "QUIT",
])

add_case("03_func_add_update", "functional", "Update skill, sport and window then re-rank partners", [
    "ADD p1 TENNIS 4 300 500",
    "ADD p2 TENNIS 9 300 500",
    "ADD p3 TENNIS 6 400 600",
    "FIND p1 2",
    "UPDATE p1 skill 8",
    "FIND p1 3",
    "UPDATE p1 sport SWIM",
    "FIND p1 3",
    "UPDATE p2 window 420 600",
    "FIND p1 3",
    "STATS",
    "UPDATE p2 skill 6",
    "UPDATE p2 sport SWIM",
    "FIND p1 2",
    "STATS",
    "QUIT",
])

add_case("04_func_find_ranking", "functional", "Ranking weights, equal-score ties and top-K truncation", [
    "ADD t1 TENNIS 5 600 700",
    "ADD t2 TENNIS 5 650 720",
    "ADD t3 TENNIS 5 620 690",
    "ADD t4 TENNIS 9 600 700",
    "ADD t5 TENNIS 3 600 700",
    "ADD aa TENNIS 5 600 700",
    "ADD zz TENNIS 5 600 700",
    "ADD swim SWIM 5 600 700",
    "FIND t1 3",
    "FIND t1 10",
    "FIND t4 2",
    "FIND zz 3",
    "STATS",
    "QUIT",
])

add_case("05_func_book_flow", "functional", "Session booking, conflict detection and id assignment", [
    "ADD a TENNIS 5 500 800",
    "ADD b TENNIS 6 400 900",
    "ADD c TENNIS 7 500 800",
    "BOOK a b 600 700",
    "BOOK a c 610 690",
    "BOOK b c 700 760",
    "BOOK b c 705 755",
    "BOOK a c 720 780",
    "BOOK a b 600 700",
    "STATS",
    "FIND c 3",
    "QUIT",
])

add_case("06_func_delete_cascade", "functional", "Deleting a player cancels sessions and unwinds undo history", [
    "ADD x RUN 5 0 400",
    "ADD y RUN 6 0 400",
    "ADD w RUN 7 0 400",
    "BOOK x y 100 200",
    "BOOK x w 250 350",
    "BOOK y w 50 90",
    "STATS",
    "DEL x",
    "STATS",
    "DEL y",
    "STATS",
    "UNDO",
    "STATS",
    "UNDO",
    "STATS",
    "QUIT",
])

add_case("07_func_undo_add_update", "functional", "LIFO undo replays window, skill, add and final removal", [
    "ADD u1 CYCLING 3 100 300",
    "ADD u2 CYCLING 8 100 400",
    "UPDATE u1 skill 9",
    "UPDATE u1 window 50 250",
    "STATS",
    "UNDO",
    "STATS",
    "UNDO",
    "UNDO",
    "STATS",
    "UNDO",
    "FIND u1 2",
    "STATS",
    "QUIT",
])

add_case("08_func_undo_delete_book", "functional", "Undo a delete then undo bookings whose sessions were cancelled", [
    "ADD d1 SWIM 4 0 300",
    "ADD d2 SWIM 6 0 300",
    "ADD d3 SWIM 5 0 300",
    "BOOK d1 d2 10 60",
    "BOOK d1 d3 100 150",
    "STATS",
    "DEL d1",
    "STATS",
    "UNDO",
    "STATS",
    "UNDO",
    "STATS",
    "UNDO",
    "STATS",
    "QUIT",
])

add_case("09_func_stats_aggregates", "functional", "Integer mean, lower median, minute totals and pair counts", [
    "STATS",
    "ADD a RUN 2 0 100",
    "ADD b RUN 4 0 100",
    "ADD c RUN 9 0 100",
    "ADD d SWIM 7 0 100",
    "STATS",
    "ADD e SWIM 3 0 100",
    "STATS",
    "BOOK a b 10 20",
    "BOOK a c 20 30",
    "BOOK d e 10 40",
    "STATS",
    "UNDO",
    "STATS",
    "QUIT",
])

add_case("10_func_multi_sport_mix", "functional", "Mixed-sport roster keeps searches and bookings separated", [
    "ADD r1 RUN 4 100 400",
    "ADD r2 RUN 6 200 500",
    "ADD s1 SWIM 3 100 300",
    "ADD s2 SWIM 7 150 350",
    "ADD s3 SWIM 5 250 450",
    "ADD c1 CYCLE 8 0 200",
    "ADD c2 CYCLE 2 50 250",
    "ADD b1 BOX 9 0 120",
    "FIND r1 3",
    "FIND s1 3",
    "FIND c2 2",
    "FIND b1 2",
    "BOOK r1 r2 250 350",
    "BOOK s2 s3 250 400",
    "STATS",
    "QUIT",
])

add_case("11_edge_empty", "boundary", "Whitespace and comment-only stdin yields no output", [
    "   ",
    "",
    "# nothing but comments and blank lines",
    "\t",
    "",
])

add_case("12_edge_thresholds", "boundary", "Skill 1/10, clock 0/1440 and exact window boundaries", [
    "ADD lo SWIM 1 0 1",
    "ADD hi SWIM 10 1439 1440",
    "ADD mid SWIM 5 0 1440",
    "FIND lo 10",
    "FIND hi 10",
    "BOOK lo hi 0 1",
    "BOOK lo mid 0 1",
    "BOOK mid hi 1439 1440",
    "BOOK mid hi 1440 1440",
    "BOOK mid mid 0 1440",
    "FIND lo 1",
    "STATS",
    "QUIT",
])

add_case("13_edge_zero_neg_extremes", "boundary", "Signed tokens, leading zeros and out-of-range integers", [
    "ADD z1 RUN +5 0 100",
    "ADD z2 RUN -1 0 100",
    "ADD z3 RUN 5 -1 100",
    "ADD z4 RUN 5 100 100",
    "ADD z5 RUN 5 100 99",
    "ADD z6 RUN 007 000 050",
    "ADD z7 RUN 5 0 999999999999",
    "ADD z8 RUN 5 +0 +1440",
    "ADD 123 RUN 5 0 100",
    "ADD bad!id RUN 5 0 100",
    "ADD 1234567890123 RUN 5 0 100",
    "ADD s RUN 5 0 100",
    "BOOK z1 z6 010 020",
    "FIND z8 10",
    "STATS",
    "QUIT",
])

add_case("14_edge_single_and_ties", "boundary", "Lone player, then three identical candidates tie-broken by id", [
    "ADD solo RUN 5 0 100",
    "STATS",
    "FIND solo 5",
    "ADD aa RUN 5 10 90",
    "ADD zz RUN 5 10 90",
    "ADD mm RUN 5 10 90",
    "FIND aa 10",
    "FIND zz 2",
    "STATS",
    "QUIT",
])

add_case("15_cf_early_exits", "control_flow", "Unknown verb, then QUIT stops the loop immediately", [
    "ADD e1 RUN 5 0 100",
    "NOPE alpha",
    "",
    "ADD e2 RUN 5 0 100",
    "QUIT",
    "ADD e3 RUN 5 0 100",
    "STATS",
])

add_case("16_cf_loop_continue_break", "control_flow", "Conflict scan skips unrelated sessions and honours touching slots", [
    "ADD s1 RUN 1 0 500",
    "ADD s2 RUN 2 0 500",
    "ADD s3 RUN 3 0 500",
    "ADD s4 RUN 4 0 500",
    "BOOK s1 s2 100 200",
    "BOOK s3 s4 110 190",
    "BOOK s1 s3 250 300",
    "BOOK s2 s4 150 260",
    "BOOK s2 s4 200 260",
    "BOOK s1 s2 200 260",
    "STATS",
    "QUIT",
])

add_case("17_err_syntax_args", "error_handling", "Arity, id, sport, field and verb syntax errors with recovery", [
    "ADD",
    "ADD a",
    "ADD a RUN",
    "ADD a RUN 5",
    "ADD a RUN 5 0",
    "ADD a RUN 5 0 100 200",
    "ADD a RUN five 0 100",
    "ADD a R1N 5 0 100",
    "ADD a! RUN 5 0 100",
    "UPDATE",
    "UPDATE ghost skill 5",
    "UPDATE ghost power 5",
    "ADD real RUN 5 0 100",
    "UPDATE real power 9",
    "UPDATE real skill",
    "UPDATE real skill 11",
    "UPDATE real sport R2",
    "UPDATE real window 0",
    "UPDATE real window 50 50",
    "BREAK",
    "stats",
    "QUIT now",
])

add_case("18_err_domain_recovery", "error_handling", "Duplicate, same-id, mismatch and capacity errors keep engine alive", [
    "ADD k1 RUN 5 0 300",
    "ADD k2 RUN 6 0 300",
    "ADD k1 SWIM 4 0 200",
    "BOOK k1 k1 100 200",
    "ADD k3 SWIM 5 0 300",
    "BOOK k1 k3 100 200",
    "BOOK k1 k2 100 200",
    "BOOK k1 k2 100 200",
    "ADD k4 RUN 5 0 300",
    "BOOK k1 k4 0 400",
    "BOOK k1 k4 200 300",
    "BOOK k1 k4 150 250",
    "DEL k2",
    "STATS",
    "DEL k2",
    "UNDO",
    "STATS",
    "ADD k5 RUN 11 0 100",
    "ADD k5 RUN 5 0 100",
    "FIND k5 3",
    "STATS",
    "QUIT",
])

add_case("22_cf_guard_ordering", "control_flow", "Validation guard order decides which error code wins", [
    "ADD g1 RUN 5 0 300",
    "ADD g1 RUN 11 0 300",
    "ADD g1 RUN 5 300 300",
    "ADD g1 X9 5 0 300",
    "ADD g1 RUN 5 0 300",
    "UPDATE g1 power 5",
    "UPDATE g1 skill 0",
    "UPDATE g1 skill 5 extra",
    "UPDATE ghost skill 5",
    "UPDATE g1 window 10 10",
    "BOOK g1 g1 0 0",
    "BOOK g1 g1 100 200",
    "BOOK g1 g2 100 0",
    "BOOK g1 g2 100 200",
    "BOOK g1 g3 100 200",
    "STATS",
    "QUIT",
])


def build_stress_scale():
    rng = random.Random(2026)
    sports = ["RUN", "SWIM", "TENNIS", "CYCLE", "ROW"]
    lines = []
    for i in range(120):
        sport = sports[rng.randrange(len(sports))]
        skill = 1 + (i * 7 + 3) % 10
        start = (i * 13) % 1000
        end = start + 120 + (i % 5) * 40
        lines.append("ADD p%03d %s %d %d %d" % (i, sport, skill, start, end))
    for i in range(200):
        base = (i * 37) % 120
        other = (base + 1 + (i % 17)) % 120
        if i % 3 == 0:
            lines.append("FIND p%03d %d" % (base, 1 + (i % 10)))
        elif i % 3 == 1:
            start = (i * 11) % 900
            lines.append("BOOK p%03d p%03d %d %d" % (base, other, start, start + 60))
        else:
            lines.append("UPDATE p%03d skill %d" % (base, 1 + (i % 10)))
    qids = []
    for i in range(120):
        if i % 4 == 0:
            lines.append("STATS")
        elif i % 4 == 1:
            lines.append("UNDO")
        elif i % 4 == 2:
            pid = "q%03d" % i
            qids.append(pid)
            start = (i * 7) % 600
            lines.append("ADD %s RUN %d %d %d" % (pid, 1 + i % 10, start, start + 200))
        else:
            if qids:
                lines.append("DEL " + qids.pop(len(qids) // 2))
            else:
                lines.append("STATS")
    for i in range(90):
        pid = "p%03d" % ((i * 23) % 120)
        if i % 2 == 0:
            lines.append("FIND %s %d" % (pid, 1 + (i % 10)))
        else:
            lines.append("BOOK %s p%03d %d %d" % (pid, (i * 31) % 120, (i * 9) % 800, (i * 9) % 800 + 50))
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_stress_churn():
    rng = random.Random(2026)
    sports = ["RUN", "SWIM", "ROW", "BOX"]
    lines = []
    for step in range(560):
        mode = step % 9
        pid = "ch%02d" % ((step * 7) % 45)
        other = "ch%02d" % ((step * 11 + 5) % 45)
        if mode == 0 or mode == 1:
            start = (step * 23) % 700
            lines.append("ADD %s %s %d %d %d" % (
                pid, sports[rng.randrange(len(sports))], 1 + (step % 10), start, start + 200))
        elif mode == 2:
            lines.append("UPDATE %s skill %d" % (pid, 1 + ((step * 3) % 10)))
        elif mode == 3:
            start = (step * 5) % 600
            lines.append("UPDATE %s window %d %d" % (pid, start, start + 180))
        elif mode == 4:
            start = (step * 29) % 700
            lines.append("BOOK %s %s %d %d" % (pid, other, start, start + 90))
        elif mode == 5:
            lines.append("DEL %s" % pid)
        elif mode == 6:
            lines.append("UNDO")
        elif mode == 7:
            lines.append("FIND %s %d" % (pid, 1 + (step % 10)))
        else:
            lines.append("STATS")
    lines.append("UNDO")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


add_case("19_stress_scale", "stress", "120 profiles with 300 mixed searches, bookings, updates, undos", build_stress_scale())
add_case("20_stress_adversarial_churn", "stress", "560 interleaved add/update/delete/undo/query operations", build_stress_churn())


def build_capacity():
    lines = []
    for i in range(205):
        lines.append("ADD p%03d RUN 5 0 1000" % i)
    lines.append("STATS")
    lines.append("ADD p205 RUN 6 0 1000")
    lines.append("DEL p100")
    lines.append("ADD p206 RUN 7 0 1000")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


add_case("21_func_capacity_reuse", "functional", "Player capacity 200 rejects overflow and accepts a freed slot", build_capacity())


def main():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    entries = []
    for case in CASES:
        cid = case["id"]
        in_name = "cases/" + cid + ".in"
        out_name = "cases/" + cid + ".out"
        with open(os.path.join(CASE_DIR, cid + ".in"), "w") as handle:
            handle.write("\n".join(case["lines"]) + "\n")
        entries.append({
            "id": cid,
            "tag": case["tag"],
            "in_file": in_name,
            "out_file": out_name,
            "expected_exit_code": 0,
            "timeout_ms": TIMEOUT,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p115_sportsplayer_connect",
        "default_timeout_ms": TIMEOUT,
        "float_tol": None,
        "cases": entries,
    }
    with open(MANIFEST, "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
