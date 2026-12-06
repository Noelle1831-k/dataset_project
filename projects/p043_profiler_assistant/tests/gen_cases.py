"""Deterministic generator for the 20-case profiler semantic suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST_PATH = os.path.join(HERE, "manifest.json")
METRICS = ["self", "cpu", "mem", "io", "inclusive"]

RECORDS = []


def add(cid, tag, description, lines):
    body = "\n".join(lines)
    if body and not body.endswith("\n"):
        body += "\n"
    RECORDS.append(
        {
            "id": cid,
            "tag": tag,
            "description": description,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "body": body,
        }
    )


def build_smoke():
    add(
        "01_smoke_basic",
        "smoke",
        "Single session, one frame, one metric record, stats echo.",
        [
            "OPEN s1 main",
            "FRAME s1 1 -1 root 100",
            "REC s1 1 10 4 2",
            "STATS s1",
            "QUIT",
        ],
    )
    add(
        "02_smoke_workflow",
        "smoke",
        "Two sessions, call tree, list, rank, hot path, undo.",
        [
            "OPEN s1 render",
            "OPEN s2 net",
            "FRAME s1 1 -1 frame 200",
            "FRAME s1 2 1 draw 60",
            "FRAME s1 3 2 shade 25",
            "REC s1 2 5 8 1",
            "LIST s1 0 500",
            "RANK s1 2 inclusive",
            "STATS s1",
            "HOT s1",
            "FRAME s2 1 -1 parse 90",
            "REC s2 1 40 12 9",
            "LIST s2 90 90",
            "UNDO s2",
            "STATS s2",
            "QUIT",
        ],
    )


def build_functional():
    add(
        "03_func_open_frame",
        "functional",
        "Session creation, duplicate ids, parent linkage, hierarchy depth.",
        [
            "OPEN alpha worker",
            "OPEN alpha again",
            "FRAME alpha 1 -1 root 10",
            "FRAME alpha 1 1 dup 20",
            "FRAME alpha 2 1 child 30",
            "FRAME alpha 3 9 orphan 40",
            "FRAME alpha 4 2 grand 50",
            "FRAME alpha 5 -1 second 60",
            "STATS alpha",
            "HOT alpha",
            "QUIT",
        ],
    )
    add(
        "04_func_rec_accumulate",
        "functional",
        "Repeated REC calls accumulate instead of overwriting.",
        [
            "OPEN s rec",
            "FRAME s 1 -1 hot 50",
            "FRAME s 2 1 cold 5",
            "REC s 1 10 20 3",
            "REC s 1 15 30 4",
            "REC s 2 7 1 1",
            "REC s 2 0 0 0",
            "LIST s 0 100",
            "RANK s 2 cpu",
            "STATS s",
            "UNDO s",
            "REC s 1 1 1 1",
            "STATS s",
            "QUIT",
        ],
    )
    add(
        "05_func_del_subtree",
        "functional",
        "Cascading deletion removes the whole subtree and reports its size.",
        [
            "OPEN s tree",
            "FRAME s 1 -1 root 100",
            "FRAME s 2 1 a 40",
            "FRAME s 3 1 b 20",
            "FRAME s 4 2 aa 30",
            "FRAME s 5 4 aaa 10",
            "FRAME s 6 3 ba 5",
            "DEL s 2",
            "STATS s",
            "DEL s 4",
            "HOT s",
            "DEL s 3",
            "LIST s 0 1000",
            "QUIT",
        ],
    )
    add(
        "06_func_list_range",
        "functional",
        "Inclusive range scans with descending self time and id tie breaks.",
        [
            "OPEN r scan",
            "FRAME r 1 -1 one 50",
            "FRAME r 2 -1 two 50",
            "FRAME r 3 -1 three 0",
            "FRAME r 4 -1 four 99",
            "FRAME r 5 -1 five 100",
            "FRAME r 6 -1 six 51",
            "LIST r 50 50",
            "LIST r 0 0",
            "LIST r 51 99",
            "LIST r 100 100",
            "LIST r 0 100",
            "LIST r 60 40",
            "QUIT",
        ],
    )
    add(
        "07_func_rank_metrics",
        "functional",
        "Ranking across every metric with truncation and tie handling.",
        [
            "OPEN k rank",
            "FRAME k 1 -1 root 300",
            "FRAME k 2 1 mid 100",
            "FRAME k 3 2 leaf 25",
            "FRAME k 4 1 side 100",
            "FRAME k 5 -1 other 400",
            "REC k 1 5 100 1",
            "REC k 2 50 0 2",
            "REC k 3 70 5 3",
            "REC k 4 0 900 4",
            "REC k 5 1 1 900",
            "RANK k 3 self",
            "RANK k 3 cpu",
            "RANK k 2 mem",
            "RANK k 5 io",
            "RANK k 4 inclusive",
            "RANK k 3 bogus",
            "QUIT",
        ],
    )
    add(
        "08_func_stats_multi",
        "functional",
        "Aggregate statistics with floor mean, lower median and depth.",
        [
            "OPEN t stats",
            "FRAME t 1 -1 root 0",
            "FRAME t 2 1 a 7",
            "FRAME t 3 2 b 13",
            "FRAME t 4 2 c 13",
            "FRAME t 5 3 d 21",
            "FRAME t 6 -1 e 3",
            "REC t 1 1 10 10",
            "REC t 5 2 20 20",
            "STATS t",
            "DEL t 5",
            "STATS t",
            "QUIT",
        ],
    )
    add(
        "09_func_hot_path",
        "functional",
        "Hot path picks the largest inclusive chain, ties by ascending id.",
        [
            "OPEN h hot",
            "FRAME h 1 -1 root 10",
            "FRAME h 2 1 narrow 90",
            "FRAME h 3 2 deep 30",
            "FRAME h 4 -1 wide 100",
            "FRAME h 5 4 widechild 30",
            "FRAME h 6 -1 twin 130",
            "HOT h",
            "FRAME h 7 6 twinchild 1",
            "HOT h",
            "DEL h 2",
            "HOT h",
            "UNDO h",
            "HOT h",
            "QUIT",
        ],
    )
    add(
        "10_func_undo_chain",
        "functional",
        "Deep undo stack replay across frame, record and delete actions.",
        [
            "OPEN u undo",
            "FRAME u 1 -1 root 10",
            "FRAME u 2 1 mid 20",
            "REC u 2 5 5 5",
            "REC u 2 5 5 5",
            "DEL u 1",
            "STATS u",
            "UNDO u",
            "STATS u",
            "UNDO u",
            "STATS u",
            "UNDO u",
            "STATS u",
            "UNDO u",
            "STATS u",
            "UNDO u",
            "STATS u",
            "QUIT",
        ],
    )


def build_boundary():
    add(
        "11_edge_empty",
        "boundary",
        "Blank and whitespace-only stdin yields no output.",
        ["", "   ", "\t", "", "  \t  ", ""],
    )
    add(
        "12_edge_thresholds",
        "boundary",
        "Exact bound sweeps for self time, rank limits and list ranges.",
        [
            "OPEN b bounds",
            "FRAME b 1 -1 zero 0",
            "FRAME b 2 -1 max 100000",
            "FRAME b 3 -1 over 100001",
            "FRAME b 4 -1 edge 99999",
            "LIST b 0 0",
            "LIST b 99999 100000",
            "LIST b 100000 100000",
            "RANK b 1 self",
            "RANK b 1000 self",
            "RANK b 0 self",
            "REC b 2 100000 1000000 100000",
            "REC b 2 100001 0 0",
            "REC b 2 0 1000001 0",
            "REC b 2 0 0 100001",
            "STATS b",
            "QUIT",
        ],
    )
    add(
        "13_edge_zero_neg_extremes",
        "boundary",
        "Zeros, negative parents and negative numeric arguments.",
        [
            "OPEN z zeros",
            "FRAME z 0 -1 zero 0",
            "FRAME z 1 0 minus -5",
            "FRAME z 2 -1 negparent -2",
            "REC z 0 0 0 0",
            "REC z 9 0 0 0",
            "LIST z 0 0",
            "STATS z",
            "HOT z",
            "RANK z 2 inclusive",
            "QUIT",
        ],
    )
    add(
        "14_edge_single_and_ties",
        "boundary",
        "Single frame session plus fully tied metrics.",
        [
            "OPEN one solo",
            "FRAME one 7 -1 only 42",
            "STATS one",
            "HOT one",
            "RANK one 5 self",
            "LIST one 42 42",
            "UNDO one",
            "STATS one",
            "OPEN tie ties",
            "FRAME tie 1 -1 a 10",
            "FRAME tie 2 -1 b 10",
            "FRAME tie 3 -1 c 10",
            "RANK tie 2 self",
            "RANK tie 9 inclusive",
            "HOT tie",
            "QUIT",
        ],
    )


def build_control_flow():
    add(
        "15_cf_early_exits",
        "control_flow",
        "Guard clauses, short-circuit validation and QUIT stopping the stream.",
        [
            "OPEN c flow",
            "FRAME c 1 -1 root 10",
            "FRAME c 2 1 leaf 20",
            "STATS c",
            "REC c 2 1 1 1",
            "LIST c 0 100",
            "QUIT",
            "FRAME c 3 2 never 30",
            "STATS c",
        ],
    )
    add(
        "16_cf_loop_continue_break",
        "control_flow",
        "Rejected commands sit between accepted ones; loops skip bad rows.",
        [
            "OPEN l loop",
            "FRAME l 1 -1 a 5",
            "FRAME l 1 -1 dup 5",
            "FRAME l 2 1 b 15",
            "FRAME l 3 2 c 25",
            "FRAME l 4 3 d 35",
            "FRAME l 5 4 e 45",
            "REC l 2 3 3 3",
            "REC l 4 4 4 4",
            "LIST l 0 20",
            "LIST l 21 40",
            "RANK l 2 cpu",
            "STATS l",
            "UNDO l",
            "UNDO l",
            "UNDO l",
            "UNDO l",
            "STATS l",
            "QUIT",
        ],
    )


def build_errors():
    add(
        "17_err_syntax_args",
        "error_handling",
        "Unknown commands, wrong arity and non numeric tokens.",
        [
            "HELLO world",
            "OPEN",
            "OPEN onlyone",
            "OPEN bad|id name",
            "FRAME s 1 -1 root",
            "FRAME s one -1 root 5",
            "REC s 1 x 0 0",
            "LIST s 0",
            "LIST s a b",
            "RANK s 2",
            "STATS",
            "HOT",
            "UNDO",
            "del s 1",
            "QUIT",
        ],
    )
    add(
        "18_err_domain_recovery",
        "error_handling",
        "Domain errors followed by valid recovery commands.",
        [
            "FRAME ghost 1 -1 root 5",
            "OPEN g live",
            "FRAME g 1 5 child 10",
            "FRAME g 2 1 ok 20",
            "REC g 1 1 1 1",
            "REC g 9 1 1 1",
            "DEL g 9",
            "UNDO g",
            "LIST g 0 100",
            "OPEN g again",
            "STATS g",
            "REC g 2 10 10 10",
            "UNDO ghost",
            "HOT ghost",
            "STATS g",
            "QUIT",
        ],
    )


def build_stress():
    rng = random.Random(2026)
    lines = ["OPEN s1 core", "OPEN s2 io"]
    known = {"s1": [], "s2": []}
    next_fid = 1
    for _ in range(600):
        sid = "s1" if rng.random() < 0.6 else "s2"
        roll = rng.random()
        pool = known[sid]
        if roll < 0.45 or len(pool) == 0:
            fid = next_fid
            next_fid += 1
            pid = -1
            if len(pool) > 0 and rng.random() < 0.7:
                pid = pool[rng.randrange(0, len(pool))]
            name = "fn%d" % (fid % 17)
            value = rng.randrange(0, 900)
            lines.append("FRAME %s %d %d %s %d" % (sid, fid, pid, name, value))
            pool.append(fid)
        elif roll < 0.72:
            fid = pool[rng.randrange(0, len(pool))]
            lines.append(
                "REC %s %d %d %d %d"
                % (sid, fid, rng.randrange(0, 200), rng.randrange(0, 300), rng.randrange(0, 50))
            )
        elif roll < 0.80:
            metric = METRICS[rng.randrange(0, len(METRICS))]
            lines.append("RANK %s %d %s" % (sid, rng.randrange(1, 6), metric))
        elif roll < 0.86:
            lo = rng.randrange(0, 400)
            hi = lo + rng.randrange(0, 500)
            lines.append("LIST %s %d %d" % (sid, lo, hi))
        elif roll < 0.91:
            lines.append("STATS %s" % sid)
        elif roll < 0.95:
            lines.append("HOT %s" % sid)
        elif roll < 0.98:
            lines.append("UNDO %s" % sid)
        else:
            lines.append("DEL %s %d" % (sid, pool[rng.randrange(0, len(pool))]))
    lines.append("STATS s1")
    lines.append("STATS s2")
    lines.append("QUIT")
    add("19_stress_scale", "stress", "605 command mixed workload over two sessions.", lines)

    rng = random.Random(2026)
    lines = ["OPEN churn hot"]
    known = []
    next_fid = 1
    for step in range(220):
        roll = rng.random()
        if roll < 0.30 or not known:
            pid = -1
            if known and rng.random() < 0.65:
                pid = known[rng.randrange(0, len(known))]
            lines.append("FRAME churn %d %d n%d %d" % (next_fid, pid, next_fid % 11, rng.randrange(0, 400)))
            known.append(next_fid)
            next_fid += 1
        elif roll < 0.50:
            lines.append("REC churn %d %d %d %d" % (
                known[rng.randrange(0, len(known))],
                rng.randrange(0, 90),
                rng.randrange(0, 90),
                rng.randrange(0, 9),
            ))
        elif roll < 0.62:
            lines.append("UNDO churn")
        elif roll < 0.74:
            lines.append("DEL churn %d" % known[rng.randrange(0, len(known))])
        elif roll < 0.84:
            lines.append("LIST churn %d %d" % (rng.randrange(0, 200), rng.randrange(200, 500)))
        elif roll < 0.92:
            lines.append("RANK churn %d %s" % (rng.randrange(1, 4), METRICS[rng.randrange(0, 5)]))
        else:
            lines.append("HOT churn")
    lines.append("STATS churn")
    lines.append("HOT churn")
    add("20_stress_adversarial_churn", "stress", "220 interleaved add/update/delete/undo/query ops.", lines)


def write_all():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    cases = []
    for record in RECORDS:
        path = os.path.join(CASES_DIR, record["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(record["body"])
        cases.append(
            {
                "id": record["id"],
                "tag": record["tag"],
                "in_file": record["in_file"],
                "out_file": record["out_file"],
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": record["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p043_profiler_assistant",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(MANIFEST_PATH, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    return len(cases)


def main():
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    total = write_all()
    print("generated %d cases" % total)


if __name__ == "__main__":
    main()
