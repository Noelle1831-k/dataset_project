"""Deterministic case generator for the photo framing engine (20 cases)."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK = "p384_photo_framing_software"

CASES = os.path.join(HERE, "cases")


def body(name, text):
    return (name, text)


def smoke_basic():
    return "CREATE 800 600 studio\nFRAME classic 10 10 300 200 8 none\nFRAME modern 400 50 200 200 4 glow\nSTATS\nQUIT\n"


def smoke_workflow():
    return (
        "CREATE 1000 800 gallery\n"
        "FRAME artistic 0 0 400 300 12 vignette\n"
        "MOVE 1 100 50\n"
        "RESIZE 1 500 350\n"
        "EFFECT 1 shadow\n"
        "LIST area * 0\n"
        "STATS\n"
        "DELETE 1\n"
        "UNDO\n"
        "LIST border * 0\n"
        "QUIT\n"
    )


def func_create():
    return (
        "CREATE 4000 3000 wall\n"
        "FRAME classic 0 0 1000 800 20 none\n"
        "FRAME modern 1200 100 900 900 0 glow\n"
        "FRAME artistic 2500 2000 1200 900 55 shadow\n"
        "LIST id * 0\n"
        "LIST style modern 0\n"
        "STATS\n"
    )


def func_transform():
    return (
        "CREATE 2000 1500 desk\n"
        "FRAME modern 100 100 600 400 10 none\n"
        "MOVE 1 -100 -100\n"
        "MOVE 1 50 50\n"
        "MOVE 1 100000 0\n"
        "MOVE 1 -1350 0\n"
        "RESIZE 1 700 500\n"
        "RESIZE 1 5000 500\n"
        "LIST area * 0\n"
        "STATS\n"
    )


def func_effect():
    return (
        "CREATE 900 700 album\n"
        "FRAME classic 20 20 200 150 5 none\n"
        "FRAME modern 250 20 200 150 5 none\n"
        "FRAME artistic 480 20 200 150 5 none\n"
        "EFFECT 1 glow\nEFFECT 2 vignette\nEFFECT 3 shadow\n"
        "EFFECT 2 none\nEFFECT 4 glow\nEFFECT 1 blur\n"
        "DELETE 2\nDELETE 2\n"
        "LIST id * 0\nSTATS\n"
    )


def func_undo():
    return (
        "CREATE 1200 900 studio\n"
        "FRAME classic 10 10 300 200 6 none\n"
        "MOVE 1 40 40\n"
        "RESIZE 1 500 300\n"
        "EFFECT 1 glow\n"
        "DELETE 1\n"
        "UNDO\nUNDO\nUNDO\nUNDO\nUNDO\nUNDO\n"
        "LIST id * 0\nSTATS\n"
    )


def func_order():
    return (
        "CREATE 3000 3000 studio\n"
        "FRAME classic 0 0 100 100 1 none\n"
        "FRAME modern 500 0 200 50 2 glow\n"
        "FRAME artistic 900 0 300 300 3 shadow\n"
        "FRAME classic 1200 0 400 100 4 vignette\n"
        "LIST x * 0\nLIST y * 0\nLIST area * 0\nLIST border * 0\nLIST id * 0\n"
    )


def func_filter():
    return (
        "CREATE 2000 2000 bench\n"
        "FRAME classic 10 10 100 100 0 none\n"
        "FRAME modern 200 10 100 100 5 glow\n"
        "FRAME artistic 400 10 100 100 10 shadow\n"
        "FRAME classic 600 10 100 100 20 vignette\n"
        "LIST id classic 0\nLIST id modern 5\nLIST id * 10\nLIST id * 21\nLIST area artistic 0\n"
    )


def func_stats():
    return (
        "CREATE 1000 1000 square\n"
        "FRAME classic 0 0 100 100 3 none\n"
        "FRAME classic 100 0 100 100 1 glow\n"
        "FRAME modern 200 0 100 100 7 shadow\n"
        "FRAME artistic 300 0 100 100 2 vignette\n"
        "FRAME artistic 400 0 100 50 0 none\n"
        "STATS\nDELETE 5\nSTATS\nDELETE 3\nSTATS\n"
    )


def func_cross():
    return (
        "CREATE 500 500 tiny\n"
        "FRAME classic 0 0 500 500 9 glow\nSTATS\n"
        "DELETE 1\nSTATS\nUNDO\nSTATS\n"
        "RESIZE 1 250 250\nSTATS\n"
        "MOVE 1 250 250\nLIST area * 0\nSTATS\n"
    )


def edge_empty():
    return "\n   \n\t\n\n  \n"


def edge_thresholds():
    rows = ["CREATE 100 100 unit"]
    w = [99, 100, 101, 50]
    for k in w:
        rows.append("FRAME classic 0 0 %d 10 0 none" % k)
    rows.append("FRAME classic 1 0 100 10 0 none")
    rows.append("FRAME classic 0 1 10 99 0 none")
    rows.append("FRAME classic 0 0 10 100 0 none")
    rows.append("FRAME classic 0 0 10 101 0 none")
    rows.append("STATS")
    return "\n".join(rows) + "\n"


def edge_zero_neg():
    return (
        "CREATE 10 10 z\n"
        "FRAME classic 0 0 10 10 0 none\n"
        "MOVE 1 -1 0\nMOVE 1 0 -1\nMOVE 1 -100000 0\nMOVE 1 0 0\n"
        "RESIZE 1 1 1\nMOVE 1 9 9\nMOVE 1 -9 -9\n"
        "FRAME classic 0 0 0 10 0 none\n"
        "FRAME classic -5 -5 10 10 0 none\n"
        "FRAME classic 0 0 10 10 1001 none\n"
        "LIST id * 0\nSTATS\n"
    )


def edge_ties():
    return (
        "CREATE 900 900 t\n"
        "FRAME classic 0 0 60 60 5 none\n"
        "FRAME modern 100 0 60 60 5 glow\n"
        "FRAME artistic 200 0 60 60 5 shadow\n"
        "FRAME classic 300 0 60 60 5 vignette\n"
        "FRAME modern 400 0 60 60 5 none\n"
        "LIST area * 0\nLIST border * 0\nLIST x * 5\nSTATS\nUNDO\nUNDO\nLIST area * 0\n"
    )


def cf_early():
    return (
        "FRAME classic 0 0 10 10 0 none\n"
        "STATS\n"
        "MOVE 1 0 0\n"
        "UNDO\n"
        "CREATE 200 200 c\n"
        "MOVE 1 0 0\nDELETE 9\nUNDO\n"
        "QUIT\n"
        "STATS\nLIST id * 0\n"
    )


def cf_loops():
    return (
        "CREATE 1000 1000 pad\n"
        "FRAME classic 0 0 10 10 0 none\n"
        "FRAME modern 10 0 20 20 1 glow\n"
        "FRAME artistic 30 0 30 30 2 shadow\n"
        "FRAME classic 60 0 40 40 3 vignette\n"
        "FRAME modern 100 0 50 50 4 none\n"
        "FRAME artistic 150 0 60 60 5 glow\n"
        "LIST id * 6\n"
        "LIST id classic 3\n"
        "LIST id modern 0\n"
        "LIST area * 2\n"
        "LIST border * 4\n"
        "STATS\n"
    )


def err_syntax():
    return (
        "CREATE\n"
        "CREATE a b c\n"
        "CREATE 10 10 BAD\n"
        "CREATE 10 10 ok\n"
        "FRAME\n"
        "FRAME classic 0 0 5 5 0\n"
        "FRAME weird 0 0 5 5 0 none\n"
        "FRAME classic 0 0 5 5 0 blur\n"
        "FRAME classic x 0 5 5 0 none\n"
        "MOVE 1 2\n"
        "MOVE x 0 0\n"
        "RESIZE 1 0 5\n"
        "EFFECT 1\n"
        "DELETE\n"
        "LIST\n"
        "LIST id\n"
        "LIST bogus * 0\n"
        "STATS extra\n"
        "UNDO extra\n"
        "BOGUS 1 2\n"
        "\n"
        "QUIT\n"
    )


def err_domain():
    return (
        "MOVE 1 0 0\n"
        "DELETE 1\n"
        "LIST id * 0\n"
        "UNDO\n"
        "CREATE 100 100 r\n"
        "UNDO\n"
        "DELETE 3\nDELETE 3\nDELETE 3\n"
        "FRAME classic 0 0 100 100 0 none\n"
        "FRAME modern 50 50 100 100 0 glow\n"
        "RESIZE 1 101 10\n"
        "MOVE 1 1 0\n"
        "RESIZE 1 99 10\n"
        "STATS\n"
        "EFFECT 9 glow\n"
        "MOVE 9 1 1\n"
        "UNDO\nUNDO\nUNDO\n"
        "LIST id * 0\nSTATS\n"
    )


def stress_scale():
    rng = random.Random(2026)
    rows = ["CREATE 2000 2000 stress"]
    styles = ["classic", "modern", "artistic"]
    effects = ["none", "glow", "shadow", "vignette"]
    live = []
    nid = 0
    for _ in range(620):
        pick = rng.randrange(100)
        if pick < 45:
            nid += 1
            live.append(nid)
            w = rng.randint(10, 200)
            h = rng.randint(10, 200)
            x = rng.randint(0, 2000 - w)
            y = rng.randint(0, 2000 - h)
            rows.append("FRAME %s %d %d %d %d %d %s" % (
                styles[rng.randrange(3)], x, y, w, h, rng.randint(0, 30),
                effects[rng.randrange(4)]))
        elif pick < 62 and live:
            fid = live[rng.randrange(len(live))]
            rows.append("MOVE %d %d %d" % (fid, rng.randint(-20, 20), rng.randint(-20, 20)))
        elif pick < 74 and live:
            fid = live[rng.randrange(len(live))]
            rows.append("RESIZE %d %d %d" % (fid, rng.randint(10, 300), rng.randint(10, 300)))
        elif pick < 84 and live:
            fid = live[rng.randrange(len(live))]
            rows.append("EFFECT %d %s" % (fid, effects[rng.randrange(4)]))
        elif pick < 92 and live:
            fid = live.pop(rng.randrange(len(live)))
            rows.append("DELETE %d" % fid)
        elif pick < 97 and live:
            rows.append("LIST %s %s %d" % (
                ["id", "area", "border", "x", "y"][rng.randrange(5)],
                ["*", "classic", "modern", "artistic"][rng.randrange(4)],
                rng.randrange(10)))
        else:
            rows.append("STATS")
    rows.append("STATS")
    return "\n".join(rows) + "\n"


def stress_churn():
    rng = random.Random(2026)
    rows = ["CREATE 1500 1200 churn"]
    styles = ["classic", "modern", "artistic"]
    effects = ["none", "glow", "shadow", "vignette"]
    live = []
    nid = 0
    for k in range(420):
        step = k % 7
        if step == 0:
            nid += 1
            live.append(nid)
            rows.append("FRAME %s %d %d %d %d %d %s" % (
                styles[rng.randrange(3)], rng.randint(0, 400), rng.randint(0, 300),
                rng.randint(50, 300), rng.randint(50, 300), rng.randint(0, 12),
                effects[rng.randrange(4)]))
        elif step == 1 and live:
            rows.append("MOVE %d %d %d" % (live[rng.randrange(len(live))],
                                            rng.randint(-30, 30), rng.randint(-30, 30)))
        elif step == 2 and live:
            rows.append("RESIZE %d %d %d" % (live[rng.randrange(len(live))],
                                              rng.randint(30, 300), rng.randint(30, 300)))
        elif step == 3 and live:
            rows.append("DELETE %d" % live.pop(rng.randrange(len(live))))
        elif step == 4:
            rows.append("UNDO")
        elif step == 5:
            rows.append("LIST area * %d" % rng.randrange(6))
        else:
            rows.append("STATS")
    rows.append("LIST id * 0")
    rows.append("STATS")
    return "\n".join(rows) + "\n"


def build():
    specs = [
        ("01_smoke_basic", "smoke", "create canvas, add two frames, stats", smoke_basic()),
        ("02_smoke_workflow", "smoke", "full frame lifecycle with undo", smoke_workflow()),
        ("03_func_create_styles", "functional", "all three frame styles", func_create()),
        ("04_func_transform", "functional", "move and resize including bounds failures", func_transform()),
        ("05_func_effect_delete", "functional", "effect changes and deletes", func_effect()),
        ("06_func_undo_chain", "functional", "deep undo chain unwinds every transition", func_undo()),
        ("07_func_sort_orders", "functional", "all list sort keys", func_order()),
        ("08_func_filter_scan", "functional", "style and border filters", func_filter()),
        ("09_func_stats_aggregate", "functional", "stats after deletes", func_stats()),
        ("10_func_cross_state", "functional", "cross-command state with undo", func_cross()),
        ("11_edge_empty", "boundary", "blank and whitespace-only stdin", edge_empty()),
        ("12_edge_thresholds", "boundary", "exact bounds equality sweep", edge_thresholds()),
        ("13_edge_zero_neg_extremes", "boundary", "zero border, negative moves, extremes", edge_zero_neg()),
        ("14_edge_single_and_ties", "boundary", "equal areas tie-break by id", edge_ties()),
        ("15_cf_early_exits", "control_flow", "guard clauses and QUIT early exit", cf_early()),
        ("16_cf_loop_continue_break", "control_flow", "filter loop continuations", cf_loops()),
        ("17_err_syntax_args", "error_handling", "bad arity, types and sort keys", err_syntax()),
        ("18_err_domain_recovery", "error_handling", "domain errors followed by recovery", err_domain()),
        ("19_stress_scale", "stress", "620 deterministic commands at scale", stress_scale()),
        ("20_stress_adversarial_churn", "stress", "interleaved add/update/delete/undo churn", stress_churn()),
    ]
    return specs


def main():
    os.makedirs(CASES, exist_ok=True)
    specs = build()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, text in specs:
        in_name = cid + ".in"
        with open(os.path.join(CASES, in_name), "w", encoding="utf-8") as fh:
            fh.write(text)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("wrote %d cases" % len(specs))


if __name__ == "__main__":
    main()
