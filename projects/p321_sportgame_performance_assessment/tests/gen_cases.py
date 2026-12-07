"""Deterministic generator for the semantic-preservation test corpus."""

import json
import random
import pathlib

ROOT = pathlib.Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)
CASES_LIST = []


def score_of(goals, assists, minutes, shots):
    bonus = (goals * 1000) // shots if shots > 0 else 0
    if minutes > 90:
        penalty = min(250, (minutes - 90) * 5)
    elif minutes < 30:
        penalty = min(150, (30 - minutes) * 5)
    else:
        penalty = 0
    raw = goals * 420 + assists * 180 + shots * 45 + bonus - penalty
    return max(0, min(10000, raw))


def add_case(cid, tag, desc, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / (cid + ".in")).write_text(text)
    CASES_LIST.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        }
    )


def find_equal_totals():
    """Locate two metric tuples with equal totals but different goals."""
    pool = []
    for goals in range(0, 7):
        for assists in range(0, 5):
            for shots in range(goals, 11):
                for minutes in (60, 75, 90):
                    pool.append((score_of(goals, assists, minutes, shots), goals, assists, minutes, shots))
    best = None
    for left in range(len(pool)):
        total = pool[left][0]
        if total < 1500:
            continue
        for right in range(left + 1, len(pool)):
            other = pool[right]
            if other[0] != total:
                continue
            if other[1] == pool[left][1]:
                continue
            if best is None or total > best[0]:
                best = (total, pool[left], other)
    if best is None:
        return None
    return best


def build_smoke():
    add_case(
        "01_smoke_basic",
        "smoke",
        "Two athletes, two records, score, ranking and stats.",
        [
            "INIT football 8",
            "ADD a1 Alex",
            "ADD a2 Blaze",
            "RECORD 1 a1 2 1 90 5",
            "RECORD 2 a2 1 0 60 2",
            "SCORE 1",
            "SCORE 2",
            "TOP 0 5",
            "STATS",
            "QUIT",
        ],
    )
    add_case(
        "02_smoke_workflow",
        "smoke",
        "Edit, undo, delete, stats and restored delete.",
        [
            "INIT handball 6",
            "ADD h1 Nova",
            "ADD h2 Rex",
            "RECORD 11 h1 3 2 90 6",
            "RECORD 12 h2 2 1 75 4",
            "TOP 1000 3",
            "EDIT 11 4 2 90 6",
            "SCORE 11",
            "UNDO",
            "SCORE 11",
            "DEL 12",
            "STATS",
            "UNDO",
            "STATS",
            "QUIT",
        ],
    )


def build_functional():
    add_case(
        "03_func_roster",
        "functional",
        "Roster creation with duplicate, capacity and malformed ids.",
        [
            "ADD a1 TooEarly",
            "INIT football 3",
            "ADD a1 Alex",
            "ADD a2 Blaze",
            "ADD a1 Clone",
            "ADD _bad Dash",
            "ADD 9nine Nine",
            "ADD a3 C",
            "ADD a4 Over",
            "TOP 0 10",
            "STATS",
            "QUIT",
        ],
    )
    add_case(
        "04_func_records",
        "functional",
        "Record validation: arity, range, goals-over-shots, duplicates.",
        [
            "INIT football 10",
            "ADD a1 Alex",
            "RECORD 5 a1 1 1 90",
            "RECORD x a1 1 1 90 2",
            "RECORD 5 a1 2 1 90 1",
            "RECORD 5 a1 -1 0 90 2",
            "RECORD 5 a1 1 0 1000 2",
            "RECORD 5 a1 1 100 90 2",
            "RECORD 5 h9 1 0 90 2",
            "RECORD 5 a1 2 1 90 4",
            "RECORD 5 a1 3 1 90 4",
            "SCORE 5",
            "TOP 0 4",
            "QUIT",
        ],
    )
    tiers = [
        (11, "t11", 99, 0, 90, 99),
        (12, "t12", 12, 5, 90, 15),
        (13, "t13", 8, 4, 90, 10),
        (14, "t14", 5, 3, 90, 8),
        (15, "t15", 2, 1, 90, 5),
        (16, "t16", 0, 0, 20, 0),
        (17, "t17", 1, 0, 29, 1),
        (18, "t18", 3, 0, 91, 3),
        (19, "t19", 0, 2, 30, 1),
    ]
    lines = ["INIT football 20"]
    for rid, aid, goals, assists, minutes, shots in tiers:
        lines.append("ADD %s Ath%s" % (aid, rid))
        lines.append("RECORD %d %s %d %d %d %d" % (rid, aid, goals, assists, minutes, shots))
        lines.append("SCORE %d" % rid)
    lines.append("STATS")
    lines.append("TOP 3000 9")
    lines.append("QUIT")
    add_case("05_func_scoring", "functional", "Every tier of the integer score formula.", lines)

    add_case(
        "06_func_edit_del",
        "functional",
        "Edit then delete lifecycle with score refresh and repeated delete.",
        [
            "INIT tennis 8",
            "ADD p1 Ace",
            "ADD p2 Base",
            "EDIT 1 p1 1 1 90 2",
            "RECORD 1 p1 4 2 90 6",
            "SCORE 1",
            "EDIT 1 9 1 120 12",
            "SCORE 1",
            "DEL 1",
            "SCORE 1",
            "DEL 1",
            "TOP 0 5",
            "STATS",
            "UNDO",
            "SCORE 1",
            "QUIT",
        ],
    )
    add_case(
        "07_func_undo_chain",
        "functional",
        "Six-deep undo replay then an empty stack and a reset.",
        [
            "INIT football 10",
            "ADD u1 Uno",
            "ADD u2 Dos",
            "RECORD 21 u1 3 1 90 5",
            "EDIT 21 7 2 80 9",
            "DEL 21",
            "UNDO",
            "SCORE 21",
            "UNDO",
            "SCORE 21",
            "UNDO",
            "SCORE 21",
            "UNDO",
            "TOP 0 5",
            "UNDO",
            "ERR EXPECTED",
            "UNDO",
            "INIT hockey 5",
            "UNDO",
            "QUIT",
        ],
    )
    tie = find_equal_totals()
    lines = ["INIT football 12", "ADD x1 Alpha", "ADD x2 Beta", "ADD x3 Gamma", "ADD x4 Delta"]
    if tie is not None:
        total, left, right = tie
        lines.append("RECORD 31 x1 %d %d %d %d" % (left[1], left[2], left[3], left[4]))
        lines.append("RECORD 32 x2 %d %d %d %d" % (right[1], right[2], right[3], right[4]))
        lines.append("RECORD 33 x3 0 0 15 0")
        lines.append("RECORD 34 x4 %d %d %d %d" % (left[1], left[2], left[3], left[4]))
        lines.append("TOP %d 10" % max(0, total - 1))
        lines.append("TOP %d 2" % total)
        lines.append("TOP 9999999 10")
    lines.append("STATS")
    lines.append("QUIT")
    add_case("08_func_ranking", "functional", "Ranking tie-breaks on total, goals then id.", lines)

    stats_records = [
        (41, "q1", 2, 1, 90, 5),
        (42, "q1", 5, 2, 90, 7),
        (43, "q2", 0, 0, 10, 0),
        (44, "q2", 12, 4, 90, 15),
        (45, "q3", 1, 1, 45, 2),
    ]
    lines = ["INIT football 12", "ADD q1 Quinn", "ADD q2 Reed", "ADD q3 Sage"]
    for rid, aid, goals, assists, minutes, shots in stats_records:
        lines.append("RECORD %d %s %d %d %d %d" % (rid, aid, goals, assists, minutes, shots))
    lines += ["STATS", "TOP 0 2", "STATS", "QUIT"]
    add_case("09_func_stats", "functional", "Odd median, mean floor and elite counting.", lines)

    add_case(
        "10_func_cross_state",
        "functional",
        "Sport switch resets every index and clears the undo stack.",
        [
            "INIT football 6",
            "ADD c1 Cat",
            "RECORD 51 c1 4 1 90 6",
            "STATS",
            "INIT tennis 6",
            "STATS",
            "ADD c1 Net",
            "STATS",
            "TOP 0 3",
            "INIT football 6",
            "STATS",
            "TOP 0 3",
            "RECORD 52 c1 1 0 90 1",
            "QUIT",
        ],
    )


def build_boundary():
    add_case("11_edge_empty", "boundary", "Whitespace-only stdin and blank separators.", ["   ", "", "\t", "  "])
    add_case(
        "12_edge_thresholds",
        "boundary",
        "Exact metric and capacity boundaries around the scoring cuts.",
        [
            "INIT football 2",
            "ADD a1 Edge",
            "ADD a2 Second",
            "ADD a3 Overflow",
            "RECORD 61 a1 0 0 29 0",
            "SCORE 61",
            "RECORD 62 a1 0 0 30 0",
            "SCORE 62",
            "RECORD 63 a1 0 0 90 0",
            "SCORE 63",
            "RECORD 64 a1 0 0 91 0",
            "SCORE 64",
            "RECORD 65 a1 99 99 90 99",
            "SCORE 65",
            "RECORD 66 a1 0 0 999 0",
            "SCORE 66",
            "RECORD 67 a1 0 0 30 0",
            "STATS",
            "INIT football 1",
            "ADD b1 Solo",
            "RECORD 68 b1 1 1 90 2",
            "RECORD 69 b1 1 1 90 2",
            "INIT football 0",
            "INIT football 50001",
            "QUIT",
        ],
    )
    add_case(
        "13_edge_zero_neg_extremes",
        "boundary",
        "Zero metrics, negative tokens and oversized numeric literals.",
        [
            "INIT football 5",
            "ADD a1 Zero",
            "RECORD 71 a1 0 0 0 0",
            "SCORE 71",
            "RECORD -5 a1 1 1 90 2",
            "RECORD 1000000001 a1 1 1 90 2",
            "RECORD 72 a1 -1 -1 -1 -1",
            "RECORD 73 a1 999999999 0 90 999999999",
            "RECORD 74 a1 1 1 90 99999999999999",
            "RECORD 010 a1 1 1 90 1",
            "SCORE 010",
            "STATS",
            "QUIT",
        ],
    )
    add_case(
        "14_edge_single_and_ties",
        "boundary",
        "Single entity, exact total threshold and id-ascending ties.",
        [
            "INIT football 5",
            "ADD s1 Solo",
            "RECORD 81 s1 3 0 90 3",
            "SCORE 81",
            "TOP 2395 4",
            "TOP 2396 4",
            "TOP 0 1",
            "ADD s2 Twin",
            "ADD s3 Twin",
            "RECORD 82 s2 3 0 90 3",
            "RECORD 83 s3 3 0 90 3",
            "TOP 0 10",
            "STATS",
            "QUIT",
        ],
    )
    add_case(
        "21_edge_median_even",
        "boundary",
        "Even-sized median with floor mean and empty-sport stats.",
        [
            "INIT football 10",
            "ADD m1 One",
            "RECORD 91 m1 1 0 90 1",
            "SCORE 91",
            "RECORD 92 m1 2 0 90 2",
            "SCORE 92",
            "RECORD 93 m1 3 0 90 3",
            "SCORE 93",
            "RECORD 94 m1 4 0 90 4",
            "SCORE 94",
            "STATS",
            "INIT rowing 4",
            "STATS",
            "QUIT",
        ],
    )


def build_control_and_errors():
    add_case(
        "15_cf_early_exits",
        "control_flow",
        "Quit mid-stream, blank guards and ignored trailing commands.",
        [
            "INIT football 5",
            "",
            "ADD e1 Early",
            "",
            "RECORD 95 e1 2 2 90 4",
            "   ",
            "SCORE 95",
            "QUIT",
            "ADD e2 Ghost",
            "RECORD 96 e1 1 1 90 2",
        ],
    )
    lines = ["INIT football 6", "ADD f1 Flow"]
    rid = 200
    for idx in range(1, 14):
        if idx % 3 == 0:
            lines.append("  ")
            lines.append("BADVERB %d" % idx)
            continue
        if idx % 4 == 0:
            lines.append("SCORE 999999")
            continue
        rid += 1
        goals = idx % 6
        shots = goals + (idx % 3)
        lines.append("RECORD %d f1 %d %d %d %d" % (rid, goals, idx % 4, 45 + idx, shots))
        if idx % 2 == 0:
            lines.append("SCORE %d" % rid)
        else:
            lines.append("EDIT %d %d %d 90 %d" % (rid, goals + 1, idx % 3, goals + 2))
    lines += ["STATS", "QUIT"]
    add_case("16_cf_loop_continue_break", "control_flow", "Alternating valid and invalid lines in a long scan.", lines)

    add_case(
        "17_err_syntax_args",
        "error_handling",
        "Arity and token failures for every verb plus unknown verbs.",
        [
            "INIT",
            "INIT football",
            "INIT football 5 extra",
            "ADD a1",
            "ADD a1 Alex extra",
            "RECORD 1 a1 1 1 90",
            "RECORD 1 a1 1 1 90 2 extra",
            "EDIT 1 1 1 90",
            "DEL",
            "DEL 1 2",
            "UNDO now",
            "SCORE",
            "TOP 0",
            "TOP 0 1 2",
            "STATS extra",
            "FLY a1",
            "init football 5",
            "add a1 Lower",
            "RECORD 1 a1 1 0 90 1",
            "QUIT",
        ],
    )
    add_case(
        "18_err_domain_recovery",
        "error_handling",
        "Domain errors immediately followed by successful recovery.",
        [
            "INIT football 6",
            "ADD r1 First",
            "ADD r1 Again",
            "ADD r2 Second",
            "RECORD 101 r9 1 0 90 1",
            "RECORD 101 r1 1 0 90 1",
            "RECORD 101 r2 1 0 90 1",
            "EDIT 102 r1 1 0 90 1",
            "EDIT 101 9 0 90 9",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "SCORE 101",
            "DEL 101",
            "SCORE 101",
            "STATS",
            "UNDO",
            "SCORE 101",
            "TOP 0 3",
            "QUIT",
        ],
    )


def build_stress():
    athlete_ids = ["s%02d" % i for i in range(1, 61)]
    lines = ["INIT football 500"]
    for idx, aid in enumerate(athlete_ids, start=1):
        lines.append("ADD %s Player%d" % (aid, idx))
    record_ids = []
    rid = 1000
    for _ in range(380):
        rid += 1
        aid = athlete_ids[RNG.randrange(0, len(athlete_ids))]
        goals = RNG.randrange(0, 12)
        assists = RNG.randrange(0, 6)
        minutes = RNG.choice([15, 30, 45, 60, 75, 90, 95, 120])
        shots = goals + RNG.randrange(0, 6)
        if shots > 99:
            shots = 99
        lines.append("RECORD %d %s %d %d %d %d" % (rid, aid, goals, assists, minutes, shots))
        record_ids.append(rid)
    deleted = []
    for _ in range(100):
        mode = RNG.randrange(0, 6)
        if mode == 0:
            lines.append("SCORE %d" % record_ids[RNG.randrange(0, len(record_ids))])
        elif mode == 1:
            lines.append("TOP %d %d" % (RNG.randrange(0, 4000), RNG.randrange(1, 12)))
        elif mode == 2:
            lines.append("STATS")
        elif mode == 3:
            target = record_ids[RNG.randrange(0, len(record_ids))]
            goals = RNG.randrange(0, 8)
            lines.append("EDIT %d %d %d %d %d" % (target, goals, RNG.randrange(0, 4), RNG.randrange(20, 100), goals + 1))
        elif mode == 4:
            target = record_ids[RNG.randrange(0, len(record_ids))]
            deleted.append(target)
            lines.append("DEL %d" % target)
        else:
            lines.append("UNDO")
    lines += ["STATS", "TOP 5000 8", "QUIT"]
    add_case("19_stress_scale", "stress", "521 deterministic commands over a 60 athlete roster.", lines)

    lines = ["INIT basketball 200"]
    for idx in range(1, 26):
        lines.append("ADD k%02d Roster%d" % (idx, idx))
    live = []
    rid = 5000
    for step in range(260):
        mode = RNG.randrange(0, 9)
        if mode <= 2:
            rid += 1
            aid = "k%02d" % RNG.randrange(1, 26)
            goals = RNG.randrange(0, 9)
            lines.append("RECORD %d %s %d %d %d %d" % (rid, aid, goals, RNG.randrange(0, 6), RNG.randrange(10, 130), goals + RNG.randrange(0, 4)))
            live.append(rid)
        elif mode == 3 and live:
            lines.append("EDIT %d %d %d %d %d" % (live[RNG.randrange(0, len(live))], RNG.randrange(0, 9), RNG.randrange(0, 5), RNG.randrange(30, 120), RNG.randrange(0, 12)))
        elif mode == 4 and live:
            lines.append("DEL %d" % live[RNG.randrange(0, len(live))])
        elif mode == 5:
            lines.append("UNDO")
        elif mode == 6:
            lines.append("TOP %d %d" % (RNG.randrange(0, 3000), RNG.randrange(1, 6)))
        elif mode == 7:
            lines.append("SCORE %d" % RNG.randrange(5001, rid + 1))
        else:
            lines.append("STATS")
    lines += ["TOP 0 5", "STATS", "UNDO", "STATS", "QUIT"]
    add_case("20_stress_adversarial_churn", "stress", "Interleaved create/edit/delete/undo/query churn.", lines)

    add_case(
        "22_func_score_cap",
        "functional",
        "Score cap saturation and high-volume efficiency bonus.",
        [
            "INIT football 6",
            "ADD z1 Peak",
            "RECORD 301 z1 99 99 90 99",
            "SCORE 301",
            "RECORD 302 z1 20 0 90 20",
            "SCORE 302",
            "RECORD 303 z1 20 0 90 40",
            "SCORE 303",
            "RECORD 304 z1 1 0 0 1",
            "SCORE 304",
            "TOP 9000 3",
            "STATS",
            "QUIT",
        ],
    )


def main():
    build_smoke()
    build_functional()
    build_boundary()
    build_control_and_errors()
    build_stress()
    ordered = sorted(CASES_LIST, key=lambda item: item["id"])
    manifest = {
        "schema_version": "2.0",
        "task_id": "p321_sportgame_performance_assessment",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ordered,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print("generated %d cases" % len(ordered))


if __name__ == "__main__":
    main()
