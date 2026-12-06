"""Deterministic generator for the stargazer semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(BASE, "tests", "cases")

CONS = ["Lyra", "Orion", "Canis", "Draco", "Vela", "Cygnus"]

def star_line(rng, sid, cons=None):
    cons = cons or rng.choice(CONS)
    name = "n" + sid
    mag = rng.randrange(0, 10001)
    ra = rng.randrange(0, 360001)
    dec = rng.randrange(-90000, 90001)
    return "ADD %s %s %d %d %d %s" % (sid, name, mag, ra, dec, cons)

def build_cases():
    cases = []
    rng = random.Random(2026)

    cases.append(("01_smoke_basic", "smoke", "Add three stars and list the catalog",
                  ["ADD s1 Vega 800 120000 25000 Lyra",
                   "ADD s2 Sirius 950 50000 -10000 Canis",
                   "ADD s3 Rigel 700 300000 -30000 Orion",
                   "LIST * 0 10000",
                   "STATS *"]))

    cases.append(("02_smoke_workflow", "smoke", "Add, update, rank and undo a step",
                  ["ADD a1 Altair 600 1000 5000 Lyra",
                   "ADD a2 Deneb 900 2000 6000 Cygnus",
                   "UPDATE a1 650 1500 5500 Lyra",
                   "LIST Lyra 0 10000",
                   "RANK 2 mag",
                   "UNDO 1",
                   "STATS Lyra"]))

    cases.append(("03_func_add_index", "functional", "Constellation index after inserts",
                  ["ADD f1 n1 500 100 100 Lyra",
                   "ADD f2 n2 400 200 200 Orion",
                   "ADD f3 n3 300 300 300 Lyra",
                   "LIST Lyra 0 10000",
                   "LIST Orion 0 10000",
                   "STATS Lyra"]))

    cases.append(("04_func_update_fields", "functional", "Update rewrites coordinates and magnitude",
                  ["ADD u1 n1 100 1000 1000 Draco",
                   "ADD u2 n2 900 2000 2000 Draco",
                   "UPDATE u1 999 350000 -88000 Vela",
                   "LIST Vela 0 10000",
                   "STATS Draco",
                   "ZOOM 0 360000 -90000 90000"]))

    cases.append(("05_func_delete_reindex", "functional", "Deletion removes rows from every view",
                  ["ADD d1 n1 300 100 100 Lyra",
                   "ADD d2 n2 400 200 200 Lyra",
                   "ADD d3 n3 500 300 300 Orion",
                   "DEL d2",
                   "LIST Lyra 0 10000",
                   "DEL d1",
                   "STATS *",
                   "RANK 5 mag"]))

    cases.append(("06_func_rank_ties", "functional", "Tie breaking by ascending id",
                  ["ADD t3 n3 700 10 10 Lyra",
                   "ADD t1 n1 700 20 20 Lyra",
                   "ADD t2 n2 700 30 30 Lyra",
                   "ADD t0 n0 900 40 40 Lyra",
                   "RANK 4 mag",
                   "RANK 2 dec"]))

    cases.append(("07_func_rank_keys", "functional", "Ranking on ra and dec keys",
                  ["ADD k1 n1 100 300000 -90000 Lyra",
                   "ADD k2 n2 100 100000 90000 Lyra",
                   "ADD k3 n3 100 200000 0 Lyra",
                   "RANK 3 ra",
                   "RANK 3 dec",
                   "RANK 0 mag"]))

    cases.append(("08_func_zoom_box", "functional", "Inclusive rectangular zoom windows",
                  ["ADD z1 n1 500 100 100 Lyra",
                   "ADD z2 n2 900 150 120 Lyra",
                   "ADD z3 n3 700 500 500 Orion",
                   "ZOOM 100 150 100 130",
                   "ZOOM 100 150 100 120",
                   "ZOOM 0 100 0 100",
                   "ZOOM 200 300 200 300"]))

    cases.append(("09_func_stats_median", "functional", "Lower median with even cardinality",
                  ["ADD m1 n1 100 1 1 Lyra",
                   "ADD m2 n2 200 2 2 Lyra",
                   "ADD m3 n3 300 3 3 Lyra",
                   "ADD m4 n4 400 4 4 Lyra",
                   "STATS *",
                   "STATS Lyra",
                   "STATS Orion"]))

    cases.append(("10_func_undo_chain", "functional", "Undo replays update and delete inverses",
                  ["ADD c1 n1 100 10 10 Lyra",
                   "ADD c2 n2 200 20 20 Lyra",
                   "UPDATE c1 900 30 30 Vela",
                   "DEL c2",
                   "UNDO 1",
                   "STATS Lyra",
                   "UNDO 1",
                   "STATS Lyra",
                   "UNDO 5",
                   "STATS *"]))

    cases.append(("11_func_cross_command", "functional", "Churn across commands keeps state coherent",
                  ["ADD x1 n1 100 1000 1000 Orion",
                   "UPDATE x1 800 2000 2000 Orion",
                   "ADD x2 n2 800 3000 3000 Orion",
                   "DEL x1",
                   "UNDO 1",
                   "RANK 2 mag",
                   "STATS Orion",
                   "ZOOM 0 5000 0 5000"]))

    cases.append(("12_edge_empty", "boundary", "Whitespace-only input produces no output",
                  ["   ", "", "\t\t", " "]))

    cases.append(("13_edge_thresholds", "boundary", "Exact inclusive range boundaries",
                  ["ADD b1 n1 0 0 -90000 Lyra",
                   "ADD b2 n2 10000 360000 90000 Lyra",
                   "ADD b3 n3 9999 359999 89999 Lyra",
                   "LIST * 0 0",
                   "LIST * 10000 10000",
                   "LIST * 9999 10000",
                   "LIST * 0 10000",
                   "ZOOM 0 0 -90000 -90000",
                   "ZOOM 0 360000 -90000 90000",
                   "STATS *"]))

    cases.append(("14_edge_zero_neg", "boundary", "Zero and negative coordinates",
                  ["ADD e1 n1 0 -5 -90000 Vela",
                   "ADD e2 n2 5000 0 0 Vela",
                   "ADD e3 n3 10000 360000 90000 Vela",
                   "STATS Vela",
                   "RANK 3 dec",
                   "LIST Vela 0 10000"]))

    cases.append(("15_edge_single_ties", "boundary", "Single star and full magnitude ties",
                  ["ADD s1 only 500 10 10 Lyra",
                   "STATS *",
                   "RANK 3 mag",
                   "ADD s2 two 500 20 20 Lyra",
                   "ADD s3 three 500 30 30 Lyra",
                   "RANK 3 mag",
                   "LIST Lyra 500 500"]))

    cases.append(("16_edge_empty_catalog", "boundary", "Queries against an empty catalog",
                  ["LIST * 0 10000",
                   "STATS *",
                   "STATS Lyra",
                   "RANK 3 mag",
                   "ZOOM 0 360000 -90000 90000",
                   "UNDO 4"]))

    cases.append(("17_cf_early_exits", "control_flow", "QUIT stops the loop immediately",
                  ["ADD q1 n1 10 10 10 Lyra",
                   "QUIT",
                   "ADD q2 n2 20 20 20 Lyra",
                   "LIST * 0 10000"]))

    cases.append(("18_cf_clamp_continue", "control_flow", "Clamped sizes and empty intervals",
                  ["ADD l1 n1 600 100 100 Lyra",
                   "RANK 9999 mag",
                   "LIST * 900 100",
                   "UNDO 99999",
                   "UNDO 0",
                   "LIST * 0 10000",
                   "RANK 1 dec"]))

    cases.append(("19_err_syntax", "error_handling", "Bad token counts and non-integer fields",
                  ["ADD", "ADD e1", "ADD e1 n1 5 5 x Lyra",
                   "ADD e1 n1 5 5 5",
                   "UPDATE e2 5 5",
                   "LIST * 1",
                   "RANK x mag",
                   "ZOOM 1 2 3",
                   "UNDO 1 2",
                   "WAT 1 2",
                   "STATS",
                   "ADD ok1 n1 5 5 5 Lyra",
                   "STATS *"]))

    cases.append(("20_err_domain_recovery", "error_handling", "Domain errors then successful recovery",
                  ["ADD r1 n1 10001 0 0 Lyra",
                   "ADD r2 n2 5 360001 0 Lyra",
                   "ADD r3 n3 5 0 -90001 Lyra",
                   "ADD r4 n4 5 0 0 Bad!Cons",
                   "ADD r5 n5 100 100 100 Lyra",
                   "ADD r5 n5 200 200 200 Lyra",
                   "UPDATE r5 500 500 500 Orion",
                   "UPDATE nope 1 1 1 Lyra",
                   "DEL nope",
                   "LIST * 0 10000",
                   "UNDO 2",
                   "LIST * 0 10000"]))

    cases.append(("21_stress_scale", "stress", "600 deterministic commands over a growing catalog",
                  stress_scale(rng)))

    cases.append(("22_stress_churn", "stress", "Interleaved add/update/delete/undo churn",
                  stress_churn(rng)))

    return cases

def stress_scale(rng):
    lines = []
    ids = []
    for i in range(240):
        sid = "g%04d" % i
        lines.append(star_line(rng, sid))
        ids.append(sid)
        if i % 40 == 39:
            lines.append("LIST * 0 10000")
            lines.append("RANK 5 mag")
    for i in range(160):
        pick = rng.choice(ids)
        mag = rng.randrange(0, 10001)
        lines.append("UPDATE %s %d %d %d %s" % (pick, mag, rng.randrange(0, 360001),
                                                 rng.randrange(-90000, 90001),
                                                 rng.choice(CONS)))
        if i % 20 == 19:
            lines.append("STATS *")
    for i in range(120):
        cons = rng.choice(CONS + ["*"])
        if i % 3 == 0:
            lines.append("LIST %s %d %d" % (cons, rng.randrange(0, 5000),
                                            rng.randrange(5000, 10001)))
        elif i % 3 == 1:
            lines.append("ZOOM %d %d %d %d" % (rng.randrange(0, 180000),
                                                rng.randrange(180000, 360001),
                                                rng.randrange(-90000, 0),
                                                rng.randrange(0, 90001)))
        else:
            lines.append("RANK %d %s" % (rng.randrange(0, 20), rng.choice(["mag", "ra", "dec"])))
    lines.append("STATS *")
    lines.append("QUIT")
    return lines

def stress_churn(rng):
    lines = []
    live = []
    for i in range(50):
        sid = "c%04d" % i
        lines.append(star_line(rng, sid))
        live.append(sid)
    for i in range(400):
        action = i % 5
        if action == 0 and len(live) < 40:
            sid = "c%04d" % (1000 + i)
            lines.append(star_line(rng, sid))
            live.append(sid)
        elif action == 1 and live:
            pick = rng.choice(live)
            lines.append("UPDATE %s %d %d %d %s" % (pick, rng.randrange(0, 10001),
                                                     rng.randrange(0, 360001),
                                                     rng.randrange(-90000, 90001),
                                                     rng.choice(CONS)))
        elif action == 2 and live:
            pick = rng.choice(live)
            lines.append("DEL " + pick)
            live.remove(pick)
        elif action == 3:
            lines.append("UNDO %d" % rng.randrange(0, 4))
        else:
            lines.append("RANK %d %s" % (rng.randrange(1, 6), rng.choice(["mag", "ra", "dec"])))
        if i % 50 == 49:
            lines.append("STATS *")
            lines.append("LIST * 0 10000")
    return lines

def write_all():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p466_night_sky_stargazer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, lines in cases:
        text = "\n".join(lines)
        if text != "":
            text += "\n"
        path = os.path.join(CASES_DIR, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(BASE, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(cases)

if __name__ == "__main__":
    print("generated %d cases" % write_all())
