"""Deterministic case generator for the traffic predictor engine."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
TASK_ID = "p181_traffic_predictor"


def emit(cases, cid, tag, desc, body):
    if not body.endswith("\n"):
        body += "\n"
    with open(os.path.join(CASES_DIR, cid + ".in"), "w", encoding="utf-8") as fh:
        fh.write(body)
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def build_scale(rng):
    lines = []
    for sid in range(1, 46):
        cls = rng.choice(["local", "arterial", "highway", "express"])
        lanes = rng.randint(1, 4)
        length = rng.randint(120, 9000)
        lines.append("ADD %d S%d %s %d %d" % (sid, sid, cls, lanes, length))
    for _ in range(420):
        sid = rng.randint(1, 45)
        lines.append("OBS %d %d %d %d %d" % (
            sid, rng.randint(0, 23), rng.randint(0, 6000),
            rng.randint(2, 120), rng.randint(0, 10000)))
    for _ in range(100):
        sid = rng.randint(1, 45)
        kind = rng.randint(0, 4)
        if kind == 0:
            lines.append("PREDICT %d %d" % (sid, rng.randint(0, 23)))
        elif kind == 1:
            lines.append("RANK %d" % rng.randint(1, 25))
        elif kind == 2:
            cls = rng.choice(["*", "local", "arterial", "highway", "express"])
            low = rng.randint(0, 3000)
            lines.append("QUERY %s %d %d" % (cls, low, low + rng.randint(0, 6000)))
        elif kind == 3:
            lines.append("STATS %d" % sid)
        else:
            lines.append("OBS %d %d %d %d %d" % (
                sid, rng.randint(0, 23), rng.randint(0, 6000),
                rng.randint(2, 120), rng.randint(0, 10000)))
    lines.append("QUIT")
    return "\n".join(lines)


def build_churn(rng):
    lines = []
    live = {}
    snaps = {}
    log = []
    next_id = 1
    classes = ["local", "arterial", "highway", "express"]
    for _ in range(540):
        roll = rng.random()
        if roll < 0.22 and len(live) < 34:
            sid = next_id
            next_id += 1
            cls = rng.choice(classes)
            lines.append("ADD %d C%d %s %d %d" % (
                sid, sid, cls, rng.randint(1, 4), rng.randint(80, 7000)))
            live[sid] = set()
            log.append(("ADD", sid, None, -1))
        elif roll < 0.52 and live:
            sid = rng.choice(sorted(live))
            hour = rng.randint(0, 23)
            prev = hour in live[sid]
            lines.append("OBS %d %d %d %d %d" % (
                sid, hour, rng.randint(0, 5000),
                rng.randint(5, 120), rng.randint(0, 10000)))
            live[sid].add(hour)
            log.append(("OBS", sid, prev, hour))
        elif roll < 0.64 and live:
            sid = rng.choice(sorted(live))
            lines.append("DEL %d" % sid)
            snaps[sid] = set(live.pop(sid))
            log.append(("DEL", sid, None, -1))
        elif roll < 0.80:
            lines.append("UNDO")
            if log:
                kind, sid, prev, hour = log.pop()
                if kind == "ADD":
                    live.pop(sid, None)
                elif kind == "DEL":
                    live[sid] = set(snaps.get(sid, set()))
                else:
                    if prev:
                        live[sid].add(hour)
                    else:
                        live[sid].discard(hour)
        elif roll < 0.88:
            if live:
                sid = rng.choice(sorted(live))
                lines.append("PREDICT %d %d" % (sid, rng.randint(0, 23)))
                lines.append("STATS %d" % sid)
            else:
                lines.append("RANK 3")
        elif roll < 0.94:
            lines.append("RANK %d" % rng.randint(1, 15))
        else:
            low = rng.randint(0, 4000)
            cls = rng.choice(["*", "local", "highway"])
            lines.append("QUERY %s %d %d" % (cls, low, low + rng.randint(0, 5000)))
    lines.append("RANK 10")
    lines.append("QUIT")
    return "\n".join(lines)


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    rng = random.Random(2026)
    cases = []

    emit(cases, "01_smoke_basic", "smoke", "single segment add, observe, predict and stats", """\
ADD 101 Riverside arterial 2 1500
OBS 101 8 900 30 4200
PREDICT 101 8
STATS 101
QUIT
""")

    emit(cases, "02_smoke_workflow", "smoke", "two segments, ranking, query and undo of the latest observation", """\
ADD 201 Harbor highway 3 2400
ADD 202 Mill local 1 600
OBS 201 7 1800 55 3800
OBS 201 18 2600 40 5600
OBS 202 12 300 18 7100
RANK 2
QUERY * 0 2000
UNDO
STATS 202
QUIT
""")

    emit(cases, "03_func_add_obs", "functional", "all four classes, duplicate id rejection and observation slots", """\
ADD 1 A1 local 1 100
ADD 2 A2 arterial 2 250
ADD 3 A3 highway 4 900
ADD 4 A4 express 8 5000
ADD 1 DUP local 1 100
ADD 5 bad_name_ok arterial 2 300
OBS 1 0 100 40 1000
OBS 3 23 9000 20 9500
OBS 5 0 100 40 1000
QUERY express 0 10000
QUERY * 100 900
QUIT
""")

    emit(cases, "04_func_predict_kernel", "functional", "cyclic kernel smoothing across midnight and a refreshed slot", """\
ADD 10 Ring arterial 4 3000
OBS 10 23 1500 40 5000
OBS 10 0 800 48 3000
OBS 10 1 700 50 2500
PREDICT 10 0
PREDICT 10 23
PREDICT 10 2
PREDICT 10 12
OBS 10 2 600 52 2000
PREDICT 10 12
PREDICT 10 11
QUIT
""")

    emit(cases, "05_func_rank_tiebreak", "functional", "equal risk ties resolved by ascending id and truncated top-k", """\
ADD 7 Alpha arterial 2 1000
ADD 3 Beta arterial 2 1000
ADD 5 Gamma arterial 2 1000
OBS 7 8 1000 30 5000
OBS 3 8 1000 30 5000
OBS 5 8 1000 30 5000
ADD 9 Delta express 2 2000
OBS 9 8 2000 60 6000
RANK 10
RANK 2
QUIT
""")

    emit(cases, "06_func_query_filters", "functional", "class filter, length window and full wildcard scan", """\
ADD 1 LocalA local 1 500
ADD 2 LocalB local 1 500
ADD 3 ArtA arterial 2 500
ADD 4 ArtB arterial 2 1500
ADD 5 HwyA highway 3 20000
QUERY * 500 1500
QUERY local 0 100000
QUERY arterial 501 1499
QUERY highway 0 100
QUERY 500 0 100
QUERY * 900 100
QUIT
""")

    emit(cases, "07_func_stats_aggregate", "functional", "vehicle totals, floor means and smallest-hour peak tie", """\
ADD 1 S1 arterial 2 1200
OBS 1 6 500 45 3000
OBS 1 7 900 30 5000
OBS 1 8 900 25 6000
OBS 1 9 700 35 5500
STATS 1
OBS 1 9 700 35 5500
STATS 1
ADD 2 S2 local 1 300
STATS 2
DEL 1
STATS 1
QUIT
""")

    emit(cases, "08_func_undo_stack", "functional", "deep undo unwinds add, add, obs, delete then reports empty", """\
ADD 1 U1 local 1 400
ADD 2 U2 local 1 400
OBS 1 5 100 40 2000
DEL 1
UNDO
UNDO
UNDO
UNDO
UNDO
UNDO
QUERY * 0 10000
QUIT
""")

    emit(cases, "09_func_del_restore", "functional", "delete keeps hidden observations that undo restores verbatim", """\
ADD 1 Keep arterial 3 2000
OBS 1 8 1500 25 6500
OBS 1 18 2200 20 7800
STATS 1
DEL 1
QUERY * 0 10000
UNDO
STATS 1
PREDICT 1 18
DEL 1
DEL 1
UNDO
RANK 5
QUIT
""")

    emit(cases, "10_func_cross_state", "functional", "shared state across mutation, ranking, stats and undo", """\
ADD 1 C1 arterial 2 1000
OBS 1 8 1000 30 5000
ADD 2 C2 highway 2 2000
OBS 2 8 1500 40 6000
RANK 2
QUERY arterial 0 10000
STATS 2
OBS 1 8 2000 20 8000
STATS 1
RANK 1
DEL 2
RANK 3
UNDO
ADD 3 C3 local 2 800
RANK 4
QUIT
""")

    emit(cases, "11_edge_empty", "boundary", "whitespace-only stdin yields no output", "\n   \n\t\n\n")

    emit(cases, "12_edge_thresholds", "boundary", "inclusive length windows and exact light/moderate/high cut points", """\
ADD 1 T1 local 1 500
ADD 2 T2 local 1 500
ADD 3 T3 local 1 500
OBS 1 12 0 40 0
OBS 2 12 1200 40 0
OBS 3 12 600 20 3300
PREDICT 1 12
PREDICT 2 12
PREDICT 3 12
QUERY * 499 500
QUERY * 500 500
QUERY * 500 499
QUERY * 501 500
ADD 4 L4 local 1 500
OBS 4 12 0 40 3234
PREDICT 4 12
ADD 5 L5 local 1 500
OBS 5 12 0 40 3233
PREDICT 5 12
ADD 6 L6 local 1 500
OBS 6 12 0 40 6567
PREDICT 6 12
ADD 7 L7 local 1 500
OBS 7 12 0 40 6566
PREDICT 7 12
ADD 8 L8 local 1 500
OBS 8 12 0 40 9900
PREDICT 8 12
ADD 9 L9 local 1 500
OBS 9 12 0 40 9899
PREDICT 9 12
QUIT
""")

    emit(cases, "13_edge_zero_neg_extremes", "boundary", "zero, negative and upper-bound identifiers plus extreme readings", """\
ADD 0 Z local 1 500
ADD -5 N local 1 500
ADD 1000001 BIG local 1 500
ADD 1000000 MAX local 8 100000
OBS 1000000 23 100000 0 10000
OBS 1000000 0 0 200 0
PREDICT 1000000 0
PREDICT 1000000 23
STATS 1000000
PREDICT 9999999 5
ADD 3 ok_name local 1 10
OBS 3 24 1 1 1
OBS 3 -1 1 1 1
OBS 3 5 -1 1 1
OBS 3 5 1 201 1
OBS 3 5 1 1 10001
ADD 4 name_with-ok local 1 10
QUIT
""")

    emit(cases, "14_edge_single_and_ties", "boundary", "one segment then a perfect twin that ties on every metric", """\
ADD 42 OnlyOne highway 2 2500
OBS 42 17 1200 60 4000
OBS 42 18 2000 30 7000
OBS 42 19 2100 25 8000
STATS 42
PREDICT 42 18
RANK 1
RANK 3
ADD 43 OnlyTwo highway 2 2500
OBS 43 17 1200 60 4000
OBS 43 18 2000 30 7000
OBS 43 19 2100 25 8000
RANK 5
STATS 43
QUIT
""")

    emit(cases, "15_cf_early_exits", "control_flow", "quit terminates the loop and swallows trailing commands", """\
ADD 1 E1 local 1 500
NOPE 1
PREDICT
PREDICT 1
QUIT
ADD 2 Never local 1 500
PREDICT 2 5
STATS 2
""")

    emit(cases, "16_cf_loop_continue_break", "control_flow", "blank lines skipped, failures survived, rank truncation breaks early", """\
ADD 1 L1 local 1 500

BOGUS
ADD 1 2 3

OBS 1 8 100 30 3000

RANK 9
QUERY * 0 100000
UNDO
UNDO
UNDO
QUIT
""")

    emit(cases, "17_err_syntax_args", "error_handling", "missing arguments, unknown verbs and signed identifiers", """\
ADD
ADD 1
ADD 1 Name
ADD 1 Name local
ADD 1 Name local 2
OBS 1
DIRECT
add 1 lower local 1 500
ADD +1 Plus local 1 500
ADD 001 Lead local 1 500
UNDO
UNDO
QUIT
""")

    emit(cases, "18_err_domain_recovery", "error_handling", "each domain failure is followed by a valid recovery command", """\
ADD 1 Node1 subway 2 800
OBS 1 25 100 40 3000
OBS 5 8 100 40 3000
ADD 1 Node1 local 1 500
OBS 1 8 abc 40 3000
ADD 2 Node2 local 1 500
OBS 2 8 500 40 3000
PREDICT 2 25
STATS 2
ADD 2 Node3 express 4 4000
ADD 3 Node3 express 4 4000
DEL 77
QUERY bogus 0 100
QUERY * 500 100
RANK 0
RANK 300
UNDO
QUIT
""")

    emit(cases, "19_stress_scale", "stress", "45 segments, 420 observations and 100 mixed queries", build_scale(rng))
    emit(cases, "20_stress_adversarial_churn", "stress", "interleaved add/observe/delete/undo/query churn", build_churn(rng))

    emit(cases, "21_func_exposure_and_peaks", "functional", "length exposure cap and weekday peak window shifts", """\
ADD 1 P1 arterial 2 200
ADD 2 P2 arterial 2 1200
ADD 3 P3 arterial 2 100000
OBS 1 8 900 30 4000
OBS 2 8 900 30 4000
OBS 3 8 900 30 4000
PREDICT 1 8
PREDICT 2 8
PREDICT 3 8
PREDICT 1 2
PREDICT 1 3
PREDICT 1 6
PREDICT 1 10
ADD 4 P4 arterial 2 1200
OBS 4 17 900 30 4000
OBS 4 18 900 30 4000
OBS 4 19 900 30 4000
PREDICT 4 17
PREDICT 4 20
QUIT
""")

    emit(cases, "22_func_undo_replace", "functional", "observing an occupied slot replaces it and undo reinstates the old reading", """\
ADD 1 R1 arterial 2 1000
OBS 1 8 500 40 3000
STATS 1
OBS 1 8 2000 15 9000
STATS 1
PREDICT 1 8
UNDO
STATS 1
PREDICT 1 8
OBS 1 9 100 50 1000
UNDO
STATS 1
QUERY * 0 10000
QUIT
""")

    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("wrote %d cases" % len(cases))


if __name__ == "__main__":
    main()
