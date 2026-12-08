"""Deterministic case generator for the snippet-organizer conformance suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
SEED = 7777
TAGS = ["algo", "dp", "io", "net", "parse", "sort", "string", "tree"]


def reg(sid, lang, tags, score, size):
    return "REGISTER id=%s lang=%s tags=%s score=%d size=%d" % (sid, lang, tags, score, size)


def build_basic():
    return [
        reg("warm1", "py", "algo", 6400, 210),
        reg("warm2", "js", "io,net", 4200, 95),
        "FILTER lang=py",
        "LEADERBOARD k=2",
        "REPORT",
        "EXIT",
    ]


def build_workflow():
    return [
        reg("flow1", "cpp", "tree,algo", 8800, 400),
        reg("flow2", "go", "net", 3100, 150),
        "UPDATE id=flow2 score=7600",
        "REMOVE id=flow1",
        "REPORT",
        "ROLLBACK n=2",
        "REPORT",
        "EXIT",
    ]


def build_register_batch():
    rows = [
        reg("a01", "py", "algo", 9100, 320),
        reg("a02", "py", "dp", 7300, 180),
        reg("a03", "c", "io", 5600, 64),
        reg("a04", "cpp", "tree", 8200, 500),
        reg("a05", "js", "net", 4400, 90),
        reg("a06", "rs", "parse", 9900, 700),
        reg("a07", "sql", "sort", 2700, 40),
        "FILTER sort=id order=asc limit=50",
        "REPORT",
        "EXIT",
    ]
    return rows


def build_update_versions():
    return [
        reg("u01", "py", "algo", 5000, 200),
        "UPDATE id=u01 score=6200",
        "UPDATE id=u01 tags=dp,algo",
        "UPDATE id=u01 score=7400 tags=tree",
        "UPDATE id=u01 score=0",
        "FILTER sort=id",
        "LEADERBOARD k=1",
        "REPORT",
        "EXIT",
    ]


def build_remove_tally():
    return [
        reg("r1", "py", "algo", 8000, 100),
        reg("r2", "py", "io", 7000, 120),
        reg("r3", "c", "io", 6000, 140),
        reg("r4", "go", "net", 9000, 160),
        "REMOVE id=r2",
        "REPORT",
        "REMOVE id=r4",
        "REPORT",
        "FILTER lang=py",
        "FILTER lang=go",
        "EXIT",
    ]


def build_filter_window():
    rows = [
        reg("f1", "py", "algo", 0, 10),
        reg("f2", "py", "algo", 2500, 20),
        reg("f3", "js", "io", 5000, 30),
        reg("f4", "c", "io", 7500, 40),
        reg("f5", "go", "net", 10000, 50),
        "FILTER min=2500 max=7500",
        "FILTER min=0 max=2499",
        "FILTER min=7501",
        "FILTER min=5000 max=5000",
        "FILTER min=5000 max=4000",
        "FILTER limit=0",
        "FILTER limit=2 order=asc",
        "EXIT",
    ]
    return rows


def build_filter_tag_lang():
    return [
        reg("t1", "py", "algo,dp", 8100, 210),
        reg("t2", "py", "algo", 5600, 130),
        reg("t3", "js", "algo", 6900, 175),
        reg("t4", "c", "dp,io", 9200, 320),
        reg("t5", "cpp", "tree", 4800, 260),
        "FILTER tag=algo",
        "FILTER lang=py tag=algo",
        "FILTER lang=c tag=algo",
        "FILTER tag=tree sort=size order=desc",
        "FILTER lang=py tag=dp min=8000",
        "EXIT",
    ]


def build_sort_tiebreaks():
    rows = [
        reg("s04", "py", "algo", 6000, 400),
        reg("s02", "js", "io", 6000, 200),
        reg("s09", "c", "net", 6000, 300),
        reg("s01", "go", "dp", 3000, 100),
        reg("s07", "rs", "tree", 9000, 500),
        "LEADERBOARD k=5",
        "FILTER sort=score order=asc limit=50",
        "FILTER sort=size order=desc limit=50",
        "FILTER sort=id order=desc limit=3",
        "FILTER sort=size order=asc limit=50",
    ]
    return rows + ["EXIT"]


def build_leaderboard_topk():
    return [
        reg("k1", "py", "algo", 4500, 100),
        reg("k2", "py", "dp", 8800, 220),
        reg("k3", "c", "io", 6100, 310),
        reg("k4", "go", "net", 9300, 140),
        reg("k5", "js", "tree", 7700, 260),
        "LEADERBOARD k=1",
        "LEADERBOARD k=3",
        "LEADERBOARD k=20",
        "REMOVE id=k4",
        "LEADERBOARD k=2",
        "EXIT",
    ]


def build_rollback_chain():
    return [
        reg("b1", "py", "algo", 5000, 120),
        reg("b2", "c", "io", 7000, 240),
        "UPDATE id=b1 score=8100 tags=dp",
        "REMOVE id=b2",
        reg("b3", "go", "net", 3300, 90),
        "ROLLBACK n=1",
        "ROLLBACK n=2",
        "REPORT",
        "REMOVE id=b1",
        "ROLLBACK n=1",
        "LEADERBOARD k=3",
        "ROLLBACK n=4",
        "REPORT",
        "EXIT",
    ]


def build_empty():
    return [
        "",
        "   ",
        "FILTER",
        "FILTER lang=py",
        "LEADERBOARD k=5",
        "REPORT",
        "REMOVE id=ghost",
        "ROLLBACK n=1",
        "UPDATE id=ghost score=100",
        "",
        "EXIT",
    ]


def build_thresholds():
    return [
        reg("th0", "py", "algo", 0, 1),
        reg("th1", "py", "algo", 2500, 10),
        reg("th2", "js", "io", 5000, 20),
        reg("th3", "c", "io", 7500, 30),
        reg("th4", "go", "net", 10000, 40),
        "FILTER min=0 max=0",
        "FILTER min=10000 max=10000",
        "FILTER min=4999 max=5001",
        "FILTER min=7500",
        "FILTER max=2499",
        "REPORT",
        "EXIT",
    ]


def build_extremes():
    return [
        reg("x1", "py", "a", 0, 1),
        reg("x2", "sql", "z9", 10000, 1000000),
        "FILTER sort=size order=asc",
        "REPORT",
        "REGISTER id=x3 lang=py tags=a score=-1 size=5",
        "REGISTER id=x4 lang=py tags=a score=5 size=0",
        "REGISTER id=x5 lang=py tags=a score=5 size=1000001",
        "REGISTER id=x6 lang=py tags=a score=9999999999 size=5",
        "REGISTER id=x7 lang=py tags=a score=10001 size=5",
        "FILTER limit=51",
        "FILTER min=-5",
        "LEADERBOARD k=0",
        "LEADERBOARD k=21",
        "REPORT",
        "EXIT",
    ]


def build_single_ties():
    rows = [
        reg("only", "cpp", "solo", 4200, 77),
        "LEADERBOARD k=1",
        "LEADERBOARD k=20",
        "FILTER limit=50",
        "REPORT",
        reg("tie1", "py", "algo", 4200, 10),
        reg("tie0", "py", "algo", 4200, 20),
        "LEADERBOARD k=3",
        "FILTER sort=id order=desc limit=50",
    ]
    return rows + ["EXIT"]


def build_limit_bounds():
    rows = []
    for index in range(55):
        rows.append(reg("L%03d" % index, "py", "bulk", 1000 + index * 60, 100 + index))
    rows += [
        "FILTER limit=0",
        "FILTER limit=1",
        "FILTER limit=50",
        "FILTER limit=50 order=asc",
        "FILTER limit=51",
        "EXIT",
    ]
    return rows


def build_early_exits():
    return [
        reg("e1", "py", "algo", 6000, 100),
        "QUIT",
        reg("e2", "js", "io", 7000, 200),
        "LEADERBOARD k=2",
    ]


def build_loop_continue():
    return [
        "",
        reg("c01", "py", "algo", 4100, 110),
        "   ",
        reg("c02", "py", "dp", 5200, 220),
        "REMOVE id=c02",
        "",
        reg("c03", "c", "io", 6300, 330),
        "ROLLBACK n=1",
        "ROLLBACK n=1",
        "",
        "REMOVE id=c01",
        "FILTER lang=py order=asc",
        "REPORT",
        "EXIT",
    ]


def build_err_syntax():
    return [
        "REGISTER id=a1 lang=py tags=algo",
        "REGISTER id=a2 lang=py tags=algo score=5 size=5 extra=7",
        "REGISTER id=a3 lang=py tags=algo score=5 size=5 score=6",
        "REGISTER id=a4 lang=py tags=algo score=5 size=5 junk",
        "REGISTER id=a5 lang=py tags=algo score=5 size=5 id=a5",
        "UPDATE id=a9",
        "UPDATE id=a9 score",
        "FILTER sort=bogus",
        "FILTER order=up",
        "FILTER tag=Bad-Tag",
        "LEADERBOARD",
        "LEADERBOARD k=abc",
        "REPORT extra=1",
        "REGISTER id=a6 lang=py tags=algo score=5 size=5",
        "REPORT",
        "EXIT",
    ]


def build_err_recovery():
    return [
        reg("g1", "py", "algo", 5000, 100),
        "UPDATE id=ghost score=9000",
        "REMOVE id=ghost",
        "UPDATE id=g1 score=12000",
        "UPDATE id=g1 tags=",
        "UPDATE id=g1 tags=a,b,c,d,e",
        "ROLLBACK n=0",
        "ROLLBACK n=99",
        "REGISTER id=g1 lang=py tags=algo score=1 size=1",
        "UPDATE id=g1 score=8100",
        "ROLLBACK n=1",
        "FILTER",
        "LEADERBOARD k=1",
        "EXIT",
    ]


def build_stress_scale():
    rng = random.Random(SEED)
    langs = ["py", "js", "c", "cpp", "go", "rs", "java", "sql"]
    rows = []
    for index in range(240):
        sid = "n%03d" % index
        lang = langs[index % len(langs)]
        tags = TAGS[index % len(TAGS)] + "," + TAGS[(index * 3) % len(TAGS)]
        tags = ",".join(sorted(set(tags.split(","))))
        rows.append(reg(sid, lang, tags, rng.randrange(0, 10001), rng.randrange(1, 1001)))
    for index in range(200):
        sid = "n%03d" % (index * 7 % 240)
        rows.append("UPDATE id=%s score=%d" % (sid, rng.randrange(0, 10001)))
    for index in range(80):
        rows.append("FILTER lang=%s limit=%d" % (langs[index % len(langs)], index % 11))
    for index in range(40):
        rows.append("LEADERBOARD k=%d" % (index % 20 + 1))
    for index in range(20):
        rows.append("REMOVE id=n%03d" % (index * 11))
    for index in range(19):
        rows.append("ROLLBACK n=%d" % (index % 3 + 1))
    rows += ["REPORT", "FILTER limit=50 order=asc", "EXIT"]
    return rows


def build_churn():
    rng = random.Random(SEED + 11)
    rows = []
    alive = []
    for cycle in range(60):
        sid = "q%02d" % cycle
        rows.append(reg(sid, ["py", "js", "c"][cycle % 3], TAGS[cycle % len(TAGS)], rng.randrange(0, 10001), rng.randrange(1, 500)))
        alive.append(sid)
        rows.append("UPDATE id=%s score=%d" % (sid, rng.randrange(0, 10001)))
        rows.append("FILTER tag=%s limit=3" % TAGS[cycle % len(TAGS)])
        if cycle % 4 == 3:
            victim = alive.pop(0)
            rows.append("REMOVE id=%s" % victim)
            rows.append("ROLLBACK n=1")
        if cycle % 7 == 6:
            rows.append("ROLLBACK n=2")
            if alive:
                alive.pop()
        if cycle % 5 == 4:
            rows.append("LEADERBOARD k=%d" % (cycle % 5 + 1))
    rows += ["REPORT", "FILTER sort=size order=desc limit=20", "EXIT"]
    return rows


CASES = [
    ("01_smoke_basic", "smoke", build_basic, "Two registrations, a language filter and a small board."),
    ("02_smoke_workflow", "smoke", build_workflow, "Create, update, remove then roll the journal back."),
    ("03_func_register_batch", "functional", build_register_batch, "Batch registration across languages with id ordering."),
    ("04_func_update_versions", "functional", build_update_versions, "Repeated updates bump versions and rewrite tags."),
    ("05_func_remove_tally", "functional", build_remove_tally, "Removal keeps the language tally consistent."),
    ("06_func_filter_window", "functional", build_filter_window, "Score window sweeps including inverted and empty limits."),
    ("07_func_filter_tag_lang", "functional", build_filter_tag_lang, "Tag and language predicates combined."),
    ("08_func_sort_tiebreaks", "functional", build_sort_tiebreaks, "Equal scores fall back to ascending id."),
    ("09_func_leaderboard_topk", "functional", build_leaderboard_topk, "Top-K boards before and after a removal."),
    ("10_func_rollback_chain", "functional", build_rollback_chain, "Stacked rollbacks across register, update and remove."),
    ("11_edge_empty", "boundary", build_empty, "Empty catalogue queries plus blank-line padding."),
    ("12_edge_thresholds", "boundary", build_thresholds, "Exact min/max equality and adjacent bound sweeps."),
    ("13_edge_zero_neg_extremes", "boundary", build_extremes, "Zero, maximum and out-of-range numeric extremes."),
    ("14_edge_single_and_ties", "boundary", build_single_ties, "Single entity and fully tied score groups."),
    ("15_edge_limit_bounds", "boundary", build_limit_bounds, "Limit clamp at 0, 1, 50 and the rejected 51."),
    ("16_cf_early_exits", "control_flow", build_early_exits, "QUIT stops the session before later commands."),
    ("17_cf_loop_continue", "control_flow", build_loop_continue, "Blank lines are skipped while rollbacks drain."),
    ("18_err_syntax_args", "error_handling", build_err_syntax, "Duplicate keys, junk tokens and bad values then recovery."),
    ("19_err_domain_recovery", "error_handling", build_err_recovery, "Domain errors each followed by a valid command."),
    ("20_stress_scale", "stress", build_stress_scale, "Six hundred deterministic commands at scale."),
    ("21_stress_adversarial_churn", "stress", build_churn, "Interleaved create/update/remove/rollback cycles."),
]


def main():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    cases = []
    for case_id, tag, builder, description in CASES:
        lines = builder()
        path = os.path.join(CASE_DIR, case_id + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        cases.append(
            {
                "id": case_id,
                "tag": tag,
                "in_file": "cases/" + case_id + ".in",
                "out_file": "cases/" + case_id + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": description,
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p142_code_snippet_organizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    target = os.path.join(BASE, "manifest.json")
    with open(target, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(cases))


if __name__ == "__main__":
    main()
