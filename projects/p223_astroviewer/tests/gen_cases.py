"""Deterministic generator for the AstroViewer semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
RNG = random.Random(2026)

KINDS = ("star", "planet", "galaxy", "nebula")
CONSTS = ("ori", "cma", "lyr", "cyg", "uma", "sco", "peg", "and", "cru", "tau")

CASES = []


def case(cid, tag, desc, lines):
    CASES.append({
        "id": cid,
        "tag": tag,
        "description": desc,
        "lines": list(lines),
    })


def add_line(oid, name, kind, ra, dec, mag, const):
    return "ADD %d %s %s %d %d %d %s" % (oid, name, kind, ra, dec, mag, const)


def seed_catalog():
    return [
        add_line(1, "sirius", "star", 101000, -16700, -1460, "cma"),
        add_line(2, "vega", "star", 279000, 38700, 30, "lyr"),
        add_line(3, "altair", "star", 297000, 8600, 750, "aql"),
        add_line(4, "orion", "nebula", 83000, -500, 4000, "ori"),
        add_line(5, "andromeda", "galaxy", 10500, 41000, 3500, "and"),
        add_line(6, "mars", "planet", 45000, 12000, -2100, "sco"),
        add_line(7, "jupiter", "planet", 12000, -3000, -2600, "peg"),
        add_line(8, "polaris", "star", 263000, 89300, 1980, "uma"),
    ]


# ---------------------------------------------------------------- smoke
case("01_smoke_basic", "smoke", "Add three objects then report stats and rank.",
     seed_catalog()[:3] + ["STATS", "RANK 2", "QUIT"])

case("02_smoke_workflow", "smoke", "Observer setup, search, visibility and undo in one session.",
     ["LOC 45000 -120000 720"] + seed_catalog()[:4] +
     ["SEARCH s", "VISIBLE -90000 5000", "UPD 3 mag -900", "STATS", "UNDO", "STATS", "QUIT"])

# ----------------------------------------------------------- functional
case("03_func_catalog_crud", "functional", "Full CRUD sweep across every updatable field.",
     seed_catalog()[:5] + [
         "UPD 1 name alphacen", "UPD 1 const cen", "UPD 2 ra 280000",
         "UPD 2 dec -45000", "UPD 3 mag 1200", "UPD 4 kind galaxy",
         "UPD 5 const vir", "DEL 4", "SEARCH ori", "STATS", "QUIT"])

case("04_func_search_match", "functional", "Prefix matches on name and constellation plus exact kind match.",
     seed_catalog() + [
         "SEARCH al", "SEARCH ori", "SEARCH star", "SEARCH planet",
         "SEARCH neb", "SEARCH zzz", "SEARCH p", "QUIT"])

case("05_func_visibility_scan", "functional", "Altitude scan at a northern observer site.",
     ["LOC 40000 -75000 600"] + seed_catalog() + [
         "VISIBLE -90000 5000", "VISIBLE 0 0", "VISIBLE 20000 -1000",
         "VISIBLE 57296 10000", "QUIT"])

case("06_func_ranking_ties", "functional", "Ranking with magnitude ties resolved by identifier.",
     [add_line(10, "tiea", "star", 10000, 0, 500, "ori"),
      add_line(11, "tieb", "star", 20000, 0, -500, "ori"),
      add_line(12, "tiec", "star", 30000, 0, 500, "ori"),
      add_line(13, "tied", "star", 40000, 0, -500, "ori"),
      add_line(14, "tiee", "star", 50000, 0, 500, "ori"),
      "RANK 3", "RANK 2", "RANK 5", "RANK 6", "QUIT"])

case("07_func_undo_replay", "functional", "Deep undo including delete restoration.",
     seed_catalog()[:4] + [
         "UPD 2 mag -100", "ADD 20 nova star 5000 5000 900 cyg",
         "DEL 1", "UPD 4 name orion2", "UNDO", "UNDO", "UNDO", "UNDO",
         "STATS", "SEARCH ori", "RANK 4", "UNDO", "QUIT"])

case("08_func_stats_median", "functional", "Integer median for even and odd populations.",
     [add_line(1, "m1", "star", 0, 0, -1000, "ori"),
      add_line(2, "m2", "star", 1000, 0, 0, "ori"),
      add_line(3, "m3", "star", 2000, 0, 500, "ori"),
      add_line(4, "m4", "star", 3000, 0, 900, "ori"),
      "STATS",
      add_line(5, "m5", "planet", 4000, 0, 1000, "ori"),
      "STATS", "RANK 2", "QUIT"])

case("09_func_cross_command", "functional", "Updates ripple through visibility, ranking and stats.",
     ["LOC 30000 20000 300"] + seed_catalog() + [
         "VISIBLE 0 0", "RANK 3", "STATS",
         "UPD 6 mag 2500", "UPD 7 ra 45000", "UPD 8 dec -20000",
         "VISIBLE 0 0", "RANK 3", "STATS", "QUIT"])

case("10_func_location_sidereal", "functional", "Local sidereal angle wrap-around at both edges.",
     seed_catalog()[:2] + [
         "LOC 0 0 0", "LOC 0 359999 1439", "LOC -90000 -180000 0",
         "LOC 90000 180000 720", "LOC 1000 2000 1", "QUIT"])

# ------------------------------------------------------------- boundary
case("11_edge_empty", "boundary", "Blank, whitespace-only and tab-only input lines.",
     ["", "   ", "\t", "   \t   ", "", "QUIT"])

case("12_edge_thresholds", "boundary", "Exact altitude and magnitude boundaries plus rank edges.",
     ["LOC 0 0 0",
      add_line(1, "zenith", "star", 0, 0, 0, "ori"),
      add_line(2, "fainter", "star", 0, 0, -100, "ori"),
      add_line(3, "deeper", "star", 0, 0, -101, "ori"),
      "VISIBLE 57296 10000", "VISIBLE 57297 10000",
      "VISIBLE -90000 -100", "VISIBLE -90000 -101",
      "RANK 0", "RANK 3", "RANK 512", "RANK 513", "QUIT"])

case("13_edge_zero_neg_extremes", "boundary", "Extreme identifiers, angles and magnitudes.",
     [add_line(999999, "edge", "star", 0, -90000, -30000, "ori"),
      add_line(1, "edge2", "star", 359999, 90000, 30000, "ori"),
      add_line(2, "zero", "nebula", 0, 0, 0, "ori"),
      "STATS", "RANK 3", "VISIBLE -90000 30000",
      "UPD 999999 dec 90000", "UPD 2 mag -30000", "STATS", "QUIT"])

case("14_edge_single_and_ties", "boundary", "Single-element catalog and total magnitude ties.",
     [add_line(7, "only", "planet", 180000, 0, 42, "ori"),
      "STATS", "RANK 1", "RANK 2", "SEARCH only", "DEL 7", "STATS", "UNDO", "STATS", "QUIT"])

# -------------------------------------------------------- control flow
case("15_cf_early_exits", "control_flow", "Guard clauses reject early, recovery continues.",
     ["VISIBLE 0 0", "RANK 2"] + seed_catalog()[:3] + [
         "STATS", "UPD 99 mag 5", "DEL 99", "SEARCH q", "ADD 1 dup star 0 0 0 ori",
         "RANK 1", "quit"])

case("16_cf_loop_continue_break", "control_flow", "Undo drain until NO_UNDO then fresh mutations.",
     seed_catalog()[:3] + [
         "UPD 1 mag -10", "DEL 2", "ADD 30 extra galaxy 20000 20000 1500 cyg",
         "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
         "STATS", "RANK 0", "VISIBLE 90000 30000", "ADD 40 after star 0 0 1 ori",
         "STATS", "QUIT"])

# ------------------------------------------------------- error handling
case("17_err_syntax_args", "error_handling", "Syntax, argument and range errors on every command.",
     ["LOC 1 2", "LOC a b c", "ADD 1 x", "ADD 1 x quasar 0 0 0 ori",
      "ADD 1 x star 0 0", "ADD 1 x star q 0 0 ori", "ADD -5 x star 0 0 0 ori",
      "ADD 1 x star 0 999999 0 ori", "DEL", "DEL abc", "UPD 1", "UPD 1 mag abc",
      "UPD 1 bogus 5", "SEARCH", "VISIBLE 1", "VISIBLE x 0", "RANK -1",
      "STATS extra", "UNDO extra", "FLY to moon", "QUIT"])

case("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.",
     ["LOC 90001 0 0", "LOC 0 0 0"] + seed_catalog()[:2] + [
         "VISIBLE 99999 0", "VISIBLE 0 99999", "ADD 2 clone star 0 0 0 ori",
         "DEL 42", "UPD 42 mag 7", "ADD 3 comet star 1000 1000 -50 ori",
         "STATS", "RANK 2", "UNDO", "UNDO", "UNDO", "UNDO", "STATS", "QUIT"])

# --------------------------------------------------------------- stress
def build_scale():
    lines = ["LOC 25000 -80000 480"]
    live = []
    oid = 1
    for step in range(640):
        pick = RNG.randint(0, 9)
        if pick <= 3 or not live:
            oid += 1
            name = "obj%d" % oid
            kind = KINDS[RNG.randint(0, 3)]
            const = CONSTS[RNG.randint(0, 9)]
            ra = RNG.randint(0, 359999)
            dec = RNG.randint(-90000, 90000)
            mag = RNG.randint(-3000, 8000)
            lines.append(add_line(oid, name, kind, ra, dec, mag, const))
            live.append(oid)
        elif pick == 4:
            victim = live[RNG.randint(0, len(live) - 1)]
            lines.append("DEL %d" % victim)
            live.remove(victim)
        elif pick == 5:
            target = live[RNG.randint(0, len(live) - 1)]
            field = ("ra", "dec", "mag", "name", "const")[RNG.randint(0, 4)]
            if field == "ra":
                value = str(RNG.randint(0, 359999))
            elif field == "dec":
                value = str(RNG.randint(-90000, 90000))
            elif field == "mag":
                value = str(RNG.randint(-3000, 8000))
            elif field == "name":
                value = "ren%d" % target
            else:
                value = CONSTS[RNG.randint(0, 9)]
            lines.append("UPD %d %s %s" % (target, field, value))
        elif pick == 6:
            lines.append("SEARCH %s" % ("obj1" if step % 2 == 0 else "star"))
        elif pick == 7:
            lines.append("VISIBLE %d %d" % (RNG.randint(0, 40000), RNG.randint(-2000, 5000)))
        elif pick == 8:
            lines.append("RANK %d" % RNG.randint(0, 12))
        else:
            lines.append("STATS")
        if step % 97 == 0:
            lines.append("UNDO")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_churn():
    lines = ["LOC -30000 150000 1200"]
    live = []
    oid = 100
    for step in range(480):
        pick = step % 6
        if pick == 0 or not live:
            oid += 1
            lines.append(add_line(oid, "c%d" % oid, KINDS[step % 4],
                                  (oid * 977) % 360000, ((oid * 331) % 180000) - 90000,
                                  ((oid * 61) % 4000) - 2000, CONSTS[step % 10]))
            live.append(oid)
        elif pick == 1 and live:
            victim = live[(step * 7) % len(live)]
            lines.append("DEL %d" % victim)
            live.remove(victim)
        elif pick == 2 and live:
            target = live[(step * 3) % len(live)]
            lines.append("UPD %d mag %d" % (target, ((step * 53) % 6000) - 3000))
        elif pick == 3:
            lines.append("UNDO")
        elif pick == 4:
            lines.append("VISIBLE %d %d" % (-5000 if step % 2 else 10000, 2000))
        else:
            lines.append("RANK %d" % (step % 9))
    lines.append("STATS")
    lines.append("SEARCH c")
    lines.append("QUIT")
    return lines


case("19_stress_scale", "stress", "640 interleaved catalog commands over a live population.",
     build_scale())

case("20_stress_adversarial_churn", "stress", "480 churn steps mixing add, delete, update and undo.",
     build_churn())

# ------------------------------------------------ extra functional depth
def build_capacity():
    lines = []
    for oid in range(1, 526):
        lines.append(add_line(oid, "cap%d" % oid, KINDS[oid % 4], oid * 3 % 360000,
                              (oid * 17 % 180000) - 90000, (oid % 5000) - 2000, CONSTS[oid % 10]))
    lines.append("STATS")
    lines.append("RANK 5")
    lines.append("DEL 1")
    lines.append("DEL 2")
    lines.append(add_line(900001, "late1", "star", 10, 10, -100, "ori"))
    lines.append(add_line(900002, "late2", "star", 20, 20, -90, "ori"))
    lines.append("ADD 900003 late3 star 30 30 -80 ori")
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


case("21_func_capacity_pressure", "functional", "Capacity ceiling, eviction by delete and undo refill.",
     build_capacity())

case("22_func_kind_mix", "functional", "Every kind populated, mean of mixed magnitudes, brightest tie.",
     [add_line(1, "k1", "star", 10, 10, -200, "ori"),
      add_line(2, "k2", "star", 20, 20, -200, "ori"),
      add_line(3, "k3", "planet", 30, 30, 100, "ori"),
      add_line(4, "k4", "planet", 40, 40, 100, "ori"),
      add_line(5, "k5", "galaxy", 50, 50, 100, "ori"),
      add_line(6, "k6", "nebula", 60, 60, 300, "ori"),
      add_line(7, "k7", "nebula", 70, 70, -400, "ori"),
      "STATS", "RANK 4", "SEARCH k", "SEARCH star", "SEARCH nebula",
      "RANK 7", "STATS", "QUIT"])


def main():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p223_astroviewer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for item in CASES:
        in_name = item["id"] + ".in"
        out_name = item["id"] + ".out"
        payload = "\n".join(item["lines"]) + "\n"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(payload)
        manifest["cases"].append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
