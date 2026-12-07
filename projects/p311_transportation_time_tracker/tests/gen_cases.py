import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
MODES = ("walk", "bike", "drive", "transit")
rng = random.Random(2026)


def add(rid, mode, dist, start, traffic):
    return "ADD %s %s %d %d %d" % (rid, mode, dist, start, traffic)


def case(cid, tag, desc, lines, timeout=2000):
    return {
        "id": cid,
        "tag": tag,
        "description": desc,
        "timeout_ms": timeout,
        "lines": lines,
    }


def smoke_basic():
    return [
        add("w1", "walk", 4000, 480, 20),
        add("b1", "bike", 12000, 500, 35),
        add("d1", "drive", 24000, 510, 60),
        add("t1", "transit", 9000, 520, 40),
        "RANK ALL 0",
        "STATS ALL",
        "STATS drive",
        "QUIT",
    ]


def smoke_workflow():
    return [
        add("c1", "drive", 15000, 600, 30),
        add("c2", "bike", 8000, 600, 10),
        "DONE c1 40",
        "UPD c2 16000 20",
        "RANK ALL 1",
        "DEL c2",
        "UNDO",
        "STATS ALL",
        "QUIT",
    ]


def func_estimates():
    lines = []
    dists = (6000, 1000, 100000)
    for mi, mode in enumerate(MODES):
        for di, dist in enumerate(dists):
            for ti, traffic in enumerate((0, 50, 100)):
                start = 0 if ti == 0 else (700 if ti == 1 else 1439)
                rid = "m%d%d%d" % (mi, di, ti)
                lines.append(add(rid, mode, dist, start, traffic))
    lines.append("RANK ALL 0")
    lines.append("STATS ALL")
    lines.append("STATS transit")
    lines.append("QUIT")
    return lines


def func_update():
    lines = [
        add("a1", "drive", 15000, 600, 10),
        add("a2", "walk", 4000, 300, 0),
        add("a3", "transit", 9000, 420, 55),
        add("a4", "bike", 8000, 610, 90),
        "DONE a1 18",
        "DONE a3 30",
        "STATS ALL",
        "UPD a1 30000 90",
        "UPD a2 12000 0",
        "UPD a3 9000 0",
        "RANK ALL 0",
        "STATS ALL",
        "DONE a1 25",
        "STATS ALL",
        "QUIT",
    ]
    return lines


def func_delete():
    lines = [
        add("d1", "walk", 800, 100, 0),
        add("d2", "bike", 5000, 200, 30),
        add("d3", "drive", 12000, 300, 45),
        add("d4", "transit", 7000, 400, 20),
        add("d5", "walk", 2000, 500, 0),
        "DEL d2",
        "DEL d4",
        "RANK ALL 0",
        "DEL d2",
        add("d2", "bike", 9000, 210, 40),
        add("d4", "transit", 7000, 400, 20),
        "RANK bike 0",
        "STATS ALL",
        "QUIT",
    ]
    return lines


def func_done():
    lines = [
        add("p1", "walk", 400, 0, 0),
        add("p2", "drive", 600, 60, 0),
        add("p3", "bike", 250, 120, 0),
        add("p4", "transit", 400, 180, 0),
        "DONE p1 3",
        "DONE p1 7",
        "DONE p2 1",
        "DONE p3 1",
        "DONE p4 14",
        "STATS ALL",
        "RANK ALL 0",
        "QUIT",
    ]
    return lines


def func_undo_chain():
    lines = [
        add("u1", "walk", 1600, 0, 0),
        add("u2", "bike", 4000, 100, 25),
        "DONE u1 21",
        "UPD u2 8000 75",
        "DEL u1",
        add("u3", "drive", 3000, 700, 10),
        "UPD u3 6000 80",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS ALL",
        "RANK ALL 0",
        "UNDO",
        "UNDO",
        "QUIT",
    ]
    return lines


def func_rank_ties():
    lines = [
        add("b", "walk", 80, 0, 0),
        add("a", "walk", 80, 30, 0),
        add("c", "walk", 80, 60, 0),
        add("z9", "walk", 160, 90, 0),
        "RANK ALL 2",
        "RANK ALL 0",
        "RANK walk 1",
        "RANK bike 5",
        "QUIT",
    ]
    return lines


def func_stats():
    lines = [
        add("s1", "walk", 800, 0, 0),
        add("s2", "walk", 1600, 60, 0),
        add("s3", "bike", 5000, 120, 40),
        add("s4", "drive", 6000, 300, 60),
        add("s5", "transit", 4000, 480, 20),
        add("s6", "drive", 1800, 600, 100),
        add("s7", "bike", 750, 720, 0),
        "DONE s1 10",
        "DONE s2 25",
        "DONE s3 22",
        "DONE s4 50",
        "DONE s6 15",
        "DONE s7 3",
        "STATS ALL",
        "STATS walk",
        "STATS transit",
        "STATS bike",
        "STATS ALL",
        "QUIT",
    ]
    return lines


def func_cross():
    lines = [
        add("x1", "transit", 12000, 530, 70),
        "DONE x1 64",
        add("x2", "bike", 3000, 540, 0),
        "RANK ALL 0",
        "UPD x1 12000 0",
        "STATS ALL",
        "UNDO",
        "DONE x2 11",
        "DEL x2",
        "UNDO",
        "UNDO",
        "STATS ALL",
        "RANK transit 5",
        "QUIT",
    ]
    return lines


def stress_scale():
    lines = []
    live = []
    for n in range(1, 561):
        rid = "s%03d" % n
        mode = MODES[n % 4]
        dist = rng.randint(1, 200000)
        start = rng.randint(0, 1439)
        traffic = rng.randint(0, 100)
        lines.append(add(rid, mode, dist, start, traffic))
        live.append(rid)
        while len(live) > 3:
            lines.append("DEL " + live.pop(0))
        if n % 17 == 0:
            lines.append("DONE %s %d" % (live[rng.randrange(len(live))], rng.randint(0, 1000)))
        if n % 23 == 0:
            lines.append("UNDO")
        if n % 31 == 0:
            lines.append("STATS " + MODES[n % 4])
        if n % 47 == 0:
            lines.append("RANK ALL %d" % rng.randint(0, 20))
    lines.append("STATS ALL")
    lines.append("RANK ALL 5")
    lines.append("QUIT")
    return lines


def stress_churn():
    lines = []
    live = []
    seq = 0
    for step in range(700):
        pick = rng.randrange(100)
        if pick < 42 or not live:
            seq += 1
            rid = "c%03d" % seq
            mode = MODES[rng.randrange(4)]
            lines.append(add(rid, mode, rng.randint(1, 120000), rng.randint(0, 1439), rng.randint(0, 100)))
            live.append(rid)
        elif pick < 60:
            rid = live[rng.randrange(len(live))]
            lines.append("UPD %s %d %d" % (rid, rng.randint(1, 120000), rng.randint(0, 100)))
        elif pick < 74:
            rid = live[rng.randrange(len(live))]
            lines.append("DONE %s %d" % (rid, rng.randint(0, 900)))
        elif pick < 86:
            idx = rng.randrange(len(live))
            lines.append("DEL " + live.pop(idx))
        elif pick < 93:
            lines.append("UNDO")
        elif pick < 97:
            lines.append("RANK %s %d" % (MODES[rng.randrange(4)], rng.randint(0, 5)))
        else:
            lines.append("STATS ALL")
    lines.append("STATS ALL")
    lines.append("RANK ALL 0")
    lines.append("QUIT")
    return lines


def build():
    cases = []
    cases.append(case("01_smoke_basic", "smoke", "add four modes then rank and stats", smoke_basic()))
    cases.append(case("02_smoke_workflow", "smoke", "add, done, update, rank, delete, undo", smoke_workflow()))
    cases.append(case("03_func_mode_estimates", "functional", "duration model across every mode, distance and traffic band", func_estimates()))
    cases.append(case("04_func_update_recompute", "functional", "update recomputes duration and clears recorded actual", func_update()))
    cases.append(case("05_func_delete_readd", "functional", "delete, duplicate detection, re-add and refilter", func_delete()))
    cases.append(case("06_func_done_delay", "functional", "actual time deltas including negative delays", func_done()))
    cases.append(case("07_func_undo_chain", "functional", "long undo chain draining to empty history", func_undo_chain()))
    cases.append(case("08_func_rank_ties", "functional", "duration ties broken by ascending id and k truncation", func_rank_ties()))
    cases.append(case("09_func_stats_aggregate", "functional", "floor mean, lower median, on-time and delayed counts", func_stats()))
    cases.append(case("10_func_cross_command", "functional", "interleaved cross-command state transitions", func_cross()))
    cases.append(case("11_edge_empty", "boundary", "blank and whitespace-only stdin", ["", "   ", "\t", " ", "", "QUIT"]))
    cases.append(case("12_edge_thresholds", "boundary", "exact boundary values for every numeric field", [
        add("e1", "walk", 1, 0, 0),
        add("e2", "drive", 200000, 1439, 100),
        add("e3", "bike", 200000, 1439, 0),
        add("e4", "transit", 1, 0, 100),
        add("e5", "walk", 200000, 1439, 100),
        "DONE e1 0",
        "DONE e2 100000",
        "DONE e3 1",
        "RANK ALL 1000",
        "STATS ALL",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS ALL",
        "QUIT",
    ]))
    cases.append(case("13_edge_zero_neg_extremes", "boundary", "zero, negative and oversized literals rejected then recovery", [
        add("z1", "walk", 0, 0, 0),
        add("z2", "walk", -1, 0, 0),
        add("z3", "drive", 100, 1440, 0),
        add("z4", "drive", 100, 0, 101),
        add("z5", "bike", 999999999, 0, 0),
        "DONE z5 -1",
        "ADD z6 walk 100 0",
        "ADD abcdefghijklmnopq walk 100 0 0",
        add("ok1", "walk", 1, 0, 0),
        "STATS ALL",
        "QUIT",
    ]))
    cases.append(case("14_edge_single_and_ties", "boundary", "single record, single-slot rank and duplicate durations", [
        add("only", "bike", 750, 720, 100),
        "RANK ALL 1",
        "RANK ALL 0",
        "RANK ALL 100",
        "STATS ALL",
        "DONE only 5",
        "STATS ALL",
        "QUIT",
    ]))
    cases.append(case("15_cf_early_exits", "control_flow", "guard-clause early returns with valid recovery", [
        add("g1", "drive", 6000, 600, 30),
        add("g1", "walk", 10, 0, 0),
        "UPD missing 500 10",
        "DONE missing 12",
        "DEL missing",
        "UNDO",
        "UPD g1 12000 90",
        "DONE g1 40",
        "DEL g1",
        "DEL g1",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS ALL",
        "QUIT",
    ]))
    cases.append(case("16_cf_loop_continue_break", "control_flow", "blank-line continue, quit break and trailing junk", [
        "",
        add("k1", "walk", 4000, 100, 10),
        "",
        "BOGUS k1",
        add("k2", "transit", 9000, 200, 50),
        "   ",
        "DONE k2 30",
        "RANK ALL 0",
        "QUIT",
        add("after1", "bike", 1000, 0, 0),
        "STATS ALL",
    ]))
    cases.append(case("17_err_syntax_args", "error_handling", "bad arity, bad literals, bad mode and bad id", [
        "ADD w1 walk 4000 480",
        "ADD w2 walk four 480 20",
        "ADD w3 bus 4000 480 20",
        "ADD bad*id walk 4000 480 20",
        "UPD w1 5000",
        "RANK",
        "STATS ferry",
        "DONE w1 10 20",
        "UNDO now",
        add("low", "walk", 400, 0, 0),
        "rank all 0",
        "stats all",
        "QUIT",
    ]))
    cases.append(case("18_err_domain_recovery", "error_handling", "out-of-domain values followed by valid recovery commands", [
        add("r1", "walk", 0, 0, 0),
        add("r2", "walk", 4000, 1440, 0),
        add("r3", "walk", 4000, 0, 101),
        add("r4", "walk", 4000, 0, 0),
        add("r4", "walk", 4000, 1, 0),
        "DONE r4 200000",
        "DONE r4 0",
        "STATS ALL",
        "DEL r1",
        "UNDO",
        "STATS walk",
        "QUIT",
    ]))
    cases.append(case("19_stress_scale", "stress", "560 churn commands with rolling deletes", stress_scale(), 4000))
    cases.append(case("20_stress_adversarial_churn", "stress", "700 interleaved add/update/done/delete/undo/query commands", stress_churn(), 4000))
    return cases


def write_all():
    os.makedirs(CASES, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p311_transportation_time_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for item in build():
        in_name = item["id"] + ".in"
        body = "\n".join(item["lines"])
        if body:
            body += "\n"
        with open(os.path.join(CASES, in_name), "w", encoding="utf-8") as fh:
            fh.write(body)
        manifest["cases"].append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": item["timeout_ms"],
            "description": item["description"],
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("cases=%d" % len(manifest["cases"]))


if __name__ == "__main__":
    write_all()
