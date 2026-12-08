#!/usr/bin/env python3
"""Generate the deterministic panorama-stitcher acceptance corpus."""

import json
import os
import random

RNG = random.Random(7777)
HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")

FIELDS = ("exposure", "width", "height", "rotation", "overlap", "tint")
MODES = ("linear", "wide", "crop")


def reg(fid, width, height, exposure=5000, rotation=0, overlap=20, tint=0):
    return ("REGISTER id=%s width=%d height=%d exposure=%d rotation=%d "
            "overlap=%d tint=%d") % (fid, width, height, exposure, rotation,
                                     overlap, tint)


def case_01():
    lines = [
        reg("img_a", 1024, 768, 5200, 2, 25, 3),
        reg("img_b", 1024, 768, 5000, 0, 30, 0),
        reg("img_c", 1024, 768, 4800, -3, 35, -4),
        "STITCH project=alpha frames=img_a,img_b,img_c",
        "REPORT project=alpha",
        "REPORT scope=frames",
        "FILTER field=width min=1024",
        "EXIT",
    ]
    return lines


def case_02():
    lines = [
        reg("left", 1600, 900, 6100, 1, 18, 6),
        reg("mid", 1600, 900, 5900, -2, 22, 2),
        reg("right", 1600, 900, 6400, 4, 26, 9),
        "STITCH project=sweep frames=left,mid,right mode=wide",
        "UPDATE id=mid exposure=7200 rotation=-6",
        "FILTER field=exposure min=6000 sort=rotation order=desc limit=2",
        "REPORT scope=projects",
        "ROLLBACK steps=2",
        "REPORT scope=frames",
        "STITCH project=sweep frames=left,right mode=crop",
        "REPORT project=sweep",
        "QUIT",
    ]
    return lines


def case_03():
    lines = [reg("bare1", 800, 600), reg("bare2", 900, 700)]
    lines += ["UPDATE id=bare1 tint=-100", "FILTER field=tint min=-100 max=-100",
              "REPORT project=missing", "STITCH project=dup frames=bare1,bare2",
              "REPORT project=dup", "EXIT"]
    return lines


def case_04():
    lines = [reg("f1", 1200, 800, 3000, 0, 0, 0),
             reg("f2", 1200, 800, 5000, 0, 0, 0)]
    for exposure in (0, 2500, 9999, 10000, 5000):
        lines.append("UPDATE id=f1 exposure=%d" % exposure)
        lines.append("FILTER field=exposure min=%d max=%d" % (exposure, exposure))
    lines += ["UPDATE id=f2 rotation=180", "UPDATE id=f2 rotation=-180",
              "UPDATE id=f2 tint=100", "UPDATE id=f2 tint=-100",
              "REPORT scope=frames", "EXIT"]
    return lines


def case_05():
    lines = [reg("r1", 640, 480, 4100, 0, 10, 0),
             reg("r2", 640, 480, 4200, 0, 20, 0),
             reg("r3", 640, 480, 4300, 0, 30, 0),
             "REMOVE id=r2", "REMOVE id=r2",
             reg("r2", 700, 500, 4400, 5, 25, 1),
             "FILTER field=width min=640 sort=width order=desc",
             "STITCH project=after frames=r1,r2,r3",
             "REMOVE id=r1", "REMOVE id=r3",
             "REPORT project=after", "REPORT scope=frames",
             "EXIT"]
    return lines


def case_06():
    lines = [reg("s1", 1000, 500, 5000, 0, 40, 0),
             reg("s2", 1100, 620, 5100, 8, 50, 2),
             reg("s3", 900, 480, 4900, -8, 60, -2)]
    for mode in MODES:
        lines.append("STITCH project=plan_%s frames=s1,s2,s3 mode=%s" % (mode, mode))
        lines.append("REPORT project=plan_%s" % mode)
    lines += ["REPORT scope=projects", "FILTER field=height max=480",
              "FILTER field=overlap min=50 sort=overlap order=desc", "EXIT"]
    return lines


def case_07():
    lines = [reg("g%d" % index, 500 + index * 10, 300 + index * 5,
                 3000 + index * 700, index - 2, index * 9, index - 3)
             for index in range(5)]
    lines += ["FILTER field=exposure sort=exposure desc",
              "FILTER field=rotation sort=rotation order=desc limit=2",
              "FILTER field=width min=520 max=530 sort=width",
              "FILTER field=tint min=-3 max=0 sort=exposure order=desc",
              "FILTER field=overlap min=36 sort=tint limit=1",
              "FILTER field=height min=310 sort=height order=desc limit=3",
              "EXIT"]
    return lines


def case_08():
    lines = []
    for index in range(4):
        lines.append(reg("h%d" % index, 700 + index * 60, 400 + index * 30,
                         4000 + index * 500, index, 10 + index * 10, index))
    pairs = [("a", "h0,h1"), ("b", "h1,h2"), ("c", "h2,h3"), ("d", "h0,h1,h2,h3"),
             ("e", "h0,h3"), ("f", "h0,h2")]
    for pid, members in pairs:
        lines.append("STITCH project=%s frames=%s" % (pid, members))
    lines += ["REPORT scope=frames", "REPORT scope=projects",
              "REPORT project=d", "REPORT project=f", "EXIT"]
    return lines


def case_09():
    lines = [reg("j1", 500, 400, 6000, 0, 20, 0),
             reg("j2", 600, 400, 6500, 5, 25, 1)]
    lines += ["STITCH project=jp frames=j1,j2",
              "UPDATE id=j1 tint=40",
              "REMOVE id=j1",
              "ROLLBACK steps=1",
              "REPORT scope=frames",
              "ROLLBACK steps=2",
              "REPORT scope=projects",
              "ROLLBACK steps=1",
              "REPORT scope=frames",
              "ROLLBACK steps=5",
              "EXIT"]
    return lines


def case_10():
    lines = [reg("x1", 1200, 700, 4500, -4, 15, -2),
             reg("x2", 1250, 720, 4800, 3, 25, 4),
             "STITCH project=first frames=x1,x2"]
    lines += ["UPDATE id=x2 exposure=9000",
              "STITCH project=second frames=x1,x2 mode=wide",
              "STITCH project=third frames=x1,x2 mode=crop",
              "REPORT scope=projects",
              "REPORT project=first",
              "REPORT project=third",
              "FILTER field=exposure min=4700 max=9100 sort=exposure order=desc",
              "EXIT"]
    return lines


def case_11():
    lines = ["REPORT scope=frames", "REPORT scope=projects",
             "FILTER field=exposure", "FILTER field=width min=0",
             "REPORT project=ghost", "ROLLBACK steps=1",
             "REMOVE id=ghost", "REMOVE", "EXIT"]
    return lines


def case_12():
    lines = [reg("t0", 1, 1, 0, -180, 0, -100),
             reg("t1", 20000, 20000, 10000, 180, 100, 100),
             reg("t2", 1000, 600, 5000, 0, 90, 0),
             "STITCH project=extreme frames=t0,t1 mode=wide",
             "FILTER field=exposure min=0 max=0",
             "FILTER field=exposure min=10000 max=10000",
             "FILTER field=overlap min=90 max=90",
             "FILTER field=rotation min=-180 max=180",
             "FILTER field=width min=5 max=4",
             "FILTER field=exposure min=0 max=10000 limit=64",
             "FILTER limit=0",
             "EXIT"]
    return lines


def case_13():
    lines = [reg("neg", 1, 1, 0, -1, 0, -100),
             "UPDATE id=neg rotation=-180 tint=-100",
             "STITCH project=n1 frames=neg,neg",
             "STITCH project=n2 frames=neg",
             "FILTER field=height min=0 max=0",
             "FILTER field=tint min=-100 max=-100 sort=tint order=desc",
             "REPORT scope=frames",
             "ROLLBACK steps=0",
             "ROLLBACK steps=-1",
             "EXIT"]
    return lines


def case_14():
    lines = []
    for index in range(5):
        lines.append(reg("tie%d" % index, 1000, 600, 5000, 0, 20, 0))
    lines += ["FILTER field=exposure sort=exposure order=desc",
              "STITCH project=tieall frames=tie0,tie1,tie2,tie3,tie4",
              "STITCH project=tie_small frames=tie4,tie3",
              "FILTER field=width sort=exposure order=desc limit=2",
              "FILTER field=height sort=tint order=asc",
              "REPORT scope=projects",
              "REPORT project=tie_small",
              "EXIT"]
    return lines


def case_15():
    lines = [reg("e1", 640, 480), "REPORT scope=frames",
             "EXIT", "REPORT scope=projects",
             reg("e2", 640, 480), "REPORT scope=projects"]
    return lines


def case_16():
    lines = ["", "   ", "\t", reg("l1", 900, 600, 4500, 0, 20, 0), "",
             "report scope=frames",
             "FILTER field=exposure sort=exposure order=desc limit=0",
             "FILTER field=width min=800", "FILTER field=width max=700",
             reg("l2", 950, 620, 4600, 1, 22, 1),
             "update id=l2 exposure=4700", "UPDATE id=l2 exposure=4800",
             "FILTER field=exposure min=4500 max=4800 limit=1",
             "REPORT project=none", "", "EXIT"]
    return lines


def case_17():
    lines = ["REGISTER", "REGISTER id=", "REGISTER id=x width=abc height=100",
             "REGISTER id=y width=100", "REGISTER id=z width=100 height=100 extra=1",
             "REGISTER id=z width=100 width=200 height=100",
             "REGISTER =bad width=10 height=10",
             "REGISTER id=bad! width=10 height=10",
             "UPDATE id= nope",
             "UPDATE id=q exposure=1e3",
             "UPDATE id=q exposure=5000",
             "FILTER field=bogus",
             "FILTER order=sideways",
             "FILTER limit=65",
             "REPORT scope=bogus",
             "ROLLBACK",
             "ROLLBACK steps=abc",
             "NONSENSE a=1",
             "STITCH project=q1 frames=a",
             "EXIT"]
    return lines


def case_18():
    lines = [reg("d1", 1000, 700, 5000, 0, 20, 0),
             reg("d1", 1000, 700, 5000, 0, 20, 0),
             reg("bad", 0, 700), reg("bad2", 1000, 30000),
             "UPDATE id=d1 exposure=-5",
             "STITCH project=pd frames=d1,missing",
             "STITCH project=pd frames=d1,d1",
             reg("d2", 1100, 720, 5200, 2, 25, 2),
             "STITCH project=pd frames=d1,d2",
             "STITCH project=pd frames=d2,d1",
             "UPDATE id=d1 exposure=9000",
             "FILTER field=exposure min=9000 sort=exposure",
             "REPORT project=pd",
             "REMOVE id=d2", "REPORT project=pd",
             "ROLLBACK steps=1",
             "REPORT scope=frames",
             "EXIT"]
    return lines


def case_19():
    lines = []
    alive = []
    for index in range(20):
        fid = "st%02d" % index
        lines.append(reg(fid, RNG.randint(400, 2400), RNG.randint(300, 1600),
                         RNG.randint(0, 10000), RNG.randint(-180, 180),
                         RNG.randint(0, 90), RNG.randint(-100, 100)))
        alive.append(fid)
    plans = 0
    for step in range(560):
        pick = RNG.random()
        if pick < 0.22:
            fid = RNG.choice(alive)
            field = RNG.choice(FIELDS)
            value = {"exposure": RNG.randint(0, 10000), "width": RNG.randint(1, 20000),
                     "height": RNG.randint(1, 20000), "rotation": RNG.randint(-180, 180),
                     "overlap": RNG.randint(0, 100), "tint": RNG.randint(-100, 100)}[field]
            lines.append("UPDATE id=%s %s=%d" % (fid, field, value))
        elif pick < 0.36 and len(alive) >= 2:
            members = RNG.sample(alive, RNG.randint(2, min(6, len(alive))))
            plans += 1
            lines.append("STITCH project=pl%03d frames=%s mode=%s" % (
                plans, ",".join(members), RNG.choice(MODES)))
        elif pick < 0.56:
            field = RNG.choice(FIELDS)
            low, high = sorted((RNG.randint(-100, 5000), RNG.randint(0, 10000)))
            lines.append("FILTER field=%s min=%d max=%d sort=%s order=%s limit=%d" % (
                field, low, high, RNG.choice(FIELDS), RNG.choice(("asc", "desc")),
                RNG.choice((0, 1, 3, 8))))
        elif pick < 0.68:
            lines.append("REPORT scope=frames" if RNG.random() < 0.5
                         else "REPORT scope=projects")
        elif pick < 0.76 and plans:
            lines.append("REPORT project=pl%03d" % RNG.randint(1, plans))
        elif pick < 0.84:
            lines.append("ROLLBACK steps=%d" % RNG.randint(1, 3))
        elif pick < 0.92 and len(alive) >= 3:
            fid = RNG.choice(alive)
            lines.append("REMOVE id=%s" % fid)
            if RNG.random() < 0.6:
                alive.remove(fid)
                lines.append(reg(fid, RNG.randint(300, 1200), RNG.randint(200, 900),
                                 RNG.randint(0, 10000), RNG.randint(-180, 180),
                                 RNG.randint(0, 90), RNG.randint(-100, 100)))
                alive.append(fid)
        else:
            lines.append(reg("sn%03d" % step, RNG.randint(200, 1500),
                             RNG.randint(200, 1200), RNG.randint(0, 10000),
                             RNG.randint(-180, 180), RNG.randint(0, 90),
                             RNG.randint(-100, 100)))
            alive.append("sn%03d" % step)
    lines += ["REPORT scope=frames", "REPORT scope=projects", "EXIT"]
    return lines


def case_20():
    lines = [reg("c0", 800, 600), reg("c1", 900, 650)]
    plans = [0]
    alive = ["c0", "c1"]
    for cycle in range(40):
        base = "c%d" % (cycle * 3)
        lines.append(reg(base, RNG.randint(500, 1800), RNG.randint(400, 1200),
                         RNG.randint(0, 10000), RNG.randint(-180, 180),
                         RNG.randint(0, 90), RNG.randint(-100, 100)))
        alive.append(base)
        lines.append("STITCH project=cyc%d frames=%s mode=%s" % (
            cycle, ",".join(RNG.sample(alive, min(3, len(alive)))), RNG.choice(MODES)))
        plans[0] = cycle
        lines.append("FILTER field=exposure min=%d sort=tint limit=2" % RNG.randint(0, 5000))
        lines.append("UPDATE id=%s tint=%d" % (base, RNG.randint(-100, 100)))
        lines.append("ROLLBACK steps=%d" % RNG.choice((0, 1, 1, 2, 3, 99)))
        lines.append("REPORT project=cyc%d" % RNG.randint(0, max(0, cycle)))
        if cycle % 5 == 0:
            lines.append("REMOVE id=%s" % base)
            if base in alive:
                alive.remove(base)
            lines.append("REMOVE id=%s" % base)
        lines.append("REPORT scope=projects")
    lines += ["REPORT scope=frames", "EXIT"]
    return lines


def build_cases():
    specs = [
        ("01_smoke_basic", "smoke", "Register three frames and stitch one plan."),
        ("02_smoke_workflow", "smoke", "Full lifecycle with update, filter, rollback, replan."),
        ("03_func_register_defaults", "functional", "Defaults applied when optional fields are omitted."),
        ("04_func_update_cycle", "functional", "Exposure sweep through range edges plus rotation/tint bounds."),
        ("05_func_remove_chain", "functional", "Remove, re-register and query basic aggregates."),
        ("06_func_stitch_modes", "functional", "Compare linear, wide and crop canvas plans."),
        ("07_func_filter_sort", "functional", "Filter predicates, sort keys, order and limits."),
        ("08_func_report_rollups", "functional", "Frame and project statistical rollups."),
        ("09_func_rollback_chain", "functional", "Consecutive rollbacks replay journal snapshots."),
        ("10_func_cross_state", "functional", "Multiple plans and rank changes after updates."),
        ("11_edge_empty", "boundary", "Empty registry queries and empty rollback history."),
        ("12_edge_thresholds", "boundary", "Exact bound sweeps for exposure, overlap, rotation, range order."),
        ("13_edge_zero_neg_extremes", "boundary", "Minimum geometry, negative tint and degenerate stitch."),
        ("14_edge_single_and_ties", "boundary", "Equal-field tie breaking and two-frame minimum."),
        ("15_cf_early_exits", "control_flow", "EXIT short-circuits the stream."),
        ("16_cf_loop_continue_break", "control_flow", "Blank lines, case folding and alternating guards."),
        ("17_err_syntax_args", "error_handling", "Syntax, argument and range rejection."),
        ("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery."),
        ("19_stress_scale", "stress", "Six hundred interleaved deterministic commands."),
        ("20_stress_adversarial_churn", "stress", "Create/update/remove/rollback churn cycles."),
    ]
    builders = [case_01, case_02, case_03, case_04, case_05, case_06, case_07,
                case_08, case_09, case_10, case_11, case_12, case_13, case_14,
                case_15, case_16, case_17, case_18, case_19, case_20]
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for (cid, tag, description), builder in zip(specs, builders):
        lines = builder()
        path = os.path.join(CASES, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p387_panorama_stitcher",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return entries


if __name__ == "__main__":
    written = build_cases()
    print("generated %d cases" % len(written))
