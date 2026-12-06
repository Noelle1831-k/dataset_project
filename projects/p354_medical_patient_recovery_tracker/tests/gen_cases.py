"""Deterministic case generator for the medical recovery tracker (20-24 cases)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p354_medical_patient_recovery_tracker"
PLANS = ("cardiac", "ortho", "neuro", "resp")

CASES = []


def add(pid, name, age, plan, adh, phy, fol):
    return "ADD %s %s %d %s %d %d %d" % (pid, name, age, plan, adh, phy, fol)


def case(cid, tag, desc, cmds):
    CASES.append({"id": cid, "tag": tag, "description": desc, "cmds": cmds})


def stress_scale(count=560):
    rng = random.Random(2026)
    lines = []
    live = []
    births = 0
    i = 0
    while i < count:
        roll = rng.randrange(100)
        if roll < 32 or not live:
            pid = "p%04d" % births
            births += 1
            plan = PLANS[rng.randrange(len(PLANS))]
            lines.append(add(pid, "n" + str(births), rng.randrange(0, 131), plan,
                             rng.randrange(0, 10001), rng.randrange(0, 10001),
                             rng.randrange(0, 10001)))
            live.append(pid)
        elif roll < 56:
            pid = live[rng.randrange(len(live))]
            kind = ("adh", "phy", "fol")[rng.randrange(3)]
            lines.append("MILESTONE %s %s %d" % (pid, kind, rng.randrange(0, 10001)))
        elif roll < 70:
            pid = live[rng.randrange(len(live))]
            field = ("name", "age", "plan")[rng.randrange(3)]
            if field == "name":
                lines.append("UPDATE %s name nm%d" % (pid, i))
            elif field == "age":
                lines.append("UPDATE %s age %d" % (pid, rng.randrange(0, 131)))
            else:
                lines.append("UPDATE %s plan %s" % (pid, PLANS[rng.randrange(4)]))
        elif roll < 78:
            pid = live[rng.randrange(len(live))]
            lines.append("DEL %s" % pid)
            live.pop(live.index(pid))
        elif roll < 88:
            lines.append("UNDO")
        elif roll < 94:
            field = ("age", "adh", "phy", "fol", "score")[rng.randrange(5)]
            op = ("lt", "le", "eq", "ge", "gt")[rng.randrange(5)]
            plan = "*" if rng.randrange(2) == 0 else PLANS[rng.randrange(4)]
            lines.append("QUERY %s %s %s %d" % (plan, field, op, rng.randrange(0, 10001)))
        elif roll < 98:
            field = ("adh", "phy", "fol", "score")[rng.randrange(4)]
            lines.append("RANK %d %s" % (rng.randrange(0, 6), field))
        else:
            lines.append("STATS " + ("*" if rng.randrange(2) == 0 else PLANS[rng.randrange(4)]))
        i += 1
    lines.append("STATS")
    return lines


def stress_churn(count=420):
    rng = random.Random(99)
    lines = []
    live = []
    for i in range(count):
        phase = i % 9
        if phase == 0 or not live:
            pid = "c%03d" % i
            lines.append(add(pid, "x" + str(i), rng.randrange(20, 90),
                             PLANS[rng.randrange(4)], rng.randrange(4000, 10001),
                             rng.randrange(4000, 10001), rng.randrange(4000, 10001)))
            live.append(pid)
        elif phase == 1:
            pid = live[rng.randrange(len(live))]
            lines.append("MILESTONE %s adh %d" % (pid, rng.randrange(0, 10001)))
        elif phase == 2:
            lines.append("UNDO")
        elif phase == 3:
            pid = live[rng.randrange(len(live))]
            lines.append("UPDATE %s plan %s" % (pid, PLANS[rng.randrange(4)]))
        elif phase == 4:
            lines.append("QUERY * score ge %d" % rng.randrange(4000, 9500))
        elif phase == 5:
            pid = live[rng.randrange(len(live))]
            lines.append("DEL %s" % pid)
            live.pop(live.index(pid))
        elif phase == 6:
            lines.append("UNDO")
        elif phase == 7:
            lines.append("RANK 3 score")
        else:
            lines.append("STATS ortho")
    return lines


case("01_smoke_basic", "smoke", "Two patients, one stats report, clean quit", [
    add("p001", "ana", 64, "cardiac", 8000, 7500, 9000),
    add("p002", "ben", 58, "ortho", 9000, 8800, 7000),
    "STATS",
    "QUIT",
])

case("02_smoke_workflow", "smoke", "Add, milestone, update, rank, undo, stats", [
    add("p010", "cara", 71, "neuro", 6000, 5500, 5000),
    add("p011", "dan", 45, "resp", 9500, 9200, 8800),
    "MILESTONE p010 phy 8800",
    "UPDATE p011 age 46",
    "UPDATE p010 name coral",
    "RANK 2 score",
    "UNDO",
    "UNDO",
    "STATS neuro",
    "QUIT",
])

case("03_func_add_query", "functional", "Filtered queries across plans and score", [
    add("a1", "amy", 30, "cardiac", 10000, 10000, 10000),
    add("a2", "bob", 44, "cardiac", 7000, 6000, 5000),
    add("a3", "cid", 52, "ortho", 9000, 5000, 4000),
    add("a4", "dot", 61, "neuro", 3000, 2000, 1000),
    "QUERY * score ge 8000",
    "QUERY cardiac adh le 7000",
    "QUERY ortho fol lt 4500",
    "QUERY * age gt 50",
    "STATS cardiac",
])

case("04_func_milestone_update", "functional", "Milestone rewrites and text/age updates", [
    add("m1", "eve", 29, "resp", 4000, 5000, 6000),
    "MILESTONE m1 adh 9000",
    "MILESTONE m1 phy 9500",
    "MILESTONE m1 fol 8500",
    "RANK 1 score",
    "UPDATE m1 age 30",
    "UPDATE m1 name evie",
    "UPDATE m1 plan cardiac",
    "STATS cardiac",
])

case("05_func_delete_undo", "functional", "Delete then undo restores the record", [
    add("d1", "fay", 66, "ortho", 8000, 7000, 6000),
    add("d2", "gus", 74, "ortho", 5000, 4000, 3000),
    "DEL d1",
    "STATS",
    "UNDO",
    "STATS ortho",
    "RANK 2 adh",
])

case("06_func_rank_ties", "functional", "Ranking ties resolved by ascending id", [
    add("t3", "zoe", 40, "neuro", 6000, 6000, 6000),
    add("t1", "yan", 40, "neuro", 6000, 6000, 6000),
    add("t2", "xu", 40, "neuro", 6000, 6000, 6000),
    add("t0", "wu", 40, "neuro", 9900, 9900, 9900),
    "RANK 4 score",
    "RANK 2 adh",
    "RANK 0 score",
    "RANK 9 score",
])

case("07_func_stats_tiers", "functional", "Tier buckets and medians over four plans", [
    add("s1", "ivy", 33, "cardiac", 10000, 9500, 9500),
    add("s2", "jon", 47, "ortho", 8000, 7500, 7000),
    add("s3", "kim", 55, "neuro", 6500, 6000, 6000),
    add("s4", "lou", 62, "resp", 2000, 1500, 1000),
    "STATS",
    "STATS cardiac",
    "STATS resp",
])

case("08_func_query_ops", "functional", "All five comparison operators", [
    add("q1", "max", 20, "resp", 10000, 0, 0),
    add("q2", "mid", 40, "resp", 5000, 5000, 5000),
    add("q3", "low", 60, "resp", 0, 100, 0),
    "QUERY * adh eq 5000",
    "QUERY * adh lt 5000",
    "QUERY * adh le 5000",
    "QUERY * adh ge 5000",
    "QUERY * adh gt 5000",
    "QUERY * age eq 40",
])

case("09_func_undo_chain", "functional", "Deep undo chain rewinds every mutation", [
    add("u1", "ned", 50, "cardiac", 3000, 3000, 3000),
    "MILESTONE u1 adh 7000",
    "MILESTONE u1 phy 8000",
    "UPDATE u1 plan ortho",
    "DEL u1",
    "STATS",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
])

case("10_func_cross_state", "functional", "Interleaved commands share one evolving store", [
    add("x1", "ola", 41, "neuro", 5000, 6000, 7000),
    add("x2", "pia", 38, "neuro", 9000, 8000, 7000),
    "MILESTONE x1 fol 9900",
    "QUERY neuro score gt 7000",
    "DEL x2",
    "RANK 2 score",
    "UNDO",
    "RANK 2 score",
    "STATS neuro",
])

case("21_func_plan_stats", "functional", "Per-plan stats after plan migration", [
    add("g1", "rae", 25, "cardiac", 6000, 5000, 4000),
    add("g2", "sol", 35, "cardiac", 7000, 8000, 9000),
    add("g3", "tia", 45, "ortho", 4000, 4000, 4000),
    "UPDATE g3 plan cardiac",
    "STATS cardiac",
    "STATS ortho",
    "STATS resp",
])

case("22_func_rebuild", "functional", "Rebuild store after mixed deletions", [
    add("r1", "uma", 31, "ortho", 5500, 6500, 7500),
    add("r2", "vic", 42, "ortho", 9500, 500, 500),
    add("r3", "wes", 53, "resp", 1000, 1000, 1000),
    "DEL r2",
    "DEL r1",
    "STATS ortho",
    "UNDO",
    "UNDO",
    "STATS ortho",
    "RANK 3 fol",
])

case("11_edge_empty", "boundary", "Whitespace-only stdin produces no output", [
    "   ",
    "",
    "\t",
    "  \t  ",
    "",
])

case("12_edge_thresholds", "boundary", "Exact tier cuts and 0/10000/130 limits", [
    add("e1", "edgeA", 130, "cardiac", 9000, 9000, 9000),
    add("e2", "edgeB", 0, "cardiac", 7500, 7500, 7500),
    add("e3", "edgeC", 65, "ortho", 6000, 6000, 6000),
    add("e4", "edgeD", 64, "ortho", 5999, 5999, 5999),
    add("e5", "edgeMin", 1, "resp", 0, 0, 0),
    add("e6", "edgeMax", 129, "resp", 10000, 10000, 10000),
    "QUERY * score ge 9000",
    "QUERY * score lt 6000",
    "QUERY * age ge 130",
    "QUERY * age le 0",
    "STATS",
])

case("13_edge_zero_neg", "boundary", "Negative and out-of-range values rejected", [
    add("z1", "zero", 0, "neuro", 0, 0, 0),
    add("z2", "badage", -1, "neuro", 0, 0, 0),
    add("z3", "badbp", 40, "neuro", -5, 0, 0),
    add("z4", "over", 40, "neuro", 10001, 0, 0),
    "MILESTONE z1 adh -1",
    "MILESTONE z1 adh 10001",
    "UPDATE z1 age -4",
    "UPDATE z1 age 131",
    "QUERY * age lt -1",
    "QUERY * score eq 0",
    "STATS neuro",
])

case("14_edge_single_ties", "boundary", "Single record, empty selections and tie groups", [
    add("k1", "solo", 70, "resp", 1200, 3400, 5600),
    "RANK 3 score",
    "RANK 1 score",
    "QUERY resp score gt 10000",
    "QUERY resp score ge 0",
    "STATS resp",
    "DEL k1",
    "STATS resp",
])

case("15_cf_early_exits", "control_flow", "Early exits, QUIT short-circuit and guard clauses", [
    add("c1", "guard", 22, "cardiac", 8000, 8000, 8000),
    "QUIT",
    add("c2", "never", 23, "cardiac", 8000, 8000, 8000),
    "STATS",
])

case("16_cf_loop_break", "control_flow", "Loop skipping, clamping and continued scanning", [
    add("b1", "skip", 19, "cardiac", 0, 0, 5000),
    add("b2", "skip", 21, "cardiac", 5000, 5000, 5000),
    add("b3", "hit", 44, "ortho", 9000, 9000, 9000),
    add("b4", "skip", 88, "neuro", 1000, 1000, 1000),
    "QUERY cardiac score le 5000",
    "QUERY * age gt 40",
    "RANK 5 fol",
    "RANK 100 score",
    "STATS",
])

case("17_err_syntax", "error_handling", "Arity, type, field, op and plan errors", [
    "ADD",
    "ADD p1 only",
    "ADD p1 nam 40 cardiac abc 100 200",
    "ADD p1 nam 40 golf 100 200 300",
    "ADD p1 nam 40 cardiac 100 200 300",
    "ADD p1 other 40 cardiac 100 200 300",
    "QUERY * score zz 5",
    "QUERY * bogus gt 5",
    "QUERY bogus adh gt 5",
    "QUERY * adh gt x",
    "RANK -1 score",
    "RANK zz score",
    "RANK 2 bogus",
    "STATS bogus",
    "STATS a b",
    "UNDO x",
    "MILESTONE p1 bad 5",
    "UPDATE p1 bogus 5",
    "BOGUS cmd",
    "STATS",
])

case("18_err_recovery", "error_handling", "Errors followed by valid recovery commands", [
    add("v1", "rex", 28, "ortho", 4000, 4000, 4000),
    "MILESTONE v9 adh 5000",
    "MILESTONE v1 adh 10001",
    "UPDATE v9 age 40",
    "ADD v1 dup 28 ortho 4000 4000 4000",
    "MILESTONE v1 adh 9900",
    "RANK 1 adh",
    "UPDATE v1 age 131",
    "UPDATE v1 age 29",
    "DEL v9",
    "UNDO",
    "STATS ortho",
])

case("19_stress_scale", "stress", "560 deterministic interleaved operations", stress_scale())
case("20_stress_churn", "stress", "420 adversarial add/update/del/undo cycles", stress_churn())


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for entry in CASES:
        cid = entry["id"]
        text = "\n".join(entry["cmds"])
        if text != "":
            text = text + "\n"
        in_file = "cases/" + cid + ".in"
        path = os.path.join(HERE, in_file)
        with open(path, "w", encoding="utf-8", newline="\n") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": cid,
            "tag": entry["tag"],
            "in_file": in_file,
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": entry["description"],
        })
    mpath = os.path.join(HERE, "manifest.json")
    with open(mpath, "w", encoding="utf-8", newline="\n") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(CASES))


if __name__ == "__main__":
    main()
