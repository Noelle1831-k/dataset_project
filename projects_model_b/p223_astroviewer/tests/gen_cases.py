#!/usr/bin/env python3
"""Deterministic AstroViewer case generator (seed 7777, 20 cases)."""

import json
import os
import random

SEED = 7777
HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")

KINDS = ("STAR", "PLANET", "GALAXY", "NEBULA", "CLUSTER")
NAMES = ("Sirius", "Vega", "Rigel", "M31", "M42", "Orion", "Pluto", "Mars",
         "Lyra", "Cygnus", "Draco", "Atlas", "Nyx", "Helios", "Zeta")


def reg(oid, name, kind, ra, dec, mag):
    return "REGISTER id=%s name=%s kind=%s ra=%d dec=%d mag=%d" % (
        oid, name, kind, ra, dec, mag)


def upd(oid, field, value):
    return "UPDATE id=%s field=%s value=%s" % (oid, field, value)


def rm(oid):
    return "REMOVE id=%s" % oid


def rb(n):
    return "ROLLBACK n=%d" % n


def flt(**kw):
    parts = ["FILTER"]
    for key in sorted(kw):
        parts.append("%s=%s" % (key, kw[key]))
    return " ".join(parts)


def top(n, metric):
    return "TOP n=%d metric=%s" % (n, metric)


def rep():
    return "REPORT"


def small_cases():
    """Hand-authored smoke, functional, boundary and control-flow cases."""
    out = []
    out.append(("01_smoke_basic", "smoke",
                "single-star registration, full catalog dump and rollup",
                [reg("S001", "Sirius", "STAR", 10188, -1661, -14),
                 reg("S002", "Vega", "STAR", 27923, 3884, 3),
                 "",
                 reg("P003", "Jupiter", "PLANET", 1234, 500, -19),
                 flt(), rep(), top(2, "bright"), "EXIT"]))
    out.append(("02_smoke_workflow", "smoke",
                "five-kind workflow with patch, delete and short rollback",
                [reg("A1", "Andromeda", "GALAXY", 1010, 4100, 35),
                 reg("A2", "Betelgeuse", "STAR", 8880, 740, -5),
                 reg("A3", "Mars", "PLANET", 4500, -1000, -21),
                 reg("A4", "OrionNeb", "NEBULA", 8370, -530, 40),
                 reg("A5", "Pleiades", "CLUSTER", 5670, 2400, 18),
                 upd("A2", "mag", 12), rm("A5"),
                 flt(sort="id"), top(3, "dim"), rep(),
                 rb(2), rep(), top(2, "north"), "EXIT"]))
    out.append(("03_func_register_duplicates", "functional",
                "duplicate identifiers rejected without mutating the catalog",
                [reg("D1", "Alpha", "STAR", 100, 100, 10),
                 reg("D2", "Beta", "GALAXY", 200, -200, 200),
                 reg("D1", "Ghost", "NEBULA", 300, 300, 300),
                 reg("D3", "Gamma", "CLUSTER", 400, 400, 400),
                 reg("D3", "Gamma", "CLUSTER", 401, 401, 401),
                 flt(sort="id"), rep(), "EXIT"]))
    out.append(("04_func_update_fields", "functional",
                "every patchable field exercised, including kind migration",
                [reg("U1", "Old", "GALAXY", 1000, -2000, 250),
                 upd("U1", "name", "New"),
                 upd("U1", "ra", 35999), upd("U1", "dec", -9000),
                 upd("U1", "mag", 0), upd("U1", "kind", "NEBULA"),
                 flt(kind="NEBULA"), rep(),
                 upd("U1", "kind", "PLANET"),
                 flt(sort="name"), "EXIT"]))
    out.append(("05_func_remove_and_counts", "functional",
                "removal shrinks counters and frees the identifier for reuse",
                [reg("R1", "One", "STAR", 10, 10, 10),
                 reg("R2", "Two", "STAR", 20, 20, 20),
                 reg("R3", "Three", "PLANET", 30, 30, 30),
                 rm("R2"), rep(), rm("R2"), flt(sort="id"),
                 reg("R2", "TwoAgain", "CLUSTER", 25, 25, 25),
                 rep(), "EXIT"]))
    out.append(("06_func_rollback_chain", "functional",
                "successive single-step rollbacks and an over-deep request",
                [reg("C1", "Ceres", "PLANET", 100, 0, 0),
                 reg("C2", "Ceto", "STAR", 200, 0, 100),
                 reg("C3", "Caelum", "GALAXY", 300, 0, 200),
                 upd("C2", "mag", 10), upd("C2", "mag", 20), rm("C3"),
                 rb(1), flt(sort="id"), rb(2), flt(sort="id"),
                 rb(4), rep(), top(3, "south"), "EXIT"]))
    out.append(("07_func_filter_ranges", "functional",
                "inclusive magnitude and declination windows with combinations",
                [reg("F1", "InA", "STAR", 0, -1000, -100),
                 reg("F2", "InB", "STAR", 90, 0, -99),
                 reg("F3", "Zero", "GALAXY", 180, 1000, 0),
                 reg("F4", "Edge", "NEBULA", 270, 9000, 61),
                 reg("F5", "Far", "STAR", 35999, -9000, 600),
                 flt(maglo=-100, maghi=0), flt(maglo=-99, maghi=-99),
                 flt(declo=0, dechi=9000), flt(kind="STAR", maglo=0, maghi=600),
                 flt(limit=2, sort="ra"), "EXIT"]))
    out.append(("08_func_sort_ties", "functional",
                "tie-breaking on identical keys falls back to identifier order",
                [reg("Z9", "Same", "STAR", 500, 500, 100),
                 reg("A1", "Same", "STAR", 500, 500, 100),
                 reg("M5", "Alpha", "STAR", 500, 501, 100),
                 reg("B2", "Alpha", "STAR", 500, 500, 100),
                 reg("Q7", "Zulu", "STAR", 900, 500, 100),
                 flt(sort="mag"), flt(sort="id"), flt(sort="name"),
                 flt(sort="ra", limit=3), flt(maglo=101), "EXIT"]))
    out.append(("09_func_top_metrics", "functional",
                "four ranking metrics over a tied cluster plus bad arguments",
                [reg("T1", "TieOne", "STAR", 100, 100, 50),
                 reg("T2", "TieTwo", "STAR", 200, -100, 50),
                 reg("T3", "TieThree", "PLANET", 300, 300, -50),
                 reg("T4", "TieFour", "GALAXY", 400, -300, 120),
                 reg("T5", "Deep", "NEBULA", 500, 9000, 600),
                 top(3, "bright"), top(3, "dim"), top(3, "north"),
                 top(3, "south"), top(50, "bright"), top(0, "dim"),
                 top(2, "sideways"), "EXIT"]))
    out.append(("10_func_report_stats", "functional",
                "mean, even median, p90 rank and outlier sweep",
                [reg("M1", "Tail1", "STAR", 10, 0, -500),
                 reg("M2", "Tail2", "STAR", 20, 0, -100),
                 reg("M3", "Tail3", "GALAXY", 30, 0, -50),
                 reg("M4", "Tail4", "GALAXY", 40, 0, 0),
                 reg("M5", "Tail5", "NEBULA", 50, 0, 60),
                 reg("M6", "Tail6", "NEBULA", 60, 0, 61),
                 reg("M7", "Tail7", "CLUSTER", 70, 0, 200),
                 reg("M8", "Tail8", "CLUSTER", 80, 0, 600),
                 reg("M9", "Tail9", "STAR", 90, 0, 451),
                 rep(), rm("M8"), rep(), "EXIT"]))
    out.append(("11_edge_empty", "boundary",
                "empty catalog rejects query, rollup and rollback verbs",
                [flt(), top(5, "bright"), rep(), rb(1), "",
                 reg("E1", "Solo", "STAR", 0, 0, 0), rep(),
                 rb(1), flt(), rep(), "EXIT"]))
    out.append(("12_edge_thresholds", "boundary",
                "exact equality sweep around visibility and planet policy",
                [reg("V1", "VisEdge", "STAR", 100, 0, 60),
                 reg("V2", "FaintEdge", "STAR", 200, 0, 61),
                 reg("V3", "PlanetLo", "PLANET", 300, 0, -50),
                 reg("V4", "PlanetHi", "PLANET", 400, 0, 120),
                 reg("V5", "PlanetBad", "PLANET", 500, 0, 121),
                 reg("V6", "PlanetBad2", "PLANET", 600, 0, -51),
                 flt(maglo=60, maghi=60), flt(maglo=61, maghi=60),
                 flt(maglo=61), flt(limit=400), flt(limit=401),
                 flt(limit=0), flt(declo=9000, dechi=9000), "EXIT"]))
    out.append(("13_edge_zero_neg_extremes", "boundary",
                "coordinate and magnitude extremes with negative rollups",
                [reg("X1", "MinAll", "STAR", 0, -9000, -500),
                 reg("X2", "MaxAll", "GALAXY", 35999, 9000, 600),
                 reg("X3", "ZeroAll", "NEBULA", 0, 0, 0),
                 reg("X4", "NegOdd", "STAR", 18000, -1, -499),
                 flt(maglo=-500, maghi=-500), rep(),
                 upd("X1", "ra", 36000), upd("X1", "dec", -9001),
                 upd("X1", "mag", -501), flt(maglo=-500), "EXIT"]))
    out.append(("14_edge_single_and_ties", "boundary",
                "one-object catalog against top-k overshoot and limit one",
                [reg("L1", "Lone", "CLUSTER", 18000, 0, 30),
                 top(50, "dim"), flt(limit=1), upd("L1", "name", "LoneX"),
                 rm("L1"), rep(), top(1, "north"), reg("L1", "Back", "STAR", 1, 1, 1),
                 flt(sort="name"), "EXIT"]))
    out.append(("15_cf_early_exits", "control_flow",
                "guard clauses short-circuit before deeper argument decoding",
                [reg("G1", "Guard", "STAR", 100, 100, 100),
                 upd("NOPE", "mag", 1), upd("G1", "bogus", 1),
                 upd("NOPE", "bogus", 1), flt(sort="bogus", limit=9999),
                 flt(limit=9999, sort="bogus"), top(5, "bright"),
                 flt(kind="BOGUS"), reg("G2", "Guard2", "STAR", 1, 1, 1),
                 rb(99), "EXIT"]))
    out.append(("16_cf_loop_continue_break", "control_flow",
                "scan loops continue past misses and truncate at the limit",
                [reg("K1", "Loop1", "STAR", 10, 10, 10),
                 reg("K2", "Loop2", "GALAXY", 20, 20, 20),
                 reg("K3", "Loop3", "STAR", 30, 30, 30),
                 reg("K4", "Loop4", "NEBULA", 40, 40, 40),
                 reg("K5", "Loop5", "STAR", 50, 50, 50),
                 reg("K6", "Loop6", "STAR", 60, 60, 60),
                 flt(kind="STAR", maglo=20), flt(limit=2, sort="id"),
                 flt(maglo=0, maghi=100, kind="STAR", limit=1),
                 rb(2), flt(sort="id"), rb(2), rb(2), flt(sort="id"), "EXIT"]))
    out.append(("17_err_syntax_args", "error_handling",
                "malformed tokens, missing keys and unknown verbs then recovery",
                [reg("Q1", "Quiet", "STAR", 10, 10, 10),
                 "REGISTER id=Q2 name=Half kind=STAR ra=1 dec=1",
                 "REGISTER id=Q3 name=Extra kind=STAR ra=1 dec=1 mag=1 extra=9",
                 "REGISTER id=Q4 name=Alpha kind=STAR ra=1 dec=1 mag=abc",
                 "UPDATE id=Q1 field=mag value=1.5",
                 "UPDATE id=Q1 field=mag",
                 "FROBNICATE x=1",
                 "FILTER maglo=10 maghi=5",
                 "TOP n=1",
                 "",
                 reg("Q5", "Recover", "PLANET", 20, 20, 20),
                 flt(sort="id"), rep(), top(2, "bright"), "EXIT"]))
    out.append(("18_err_domain_recovery", "error_handling",
                "duplicate, policy, range and missing-id errors leave state intact",
                [reg("W1", "Volatile", "STAR", 100, 100, 0),
                 reg("W1", "Clone", "STAR", 100, 100, 0),
                 upd("W1", "kind", "PLANET"),
                 rm("W9"), upd("W9", "mag", 5),
                 upd("W1", "ra", 40000), upd("W1", "dec", 9001),
                 upd("W1", "mag", 601), upd("W1", "field", "nope"),
                 upd("W1", "mag", 55), flt(sort="id"), rep(),
                 top(1, "south"), "EXIT"]))
    return out


def _clamped_mag(rng):
    return rng.randrange(-500, 601)


def stress_scale(rng):
    """About 550 mixed commands over a 150-object catalog."""
    lines = []
    live = {}
    for i in range(150):
        oid = "X%03d" % i
        kind = KINDS[i % len(KINDS)]
        mag = rng.randrange(-50, 121) if kind == "PLANET" else _clamped_mag(rng)
        lines.append(reg(oid, "Obj%d" % rng.randrange(0, 60), kind,
                         rng.randrange(0, 36000), rng.randrange(-9000, 9001), mag))
        live[oid] = kind
    ids = sorted(live)
    for _ in range(200):
        oid = rng.choice(ids)
        kind = live[oid]
        field = rng.choice(("name", "kind", "ra", "dec", "mag"))
        if field == "name":
            lines.append(upd(oid, "name", "N%d" % rng.randrange(0, 90)))
        elif field == "mag":
            mag = rng.randrange(-50, 121) if kind == "PLANET" else _clamped_mag(rng)
            lines.append(upd(oid, "mag", mag))
        elif field == "ra":
            lines.append(upd(oid, "ra", rng.randrange(0, 36000)))
        elif field == "dec":
            lines.append(upd(oid, "dec", rng.randrange(-9000, 9001)))
        else:
            lines.append(upd(oid, "kind", kind))
    for _ in range(70):
        low = rng.randrange(-500, 601)
        high = rng.randrange(low, 601)
        lines.append(flt(maglo=low, maghi=high,
                         sort=rng.choice(("mag", "ra", "id", "name")),
                         limit=rng.randrange(1, 40)))
    for _ in range(50):
        lines.append(top(rng.randrange(1, 21),
                         rng.choice(("bright", "dim", "north", "south"))))
    for _ in range(20):
        lines.append(rep())
    for _ in range(30):
        oid = rng.choice(ids)
        if oid in live:
            lines.append(rm(oid))
            del live[oid]
    for _ in range(20):
        lines.append(rb(rng.randrange(1, 5)))
    lines.append("BOGUS cmd=1")
    lines.append("EXIT")
    return lines


def stress_churn(rng):
    """Interleaved create/update/remove/rollback/query cycles."""
    lines = []
    pool = ["Y%03d" % i for i in range(200)]
    live = set()
    for i in range(120):
        oid = pool[i]
        kind = KINDS[i % len(KINDS)]
        mag = rng.randrange(-50, 121) if kind == "PLANET" else _clamped_mag(rng)
        lines.append(reg(oid, "Ch%d" % i, kind, rng.randrange(0, 36000),
                         rng.randrange(-9000, 9001), mag))
        live.add(oid)
    cursor = 120
    for step in range(340):
        pick = rng.randrange(0, 100)
        if pick < 22 and cursor < len(pool):
            oid = pool[cursor]
            cursor += 1
            kind = KINDS[cursor % len(KINDS)]
            mag = rng.randrange(-50, 121) if kind == "PLANET" else _clamped_mag(rng)
            lines.append(reg(oid, "Ch%d" % cursor, kind, rng.randrange(0, 36000),
                             rng.randrange(-9000, 9001), mag))
            live.add(oid)
        elif pick < 44 and live:
            oid = rng.choice(sorted(live))
            lines.append(rm(oid))
            live.discard(oid)
        elif pick < 68 and live:
            oid = rng.choice(sorted(live))
            field = rng.choice(("name", "ra", "dec", "mag"))
            if field == "name":
                lines.append(upd(oid, "name", "Z%d" % rng.randrange(0, 50)))
            elif field == "ra":
                lines.append(upd(oid, "ra", rng.randrange(0, 36000)))
            elif field == "dec":
                lines.append(upd(oid, "dec", rng.randrange(-9000, 9001)))
            else:
                lines.append(upd(oid, "mag", _clamped_mag(rng)))
        elif pick < 78:
            lines.append(rb(rng.randrange(1, 4)))
        elif pick < 90:
            lines.append(flt(kind=KINDS[step % len(KINDS)],
                             sort=rng.choice(("mag", "ra", "id", "name")),
                             limit=rng.randrange(1, 25)))
        else:
            lines.append(rep())
    lines.append(flt())
    lines.append(top(10, "bright"))
    lines.append("EXIT")
    return lines


def main():
    """Write every case file plus the manifest."""
    rng = random.Random(SEED)
    specs = small_cases()
    specs.append(("19_stress_scale", "stress",
                  "deterministic 550-command scale sweep", stress_scale(rng)))
    specs.append(("20_stress_adversarial_churn", "stress",
                  "interleaved churn over 340 mutation cycles",
                  stress_churn(rng)))
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case_id, tag, desc, body in specs:
        text = "\n".join(body)
        if not text.endswith("\n"):
            text += "\n"
        path = os.path.join(CASES_DIR, case_id + ".in")
        with open(path, "w", encoding="ascii") as handle:
            handle.write(text)
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p223_astroviewer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(MANIFEST, "w", encoding="ascii") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
