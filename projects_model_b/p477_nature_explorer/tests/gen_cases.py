#!/usr/bin/env python3
"""Deterministic protocol case generator for Nature Explorer (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(7777)
HABITATS = ("desert", "forest", "grassland", "pond", "reef", "tundra")
KINDS = ("animal", "plant")
WEATHERS = ("cloudy", "foggy", "rainy", "sunny")


def sp(sid, kind="plant", habitat="forest", rarity=2, name=None):
    return "SPECIES sid=%s name=%s kind=%s habitat=%s rarity=%d" % (
        sid, name or sid, kind, habitat, rarity)


def ob(oid, sid, count=2, conf=70, weather="sunny"):
    return "OBSERVE oid=%s sid=%s count=%d conf=%d weather=%s" % (
        oid, sid, count, conf, weather)


def up(oid, **fields):
    parts = ["UPDATE oid=" + oid]
    for key in sorted(fields):
        parts.append("%s=%s" % (key, fields[key]))
    return " ".join(parts)


def lb(n, **fields):
    parts = ["LEADERBOARD n=%d" % n]
    for key in sorted(fields):
        parts.append("%s=%s" % (key, fields[key]))
    return " ".join(parts)


def rep(**fields):
    parts = ["REPORT"]
    for key in sorted(fields):
        parts.append("%s=%s" % (key, fields[key]))
    return " ".join(parts)


def case_basic():
    return [sp("fern", rarity=2), sp("heron", "animal", "pond", 3),
            ob("a1", "fern", 4, 75, "cloudy"), ob("a2", "heron", 2, 60, "rainy"),
            rep(), lb(2), "EXIT"]


def case_workflow():
    return [sp("moss", rarity=1), ob("w1", "moss", 5, 40, "foggy"), rep(),
            up("w1", conf=90), rep(), "REMOVE oid=w1", rep(),
            "ROLLBACK n=1", rep(), "EXIT"]


def case_catalog():
    lines = [sp("alder", rarity=1), sp("birch", rarity=3),
             sp("cactus", "plant", "desert", 4),
             sp("dolphin", "animal", "reef", 5),
             sp("egret", "animal", "pond", 2),
             sp("alder", rarity=2), sp("fox", "animal", "tundra", 3),
             sp("frog", "animal", "pond", 1),
             sp("guava", "plant", "grassland", 2),
             sp("hare", "animal", "grassland", 4),
             rep(), lb(4), rep(habitat="reef"), "EXIT"]
    return lines


def case_points():
    lines = [sp("p5", rarity=5), sp("p4", "plant", "forest", 4),
             sp("p3", "animal", "pond", 3), sp("p2", "plant", "grassland", 2),
             sp("p1", "animal", "desert", 1),
             ob("q5", "p5", 3, 33), ob("q4", "p4", 7, 50),
             ob("q3", "p3", 9, 11), ob("q2", "p2", 99, 1),
             ob("q1", "p1", 1, 100), rep(), lb(5), "EXIT"]
    return lines


def case_update():
    lines = [sp("fern", rarity=2), ob("u1", "fern", 10, 50),
             ob("u2", "fern", 4, 25, "rainy"), ob("u3", "fern", 7, 90, "cloudy"),
             up("u1", count=3), up("u2", conf=100),
             up("u3", weather="rainy"), up("u1", conf=0),
             up("u9", conf=50), "UPDATE oid=u1", up("u1", count=0),
             rep(), lb(3), up("u1", count=99, conf=100), rep(), "EXIT"]
    return lines


def case_remove():
    lines = [sp("fern", rarity=2), sp("owl", "animal", "forest", 4),
             sp("reed", "plant", "pond", 1),
             ob("r1", "fern", 3, 80), ob("r2", "owl", 2, 90),
             ob("r3", "reed", 6, 30), ob("r4", "owl", 1, 10),
             ob("r5", "fern", 2, 55), rep(), "REMOVE oid=r2", rep(),
             lb(3), "REMOVE oid=r2", rep(), "ROLLBACK n=1", rep(),
             lb(3), "EXIT"]
    return lines


def case_ties():
    lines = [sp("zeta", rarity=4), sp("alpha", rarity=4),
             sp("beta", "plant", "forest", 2), sp("gamma", "plant", "forest", 5),
             ob("t1", "zeta", 4, 25), ob("t2", "alpha", 5, 20),
             ob("t3", "beta", 10, 20), ob("t4", "gamma", 3, 0),
             lb(4), lb(2), lb(1), rep(), "EXIT"]
    return lines


def case_filters():
    lines = [sp("fern", rarity=2), sp("oak", rarity=3),
             sp("newt", "animal", "pond", 4), sp("owl", "animal", "forest", 5),
             sp("cactus", "plant", "desert", 1),
             ob("f1", "fern", 2, 0), ob("f2", "oak", 3, 20),
             ob("f3", "newt", 1, 40), ob("f4", "owl", 4, 60),
             ob("f5", "fern", 5, 80), ob("f6", "cactus", 2, 100),
             rep(habitat="forest"), rep(kind="animal"),
             rep(min_conf=40, max_conf=80), rep(min_conf=100),
             rep(habitat="reef"), rep(kind="plant", min_conf=0, max_conf=20),
             "REPORT min_conf=90 max_conf=10", "REPORT bogus=1", "EXIT"]
    return lines


def case_rollback():
    lines = [sp("a", rarity=2), sp("b", "animal", "pond", 3),
             ob("b1", "a", 2, 30), ob("b2", "b", 1, 60),
             ob("b3", "a", 4, 90), up("b1", conf=100), "REMOVE oid=b2",
             rep(), "ROLLBACK n=2", rep(), lb(2),
             "ROLLBACK n=1", rep(), "ROLLBACK n=2", rep(),
             "ROLLBACK n=0", "ROLLBACK n=99", rep(), "EXIT"]
    return lines


def case_cross_state():
    lines = [sp("fern", rarity=2), sp("owl", "animal", "forest", 4),
             ob("c1", "fern", 3, 50), ob("c2", "owl", 2, 80),
             up("c1", conf=100), "REMOVE oid=c2", rep(), lb(2),
             "ROLLBACK n=3", rep(), lb(2),
             sp("moss", rarity=1), ob("c3", "moss", 7, 20),
             rep(habitat="forest"), lb(3, kind="plant"), rep(), "EXIT"]
    return lines


def case_empty():
    return ["", "   ", rep(), lb(3), rep(habitat="pond"), "", "EXIT", rep()]


def case_thresholds():
    lines = [sp("t1", rarity=1), sp("t2", "animal", "pond", 5),
             ob("h1", "t1", 1, 0), ob("h2", "t2", 99, 100),
             up("h2", conf=0), lb(1), lb(50), rep(),
             "ROLLBACK n=1", rep(), "ROLLBACK n=4", lb(3),
             "ROLLBACK n=1", "ROLLBACK n=50", "ROLLBACK n=2049", rep(), "EXIT"]
    return lines


def case_extremes():
    lines = [sp("x", rarity=0), sp("x", rarity=6),
             "SPECIES sid=x name=x kind=plant habitat=forest rarity=2 count=1",
             sp("x", rarity=1, habitat="reef"),
             ob("o1", "x", 0, 50), ob("o1", "x", -1, 50),
             ob("o1", "x", 1, -1), ob("o1", "x", 1, 101),
             ob("o1", "x", 999999999999999, 50),
             "OBSERVE oid=o1 sid=x count=+5 conf=50 weather=sunny",
             "OBSERVE oid=o1 sid=x count=1 conf=+5 weather=sunny",
             "ROLLBACK n=0", "ROLLBACK n=-5",
             lb(0), lb(-3), up("zz", count=100),
             ob("o1", "x", 1, 0), rep(), lb(1), "EXIT"]
    return lines


def case_single():
    lines = [sp("solo", "animal", "tundra", 3), ob("one", "solo", 1, 50),
             rep(), lb(1), sp("twin", "animal", "tundra", 3),
             ob("two", "twin", 1, 50), lb(2), rep(), "EXIT"]
    return lines


def case_early_exits():
    return [sp("fern", rarity=2), ob("e1", "fern", 2, 50), rep(),
            "EXIT trailing=1", rep(), "EXIT", rep(), lb(1)]


def case_loop_flow():
    return ["", "SPECIES sid=bad name=bad kind=fungus habitat=forest rarity=2",
            "   ", sp("reed", "plant", "pond", 2), "FROBNICATE now=1",
            sp("owl", "animal", "forest", 4), ob("l1", "reed", 2, 30),
            ob("l2", "ghost", 1, 50), "", rep(habitat="pond"),
            rep(habitat="forest"), rep(min_conf=0, max_conf=30), lb(2),
            "QUIT", rep()]


def case_syntax():
    return [sp("fern") + " extra=1",
            "SPECIES sid=x sid=y name=z kind=plant habitat=forest rarity=2",
            "SPECIES sid=x name=y kind=plant habitat=forest rarity",
            "SPECIES =x name=y kind=plant habitat=forest rarity=2",
            "species sid=x name=y kind=plant habitat=forest rarity=2",
            "FROBNICATE", ob("o1", "fern", 1, 50), "REPORT bogus=1",
            "LEADERBOARD", "LEADERBOARD n=2 extra=1", "ROLLBACK",
            "ROLLBACK n=abc", "UPDATE", "REMOVE oid=o1 extra=1",
            sp("fern"), rep(), "EXIT"]


def case_recovery():
    return [sp("fern", rarity=2), sp("fern", rarity=3),
            ob("d1", "fern", 3, 70), ob("d1", "fern", 2, 50),
            ob("d2", "ghost", 1, 10), up("d9", conf=80), "REMOVE oid=d9",
            "ROLLBACK n=3", rep(habitat="forest"),
            sp("owl", "animal", "forest", 4), ob("d2", "owl", 1, 90),
            up("d2", conf=100), lb(3), rep(), "EXIT"]


def case_rank_filter():
    return [sp("fern", rarity=2), sp("owl", "animal", "forest", 4),
            sp("reed", "plant", "pond", 1), sp("newt", "animal", "pond", 5),
            ob("g1", "fern", 4, 50), ob("g2", "owl", 2, 80),
            ob("g3", "reed", 9, 90), ob("g4", "newt", 1, 10),
            lb(3, habitat="forest"), lb(2, kind="animal"),
            lb(1, habitat="pond", kind="plant"), lb(4, habitat="reef"),
            lb(1), rep(habitat="pond"), "EXIT"]


def case_rollback_min():
    return [sp("a"), sp("b", "animal", "pond", 3),
            ob("m1", "a", 2, 40), ob("m2", "b", 1, 70), rep(),
            "ROLLBACK n=1", rep(), "ROLLBACK n=1", rep(),
            "ROLLBACK n=1", rep(), "ROLLBACK n=2", rep(), lb(2), "EXIT"]


def case_stress_scale():
    lines = []
    for i in range(48):
        lines.append(sp("sp%02d" % i, KINDS[i % 2], HABITATS[i % 6],
                        i % 5 + 1))
    lines.append(rep())
    for i in range(420):
        sid = "sp%02d" % RNG.randrange(48)
        lines.append(ob("ob%03d" % i, sid, RNG.randrange(1, 100),
                        RNG.randrange(0, 101), WEATHERS[RNG.randrange(4)]))
        if i % 42 == 41:
            lines.append(rep())
        if i % 60 == 59:
            lines.append(lb(RNG.randrange(1, 8)))
    for i in range(130):
        target = RNG.randrange(420)
        lines.append(up("ob%03d" % target, conf=RNG.randrange(0, 101)))
        if i % 32 == 31:
            lines.append(rep(kind=KINDS[RNG.randrange(2)]))
    for _ in range(30):
        lines.append(lb(6))
    lines.append("ROLLBACK n=9")
    lines.append("ROLLBACK n=1")
    lines.append(rep())
    lines.append("EXIT")
    return lines


def case_churn():
    lines = []
    for cycle in range(60):
        if cycle < 12:
            lines.append(sp("ch%02d" % cycle, KINDS[cycle % 2],
                            HABITATS[cycle % 6], cycle % 5 + 1))
        sid = "ch%02d" % (cycle % 12)
        oid = "co%03d" % cycle
        lines.append(ob(oid, sid, 1 + cycle % 9, (cycle * 7) % 101,
                        WEATHERS[cycle % 4]))
        if cycle % 4 == 1:
            lines.append(up(oid, conf=(cycle * 11) % 101))
        if cycle % 3 == 0:
            lines.append("REMOVE oid=" + oid)
        if cycle % 5 == 0:
            lines.append("ROLLBACK n=%d" % (1 + cycle % 3))
        if cycle % 7 == 0:
            lines.append(rep(habitat=HABITATS[cycle % 6]))
        if cycle % 9 == 0:
            lines.append(lb(4))
    lines += [rep(), lb(3), "ROLLBACK n=5", rep(), "EXIT"]
    return lines


CASES = [
    ("01_smoke_basic", "smoke", case_basic,
     "catalogue two species, log two sightings, report and rank"),
    ("02_smoke_workflow", "smoke", case_workflow,
     "register, observe, update, remove, rollback full lifecycle"),
    ("03_func_species_catalog", "functional", case_catalog,
     "register ten species across habitats and reject a duplicate"),
    ("04_func_observe_points", "functional", case_points,
     "integer score floor across rarity and confidence bands"),
    ("05_func_update_recompute", "functional", case_update,
     "revision of count, confidence and weather recomputes scores"),
    ("06_func_remove_index", "functional", case_remove,
     "removal keeps the per-species index and aggregates consistent"),
    ("07_func_leaderboard_ties", "functional", case_ties,
     "multi-key tie-breaking by points, rarity then species id"),
    ("08_func_report_filters", "functional", case_filters,
     "habitat, kind and confidence range predicates on REPORT"),
    ("09_func_rollback_chain", "functional", case_rollback,
     "chained undo of update and remove operations"),
    ("10_func_cross_state", "functional", case_cross_state,
     "interleaved mutation, undo and filtered reporting"),
    ("11_edge_empty", "boundary", case_empty,
     "empty session, blank lines and empty aggregates"),
    ("12_edge_thresholds", "boundary", case_thresholds,
     "exact confidence, count, rarity and rollback boundaries"),
    ("13_edge_zero_neg_extremes", "boundary", case_extremes,
     "zero, negative, oversized and signed numeric arguments"),
    ("14_edge_single_and_ties", "boundary", case_single,
     "single-record session and an exact ranking tie"),
    ("15_cf_early_exits", "control_flow", case_early_exits,
     "EXIT with stray arguments then a clean EXIT short-circuit"),
    ("16_cf_loop_continue_break", "control_flow", case_loop_flow,
     "blank lines, bad commands and alternating filters continue"),
    ("17_err_syntax_args", "error_handling", case_syntax,
     "malformed tokens, duplicate keys and missing arguments"),
    ("18_err_domain_recovery", "error_handling", case_recovery,
     "domain conflicts followed by valid recovery commands"),
    ("19_stress_scale", "stress", case_stress_scale,
     "deterministic 600+ command scale run with undo"),
    ("20_stress_adversarial_churn", "stress", case_churn,
     "interleaved create, update, remove, rollback and query cycles"),
    ("21_func_leaderboard_filter", "functional", case_rank_filter,
     "rankings restricted by habitat and kind with EMPTY case"),
    ("22_edge_rollback_min", "boundary", case_rollback_min,
     "single-step undo until the journal is exhausted"),
]


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {"schema_version": "2.0",
                "task_id": "p477_nature_explorer",
                "default_timeout_ms": 2000,
                "float_tol": None,
                "cases": []}
    for cid, tag, builder, description in CASES:
        text = "\n".join(builder()) + "\n"
        with open(os.path.join(CASE_DIR, cid + ".in"), "w",
                  encoding="utf-8") as handle:
            handle.write(text)
        with open(os.path.join(CASE_DIR, cid + ".out"), "w",
                  encoding="utf-8") as handle:
            handle.write("")
        manifest["cases"].append({
            "id": cid, "tag": tag, "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out", "expected_exit_code": 0,
            "timeout_ms": 2000, "description": description})
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
