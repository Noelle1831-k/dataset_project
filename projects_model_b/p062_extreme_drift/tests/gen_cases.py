"""Deterministic Extreme Drift case generator (fixed seed 7777)."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)
ENTRIES = []


def emit(case_id, tag, description, lines):
    """Write one .in fixture and register its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def finalize():
    """Persist the manifest after every fixture exists."""
    payload = {
        "schema_version": "2.0",
        "task_id": "p062_extreme_drift",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    (HERE / "manifest.json").write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")


emit("01_smoke_basic", "smoke", "Minimal session, registration, one run and roster read",
     ["INIT COAST 600",
      "REGISTER AURA RWD 700 650",
      "RUN AURA 2 200 45 3",
      "INSPECT AURA",
      "STATS"])

emit("02_smoke_workflow", "smoke", "Full happy-path workflow ending in EXIT",
     ["INIT HARBOR 850",
      "REGISTER KITE AWD 620 540",
      "REGISTER NOVA FWD 480 470",
      "RUN KITE 1 160 35 3",
      "RUN NOVA 2 150 40 2",
      "TUNE KITE 120 80",
      "FILTER 0 ALL",
      "LEADERBOARD 4",
      "STATS",
      "ROLLBACK 1",
      "INSPECT KITE",
      "EXIT"])

emit("03_func_init_registry", "functional", "Track vocabulary, car classes and duplicate guards",
     ["INIT CANYON 500",
      "REGISTER ACE RWD 400 400",
      "REGISTER BOLT AWD 500 500",
      "REGISTER CRUZ FWD 600 600",
      "REGISTER ACE RWD 400 400",
      "INIT ALPINE 999",
      "INSPECT ACE",
      "INIT ATLAS 100",
      "REGISTER DUNE RWD 999 1000",
      "LEADERBOARD 8",
      "EXIT"])

emit("04_func_scoring_bands", "functional", "Speed outside, inside and far outside track bands",
     ["INIT COAST 1000",
      "REGISTER LOW RWD 900 900",
      "RUN LOW 1 100 45 3",
      "RUN LOW 2 150 45 3",
      "RUN LOW 3 240 45 3",
      "RUN LOW 4 260 45 3",
      "RUN LOW 5 400 45 3",
      "INIT NEON 900",
      "REGISTER HIGH AWD 800 800",
      "RUN HIGH 1 199 50 3",
      "RUN HIGH 2 200 50 3",
      "RUN HIGH 3 320 50 3",
      "RUN HIGH 4 90 50 3",
      "INSPECT LOW",
      "INSPECT HIGH"])

emit("05_func_grades_spin", "functional", "PERFECT, CLEAN, MESSY and SPIN grade branches",
     ["INIT COAST 1000",
      "REGISTER PERF AWD 900 900",
      "RUN PERF 1 200 45 3",
      "REGISTER CLEAN RWD 600 500",
      "RUN CLEAN 1 200 40 2",
      "REGISTER MESSY FWD 100 100",
      "RUN MESSY 1 200 45 3",
      "REGISTER SPIN AWD 200 800",
      "RUN SPIN 1 300 45 3",
      "INSPECT PERF",
      "INSPECT CLEAN",
      "INSPECT MESSY",
      "INSPECT SPIN"])

emit("06_func_tune_clamp", "functional", "TUNE clamping at both ends of the grip/power range",
     ["INIT HARBOR 700",
      "REGISTER EDGE RWD 100 900",
      "RUN EDGE 1 150 40 3",
      "TUNE EDGE -400 400",
      "INSPECT EDGE",
      "TUNE EDGE -400 400",
      "INSPECT EDGE",
      "TUNE EDGE 400 -400",
      "INSPECT EDGE",
      "RUN EDGE 2 150 40 5",
      "STATS"])

emit("07_func_filter_class", "functional", "Class-filtered and threshold-filtered roster scans",
     ["INIT ALPINE 650",
      "REGISTER ALFA RWD 900 900",
      "REGISTER BRAVO AWD 800 800",
      "REGISTER CHARL FWD 700 700",
      "REGISTER DELTA RWD 300 300",
      "RUN ALFA 1 200 45 3",
      "RUN BRAVO 1 200 45 3",
      "RUN CHARL 1 200 45 3",
      "RUN DELTA 1 200 45 3",
      "FILTER 0 ALL",
      "FILTER 0 RWD",
      "FILTER 0 AWD",
      "FILTER 0 FWD",
      "FILTER 1000000 ALL",
      "FILTER 2000000000 ALL"])

emit("08_func_leaderboard_ties", "functional", "Multi-key ordering with equal totals and bests",
     ["INIT COAST 1000",
      "REGISTER AARD RWD 900 900",
      "REGISTER AURA RWD 900 900",
      "REGISTER BOLT AWD 900 900",
      "RUN AARD 1 200 45 3",
      "RUN AURA 1 200 45 3",
      "RUN BOLT 1 200 45 3",
      "RUN BOLT 2 200 45 3",
      "LEADERBOARD 64",
      "LEADERBOARD 2",
      "LEADERBOARD 1",
      "FILTER 0 ALL"])

emit("09_func_stats_median_p90", "functional", "Median, p90, mean and outlier rollups over mixed rosters",
     ["INIT CANYON 500",
      "REGISTER ONE FWD 500 500",
      "REGISTER TWO RWD 700 700",
      "REGISTER THREE AWD 900 900",
      "RUN ONE 1 220 45 3",
      "RUN TWO 1 220 45 3",
      "RUN THREE 1 220 45 3",
      "RUN THREE 2 220 45 3",
      "STATS",
      "REGISTER FOUR RWD 100 100",
      "RUN FOUR 1 100 0 9",
      "STATS",
      "LEADERBOARD 4"])

emit("10_func_rollback_chain", "functional", "Chained ROLLBACK restoring tune, run, roster and session",
     ["INIT COAST 800",
      "REGISTER SKYE RWD 600 600",
      "RUN SKYE 1 200 45 3",
      "TUNE SKYE 200 -200",
      "REGISTER TIDE FWD 500 500",
      "RUN TIDE 1 150 40 3",
      "ROLLBACK 2",
      "INSPECT SKYE",
      "ROLLBACK 1",
      "INSPECT SKYE",
      "STATS",
      "ROLLBACK 1",
      "STATS",
      "ROLLBACK 1",
      "RUN SKYE 1 200 45 3",
      "INIT HARBOR 500",
      "REGISTER WAVE AWD 700 700",
      "EXIT"])

emit("11_edge_empty", "boundary", "Empty roster, empty journal and blank-line tolerance",
     ["",
      "   ",
      "STATS",
      "FILTER 0 ALL",
      "LEADERBOARD 1",
      "ROLLBACK 1",
      "",
      "LEADERBOARD 64",
      "STATS",
      "EXIT"])

emit("12_edge_thresholds", "boundary", "Exact grip, speed, angle, tap, k and rollback thresholds",
     ["INIT HARBOR 250",
      "REGISTER T250 RWD 250 900",
      "RUN T250 1 200 45 3",
      "REGISTER T249 RWD 249 900",
      "RUN T249 1 201 45 3",
      "REGISTER ANG9 FWD 800 800",
      "RUN ANG9 1 150 9 3",
      "REGISTER ANG10 FWD 800 800",
      "RUN ANG10 1 150 10 3",
      "REGISTER ANG80 FWD 800 800",
      "RUN ANG80 1 150 80 3",
      "REGISTER ANG81 FWD 800 800",
      "RUN ANG81 1 150 81 3",
      "REGISTER TAP7 FWD 800 800",
      "RUN TAP7 1 150 45 7",
      "REGISTER TAP8 FWD 800 800",
      "RUN TAP8 1 150 45 8",
      "LEADERBOARD 64",
      "LEADERBOARD 1",
      "STATS",
      "ROLLBACK 3",
      "INSPECT ANG81",
      "ROLLBACK 256",
      "STATS"])

emit("13_edge_zero_neg_extremes", "boundary", "Zero and maximum tuning, speeds, angles and bounds",
     ["INIT COAST 0",
      "REGISTER ZERO RWD 0 0",
      "RUN ZERO 1 0 0 0",
      "RUN ZERO 2 400 89 9",
      "TUNE ZERO -400 -400",
      "TUNE ZERO 400 400",
      "INSPECT ZERO",
      "INIT NEON 1000",
      "REGISTER MAX FWD 1000 1000",
      "RUN MAX 5 320 55 3",
      "TUNE MAX 400 400",
      "TUNE MAX -400 -400",
      "INSPECT MAX",
      "RUN MAX 1 -1 30 3",
      "TUNE MAX 500 0",
      "FILTER 2000000000 ALL",
      "LEADERBOARD 1",
      "ROLLBACK 0",
      "ROLLBACK 257",
      "ROLLBACK 256",
      "STATS"])

emit("14_edge_single_and_ties", "boundary", "Single-driver statistics and adjacent tie ordering",
     ["INIT CANYON 1000",
      "REGISTER SOLO RWD 900 900",
      "RUN SOLO 1 220 45 3",
      "STATS",
      "FILTER 0 ALL",
      "REGISTER TIEB RWD 900 900",
      "RUN TIEB 1 220 45 3",
      "LEADERBOARD 64",
      "STATS",
      "ROLLBACK 2",
      "STATS",
      "LEADERBOARD 5"])

emit("15_cf_early_exits", "control_flow", "EXIT terminates immediately and trailing lines stay unread",
     ["INIT ALPINE 400",
      "REGISTER QUIET FWD 400 400",
      "RUN QUIET 1 180 45 3",
      "STATS",
      "EXIT",
      "REGISTER GHOST RWD 900 900",
      "RUN GHOST 1 200 45 3",
      "STATS",
      "QUIT"])

emit("16_cf_loop_continue_break", "control_flow", "Guard clauses and continue-on-error through alternating lines",
     ["INIT COAST 500",
      "REGISTER LOOP RWD 500 500",
      "BOGUS 1 2 3",
      "RUN LOOP 1 200 45 3",
      "RUN MISSING 1 200 45 3",
      "RUN LOOP 0 200 45 3",
      "TUNE LOOP 100 100",
      "TUNE LOOP -100 -100",
      "RUN LOOP 9 200 45 3",
      "RUN LOOP 2 200 45 3",
      "FILTER 1 RWD",
      "FILTER 1 XXX",
      "LEADERBOARD 2",
      "LEADERBOARD 0",
      "STATS",
      "ROLLBACK 1",
      "ROLLBACK 1",
      "STATS",
      "EXIT"])

emit("17_err_syntax_args", "error_handling", "Unknown verbs, arity slips, malformed integers and enums",
     ["FLY 1 2",
      "INIT",
      "INIT COAST",
      "INIT COAST 100 5",
      "INIT ATLAS 100",
      "INIT COAST 1001",
      "REGISTER 9A RWD 500 500",
      "REGISTER AURORA9X RWD 500 500",
      "REGISTER GOOD XXX 500 500",
      "REGISTER GOOD RWD 1001 500",
      "REGISTER GOOD RWD 500 1001",
      "REGISTER GOOD RWD +500 500",
      "REGISTER GOOD RWD 500 500",
      "RUN GOOD 1 200 45 3",
      "RUN GOOD a 200 45 3",
      "RUN GOOD 1 401 45 3",
      "RUN GOOD 1 200 90 3",
      "RUN GOOD 1 200 45 10",
      "TUNE GOOD 401 0",
      "TUNE GOOD 0 -401",
      "TUNE GOOD 12x 0",
      "FILTER -1 ALL",
      "FILTER 0 NOPE",
      "LEADERBOARD 0",
      "LEADERBOARD 65",
      "ROLLBACK 257",
      "ROLLBACK -1",
      "STATS",
      "INSPECT GOOD",
      "EXIT"])

registry_case = ["INIT COAST 500"]
for index in range(64):
    registry_case.append("REGISTER R%02d RWD %d %d" % (index, 100 + index, 100 + index))
registry_case += ["REGISTER OVERFLOW RWD 500 500", "STATS", "ROLLBACK 1", "STATS",
                  "REGISTER AGAIN RWD 500 500", "INSPECT AGAIN", "EXIT"]
emit("18_err_domain_recovery", "error_handling",
     "Duplicate, missing, session, limit and empty-journal errors followed by recovery", registry_case)

stress = ["INIT NEON 750"]
ids = []
for index in range(18):
    car = ("RWD", "AWD", "FWD")[index % 3]
    ids.append("S%02d" % index)
    stress.append("REGISTER S%02d %s %d %d" % (index, car,
                                              RNG.randint(0, 1000), RNG.randint(0, 1000)))
for step in range(560):
    ident = ids[RNG.randrange(0, len(ids))]
    sector = RNG.randint(1, 5)
    speed = RNG.randint(0, 400)
    angle = RNG.randint(0, 89)
    taps = RNG.randint(0, 9)
    stress.append("RUN %s %d %d %d %d" % (ident, sector, speed, angle, taps))
    if step % 37 == 0:
        stress.append("FILTER %d ALL" % RNG.choice([0, 1000, 1000000]))
    elif step % 41 == 0:
        stress.append("TUNE %s %d %d" % (ident, RNG.randint(-400, 400), RNG.randint(-400, 400)))
    elif step % 53 == 0:
        stress.append("ROLLBACK %d" % RNG.randint(1, 4))
    elif step % 67 == 0:
        stress.append("LEADERBOARD %d" % RNG.randint(1, 12))
    elif step % 71 == 0:
        stress.append("STATS")
stress += ["STATS", "LEADERBOARD 10", "FILTER 0 AWD", "INSPECT S00", "EXIT"]
emit("19_stress_scale", "stress", "Hundreds of interleaved valid runs, tunes and aggregate scans", stress)

churn = ["INIT ALPINE 600"]
for cycle in range(22):
    ident = "C%02d" % cycle
    churn.append("REGISTER %s %s %d %d" % (ident, ("RWD", "AWD", "FWD")[cycle % 3],
                                           (cycle * 43) % 1000, (cycle * 71) % 1000))
    churn.append("RUN %s %d %d %d %d" % (ident, 1 + cycle % 5, 150 + cycle * 7,
                                         30 + cycle % 50, cycle % 10))
    churn.append("ROLLBACK 2")
    churn.append("REGISTER %s %s 500 500" % (ident, ("FWD", "AWD", "RWD")[cycle % 3]))
    churn.append("TUNE %s %d %d" % (ident, 50 - cycle * 5, 30 - cycle * 7))
    churn.append("RUN %s %d %d %d %d" % (ident, 1 + cycle % 5, 100 + cycle * 9,
                                         20 + cycle % 60, 1 + cycle % 8))
    if cycle % 4 == 0:
        churn.append("ROLLBACK 3")
    if cycle % 5 == 0:
        churn.append("LEADERBOARD 6")
        churn.append("FILTER 0 ALL")
churn += ["STATS", "INSPECT C00", "ROLLBACK 1", "STATS", "EXIT"]
emit("20_stress_adversarial_churn", "stress", "Create/update/rollback/query churn cycles", churn)

emit("21_func_cross_state", "functional", "Session replacement and journal interaction across commands",
     ["INIT COAST 100",
      "REGISTER RIVER RWD 800 800",
      "RUN RIVER 1 200 45 3",
      "INIT NEON 1000",
      "RUN RIVER 2 300 50 3",
      "ROLLBACK 2",
      "RUN RIVER 3 250 50 3",
      "INSPECT RIVER",
      "REGISTER STONE FWD 200 200",
      "RUN STONE 1 120 20 1",
      "LEADERBOARD 3",
      "FILTER 0 FWD",
      "STATS",
      "EXIT"])

finalize()
print("generated %d cases" % len(ENTRIES))
