"""Deterministic generator for the Racing Challenge semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
CASE_DIR = os.path.join(HERE, "cases")
TASK_ID = "p061_racing_challenge"
VEHICLES = ("bolt", "comet", "titan", "viper")
TRACKS = ("city", "desert", "alpine", "coast")

CASES = []


def add_case(cid, tag, description, lines):
    CASES.append({
        "id": cid,
        "tag": tag,
        "description": description,
        "lines": lines,
    })


def build_basic():
    add_case("01_smoke_basic", "smoke",
             "Single driver happy path across add, boost, run, query, rank.",
             ["INIT city 3", "ADD lea bolt 50 50", "QUERY lea", "RUN lea",
              "QUERY lea", "RANK", "STATS", "QUIT"])
    add_case("02_smoke_workflow", "smoke",
             "Two drivers, boost caps, ranking and a two-step undo walk.",
             ["INIT alpine 6", "ADD nova viper 72 64", "BOOST nova 30",
              "RUN nova", "ADD ghost titan 48 55", "BOOST ghost 100",
              "RUN ghost", "QUERY nova", "RANK 2", "STATS", "UNDO",
              "QUERY ghost", "UNDO", "RUN nova"])


def build_functional():
    add_case("03_func_init_add_query", "functional",
             "INIT resets the garage; repeated ADD and QUERY inspect state.",
             ["INIT coast 4", "ADD a1 comet 0 100", "ADD a2 comet 100 0",
              "QUERY a1", "QUERY a2", "INIT city 2", "QUERY a1",
              "ADD b1 bolt 40 40", "RANK", "STATS"])
    add_case("04_func_tune_boost_caps", "functional",
             "BOOST clamps at vehicle capacity and TUNE rewrites setup.",
             ["INIT desert 5", "ADD t titan 30 30", "BOOST t 100",
              "BOOST t 100", "QUERY t", "BOOST t 5", "QUERY t",
              "TUNE t 100 0", "QUERY t", "BOOST nope 5", "TUNE t 0 100",
              "QUERY t"])
    add_case("05_func_run_best_tracking", "functional",
             "Repeated runs keep best total, best lap and cumulative clean laps.",
             ["INIT alpine 8", "ADD r comet 80 90", "RUN r", "RUN r", "RUN r",
              "QUERY r", "RANK", "ADD s viper 100 100", "BOOST s 70",
              "RUN s", "RUN s", "QUERY s", "RANK", "STATS"])
    add_case("06_func_rank_order_limits", "functional",
             "Rank ordering with limit clipping and invalid limit guards.",
             ["INIT city 6", "ADD zz viper 90 80", "ADD aa bolt 45 40",
              "ADD mm comet 70 60", "BOOST zz 70", "BOOST aa 40", "RUN zz",
              "RUN aa", "RUN mm", "ADD bb titan 20 10", "RUN bb", "RANK 3",
              "RANK 64", "RANK 1", "RANK 0", "RANK 65", "RANK"])
    add_case("07_func_undo_stack", "functional",
             "UNDO unwinds ADD, BOOST, RUN and TUNE in exact reverse order.",
             ["INIT city 5", "ADD u1 bolt 50 50", "UNDO", "QUERY u1",
              "ADD u1 bolt 50 50", "BOOST u1 25", "QUERY u1", "UNDO",
              "QUERY u1", "RUN u1", "QUERY u1", "UNDO", "QUERY u1",
              "TUNE u1 90 90", "UNDO", "QUERY u1"])
    add_case("08_func_drop_readd", "functional",
             "DROP removes from rank and stats; re-adding restarts the record.",
             ["INIT desert 4", "ADD d1 viper 60 60", "RUN d1", "ADD d2 comet 40 40",
              "RUN d2", "DROP d1", "QUERY d1", "RANK", "STATS",
              "ADD d1 bolt 70 70", "QUERY d1", "RUN d1", "RANK", "DROP d2",
              "DROP d2"])
    add_case("09_func_cross_command_state", "functional",
             "INIT clears undo history; earlier snapshots cannot resurrect drivers.",
             ["INIT city 3", "ADD k1 bolt 10 10", "UNDO", "INIT alpine 2",
              "UNDO", "UNDO", "QUERY k1", "ADD k2 comet 20 20", "RUN k2",
              "INIT coast 1", "STATS", "UNDO", "QUERY k2"])
    add_case("10_func_stats_even_median", "functional",
             "STATS over four completed drivers exercises the even median branch.",
             ["INIT city 7", "ADD q1 bolt 60 60", "ADD q2 comet 70 70",
              "ADD q3 titan 50 50", "ADD q4 viper 80 80", "BOOST q1 40",
              "BOOST q2 60", "BOOST q3 30", "BOOST q4 70", "RUN q1",
              "RUN q2", "RUN q3", "RUN q4", "STATS", "RANK"])


def build_boundary():
    add_case("11_edge_empty", "boundary",
             "Blank and whitespace-only input produces no output.",
             ["   ", "", "\t", "  \t  "])
    add_case("12_edge_thresholds", "boundary",
             "Minimum/maximum laps, skill, consistency and boost values.",
             ["INIT city 1", "ADD e1 bolt 0 0", "BOOST e1 1", "RUN e1",
              "QUERY e1", "INIT alpine 50", "ADD e2 viper 100 100",
              "BOOST e2 100", "RUN e2", "QUERY e2", "ADD e3 titan 100 0",
              "ADD e4 comet 0 100", "RUN e3", "RUN e4", "STATS", "RANK 64"])
    add_case("13_edge_zero_neg_extremes", "boundary",
             "Out-of-range zero/negative/huge integers are rejected without a crash.",
             ["INIT city 0", "INIT city 51", "INIT city -1", "INIT city +3",
              "ADD x1 bolt 0 0", "ADD x2 bolt -1 50", "ADD x3 bolt 50 101",
              "ADD x4 bolt 101 50", "BOOST x1 0", "BOOST x1 -5",
              "BOOST x1 +40", "QUERY x1", "RUN x1", "RANK -1",
              "RANK 999999999999", "RANK 0", "STATS"])
    add_case("14_edge_single_and_ties", "boundary",
             "One and two-driver fields exercise min/median edge sizes.",
             ["INIT coast 2", "ADD solo comet 100 100", "RUN solo", "RANK",
              "RANK 1", "STATS", "QUERY solo", "ADD solo2 comet 100 100",
              "RUN solo2", "RANK 2", "STATS"])


def build_control_flow():
    add_case("15_cf_early_exits", "control_flow",
             "QUIT terminates the stream immediately; trailing commands are dropped.",
             ["INIT city 5", "ADD q bolt 50 50", "RUN q", "QUIT",
              "ADD q comet 10 10", "RUN q"])
    add_case("16_cf_loop_continue_break", "control_flow",
             "Invalid lines are skipped by the loop while valid lines keep mutating.",
             ["INIT city 4", "", "NOPE", "ADD a bolt 10 10", "BADCMD x",
              "QUERY a", "QUERY", "QUERY a extra", "BOOST a 10", "BOOST a",
              "BOOST", "RUN a", "RUN a extra", "UNDO", "UNDO", "STATS",
              "QUIT", "TUNE a 20 20"])


def build_errors():
    add_case("17_err_syntax_args", "error_handling",
             "Every command rejects wrong arity, then a valid session recovers.",
             ["INIT", "INIT city", "ADD", "ADD a", "ADD a bolt 1",
              "ADD a bolt 1 2 3", "TUNE", "TUNE a", "TUNE a 1", "BOOST",
              "BOOST a", "RUN", "RUN a b", "DROP", "DROP a b", "QUERY",
              "RANK 1 2", "STATS extra", "UNDO extra", "INIT city 3",
              "ADD a bolt 50 50", "QUERY a"])
    add_case("18_err_domain_recovery", "error_handling",
             "Bad tracks, ids, vehicles, numbers, duplicates and missing ids recover.",
             ["INIT moon 3", "INIT city 1", "ADD a! bolt 1 1",
              "ADD a rocket 1 1", "ADD a bolt 1.5 1", "ADD a bolt 1 -1",
              "ADD a bolt 50 50", "ADD a comet 20 20", "ADD b titan 20 20",
              "BOOST a 0", "BOOST a 101", "BOOST ghost 5", "TUNE ghost 1 1",
              "RUN ghost", "DROP ghost", "QUERY ghost", "RANK 0",
              "UNDO", "ADD c comet 20 20", "RUN c", "QUERY c", "STATS"])


def build_stress():
    rng = random.Random(2026)
    lines = ["INIT desert 20"]
    ids = []
    for i in range(12):
        did = "d%02d" % i
        lines.append("ADD %s %s %d %d" % (did, VEHICLES[i % 4],
                                          rng.randrange(0, 101),
                                          rng.randrange(0, 101)))
        ids.append(did)
    for _ in range(560):
        op = rng.randrange(0, 6)
        did = ids[rng.randrange(len(ids))]
        if op == 0:
            lines.append("BOOST %s %d" % (did, rng.randrange(1, 101)))
        elif op == 1:
            lines.append("TUNE %s %d %d" % (did, rng.randrange(0, 101),
                                            rng.randrange(0, 101)))
        elif op == 2:
            lines.append("RUN %s" % did)
        elif op == 3:
            lines.append("QUERY %s" % did)
        elif op == 4:
            lines.append("RANK %d" % rng.randrange(1, 17))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    add_case("19_stress_scale", "stress",
             "574 deterministic commands over a twelve-driver field.", lines)

    rng = random.Random(2026)
    lines = ["INIT coast 15"]
    field = ["c00", "c01", "c02"]
    for did in field:
        lines.append("ADD %s %s %d %d" % (did, VEHICLES[rng.randrange(4)],
                                          rng.randrange(0, 101),
                                          rng.randrange(0, 101)))
    next_id = 3
    for _ in range(600):
        if len(field) == 0:
            did = "rc%02d" % next_id
            next_id += 1
            lines.append("ADD %s bolt 50 50" % did)
            field.append(did)
            continue
        op = rng.randrange(0, 8)
        if op == 1 and len(field) < 2:
            op = 6
        if op == 0 and next_id < 24:
            did = "c%02d" % next_id
            next_id += 1
            if did not in field and len(field) < 16:
                lines.append("ADD %s %s %d %d" % (
                    did, VEHICLES[rng.randrange(4)],
                    rng.randrange(0, 101), rng.randrange(0, 101)))
                field.append(did)
            else:
                lines.append("RANK %d" % rng.randrange(1, 9))
        elif op == 1:
            did = field[rng.randrange(len(field))]
            lines.append("DROP %s" % did)
            if did in field:
                field.remove(did)
        elif op == 2:
            lines.append("UNDO")
        elif op == 3:
            did = field[rng.randrange(len(field))]
            lines.append("RUN %s" % did)
        elif op == 4:
            did = field[rng.randrange(len(field))]
            lines.append("BOOST %s %d" % (did, rng.randrange(1, 101)))
        elif op == 5:
            did = field[rng.randrange(len(field))]
            lines.append("TUNE %s %d %d" % (did, rng.randrange(0, 101),
                                            rng.randrange(0, 101)))
        elif op == 6:
            did = field[rng.randrange(len(field))]
            lines.append("QUERY %s" % did)
        else:
            lines.append("RANK %d" % rng.randrange(1, 9))
    lines.append("STATS")
    add_case("20_stress_adversarial_churn", "stress",
             "600 interleaved add/drop/undo/run/boost/tune/query operations.", lines)


def write_cases():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    entries = []
    for case in CASES:
        cid = case["id"]
        in_path = os.path.join(CASE_DIR, cid + ".in")
        text = "\n".join(case["lines"])
        if len(text) > 0:
            text = text + "\n"
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append({
            "id": cid,
            "tag": case["tag"],
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    out_path = os.path.join(HERE, "manifest.json")
    with open(out_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(entries))


build_basic()
build_functional()
build_boundary()
build_control_flow()
build_errors()
build_stress()
write_cases()
