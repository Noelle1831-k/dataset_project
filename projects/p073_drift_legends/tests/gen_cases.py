"""Deterministic generator of the Drift Legends semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
SEED = 2026
CARS = ["ae86", "rx7", "silvia", "supra"]
TRACKS = ["coastline", "harbor", "canyon", "nightfall"]
IDEALS = {
    "coastline": [(42, 3), (55, 5), (38, 2), (62, 6), (48, 4)],
    "harbor": [(35, 2), (50, 4), (68, 7), (44, 3)],
    "canyon": [(58, 6), (40, 3), (70, 8), (36, 2), (52, 5), (46, 4)],
    "nightfall": [(64, 7), (30, 2), (54, 5), (72, 9), (41, 3)],
}
CASES = []


def case(cid, tag, desc, lines):
    CASES.append({"id": cid, "tag": tag, "description": desc, "lines": list(lines)})


def perfect(track, count, ticks, shift=0):
    corners = IDEALS[track]
    out = []
    for i in range(count):
        angle, tight = corners[(i + shift) % len(corners)]
        out.append("DRIFT %d %d %d" % (angle, 60 + tight * 12, ticks))
    return out


def lap(track, count, ticks, setup=None, fuel=160):
    lines = ["INIT %s %s %d" % (CARS[count % 4], track, fuel)]
    if setup is not None:
        lines.append("SETUP %d %d %d" % setup)
    return lines + perfect(track, count, ticks)


case("01_smoke_basic", "smoke", "core lifecycle: init, drift, state, finish, rank, stats",
     ["INIT rx7 coastline 100", "", "STATE", "DRIFT 45 120 4", "   ", "STATE",
      "FINISH", "RANK 5", "STATS"])

case("02_smoke_workflow", "smoke", "workflow with tuning, undo, finish and a trailing QUIT",
     ["INIT silvia harbor 90", "SETUP 11000 10500 9500", "DRIFT 35 110 6",
      "DRIFT 40 118 5", "STATE", "UNDO", "STATE", "FINISH", "RANK 3", "QUIT",
      "DRIFT 1 1 1", "STATS"])

lines = []
for i in range(4):
    lines += ["INIT %s %s %d" % (CARS[i], TRACKS[i], 60 + i * 40), "STATE",
              "FINISH", "DRIFT 45 120 3", "STATE", "FINISH", "STATE"]
case("03_func_init_state", "functional", "init/state/finish matrix over all cars and tracks", lines)

lines = []
for ci in range(4):
    lines += ["INIT %s %s 200" % (CARS[ci], TRACKS[ci])]
    for angle in (15, 30, 45, 60, 75):
        for speed in (40, 100, 160, 220):
            lines.append("DRIFT %d %d %d" % (angle, speed, 1 + ((angle + speed) // 40) % 4))
    lines += ["STATE", "FINISH"]
case("04_func_drift_scoring", "functional", "scoring grid across angles, speeds and tick counts", lines)

case("05_func_setup_tuning", "functional", "setup basis points change scoring and can be undone",
     ["INIT supra canyon 200", "STATE", "DRIFT 58 132 4", "SETUP 5000 5000 15000",
      "DRIFT 58 132 4", "SETUP 15000 15000 5000", "DRIFT 58 132 4",
      "SETUP 10000 10000 10000", "DRIFT 58 132 4", "STATE", "UNDO", "STATE",
      "UNDO", "STATE", "FINISH", "STATS"])

lines = ["INIT rx7 nightfall 200"] + perfect("nightfall", 12, 2)
lines += ["DRIFT 75 200 2", "STATE", "DRIFT 64 204 1", "STATE", "FINISH", "STATS"]
case("06_func_combo_streak", "functional", "combo multiplier ramp, cap and reset on a bad line", lines)

lines = ["INIT silvia coastline 150"] + perfect("coastline", 6, 3)
lines += ["STATE"] + ["UNDO"] * 9 + ["STATE", "UNDO", "FINISH"]
case("07_func_undo_replay", "functional", "repeated undo replays snapshots then reports NO_HISTORY", lines)

lines = []
for rep in range(3):
    lines += ["INIT rx7 coastline 120", "DRIFT 45 120 4", "FINISH"]
lines += ["INIT supra canyon 120"] + perfect("canyon", 3, 3)
lines += ["FINISH", "RANK 10", "STATS"]
case("08_func_finish_rank", "functional", "leaderboard ordering with identical-score tie-breaks", lines)

lines = []
for rep in range(4):
    lines += ["INIT %s harbor 120" % CARS[rep], "DRIFT 50 140 %d" % (2 + rep), "FINISH"]
lines += ["RANK 2 ae86", "RANK 100 supra", "RANK 3 ae86", "RANK 1", "RANK 2 bogus",
          "RANK 0", "RANK 2 ae86 extra"]
case("09_func_rank_filter", "functional", "top-k ranking with car filters and invalid arguments", lines)

lines = []
for rep in range(4):
    lines += lap("nightfall", 1 + rep, 2, fuel=160) + ["FINISH"]
lines += ["STATS"]
lines += ["INIT rx7 canyon 160"] + perfect("canyon", 3, 3) + ["FINISH", "STATS"]
lines += ["DROP 2", "STATS", "DROP 2", "DROP 99"]
case("10_func_stats_aggregate", "functional", "aggregate statistics, even/odd medians and drops", lines)

case("11_edge_empty", "boundary", "empty and whitespace-only stdin produces no output",
     ["", "   ", "\t\t", "", "  \t "])

lines = ["INIT rx7 coastline 40", "DRIFT 45 120 1", "FINISH",
         "INIT rx7 coastline 39", "INIT rx7 coastline 201", "INIT rx7 coastline 200",
         "DRIFT 15 40 1", "DRIFT 14 40 1", "DRIFT 76 40 1", "DRIFT 75 220 1",
         "DRIFT 75 39 1", "DRIFT 75 221 1", "DRIFT 75 220 20", "DRIFT 75 220 21",
         "DRIFT 75 220 0", "SETUP 5000 15000 5000", "SETUP 4999 10000 10000",
         "SETUP 10000 10000 15001", "RANK 1", "RANK 1000", "RANK 1001", "STATE"]
case("12_edge_thresholds", "boundary", "exact inclusive/exclusive boundaries for every range check", lines)

case("13_edge_zero_neg_extremes", "boundary", "negative, zero, oversized and unknown identifiers",
     ["INIT rx7 coastline 100", "DRIFT -5 120 2", "DRIFT 45 -20 2", "DRIFT 45 120 -1",
      "DRIFT 0 0 0", "DRIFT 99999 120 2", "DRIFT 45 99999 2", "DRIFT 45 120 99999",
      "RANK -1", "RANK 100000", "DROP -3", "DROP 0", "INIT ae86 nurburgring 100",
      "INIT bogus coastline 100", "INIT ae86 coastline 0", "STATE",
      "SETUP -10000 10000 10000", "SETUP 0 0 0", "FINISH", "FINISH 1", "STATS x",
      "UNKNOWN"])

lines = ["INIT ae86 harbor 100", "DRIFT 35 84 2", "FINISH", "RANK 1", "RANK 1000",
         "RANK 999999", "STATS", "STATE", "DROP 1", "RANK 1", "STATS"]
case("14_edge_single_and_ties", "boundary", "single-run leaderboard, oversized k and tie ordering", lines)

lines = ["STATE", "UNDO", "FINISH", "DROP 1", "RANK 2", "INIT rx7 coastline 100"]
lines += perfect("coastline", 6, 2)
lines += ["INIT rx7 coastline 100", "DRIFT 45 120 0", "DRIFT 45 120 21",
          "SETUP 10000 10000 10000", "STATE", "RANK 1", "RANK 1000", "FINISH"]
case("15_cf_early_exits", "control_flow", "guard-clause early exits interleaved with valid commands", lines)

lines = ["INIT silvia canyon 200"]
for i in range(48):
    angle, tight = IDEALS["canyon"][i % 6]
    if i % 5 == 0:
        angle = angle + 13
    lines.append("DRIFT %d %d %d" % (angle, 60 + tight * 12, 1 + i % 3))
    if i % 9 == 8:
        lines.append("UNDO")
lines += ["STATE", "FINISH", "STATS"]
case("16_cf_loop_continue_break", "control_flow", "corner wrap-around, rejected ticks and periodic undo", lines)

case("17_err_syntax_args", "error_handling", "argc, type, unknown-command and exit-with-args syntax errors",
     ["INIT", "INIT rx7", "INIT rx7 coastline", "INIT rx7 coastline abc", "SETUP 1 2",
      "DRIFT 1 2", "DRIFT 45 120", "UNDO 1", "STATE extra", "RANK", "RANK 1 2 3",
      "DROP", "DROP 1 2", "STATS 1", "DRIFT 45 120 2x", "RANK 1x", "DROP 1x", "QUIT now"])

case("18_err_domain_recovery", "error_handling", "domain failures always recover into valid commands",
     ["INIT ae86 harbor 40", "SETUP 5000 5000 4999", "SETUP 15000 15000 15000",
      "DRIFT 45 200 20", "DRIFT 45 90 3", "DRIFT 45 220 20", "FINISH", "DROP 7",
      "DROP 1", "STATS", "INIT rx7 canyon 60", "FINISH", "DRIFT 40 100 2",
      "FINISH", "RANK 2"])

rng = random.Random(SEED)
lines = ["INIT ae86 coastline 200"]
active = True
for i in range(660):
    r = rng.randrange(100)
    if i % 25 == 24:
        lines.append("UNDO" if active and i % 2 == 0 else "STATS")
    if r < 42:
        lines.append("DRIFT %d %d %d" % (rng.choice([18, 30, 42, 55, 62, 70, 12]),
                                         rng.choice([60, 88, 110, 140, 176, 205]),
                                         rng.choice([1, 2, 3, 5, 8])))
    elif r < 52:
        lines.append("UNDO")
    elif r < 59:
        lines.append("STATE")
    elif r < 67:
        lines.append("RANK %d" % rng.choice([1, 3, 5, 12]))
    elif r < 73:
        lines.append("STATS")
    elif r < 81:
        lines.append("SETUP %d %d %d" % (rng.choice([6000, 9000, 11000, 14000]),
                                         rng.choice([7000, 10000, 13000]),
                                         rng.choice([8000, 10000, 12000])))
    elif r < 86:
        if active:
            lines.append("FINISH")
            active = False
        else:
            lines.append("INIT %s %s %d" % (rng.choice(CARS), rng.choice(TRACKS),
                                            rng.choice([60, 90, 120, 180])))
            active = True
    elif r < 92:
        lines.append("DROP %d" % rng.randrange(1, 20))
    elif r < 96:
        lines.append("INIT %s %s %d" % (rng.choice(CARS), rng.choice(TRACKS),
                                        rng.choice([40, 80, 150, 200])))
        active = True
    else:
        lines.append(rng.choice(["BOGUS", "", "STATE x", "RANK 0", "DRIFT 45 120 0"]))
    if not active and rng.randrange(100) < 30:
        lines.append("INIT %s %s 150" % (rng.choice(CARS), rng.choice(TRACKS)))
        active = True
case("19_stress_scale", "stress", "long deterministic mixed workload over all commands", lines)

lines = []
for rep in range(34):
    lines += ["INIT %s %s %d" % (CARS[rep % 4], TRACKS[rep % 4], 80 + rep % 5 * 20)]
    for k in range(1 + rep % 6):
        angle, tight = IDEALS[TRACKS[rep % 4]][k % len(IDEALS[TRACKS[rep % 4]])]
        lines.append("DRIFT %d %d %d" % (angle, 60 + tight * 12, 1 + rep % 4))
        if k % 3 == 2:
            lines.append("SETUP %d 10000 %d" % (9000 + rep % 4 * 500, 9500 + k * 300))
        if k % 4 == 3:
            lines.append("UNDO")
    lines += ["STATE", "FINISH", "RANK 4", "STATS"]
    if rep % 5 == 4:
        lines.append("DROP %d" % (rep // 2 + 1))
case("20_stress_adversarial_churn", "stress", "interleaved add/update/delete/undo/query churn", lines)

lines = ["INIT rx7 nightfall 150"]
lines += perfect("nightfall", 4, 2)
lines += ["SETUP 12000 11000 9000", "STATE", "FINISH", "RANK 4", "STATS"]
for rep in range(3):
    lines += ["INIT %s coastline 120" % CARS[rep], "DRIFT 42 %d 3" % (120 + rep * 10),
              "FINISH", "RANK 3", "STATS"]
lines += ["DROP 1", "DROP 1", "DROP 1", "DROP 4", "RANK 5", "STATS", "STATE"]
case("21_func_drop_recovery", "functional", "drop removes runs, shifts ranking and keeps stats consistent", lines)

lines = ["INIT supra canyon 45", "STATE"]
lines += ["DRIFT 58 132 4"]
for i in range(8):
    lines.append("DRIFT 58 132 %d" % (1 + i % 4))
lines += ["STATE", "DRIFT 58 132 20", "STATE", "FINISH", "STATS"]
case("22_edge_fuel_exhaust", "boundary", "fuel drains until NO_FUEL and state stays consistent", lines)


def main():
    random.seed(SEED)
    cases_dir = os.path.join(BASE, "cases")
    os.makedirs(cases_dir, exist_ok=True)
    entries = []
    for item in CASES:
        cid = item["id"]
        in_name = "cases/%s.in" % cid
        out_name = "cases/%s.out" % cid
        with open(os.path.join(BASE, in_name), "w", encoding="utf-8") as handle:
            handle.write("\n".join(item["lines"]))
            handle.write("\n")
        entries.append({
            "id": cid,
            "tag": item["tag"],
            "in_file": in_name,
            "out_file": out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p073_drift_legends",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    tags = {}
    for entry in entries:
        tags[entry["tag"]] = tags.get(entry["tag"], 0) + 1
    print("cases=%d tags=%s" % (len(entries), json.dumps(tags, sort_keys=True)))


if __name__ == "__main__":
    main()
