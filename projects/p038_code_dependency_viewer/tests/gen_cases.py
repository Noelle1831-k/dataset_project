"""Deterministic case generator for p038_code_dependency_viewer.

Writes tests/cases/*.in plus tests/manifest.json. Outputs (.out) are produced
by `smoke_runner.py --record-oracle` from the Python reference engine.
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")

CASES = []


def add_case(cid, tag, desc, cmds):
    CASES.append({
        "id": cid,
        "tag": tag,
        "description": desc,
        "text": "\n".join(cmds) + "\n",
    })


def ident(n):
    return "m" * (n - 1) + "z"


def stress_scale():
    rng = random.Random(2026)
    cmds = []
    n = 42
    for i in range(n):
        kind = "CLASS" if i % 3 == 0 else "MOD"
        cmds.append("ADD M%02d mod%02d %s %d" % (i, i, kind, (i * 37) % 500))
    for i in range(n):
        for step in (1, 3, 7):
            j = i + step
            if j < n:
                cmds.append("DEP M%02d M%02d" % (i, j))
    for i in range(n):
        cmds.append("DEP M%02d M%02d" % (i, i))
        cmds.append("DEP M%02d M%02d" % (i, (i + 5) % n))
    for i in range(0, n, 2):
        cmds.append("PATH M%02d M%02d" % (i, n - 1))
    for i in range(n):
        cmds.append("IMPACT M%02d" % i)
    for k in (0, 1, 5, 10, 50, 100):
        cmds.append("TOP %d" % k)
    for i in range(n):
        cmds.append("LIST " + ("MOD" if i % 2 else "CLASS"))
    for i in range(30):
        cmds.append("STATS")
    for i in range(20):
        cmds.append("DEL M%02d" % rng.randint(0, n - 1))
    for i in range(30):
        cmds.append("UNDO")
    for i in range(20):
        cmds.append("ADD X%02d extra MOD %d" % (i, i * 11))
    for i in range(20):
        cmds.append("PATH X%02d M00" % i)
    cmds.append("STATS")
    cmds.append("LIST ALL")
    cmds.append("QUIT")
    return cmds


def stress_churn():
    rng = random.Random(2026)
    cmds = []
    live = []
    for i in range(60):
        mid = "N%03d" % i
        cmds.append("ADD %s node%d MOD %d" % (mid, i, (i * 13) % 97))
        live.append(mid)
        if i % 2 == 0 and len(live) > 1:
            other = live[rng.randint(0, len(live) - 1)]
            if other != mid:
                cmds.append("DEP %s %s" % (mid, other))
        if i % 5 == 0:
            cmds.append("UNDO")
        if i % 7 == 0:
            victim = live[rng.randint(0, len(live) - 1)]
            cmds.append("DEL " + victim)
        if i % 4 == 0:
            cmds.append("TOP 4")
        if i % 6 == 0:
            cmds.append("STATS")
    for i in range(1, 40):
        cmds.append("DEP N%03d N%03d" % (i, (i * 3) % 60))
    for i in range(0, 40, 3):
        cmds.append("IMPACT N%03d" % i)
    for i in range(0, 60, 5):
        cmds.append("PATH N%03d N%03d" % (i, (i + 17) % 60))
    for i in range(25):
        cmds.append("UNDO")
    for i in range(10):
        cmds.append("ADD BAD%d bad MOD -1" % i)
        cmds.append("DEP BAD%d N000" % i)
    cmds.append("LIST MOD")
    cmds.append("TOP 6")
    cmds.append("STATS")
    cmds.append("QUIT")
    return cmds


add_case("01_smoke_basic", "smoke", "add three modules, link them, path and stats", [
    "ADD core core MOD 120",
    "ADD util util CLASS 45",
    "ADD api api MOD 260",
    "DEP api core",
    "DEP api util",
    "DEP core util",
    "PATH api util",
    "IMPACT util",
    "STATS",
    "LIST MOD",
    "TOP 3",
    "QUIT",
])

add_case("02_smoke_workflow", "smoke", "workflow with undo rollback of last edge", [
    "ADD a alpha MOD 10",
    "ADD b beta CLASS 30",
    "ADD c gamma MOD 20",
    "DEP a b",
    "DEP b c",
    "IMPACT c",
    "TOP 2",
    "UNDO",
    "IMPACT c",
    "PATH a c",
    "DEL b",
    "LIST ALL",
    "STATS",
    "QUIT",
])

add_case("03_func_add_del", "functional", "node deletion drops incident edges", [
    "ADD x x1 MOD 7",
    "ADD y y1 CLASS 9",
    "ADD z z1 MOD 0",
    "DEP x y",
    "DEP y z",
    "DEP x z",
    "DEL y",
    "LIST ALL",
    "STATS",
    "PATH x z",
    "DEL x",
    "DEL z",
    "STATS",
    "QUIT",
])

add_case("04_func_dep_dedup", "functional", "duplicate edge and self edge rejection", [
    "ADD p p1 MOD 5",
    "ADD q q1 CLASS 6",
    "DEP p q",
    "DEP p q",
    "DEP q p",
    "DEP q q",
    "DEP p p",
    "DEP p ghost",
    "DEP ghost p",
    "PATH p q",
    "PATH q p",
    "LIST ALL",
    "QUIT",
])

add_case("05_func_path_bfs", "functional", "breadth first shortest path with choke nodes", [
    "ADD n1 one MOD 10",
    "ADD n2 two MOD 20",
    "ADD n3 three MOD 30",
    "ADD n4 four MOD 40",
    "ADD n5 five MOD 50",
    "ADD n6 six MOD 60",
    "DEP n1 n2",
    "DEP n2 n4",
    "DEP n1 n3",
    "DEP n3 n4",
    "DEP n4 n5",
    "DEP n5 n6",
    "DEP n1 n6",
    "PATH n1 n4",
    "PATH n1 n6",
    "PATH n2 n6",
    "PATH n4 n1",
    "PATH n3 n3",
    "IMPACT n4",
    "IMPACT n6",
    "QUIT",
])

add_case("06_func_impact", "functional", "reverse transitive impact closure", [
    "ADD base base MOD 100",
    "ADD lib lib CLASS 50",
    "ADD svc svc MOD 200",
    "ADD web web MOD 300",
    "ADD test test CLASS 20",
    "DEP lib base",
    "DEP svc lib",
    "DEP svc base",
    "DEP web svc",
    "DEP test svc",
    "IMPACT base",
    "IMPACT lib",
    "IMPACT svc",
    "IMPACT web",
    "IMPACT test",
    "STATS",
    "QUIT",
])

add_case("07_func_top_ranking", "functional", "impact then lines then id tie breaking", [
    "ADD t1 t1 MOD 40",
    "ADD t2 t2 MOD 40",
    "ADD t3 t3 MOD 40",
    "ADD t4 t4 CLASS 400",
    "ADD t5 t5 MOD 4",
    "DEP t1 t4",
    "DEP t2 t4",
    "DEP t5 t4",
    "TOP 3",
    "TOP 10",
    "TOP 0",
    "IMPACT t4",
    "STATS",
    "QUIT",
])

add_case("08_func_list_filter", "functional", "kind filter listing with degree columns", [
    "ADD m1 m1 MOD 10",
    "ADD c1 c1 CLASS 20",
    "ADD m2 m2 MOD 30",
    "ADD c2 c2 CLASS 40",
    "DEP m1 c1",
    "DEP m2 c1",
    "DEP c2 m2",
    "LIST MOD",
    "LIST CLASS",
    "LIST ALL",
    "LIST FOO",
    "LIST",
    "QUIT",
])

add_case("09_func_stats", "functional", "aggregate counters and floor mean", [
    "ADD s1 s1 MOD 0",
    "ADD s2 s2 CLASS 7",
    "ADD s3 s3 MOD 3",
    "DEP s1 s2",
    "STATS",
    "DEL s1",
    "STATS",
    "ADD s4 s4 CLASS 1000000",
    "STATS",
    "TOP 4",
    "QUIT",
])

add_case("10_func_undo_chain", "functional", "repeated undo drains the snapshot stack", [
    "ADD u1 u1 MOD 1",
    "ADD u2 u2 MOD 2",
    "ADD u3 u3 MOD 3",
    "DEP u1 u2",
    "DEP u2 u3",
    "UNDO",
    "UNDO",
    "UNDO",
    "LIST ALL",
    "STATS",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
    "QUIT",
])

add_case("11_edge_empty", "boundary", "blank and whitespace only stdin", [
    "",
    "   ",
    "\t",
    "",
])

add_case("12_edge_thresholds", "boundary", "lines bounds 0 and 1000000 with overflow", [
    "ADD k0 k0 MOD 0",
    "ADD k1 k1 MOD 1000000",
    "ADD k2 k2 MOD 1000001",
    "ADD k3 k3 MOD -1",
    "ADD k4 k4 MOD +5",
    "ADD k5 k5 MOD 007",
    "ADD k6 k6 MOD 999999999",
    "STATS",
    "TOP 2",
    "QUIT",
])

add_case("13_edge_zero_neg_extremes", "boundary", "identifier length bounds and negative numbers", [
    "ADD " + ident(32) + " nm MOD 3",
    "ADD " + ident(33) + " nm MOD 3",
    "ADD " + "a-b_c1" + " ab MOD 0",
    "ADD !!! bad MOD 4",
    "ADD q q MOD 4",
    "DEP q q",
    "DEP q " + ident(32),
    "TOP -1",
    "TOP 999999999",
    "TOP +2",
    "IMPACT q",
    "STATS",
    "UNDO",
    "UNDO",
    "STATS",
    "QUIT",
])

add_case("14_edge_single_and_ties", "boundary", "single node graph, self path, undo to empty", [
    "ADD only only MOD 0",
    "PATH only only",
    "IMPACT only",
    "TOP 1",
    "LIST ALL",
    "STATS",
    "UNDO",
    "STATS",
    "LIST ALL",
    "TOP 3",
    "QUIT",
])

add_case("15_cf_early_exits", "control_flow", "guard clauses short circuit before lookup", [
    "DEP a b",
    "PATH a b",
    "IMPACT a",
    "DEL a",
    "LIST FOO",
    "TOP x",
    "STATS extra",
    "UNDO extra",
    "ADD a a MOD 3",
    "ADD b b CLASS 4",
    "DEP a b",
    "PATH a b",
    "IMPACT b",
    "DEL a",
    "PATH a b",
    "STATS",
    "QUIT",
])

add_case("16_cf_loop_continue_break", "control_flow", "deep chain plus chords exercise visited skips", [
    "ADD c1 n1 MOD 1",
    "ADD c2 n2 MOD 2",
    "ADD c3 n3 MOD 3",
    "ADD c4 n4 MOD 4",
    "ADD c5 n5 MOD 5",
    "ADD c6 n6 MOD 6",
    "ADD c7 n7 MOD 7",
    "ADD c8 n8 MOD 8",
    "DEP c1 c2",
    "DEP c2 c3",
    "DEP c3 c4",
    "DEP c4 c5",
    "DEP c5 c6",
    "DEP c6 c7",
    "DEP c7 c8",
    "DEP c1 c5",
    "DEP c2 c6",
    "DEP c3 c7",
    "PATH c1 c8",
    "PATH c1 c5",
    "IMPACT c8",
    "IMPACT c4",
    "TOP 8",
    "STATS",
    "QUIT",
])

add_case("17_err_syntax_args", "error_handling", "syntax arity and token type errors", [
    "ADD",
    "ADD a",
    "ADD a b",
    "ADD a b MOD",
    "ADD a b MOD 1 extra",
    "ADD a b KIND 1",
    "ADD a b MOD 1x",
    "ADD a b MOD 1.5",
    "DEP",
    "DEP a",
    "DEP a b c",
    "PATH",
    "PATH a",
    "IMPACT",
    "IMPACT a b",
    "TOP",
    "LIST",
    "STATS 1",
    "UNDO 1",
    "NOPE",
    "add a b MOD 1",
    "QUIT",
])

add_case("18_err_domain_recovery", "error_handling", "domain errors each followed by recovery", [
    "ADD r1 r1 MOD 10",
    "ADD r1 again MOD 10",
    "ADD r2 r2 CLASS 20",
    "DEP r1 r1",
    "DEP r1 r3",
    "DEP r1 r2",
    "DEP r1 r2",
    "PATH r1 r3",
    "IMPACT r3",
    "DEL r9",
    "DEL r2",
    "DEL r2",
    "UNDO",
    "LIST ALL",
    "ADD r3 r3 MOD 30",
    "DEP r3 r1",
    "IMPACT r1",
    "STATS",
    "QUIT",
])

add_case("19_stress_scale", "stress", "42 node layered graph with 600 commands", stress_scale())
add_case("20_stress_adversarial_churn", "stress", "interleaved add dep del undo churn", stress_churn())

add_case("21_func_graph_cycles", "functional", "cyclic graph still terminates for path and impact", [
    "ADD a a MOD 11",
    "ADD b b MOD 12",
    "ADD c c MOD 13",
    "ADD d d MOD 14",
    "ADD e e MOD 15",
    "DEP a b",
    "DEP b c",
    "DEP c d",
    "DEP d e",
    "DEP e a",
    "DEP a d",
    "PATH a d",
    "PATH d a",
    "PATH e e",
    "IMPACT a",
    "IMPACT d",
    "TOP 5",
    "STATS",
    "QUIT",
])

add_case("22_err_bad_verb_recovery", "error_handling", "unknown verbs and case sensitivity", [
    "ADD z1 z1 MOD 2",
    "Add z2 z2 MOD 2",
    "dep z1 z2",
    "STATS",
    "LIST ALL",
    "TOP 2",
    "IMPACT z1",
    "UNDO",
    "STATS",
    "QUIT",
])


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p038_code_dependency_viewer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        in_name = case["id"] + ".in"
        out_name = case["id"] + ".out"
        path = os.path.join(CASE_DIR, in_name)
        with open(path, "w", encoding="utf-8", newline="\n") as fh:
            fh.write(case["text"])
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    mpath = os.path.join(HERE, "manifest.json")
    with open(mpath, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(manifest, fh, indent=2, sort_keys=False)
        fh.write("\n")
    print("cases=%d" % len(manifest["cases"]))
    tags = {}
    for case in manifest["cases"]:
        tags[case["tag"]] = tags.get(case["tag"], 0) + 1
    for tag in sorted(tags):
        print("%s=%d" % (tag, tags[tag]))


if __name__ == "__main__":
    main()
