"""Deterministic case generator for the Model-B note-trainer cohort."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(7777)
GATE = 3
MAX_LEVEL = 5


def signature(eid):
    total = 0
    for index, ch in enumerate(eid):
        total += (index + 1) * ord(ch)
    return total


def expected(eid, mode, level, seed, q):
    base = signature(eid) + seed
    if mode == "NOTE":
        return ((base + (q + 1) * 7 + level * 5) % 12) + 1
    return ((base + (q + 1) * 5 + level * 3) % 12) + 1


def find_seed(eid, mode, level, q, target):
    """Smallest seed making the item at index q equal to target."""
    for seed in range(0, 10000):
        if expected(eid, mode, level, seed, q) == target:
            return seed
    raise AssertionError("unreachable seed search")


class Sim:
    """Mirror of the engine counters so generated answers are mostly correct."""

    def __init__(self):
        self.ex = {}

    def reg(self, eid, mode, level, seed):
        self.ex[eid] = {"mode": mode, "level": level, "seed": seed,
                        "q": 0, "correct": 0, "attempts": 0, "streak": 0}
        return "REGISTER id=%s mode=%s level=%d seed=%d" % (eid, mode, level, seed)

    def answer(self, eid, hit=True, latency=None):
        st = self.ex[eid]
        exp = expected(eid, st["mode"], st["level"], st["seed"], st["q"])
        value = exp if hit else (exp + 1 if exp < 12 else 1)
        if latency is None:
            latency = RNG.randint(40, 900)
        st["q"] += 1
        st["attempts"] += 1
        if hit:
            st["correct"] += 1
            st["streak"] += 1
            if st["streak"] >= GATE and st["level"] < MAX_LEVEL:
                st["level"] += 1
                st["streak"] = 0
        else:
            st["streak"] = 0
        return "ANSWER id=%s value=%d latency=%d" % (eid, value, latency)


def case_smoke_basic():
    sim = Sim()
    return [
        sim.reg("s1", "NOTE", 1, 42),
        sim.reg("s2", "INTERVAL", 2, 7),
        sim.answer("s1"),
        sim.answer("s2"),
        "INSPECT id=s1",
        "FILTER mode=ALL min_level=1 max_level=5",
        "REPORT",
        "EXIT",
    ]


def case_smoke_workflow():
    sim = Sim()
    return [
        "# comments are not commands and are rejected as unknown words",
        sim.reg("song_a", "NOTE", 2, 33),
        sim.reg("song_b", "INTERVAL", 3, 91),
        sim.answer("song_a"), sim.answer("song_a"),
        sim.answer("song_b", hit=False),
        "LEADERBOARD k=5 by=ACCURACY",
        "ROLLBACK n=2",
        "REPORT",
        "INSPECT id=song_a",
        "EXIT",
    ]


def case_register_inspect():
    sim = Sim()
    lines = [sim.reg("r1", "NOTE", 1, 0), sim.reg("r2", "NOTE", 5, 9999),
             sim.reg("r3", "INTERVAL", 3, 500), sim.reg("r4", "INTERVAL", 1, 12)]
    for eid in ("r1", "r2", "r3", "r4"):
        lines.append(sim.answer(eid))
        lines.append("INSPECT id=%s" % eid)
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def case_answer_scoring():
    sim = Sim()
    lines = [sim.reg("sc", "NOTE", 2, 77)]
    for hit in (True, True, False, True, False, False, True, True, True):
        lines.append(sim.answer("sc", hit=hit))
        if hit:
            lines.append("INSPECT id=sc")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def case_level_promotion():
    sim = Sim()
    lines = [sim.reg("lv", "NOTE", 1, 5)]
    for _ in range(3):
        lines.append(sim.answer("lv"))
    lines.append("INSPECT id=lv")
    for _ in range(3):
        lines.append(sim.answer("lv"))
    lines.append("INSPECT id=lv")
    lines.append(sim.answer("lv", hit=False))
    lines.append("INSPECT id=lv")
    for _ in range(6):
        lines.append(sim.answer("lv"))
    lines.append("INSPECT id=lv")
    lines.append("EXIT")
    return lines


def case_filter_modes():
    sim = Sim()
    lines = [sim.reg("f1", "NOTE", 1, 1), sim.reg("f2", "NOTE", 3, 2),
             sim.reg("f3", "NOTE", 5, 3), sim.reg("f4", "INTERVAL", 2, 4),
             sim.reg("f5", "INTERVAL", 4, 5), sim.reg("f6", "INTERVAL", 4, 6)]
    sim.answer("f2"), sim.answer("f5")
    lines.append("FILTER mode=ALL min_level=1 max_level=5")
    lines.append("FILTER mode=NOTE min_level=2 max_level=5")
    lines.append("FILTER mode=INTERVAL min_level=4 max_level=4")
    lines.append("FILTER mode=NOTE min_level=5 max_level=1")
    lines.append("EXIT")
    return lines


def case_leaderboard_tiebreak():
    sim = Sim()
    lines = []
    for eid in ("t_a", "t_b", "t_c", "t_d"):
        lines.append(sim.reg(eid, "NOTE", 1, 8))
    for eid, hits in (("t_a", [True, True]), ("t_b", [True, True, True, True]),
                      ("t_c", [True, True, True]), ("t_d", [False])):
        for hit in hits:
            lines.append(sim.answer(eid, hit=hit))
    for by in ("ACCURACY", "STREAK", "ATTEMPTS"):
        lines.append("LEADERBOARD k=10 by=%s" % by)
    lines.append("LEADERBOARD k=1 by=ATTEMPTS")
    lines.append("EXIT")
    return lines


def case_rollback_chain():
    sim = Sim()
    lines = [sim.reg("rb", "NOTE", 2, 21), sim.reg("rc", "INTERVAL", 3, 22)]
    for _ in range(4):
        lines.append(sim.answer("rb"))
    lines.append("ROLLBACK n=1")
    lines.append("INSPECT id=rb")
    lines.append("ROLLBACK n=2")
    lines.append("INSPECT id=rb")
    lines.append("FILTER mode=ALL min_level=1 max_level=5")
    lines.append("ROLLBACK n=2")
    lines.append("REPORT")
    lines.append("INSPECT id=rc")
    lines.append("EXIT")
    return lines


def case_report_stats():
    sim = Sim()
    lines = [sim.reg("m1", "NOTE", 1, 3), sim.reg("m2", "INTERVAL", 2, 4),
             sim.reg("m3", "NOTE", 3, 5)]
    for latency in (100, 300, 500, 700, 900):
        lines.append(sim.answer("m1", latency=latency))
    for latency in (200, 400, 600):
        lines.append(sim.answer("m2", hit=False, latency=latency))
    lines.append(sim.answer("m3", latency=0))
    lines.append("REPORT")
    lines.append("ROLLBACK n=3")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def case_cross_command():
    sim = Sim()
    lines = [sim.reg("x1", "NOTE", 1, 111), sim.reg("x2", "NOTE", 2, 222),
             sim.reg("x3", "INTERVAL", 3, 333)]
    for i in range(8):
        lines.append(sim.answer("x%d" % (1 + i % 3), hit=(i % 3 != 1)))
    lines.append("LEADERBOARD k=3 by=ACCURACY")
    lines.append("ROLLBACK n=4")
    lines.append("FILTER mode=NOTE min_level=1 max_level=2")
    lines.append("LEADERBOARD k=2 by=STREAK")
    lines.append("REPORT")
    lines.append("INSPECT id=x3")
    lines.append("ROLLBACK n=1")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def case_empty():
    return ["", "   ", "\t", "REPORT", "", "FILTER mode=ALL min_level=1 max_level=5",
            "LEADERBOARD k=5 by=ACCURACY", "", "ROLLBACK n=1", "REPORT", "", "EXIT"]


def case_thresholds():
    sim = Sim()
    seed_one = find_seed("th1", "NOTE", 1, 0, 1)
    seed_twelve = find_seed("th2", "INTERVAL", 5, 0, 12)
    lines = [sim.reg("th1", "NOTE", 1, seed_one), sim.answer("th1", latency=0),
             sim.reg("th2", "INTERVAL", 5, seed_twelve), sim.answer("th2", latency=60000),
             sim.reg("th3", "NOTE", 1, 9999), sim.answer("th3", hit=False, latency=60000),
             sim.reg("th4", "INTERVAL", 5, 0)]
    for _ in range(2):
        lines.append(sim.answer("th4"))
    lines.append("INSPECT id=th4")
    lines.append(sim.answer("th4"))
    lines.append(sim.answer("th4"))
    lines.append("INSPECT id=th4")
    lines.append("FILTER mode=ALL min_level=3 max_level=3")
    lines.append("LEADERBOARD k=10 by=ATTEMPTS")
    lines.append("EXIT")
    return lines


def case_extremes():
    return [
        "ANSWER id=none value=-1 latency=-5",
        "ANSWER id=none value=0 latency=0",
        "ANSWER id=none value=13 latency=60001",
        "REGISTER id=neg1 mode=NOTE level=-2 seed=-1",
        "REGISTER id=neg2 mode=NOTE level=6 seed=0",
        "REGISTER id=neg3 mode=NOTE level=0 seed=10000",
        "REGISTER id=zero mode=NOTE level=1 seed=0",
        "ANSWER id=zero value=1 latency=0",
        "ANSWER id=zero value=12 latency=60000",
        "INSPECT id=zero",
        "FILTER mode=ALL min_level=0 max_level=0",
        "FILTER mode=ALL min_level=-1 max_level=5",
        "LEADERBOARD k=-1 by=ACCURACY",
        "LEADERBOARD k=0 by=ACCURACY",
        "LEADERBOARD k=11 by=ACCURACY",
        "ROLLBACK n=0",
        "ROLLBACK n=-2",
        "ROLLBACK n=50",
        "REPORT",
        "EXIT",
    ]


def case_single_ties():
    sim = Sim()
    lines = [sim.reg("only", "INTERVAL", 1, 64), sim.answer("only"),
             sim.answer("only", hit=False), "INSPECT id=only",
             "LEADERBOARD k=10 by=ACCURACY", "FILTER mode=NOTE min_level=1 max_level=5",
             "REPORT", "EXIT"]
    return lines


def case_early_exit():
    sim = Sim()
    return ["REGISTER id=e1 mode=NOTE level=1 seed=1", "ANSWER id=e1 value=1 latency=50",
            "EXIT", "REGISTER id=late mode=NOTE level=2 seed=2", "ANSWER id=late value=3 latency=9",
            "REPORT"]


def case_loop_continue():
    sim = Sim()
    lines = [sim.reg("cf", "NOTE", 1, 9)]
    junk = ["", "   ", "ANSWER id=cf", "ANSWER id=cf value=abc latency=1",
            "ANSWER id=cf value=1 latency=-1", "", "REGISTER id=cf mode=NOTE level=1 seed=9"]
    for i in range(9):
        lines.append(junk[i % len(junk)])
        lines.append(sim.answer("cf", hit=(i % 3 != 0)))
        if i == 4:
            lines.append("LEADERBOARD k=2 by=STREAK")
    lines.append("REPORT")
    lines.append("QUIT")
    lines.append("ANSWER id=cf value=2 latency=2")
    return lines


def case_err_syntax():
    return [
        "register id=a mode=NOTE level=1 seed=1",
        "REGISTER id=a mode=NOTE level=1",
        "REGISTER id=a mode=NOTE level=1 seed=1 extra=2",
        "REGISTER id=a mode=NOTE mode=NOTE level=1 seed=1",
        "REGISTER id=a mode=note level=1 seed=1",
        "REGISTER id=a mode=CHORD level=1 seed=1",
        "REGISTER id=a mode=NOTE level=one seed=1",
        "REGISTER id=a mode=NOTE level=1 seed=1.5",
        "REGISTER id=way_too_long_identifier mode=NOTE level=1 seed=1",
        "REGISTER id=a! mode=NOTE level=1 seed=1",
        "REGISTER id= mode=NOTE level=1 seed=1",
        "NOPE id=a",
        "REPORT trailing=1",
        "EXIT now",
        "ANSWER id=zz value=1 latency=1",
        "INSPECT id=zz",
        "REGISTER id=a mode=NOTE level=1 seed=1",
        "REGISTER id=a mode=NOTE level=1 seed=1",
        "REPORT",
        "EXIT",
    ]


def case_err_recovery():
    sim = Sim()
    return [
        "ROLLBACK n=1",
        "INSPECT id=ghost",
        "ANSWER id=ghost value=4 latency=10",
        sim.reg("ok1", "NOTE", 1, 15),
        sim.answer("ok1"),
        "ROLLBACK n=9",
        "REGISTER id=ok1 mode=NOTE level=1 seed=15",
        "ROLLBACK n=2",
        "INSPECT id=ok1",
        "ANSWER id=ok1 value=99 latency=1",
        "REPORT",
        sim.answer("ok1"),
        "REGISTER id=ok2 mode=INTERVAL level=2 seed=25",
        "ROLLBACK n=1",
        "ROLLBACK n=1",
        "INSPECT id=ok2",
        "REPORT",
        "EXIT",
    ]


def case_stress_scale():
    sim = Sim()
    lines = []
    ids = []
    for i in range(40):
        eid = "st%02d" % i
        mode = "NOTE" if i % 2 == 0 else "INTERVAL"
        level = 1 + (i % 5)
        lines.append(sim.reg(eid, mode, level, i * 37))
        ids.append(eid)
    for i in range(40):
        for step in range(12):
            lines.append(sim.answer(ids[i], hit=(step % 5 != 3)))
    for i in range(10):
        low = 1 + (i % 3)
        lines.append("FILTER mode=%s min_level=%d max_level=%d"
                     % ("NOTE" if i % 2 else "INTERVAL", low, low + 2))
        lines.append("LEADERBOARD k=%d by=%s" % (1 + i % 9, ("ACCURACY", "STREAK", "ATTEMPTS")[i % 3]))
    lines.append("REPORT")
    lines.append("ROLLBACK n=25")
    lines.append("REPORT")
    lines.append("LEADERBOARD k=10 by=ACCURACY")
    lines.append("EXIT")
    return lines


def case_churn():
    sim = Sim()
    lines = []
    for block in range(26):
        eid = "ch%02d" % block
        lines.append(sim.reg(eid, "NOTE" if block % 2 == 0 else "INTERVAL", 1 + block % 2, block * 13))
        lines.append(sim.answer(eid))
        lines.append(sim.answer(eid, hit=False))
        lines.append("ROLLBACK n=1")
        lines.append(sim.answer(eid))
        lines.append(sim.answer(eid))
        lines.append("INSPECT id=%s" % eid)
        lines.append("ROLLBACK n=3")
        if block % 5 == 4:
            lines.append("FILTER mode=ALL min_level=1 max_level=3")
            lines.append("LEADERBOARD k=4 by=STREAK")
            lines.append("REPORT")
            lines.append("REGISTER id=%s mode=NOTE level=1 seed=1" % eid)
            lines.append("ROLLBACK n=1")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


CASES = [
    ("01_smoke_basic", "smoke", case_smoke_basic(),
     "Register two exercises and answer once each, then inspect and report."),
    ("02_smoke_workflow", "smoke", case_smoke_workflow(),
     "Two-exercise workflow with a rollback step and a leaderboard query."),
    ("03_func_register_inspect", "functional", case_register_inspect(),
     "Registration across level/seed extremes followed by per-entity inspection."),
    ("04_func_answer_scoring", "functional", case_answer_scoring(),
     "Scoring branch coverage: hits, misses and accuracy basis-point rollups."),
    ("05_func_level_promotion", "functional", case_level_promotion(),
     "Streak gate promotion from level 1 upward, including the capped level."),
    ("06_func_filter_modes", "functional", case_filter_modes(),
     "Mode predicates, inclusive level windows and an inverted window."),
    ("07_func_leaderboard_tiebreak", "functional", case_leaderboard_tiebreak(),
     "Multi-key ranking: metric desc, accuracy desc, attempts desc, id asc."),
    ("08_func_rollback_chain", "functional", case_rollback_chain(),
     "Chained rollbacks across answers and exercise creation records."),
    ("09_func_report_stats", "functional", case_report_stats(),
     "Mean, even-count median and p90 latency rollups before and after rollback."),
    ("10_func_cross_command_state", "functional", case_cross_command(),
     "Interleaved answers, filters, leaderboards, rollback and report state."),
    ("11_edge_empty", "boundary", case_empty(),
     "Blank lines, empty registry queries and an empty-journal rollback."),
    ("12_edge_thresholds", "boundary", case_thresholds(),
     "Exact bounds: value 1/12, latency 0/60000, streak gate at 2 and 3."),
    ("13_edge_zero_neg_extremes", "boundary", case_extremes(),
     "Zero and negative arguments plus out-of-range numeric sweeps."),
    ("14_edge_single_and_ties", "boundary", case_single_ties(),
     "Single entity, top-K larger than the registry and a no-match filter."),
    ("15_cf_early_exits", "control_flow", case_early_exit(),
     "EXIT short-circuits the loop; trailing commands must never run."),
    ("16_cf_loop_continue_break", "control_flow", case_loop_continue(),
     "Blank lines and malformed lines continue the loop; QUIT breaks it."),
    ("17_err_syntax_args", "error_handling", case_err_syntax(),
     "Malformed tokens, duplicates, bad modes, ids and arity errors."),
    ("18_err_domain_recovery", "error_handling", case_err_recovery(),
     "Unknown ids and over-deep rollbacks followed by valid recovery."),
    ("19_stress_scale", "stress", case_stress_scale(),
     "Forty registered exercises with 480 scored answers and periodic queries."),
    ("20_stress_adversarial_churn", "stress", case_churn(),
     "Interleaved create/answer/rollback/query cycles over 26 churn blocks."),
]


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {"schema_version": "2.0", "task_id": "p318_music_note_trainer",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for cid, tag, lines, description in CASES:
        body = "\n".join(lines) + "\n"
        with open(os.path.join(CASE_DIR, cid + ".in"), "w", encoding="utf-8") as handle:
            handle.write(body)
        manifest["cases"].append({
            "id": cid, "tag": tag, "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid, "expected_exit_code": 0,
            "timeout_ms": 2000, "description": description})
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
