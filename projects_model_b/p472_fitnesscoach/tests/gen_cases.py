"""Deterministic case generator for the FitnessCoach protocol (seed 7777)."""
import json
import os
import random

BASE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASE_DIR = os.path.join(BASE, "tests", "cases")
MANIFEST = os.path.join(BASE, "tests", "manifest.json")

MUSCLES = ("CHEST", "BACK", "LEGS", "CORE", "ARMS", "CARDIO")
GOALS = ("STRENGTH", "FATLOSS", "ENDURANCE", "MOBILITY")
ALL_EQUIPS = ("NONE", "DB", "BAR", "MACH", "CARDIO")

EXERCISES = [
    ("e1", "bench", "CHEST", 1, "DB", 30),
    ("e2", "press", "CHEST", 2, "BAR", 45),
    ("e3", "row", "BACK", 1, "NONE", 20),
    ("e4", "pulldown", "BACK", 3, "MACH", 50),
    ("e5", "squat", "LEGS", 1, "NONE", 25),
    ("e6", "deadlift", "LEGS", 2, "BAR", 40),
    ("e7", "plank", "CORE", 1, "NONE", 15),
    ("e8", "crunch", "CORE", 2, "DB", 25),
    ("e9", "run", "CARDIO", 1, "NONE", 35),
    ("e10", "curl", "ARMS", 1, "DB", 20),
    ("e11", "raise", "ARMS", 3, "BAR", 35),
    ("e12", "bike", "CARDIO", 3, "MACH", 40),
]

CLIENTS = [
    ("u1", "STRENGTH", 3, "DB", 45),
    ("u2", "FATLOSS", 2, "ANY", 30),
    ("u3", "ENDURANCE", 1, "NONE", 60),
    ("u4", "MOBILITY", 2, "DB", 40),
    ("u5", "STRENGTH", 5, "BAR", 90),
]

CASES = []


def ex_line(item):
    return ("ADDEX id=%s name=%s muscle=%s level=%d equip=%s dur=%d" % item)


def user_line(item):
    return ("REGISTER id=%s goal=%s level=%d equip=%s minutes=%d" % item)


def emit(cid, tag, desc, lines):
    path = os.path.join(CASE_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES.append({"id": cid, "tag": tag,
                  "in_file": "cases/%s.in" % cid, "out_file": "cases/%s.out" % cid,
                  "expected_exit_code": 0, "timeout_ms": 2000, "description": desc})


def stress_scale(rng):
    lines = [ex_line(item) for item in EXERCISES]
    for i in range(28):
        lines.append("ADDEX id=x%d name=move%d muscle=%s level=%d equip=%s dur=%d"
                     % (i, i, MUSCLES[i % 6], i % 5 + 1, ALL_EQUIPS[i % 5], 5 + (i * 7) % 86))
    for i in range(20):
        lines.append("REGISTER id=c%d goal=%s level=5 equip=ANY minutes=%d"
                     % (i, GOALS[i % 4], 15 + (i * 5) % 106))
    ids = [item[0] for item in EXERCISES] + ["x%d" % i for i in range(28)]
    for _ in range(420):
        lines.append("LOG id=c%d ex=%s reps=%d load=%d" % (
            rng.randrange(20), rng.choice(ids), rng.randint(1, 50), rng.randint(0, 500)))
    for _ in range(36):
        lines.append("PLAN id=c%d weeks=%d days=%d" % (
            rng.randrange(20), rng.randint(1, 4), rng.randint(1, 5)))
    for _ in range(40):
        lines.append("SEARCH muscle=%s level=%d" % (MUSCLES[rng.randrange(6)], rng.randint(1, 5)))
    for _ in range(20):
        lines.append("REPORT id=c%d" % rng.randrange(20))
    for _ in range(15):
        lines.append("BOARD n=%d" % rng.randint(1, 20))
    for _ in range(10):
        lines.append("ROLLBACK")
    lines.append("EXIT")
    return lines


def stress_churn(rng):
    lines = [ex_line(item) for item in EXERCISES[:10]]
    for i in range(6):
        lines.append("REGISTER id=k%d goal=%s level=5 equip=ANY minutes=%d"
                     % (i, GOALS[i % 4], 20 + i * 10))
    ids = [item[0] for item in EXERCISES[:10]]
    for i in range(180):
        mode = rng.randrange(8)
        if mode == 0:
            ident = "n%d" % i
            lines.append("ADDEX id=%s name=n%d muscle=%s level=%d equip=%s dur=%d"
                         % (ident, i, MUSCLES[i % 6], i % 5 + 1, ALL_EQUIPS[i % 5], 10 + (i * 3) % 80))
            ids.append(ident)
        elif mode <= 3:
            lines.append("LOG id=k%d ex=%s reps=%d load=%d" % (
                rng.randrange(6), rng.choice(ids), rng.randint(1, 50), rng.randint(0, 500)))
        elif mode == 4:
            victim = rng.choice(ids)
            lines.append("REMOVEEX id=%s" % victim)
            ids.remove(victim)
        elif mode == 5:
            lines.append("PLAN id=k%d weeks=%d days=%d" % (
                rng.randrange(6), rng.randint(1, 3), rng.randint(1, 4)))
        elif mode == 6:
            lines.append("ROLLBACK")
        else:
            lines.append("REPORT id=k%d" % rng.randrange(6))
        if i % 9 == 0:
            lines.append("SEARCH muscle=%s" % MUSCLES[rng.randrange(6)])
        if i % 11 == 0:
            lines.append("BOARD n=%d" % rng.randint(1, 6))
    lines.extend(["BOARD n=6", "REPORT id=k0", "SEARCH maxdur=90", "ROLLBACK", "EXIT"])
    return lines


def build_cases():
    lib = [ex_line(item) for item in EXERCISES]
    emit("01_smoke_basic", "smoke", "Library setup, one client, short plan, log and report",
         lib[:1] + lib[6:7] + lib[8:9] + [user_line(CLIENTS[0]),
         "PLAN id=u1 weeks=1 days=2", "LOG id=u1 ex=e1 reps=10 load=20",
         "REPORT id=u1", "BOARD n=3", "SEARCH muscle=CHEST", "EXIT"])
    emit("02_smoke_workflow", "smoke", "End-to-end coaching workflow with rollback",
         lib + [user_line(CLIENTS[0]), user_line(CLIENTS[1]),
         "PLAN id=u1 weeks=1 days=3", "PLAN id=u2 weeks=1 days=2",
         "LOG id=u1 ex=e1 reps=8 load=40", "LOG id=u2 ex=e9 reps=20 load=5",
         "REPORT id=u1", "REPORT id=u2", "BOARD n=5", "ROLLBACK", "REPORT id=u2", "EXIT"])
    emit("03_func_register_add", "functional", "Registration plus duplicate detection and search",
         lib[:8] + [user_line(CLIENTS[0]), user_line(CLIENTS[1]), user_line(CLIENTS[2]),
         user_line(CLIENTS[0]), "ADDEX id=e1 name=dup muscle=CHEST level=1 equip=DB dur=30",
         "SEARCH muscle=CHEST", "BOARD n=20", "EXIT"])
    emit("04_func_library_remove", "functional", "Removal, dependent log failure and restore",
         lib + [user_line(CLIENTS[0]), "REMOVEEX id=e2", "SEARCH muscle=CHEST",
         "REMOVEEX id=e2", "LOG id=u1 ex=e2 reps=10 load=20", "ROLLBACK",
         "SEARCH muscle=CHEST", "REMOVEEX id=e12", "SEARCH equip=MACH", "EXIT"])
    emit("05_func_plan_cycles", "functional", "Goal focus cycling across weeks and days",
         lib + [user_line(CLIENTS[0]), user_line(CLIENTS[1]), user_line(CLIENTS[3]),
         "PLAN id=u1 weeks=2 days=3", "PLAN id=u2 weeks=1 days=4",
         "PLAN id=u4 weeks=2 days=2", "PLAN id=nobody weeks=1 days=1",
         "PLAN id=u1 weeks=0 days=2", "EXIT"])
    emit("06_func_log_rollup", "functional", "Volume accumulation and report statistics",
         lib[:1] + lib[2:3] + lib[4:5] + lib[6:7] + lib[8:9] + [user_line(CLIENTS[2]),
         "LOG id=u3 ex=e1 reps=10 load=10", "LOG id=u3 ex=e3 reps=20 load=10",
         "LOG id=u3 ex=e5 reps=15 load=20", "LOG id=u3 ex=e7 reps=20 load=20",
         "LOG id=u3 ex=e9 reps=10 load=50", "REPORT id=u3",
         "LOG id=u3 ex=e9 reps=1 load=0", "REPORT id=u3", "BOARD n=2", "EXIT"])
    emit("07_func_rollback_chain", "functional", "Nested snapshots unwound one step at a time",
         lib[:6] + [user_line(CLIENTS[0]), "LOG id=u1 ex=e1 reps=10 load=30",
         "PLAN id=u1 weeks=2 days=2", "ROLLBACK", "ROLLBACK", "ROLLBACK",
         "REPORT id=u1", "ROLLBACK", "ROLLBACK", "ADDEX id=e1 name=again muscle=CHEST level=1 equip=DB dur=30",
         "REPORT id=u1", "EXIT"])
    emit("08_func_search_filters", "functional", "Every predicate branch and combined filter",
         lib + ["SEARCH", "SEARCH muscle=LEGS", "SEARCH level=3", "SEARCH equip=BAR",
         "SEARCH maxdur=20", "SEARCH muscle=CORE maxdur=20", "SEARCH equip=DB level=2",
         "SEARCH muscle=ANY equip=MACH", "SEARCH maxdur=5", "SEARCH maxdur=200",
         "SEARCH muscle=ARMS equip=DB maxdur=25 level=1", "EXIT"])
    emit("09_func_board_ties", "functional", "Multi-key leaderboard ties and goal filter",
         lib[:1] + [user_line(("a1", "STRENGTH", 1, "DB", 30)),
         user_line(("a2", "STRENGTH", 1, "DB", 30)),
         user_line(("a3", "STRENGTH", 1, "DB", 30)),
         user_line(("a4", "FATLOSS", 1, "DB", 30)),
         "LOG id=a1 ex=e1 reps=10 load=10", "LOG id=a1 ex=e1 reps=20 load=10",
         "LOG id=a2 ex=e1 reps=15 load=20", "LOG id=a3 ex=e1 reps=5 load=20",
         "LOG id=a3 ex=e1 reps=10 load=10", "LOG id=a3 ex=e1 reps=10 load=10",
         "LOG id=a4 ex=e1 reps=5 load=20", "LOG id=a4 ex=e1 reps=10 load=10",
         "LOG id=a4 ex=e1 reps=10 load=10", "BOARD n=3", "BOARD n=20",
         "BOARD n=10 goal=FATLOSS", "BOARD n=1 goal=MOBILITY", "EXIT"])
    emit("10_func_cross_state", "functional", "Plan invalidated by removal then restored by rollback",
         lib[:3] + [user_line(CLIENTS[0]), "LOG id=u1 ex=e1 reps=10 load=10",
         "REMOVEEX id=e1", "PLAN id=u1 weeks=1 days=2", "REPORT id=u1",
         "ROLLBACK", "REPORT id=u1", "ROLLBACK", "SEARCH muscle=CHEST",
         "LOG id=u1 ex=e1 reps=5 load=20", "REPORT id=u1", "EXIT"])
    emit("11_func_equip_matrix", "functional", "Equipment compatibility matrix across clients",
         [ex_line(("n1", "pushup", "CHEST", 1, "NONE", 20)),
          ex_line(("d1", "fly", "CHEST", 2, "DB", 30)),
          ex_line(("b1", "bench", "CHEST", 3, "BAR", 45)),
          ex_line(("m1", "machine", "BACK", 4, "MACH", 50)),
          ex_line(("c1", "sprint", "CARDIO", 5, "CARDIO", 60)),
          user_line(("n1x", "STRENGTH", 2, "NONE", 30)),
          user_line(("d1x", "STRENGTH", 2, "DB", 30)),
          user_line(("ax", "STRENGTH", 2, "ANY", 30)),
          user_line(("mx", "STRENGTH", 2, "MACH", 30)),
          "PLAN id=n1x weeks=1 days=2", "PLAN id=d1x weeks=1 days=2",
          "PLAN id=ax weeks=1 days=2", "PLAN id=mx weeks=1 days=2",
          "LOG id=mx ex=m1 reps=10 load=10", "LOG id=mx ex=c1 reps=10 load=10",
          "REPORT id=mx", "EXIT"])
    emit("12_edge_empty", "boundary", "Blank lines only, then a clean exit",
         ["", "   ", "\t", "", "EXIT", "REPORT id=ghost"])
    emit("13_edge_thresholds", "boundary", "Exact lower and upper bounds plus out-of-range sweeps",
         ["ADDEX id=b1 name=minmove muscle=CORE level=1 equip=NONE dur=5",
          "ADDEX id=b2 name=maxmove muscle=LEGS level=5 equip=BAR dur=90",
          "REGISTER id=t1 goal=MOBILITY level=1 equip=NONE minutes=15",
          "REGISTER id=t2 goal=STRENGTH level=5 equip=BAR minutes=120",
          "PLAN id=t1 weeks=1 days=1", "PLAN id=t2 weeks=4 days=5",
          "LOG id=t2 ex=b2 reps=50 load=500", "LOG id=t1 ex=b1 reps=1 load=0",
          "BOARD n=1", "BOARD n=20", "SEARCH maxdur=0", "SEARCH maxdur=200",
          "SEARCH level=1", "SEARCH level=5",
          "REGISTER id=t3 goal=STRENGTH level=0 equip=NONE minutes=15",
          "REGISTER id=t4 goal=STRENGTH level=6 equip=NONE minutes=15",
          "REGISTER id=t5 goal=STRENGTH level=1 equip=NONE minutes=14",
          "REGISTER id=t6 goal=STRENGTH level=1 equip=NONE minutes=121",
          "ADDEX id=b3 name=short muscle=CORE level=1 equip=NONE dur=4",
          "ADDEX id=b3 name=long muscle=CORE level=1 equip=NONE dur=91",
          "LOG id=t1 ex=b1 reps=0 load=10", "LOG id=t1 ex=b1 reps=51 load=10",
          "LOG id=t1 ex=b1 reps=10 load=501", "PLAN id=t1 weeks=0 days=1",
          "PLAN id=t1 weeks=1 days=6", "BOARD n=0", "BOARD n=21",
          "REPORT id=t2", "EXIT"])
    emit("14_edge_zero_neg_extremes", "boundary", "Zero volume, empty aggregates, negatives and overflow tokens",
         ["ADDEX id=z1 name=zero muscle=CARDIO level=1 equip=NONE dur=5",
          "REGISTER id=c1 goal=FATLOSS level=1 equip=NONE minutes=15",
          "LOG id=c1 ex=z1 reps=50 load=0", "LOG id=c1 ex=z1 reps=0 load=10",
          "REPORT id=c1", "BOARD n=5", "SEARCH muscle=CARDIO",
          "REGISTER id=c2 goal=FATLOSS level=-1 equip=NONE minutes=15",
          "REGISTER id=c3 goal=FATLOSS level=1 equip=NONE minutes=-5",
          "LOG id=c1 ex=z1 reps=-2 load=10", "LOG id=c1 ex=z1 reps=2 load=-10",
          "REGISTER id=c4 goal=FATLOSS level=999999999999 equip=NONE minutes=15",
          "REGISTER id=c5 goal=FATLOSS level=999999999 equip=NONE minutes=15",
          "SEARCH maxdur=-1", "SEARCH level=00",
          "REPORT id=c1", "EXIT"])
    emit("15_edge_single_and_ties", "boundary", "Singleton library and identical client totals",
         [ex_line(("only", "solo", "ARMS", 1, "NONE", 10)),
          user_line(("a1", "STRENGTH", 1, "NONE", 30)),
          user_line(("b1", "STRENGTH", 1, "NONE", 30)),
          user_line(("c1", "STRENGTH", 1, "NONE", 30)),
          "PLAN id=a1 weeks=1 days=2", "PLAN id=b1 weeks=1 days=1",
          "LOG id=a1 ex=only reps=10 load=10", "LOG id=b1 ex=only reps=10 load=10",
          "LOG id=c1 ex=only reps=10 load=10", "BOARD n=3", "BOARD n=2 goal=STRENGTH",
          "REPORT id=b1", "EXIT"])
    emit("16_cf_early_exits", "control_flow", "EXIT short-circuits the stream; trailing lines ignored",
         [ex_line(EXERCISES[0]), user_line(CLIENTS[0]), "REPORT id=u1",
          "", "EXIT", "ADDEX id=late name=late muscle=CORE level=1 equip=NONE dur=10",
          "REPORT id=u1"])
    emit("17_cf_guard_alternation", "control_flow", "Alternating guard failures and accepted commands",
         [user_line(("g1", "STRENGTH", 2, "DB", 30)), "REGISTER id=g1 goal=STRENGTH level=2 equip=DB minutes=30",
          "NOPE", "REPORT id=g1", "ADDEX id=g2 name=push muscle=CHEST level=1 equip=DB dur=20",
          "ADDEX id=g2 name=push muscle=CHEST level=6 equip=DB dur=20",
          "LOG id=g1 ex=g2 reps=10 load=20", "LOG id=g1 ex=g2 reps=10 load=20",
          "SEARCH muscle=CHEST", "ROLLBACK", "REPORT id=g1", "ROLLBACK", "REPORT id=g1",
          "EXIT"])
    emit("18_err_syntax_args", "error_handling", "Malformed tokens, keys, arity and unknown commands",
         ["REGISTER id", "REGISTER id=u1 id=u2", "ADDEX foo=1", "REGISTER",
          "=uturn", "REGISTER id=u1=x", "REGISTER id=", "register id=u1",
          "SEARCH muscle=CHEST level=1 extra=2", "FLUSH now=1",
          "ADDEX id=a1 name=ok muscle=CHEST level=1 equip=DB dur=20",
          "ADDEX id=a1 name=ok muscle=CHEST level=1 equip=DB dur=20",
          "REPORT id=a1", "QUIT"])
    emit("19_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands",
         [ex_line(EXERCISES[0]), user_line(CLIENTS[0]),
          "REGISTER id=u1 goal=STRENGTH level=3 equip=DB minutes=45",
          "ADDEX id=e1 name=bench muscle=CHEST level=1 equip=DB dur=30",
          "REPORT id=ghost", "LOG id=u1 ex=e2 reps=10 load=10",
          "LOG id=ghost ex=e1 reps=10 load=10",
          "ADDEX id=e2 name=press muscle=CHEST level=4 equip=BAR dur=45",
          "LOG id=u1 ex=e2 reps=10 load=10",
          "ROLLBACK", "LOG id=u1 ex=e2 reps=10 load=10", "REPORT id=u1",
          "BOARD n=2", "EXIT"])
    emit("20_err_type_ranges", "error_handling", "Numeric type and range rejections with recovery",
         [ex_line(EXERCISES[0]), user_line(CLIENTS[0]),
          "LOG id=u1 ex=e1 reps=ten load=10", "LOG id=u1 ex=e1 reps=1.5 load=10",
          "LOG id=u1 ex=e1 reps=+2 load=10", "LOG id=u1 ex=e1 reps= 2 load=10",
          "LOG id=u1 ex=e1 reps=10 load=500",
          "REGISTER id=u2 goal=FATLOSS level=2 equip=ANY minutes=30",
          "LOG id=u2 ex=e1 reps=10 load=50", "REPORT id=u2",
          "BOARD n=10", "ROLLBACK", "REPORT id=u2", "EXIT"])
    emit("21_stress_scale", "stress", "Seven hundred mixed commands over 40 exercises and 20 clients",
         stress_scale(random.Random(7777)))
    emit("22_stress_adversarial_churn", "stress", "Interleaved add/log/remove/plan/rollback churn",
         stress_churn(random.Random(7777)))


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    build_cases()
    manifest = {"schema_version": "2.0", "task_id": "p472_fitnesscoach",
                "default_timeout_ms": 2000, "float_tol": None, "cases": CASES}
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
