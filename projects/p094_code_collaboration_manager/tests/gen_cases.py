"""Deterministic generator for the 22-case semantic-preservation suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(ROOT, "tests", "cases")
TASK_ID = "p094_code_collaboration_manager"


def block(text):
    body = text.strip("\n")
    return body + "\n" if body else ""


def stress_scale():
    rng = random.Random(2026)
    lines = []
    for i in range(10):
        lines.append("DEV d%d Dev%d %d" % (i, i, 1 + i % 10))
    for i in range(8):
        lines.append("FILE f%d src/m%d.py d%d %d" % (i, i, i % 10, 20 + i * 7))
    for _ in range(600):
        pick = rng.randrange(100)
        fid = "f%d" % rng.randrange(8)
        did = "d%d" % rng.randrange(10)
        if pick < 30:
            lines.append("OPEN %s %s" % (fid, did))
        elif pick < 60:
            start = 1 + rng.randrange(25)
            lines.append("EDIT %s %s %d %d %d" % (fid, did, start, start + rng.randrange(3), rng.randrange(6)))
        elif pick < 72:
            lines.append("COMMIT %s %s" % (fid, did))
        elif pick < 84:
            lines.append("QUERY %s" % fid)
        elif pick < 90:
            lines.append("TOP %d" % (1 + rng.randrange(5)))
        elif pick < 95:
            lines.append("REVIEW %s" % fid)
        elif pick < 98:
            lines.append("UNDO")
        else:
            lines.append("STATS")
    return lines


def stress_churn():
    rng = random.Random(2026)
    lines = []
    dev_ids = []
    file_ids = []
    for i in range(4):
        did = "d%d" % i
        lines.append("DEV %s Dev%d %d" % (did, i, 1 + (i * 3) % 10))
        dev_ids.append(did)
    for i in range(4):
        fid = "f%d" % i
        owner = dev_ids[i % len(dev_ids)]
        lines.append("FILE %s src/f%d.py %s %d" % (fid, i, owner, 12 + i * 5))
        file_ids.append(fid)
    for _ in range(232):
        pick = rng.randrange(100)
        fid = file_ids[rng.randrange(len(file_ids))]
        did = dev_ids[rng.randrange(len(dev_ids))]
        if pick < 14 and len(dev_ids) < 12:
            new_dev = "d%d" % len(dev_ids)
            lines.append("DEV %s Dev%d %d" % (new_dev, len(dev_ids), 1 + len(dev_ids) % 10))
            dev_ids.append(new_dev)
        elif pick < 28 and len(file_ids) < 12:
            new_file = "f%d" % len(file_ids)
            owner = dev_ids[rng.randrange(len(dev_ids))]
            lines.append("FILE %s src/g%d.py %s %d" % (new_file, len(file_ids), owner, 8 + rng.randrange(30)))
            file_ids.append(new_file)
        elif pick < 48:
            lines.append("OPEN %s %s" % (fid, did))
        elif pick < 70:
            lines.append("EDIT %s %s 1 %d %d" % (fid, did, 1 + rng.randrange(3), rng.randrange(6)))
        elif pick < 82:
            lines.append("COMMIT %s %s" % (fid, did))
        elif pick < 90:
            lines.append("UNDO")
        elif pick < 95:
            lines.append("QUERY %s" % fid)
        else:
            lines.append("REVIEW %s" % fid)
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "register, lock, one patch commit, query and stats", """
DEV d1 Ada 8
DEV d2 Bob 6
FILE f1 src/app.py d1 40
QUERY f1
OPEN f1 d2
EDIT f1 d2 5 9 3
COMMIT f1 d2
QUERY f1
STATS
"""),
    ("02_smoke_workflow", "smoke", "two files, two commits, review ranking, top rank and undo", """
DEV d1 Ada 9
DEV d2 Bob 8
DEV d3 Cy 7
FILE f1 lib/core.c d1 120
FILE f2 lib/util.c d2 60
OPEN f1 d2
EDIT f1 d2 1 10 12
EDIT f1 d2 40 40 0
COMMIT f1 d2
OPEN f2 d1
EDIT f2 d1 59 60 5
COMMIT f2 d1
REVIEW f2
TOP 2
STATS
QUERY f2
UNDO
"""),
    ("03_func_registry", "functional", "registry validation: duplicates, bad skills, missing owners", """
DEV d1 Ada 5
DEV d1 Dup 7
DEV d2 Ada 6
DEV d3 Bo 0
DEV d4 Cy 11
DEV d5 Dee 10
FILE f1 a/b.py d1 10
FILE f1 a/b.py d5 20
FILE f2 a/b.py d5 20
FILE f3 a/c.py d9 20
FILE f4 a/c.py d5 0
FILE f5 a/d.py d5 7
QUERY f5
FIND a/
"""),
    ("04_func_open_lock", "functional", "exclusive locks, duplicate open, missing entities, empty commit", """
DEV d1 A 5
DEV d2 B 6
DEV d3 C 7
FILE f1 x/y.py d1 30
OPEN f1 d2
OPEN f1 d3
OPEN f1 d2
OPEN f2 d2
OPEN f1 d9
EDIT f1 d3 1 2 1
EDIT f1 d9 1 2 1
COMMIT f1 d3
COMMIT f1 d2
QUERY f1
OPEN f1 d2
"""),
    ("05_func_edit_bounds", "functional", "patch span limits, reversed spans, zero-line replacements", """
DEV d1 A 5
DEV d2 B 5
FILE f1 m.py d1 20
OPEN f1 d2
EDIT f1 d2 1 1 1
EDIT f1 d2 20 20 3
EDIT f1 d2 21 22 1
EDIT f1 d2 5 4 1
EDIT f1 d2 0 4 1
EDIT f1 d2 1 -2 1
EDIT f1 d2 1 2 100001
EDIT f1 d2 3 4 0
QUERY f1
COMMIT f1 d2
QUERY f1
"""),
    ("06_func_commit_merge", "functional", "adjacent and overlapping patch coalescing with delta math", """
DEV d1 A 5
DEV d2 B 5
FILE f1 q.py d1 50
OPEN f1 d2
EDIT f1 d2 10 12 4
EDIT f1 d2 13 15 2
EDIT f1 d2 30 39 5
EDIT f1 d2 35 35 5
EDIT f1 d2 50 50 0
COMMIT f1 d2
QUERY f1
STATS
"""),
    ("07_func_undo_chain", "functional", "undo of commit, file and developer registrations in stack order", """
DEV d1 A 5
DEV d2 B 6
FILE f1 a.py d1 10
OPEN f1 d2
EDIT f1 d2 1 5 8
COMMIT f1 d2
UNDO
QUERY f1
UNDO
QUERY f1
UNDO
UNDO
TOP 5
STATS
UNDO
"""),
    ("08_func_review_ranking", "functional", "reviewer selection by skill, lock load and id tie-break", """
DEV d1 Ow 10
DEV d2 Hi 9
DEV d3 Al 9
DEV d4 Lo 9
DEV d5 Mid 5
FILE f1 core.py d1 20
FILE f2 aux.py d1 10
OPEN f2 d3
REVIEW f1
REVIEW f2
OPEN f1 d2
REVIEW f1
"""),
    ("09_func_top_ties", "functional", "leaderboard ordering by commits, lines changed and id", """
DEV d1 A 5
DEV d2 B 5
DEV d3 C 5
FILE f1 a.py d1 30
FILE f2 b.py d2 30
FILE f3 c.py d3 30
OPEN f1 d1
EDIT f1 d1 1 10 10
COMMIT f1 d1
OPEN f2 d2
EDIT f2 d2 1 10 10
COMMIT f2 d2
TOP 3
OPEN f3 d3
EDIT f3 d3 1 1 5
COMMIT f3 d3
TOP 2
TOP 50
TOP 0
"""),
    ("10_func_query_find_cross", "functional", "cross-command state: substring scans and post-commit query", """
DEV d1 A 9
DEV d2 B 8
FILE f1 src/main.py d1 40
FILE f2 src/store.py d2 25
FILE f3 test/main_test.py d2 15
FILE f4 docs/readme.md d1 8
FIND src
FIND main
FIND zzz
FIND /
OPEN f1 d2
EDIT f1 d2 1 5 2
COMMIT f1 d2
QUERY f3
TOP 5
"""),
    ("11_edge_empty", "boundary", "whitespace-only input produces no output", """
"""),
    ("12_edge_thresholds", "boundary", "inclusive limits for skill, file size, top-K and single-line files", """
DEV d1 A 1
DEV d2 B 10
FILE f1 t.py d1 1
OPEN f1 d2
EDIT f1 d2 1 1 1
COMMIT f1 d2
TOP 1
DEV d3 C 0
DEV d4 D 11
FILE f2 u.py d2 100000
FILE f3 v.py d2 100001
TOP 50
TOP 51
UNDO
QUERY f2
"""),
    ("13_edge_zero_neg_extremes", "boundary", "zero-line replacement, negative tokens and shrink-to-zero guard", """
DEV d1 A 5
FILE f1 z.py d1 100
OPEN f1 d1
EDIT f1 d1 1 100 1
COMMIT f1 d1
EDIT f1 d1 1 1 0
QUERY f1
STATS
OPEN f1 d1
EDIT f1 d1 1 1 0
COMMIT f1 d1
QUERY f1
EDIT f1 d1 -1 1 1
EDIT f1 d1 1 1 -5
DEV -bad Bad 3
FILE f2 p.py d1 100000
"""),
    ("14_edge_single_and_ties", "boundary", "single developer and single file degenerate paths", """
DEV d1 Solo 1
FILE f1 only.py d1 1
QUERY f1
REVIEW f1
TOP 5
STATS
OPEN f1 d1
EDIT f1 d1 1 1 1
COMMIT f1 d1
QUERY f1
REVIEW f1
STATS
UNDO
STATS
"""),
    ("15_cf_early_exits", "control_flow", "guard clauses on short commands plus QUIT mid-stream exit", """
DEV d1 A 5
DEV d2 B 6
FILE f1 a.py d1 10
OPEN f1 d2
EDIT f1 d2 1 3 20
COMMIT f1 d2
BOGUS
DEV
DEV d3
QUIT
DEV d9 Z 9
"""),
    ("16_cf_loop_continue_break", "control_flow", "alternating locks, repeated commits and drain loops", """
DEV d1 A 3
DEV d2 B 4
FILE f1 a.py d1 30
OPEN f1 d2
EDIT f1 d2 1 2 5
EDIT f1 d2 2 2 5
EDIT f1 d2 30 30 0
COMMIT f1 d2
OPEN f1 d1
EDIT f1 d1 1 1 3
COMMIT f1 d1
TOP 5
FIND .py
STATS
UNDO
UNDO
QUERY f1
REVIEW f1
FIND py
"""),
    ("17_err_syntax_args", "error_handling", "truncated arity and bad numeric tokens followed by recovery", """
DEV
DEV d1
DEV d1 A
DEV d1 A 5 extra
DEV d1 A x
FILE f1 a.py
FILE f1 a.py d1
FILE f1 a.py d1 x
OPEN
OPEN f1
EDIT f1 d1
EDIT f1 d1 1 2
QUERY
FIND
TOP
STATS extra
UNDO extra
DEV d1 A 5
FILE f1 a.py d1 10
QUERY f1
"""),
    ("18_err_domain_recovery", "error_handling", "busy/lock/range domain errors then valid recovery commits", """
DEV d1 A 5
DEV d2 B 6
FILE f1 a.py d1 10
FILE f2 b.py d2 5
OPEN f1 d2
OPEN f1 d2
EDIT f1 d1 1 1 1
EDIT f1 d2 11 12 1
EDIT f1 d2 1 2 1
COMMIT f1 d1
COMMIT f1 d2
QUERY f1
UNDO
QUERY f1
REVIEW f2
TOP 0
STATS
"""),
    ("19_stress_scale", "stress", "600 seeded mixed commands across 10 devs and 8 files", ""),
    ("20_stress_adversarial_churn", "stress", "232 seeded churn commands interleaving add, edit, commit and undo", ""),
    ("21_func_stats_median", "functional", "integer mean, even/odd median and churn basis points", """
DEV d1 A 1
DEV d2 B 2
DEV d3 C 3
FILE f1 a d1 10
FILE f2 b d2 20
FILE f3 c d3 33
STATS
OPEN f3 d2
EDIT f3 d2 1 10 30
COMMIT f3 d2
FILE f4 d d3 40
STATS
TOP 3
"""),
    ("22_edge_capacity", "boundary", "registry capacity boundaries at 64 developers and 64 files", ""),
]

CAPACITY = []
for i in range(64):
    CAPACITY.append("DEV d%02d Dev%d %d" % (i, i, 1 + i % 10))
CAPACITY.append("DEV d64 Overflow 5")
for i in range(64):
    CAPACITY.append("FILE f%02d src/file%d.py d%02d %d" % (i, i, i, 3 + i))
CAPACITY.append("FILE f64 src/over.py d00 5")
CAPACITY.append("STATS")


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, text in CASES:
        if cid == "19_stress_scale":
            body = "\n".join(stress_scale()) + "\n"
        elif cid == "20_stress_adversarial_churn":
            body = "\n".join(stress_churn()) + "\n"
        elif cid == "22_edge_capacity":
            body = "\n".join(CAPACITY) + "\n"
        else:
            body = block(text)
        in_path = os.path.join(CASES_DIR, cid + ".in")
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(body)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(ROOT, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
