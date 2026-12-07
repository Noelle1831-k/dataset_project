#!/usr/bin/env python3
"""Generate the deterministic Turbo Rally acceptance corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES_DIR = ROOT / "tests" / "cases"
SEED = 7777


def join(*lines):
    return "\n".join(lines) + "\n"


def register(ident, **kwargs):
    parts = ["REGISTER", "id=" + ident]
    for key, value in kwargs.items():
        parts.append("%s=%s" % (key, value))
    return " ".join(parts)


def run(ident, stage, weather, surface):
    return "RUN id=%s stage=%d weather=%s surface=%d" % (
        ident, stage, weather, surface)


def build_fixed():
    """Return the nineteen deterministic hand-shaped cases."""
    cases = []
    cases.append(("01_smoke_basic", "smoke", join(
        register("DUST", name="DustRunner", **{"class": "buggy", "grip": 70,
                                                "power": 75, "mass": 45,
                                                "durability": 80}),
        register("ROCK", **{"class": "truck", "mass": 75, "durability": 90}),
        "RUN id=DUST stage=1 weather=dry surface=3",
        "QUERY limit=5",
        "REPORT id=DUST",
        "QUIT"), "Basic registration, one stage run, query and report."))

    cases.append(("02_smoke_workflow", "smoke", join(
        register("A1", **{"class": "buggy", "grip": 60, "durability": 90}),
        register("B2", **{"class": "rally", "power": 80, "mass": 40}),
        "TUNE id=A1 grip=+10 mass=-5",
        run("A1", 1, "wet", 2), run("B2", 1, "wet", 2),
        run("A1", 2, "mud", 4), "LEADERBOARD stage=1 limit=5",
        "REPORT id=A1", "QUERY stage=2 sort=time",
        "ROLLBACK n=1", "REPORT id=A1"), "Workflow through mutation, race and undo; EOF exit."))

    cases.append(("03_func_register_models", "functional", join(
        "REGISTER id=BASE",
        "REGISTER id=FAST name=Quick class=rally grip=100 power=100 mass=10 "
        "durability=100",
        "REGISTER id=HEAVY name=OreTruck class=truck grip=0 power=70 mass=100 "
        "durability=100",
        "REGISTER id=LIGHT name=Tiny class=buggy grip=80 power=60 mass=10 "
        "durability=1",
        "REPORT id=BASE", "REPORT id=FAST", "REPORT id=HEAVY",
        "REPORT id=LIGHT", "QUIT"), "Vehicle defaults plus class and attribute extremes."))

    cases.append(("04_func_tuning_bounds", "functional", join(
        "REGISTER id=T1 grip=50 power=50 mass=50 durability=50",
        "TUNE id=T1 grip=+50 power=-50 mass=-40 durability=+50",
        "TUNE id=T1 grip=-100 power=+100 mass=+90 durability=-99",
        "REPORT id=T1",
        "TUNE id=T1 grip=0 power=0 mass=0 durability=0",
        "REPORT id=T1", "QUIT"), "Signed deltas, all attributes and exact tuning bounds."))

    cases.append(("05_func_weather_physics", "functional", join(
        register("RALLY", **{"class": "rally", "grip": 85, "power": 85,
                             "mass": 40, "durability": 90}),
        register("BUGGY", **{"class": "buggy", "grip": 85, "power": 85,
                             "mass": 40, "durability": 90}),
        register("TRUCK", **{"class": "truck", "grip": 85, "power": 85,
                             "mass": 40, "durability": 90}),
        run("RALLY", 1, "dry", 1), run("RALLY", 1, "wet", 3),
        run("BUGGY", 2, "mud", 4), run("TRUCK", 3, "snow", 5),
        "QUERY weather=snow sort=time", "REPORT id=TRUCK", "QUIT"),
        "Weather penalties, surface scaling and class costs."))

    cases.append(("06_func_query_matrix", "functional", join(
        register("QB", **{"class": "buggy", "durability": 100}),
        register("QT", **{"class": "truck", "durability": 100}),
        register("QR", **{"class": "rally", "durability": 100}),
        register("QX", **{"class": "buggy", "durability": 1}),
        run("QB", 1, "dry", 2), run("QB", 2, "wet", 3),
        run("QT", 1, "mud", 4), run("QR", 1, "snow", 1),
        run("QR", 2, "dry", 1), run("QX", 3, "dry", 5),
        "QUERY class=buggy", "QUERY class=buggy status=dnf",
        "QUERY stage=1 sort=time", "QUERY weather=dry sort=stage order=asc",
        "QUERY min_time=60000 max_time=75000 sort=class",
        "QUERY sort=time order=desc limit=3", "QUIT"),
        "Every filter predicate and several multi-key orderings."))

    cases.append(("07_func_leaderboard_ties", "functional", join(
        register("AZ"), register("BY"),
        register("CX", **{"class": "buggy"}),
        run("AZ", 3, "dry", 2), run("BY", 3, "dry", 2),
        run("CX", 3, "dry", 2), run("AZ", 3, "dry", 3),
        run("BY", 3, "wet", 2),
        "LEADERBOARD stage=3", "LEADERBOARD stage=3 class=rally",
        "LEADERBOARD stage=3 weather=wet limit=5",
        "QUERY stage=3 sort=time limit=8", "QUIT"),
        "Best-per-vehicle ranking and identifier tie break."))

    cases.append(("08_func_report_statistics", "functional", join(
        "REGISTER id=STAT durability=100 mass=40",
        run("STAT", 1, "dry", 1), run("STAT", 2, "dry", 2),
        run("STAT", 3, "wet", 3), run("STAT", 4, "mud", 4),
        run("STAT", 5, "snow", 5),
        "REGISTER id=DNFA durability=1 mass=90",
        run("DNFA", 6, "snow", 5), "REPORT id=STAT",
        "REPORT id=DNFA", "QUIT"), "Mean, median, p90 and DNF-aware report statistics."))

    cases.append(("09_func_rollback_chain", "functional", join(
        "REGISTER id=RB",
        "TUNE id=RB grip=+10",
        run("RB", 1, "dry", 2),
        "REGISTER id=RC",
        run("RC", 1, "wet", 2),
        "QUERY limit=10",
        "ROLLBACK n=2", "REPORT id=RB", "LEADERBOARD stage=1",
        "ROLLBACK n=1", "REPORT id=RB",
        "ROLLBACK n=1", "REPORT id=RB",
        "ROLLBACK n=1", "QUERY", "QUIT"),
        "Nested snapshots and replay across a five-step transaction chain."))

    cases.append(("10_func_cross_command_state", "functional", join(
        register("X1", grip=65, power=70, mass=50),
        register("X2", **{"class": "truck", "mass": 80}),
        "TUNE id=X1 durability=+10",
        run("X1", 4, "mud", 3), run("X2", 4, "mud", 3),
        "QUERY stage=4 class=rally",
        "LEADERBOARD stage=4 limit=2",
        "ROLLBACK n=1", "REPORT id=X1",
        "QUERY status=finished stage=4 sort=time",
        "ROLLBACK n=2", "REPORT id=X1", "QUIT"),
        "State transitions shared by tune, run, query, rank and undo."))

    cases.append(("11_edge_empty", "boundary", join(
        "", "   ", "QUERY", "LEADERBOARD stage=1",
        "ROLLBACK n=1", "REPORT id=GHOST", "QUERY class=truck",
        "QUERY limit=1", "QUIT", "", "REGISTER id=AFTER"), "Empty registry, empty filters and ignored blank lines."))

    cases.append(("12_edge_thresholds", "boundary", join(
        "REGISTER id=EQ mass=30 durability=43 grip=100 power=100",
        run("EQ", 2, "dry", 5),
        "TUNE id=EQ durability=-1",
        run("EQ", 2, "dry", 5),
        "REGISTER id=OVER mass=30 durability=42 grip=100 power=100",
        run("OVER", 2, "dry", 5),
        "REGISTER id=UNDER mass=30 durability=44 grip=100 power=100",
        run("UNDER", 2, "dry", 5),
        "QUERY stage=2 sort=time", "REPORT id=EQ",
        "REPORT id=OVER", "QUIT"), "Wear equal-to, just-over and just-under durability."))

    cases.append(("13_edge_zero_neg_extremes", "boundary", join(
        "REGISTER id=ZERO grip=0 power=0 mass=100 durability=1",
        run("ZERO", 12, "snow", 5),
        "TUNE id=ZERO grip=+100 power=+100 mass=-90 durability=+99",
        "TUNE id=ZERO grip=-100 power=-100 mass=+90 durability=-50",
        run("ZERO", 12, "dry", 1),
        "REPORT id=ZERO", "QUERY min_time=0 max_time=999999 limit=100",
        "QUIT"), "Zero and negative deltas at both attribute extremes."))

    cases.append(("14_edge_single_and_ties", "boundary", join(
        "REGISTER id=SOLO",
        run("SOLO", 7, "dry", 1), run("SOLO", 7, "dry", 1),
        run("SOLO", 7, "dry", 1),
        "LEADERBOARD stage=7", "REPORT id=SOLO",
        "REGISTER id=AZ", "REGISTER id=BY",
        run("AZ", 7, "dry", 2), run("BY", 7, "dry", 2),
        "LEADERBOARD stage=7 limit=3",
        "QUERY stage=7 sort=time limit=10", "QUIT"),
        "Single vehicle repetition and exact identifier tie resolution."))

    cases.append(("15_cf_early_exits", "control_flow", join(
        "REGISTER id=STOP grip=90 power=90 durability=100",
        run("STOP", 1, "dry", 1),
        "QUERY stage=1",
        "QUIT",
        "REGISTER id=IGNORED",
        "RUN id=STOP stage=2 weather=snow surface=5",
        "NITRO"), "Normal early exit must suppress all trailing commands."))

    cases.append(("16_cf_loop_continue_break", "control_flow", join(
        "", "register id=LOOP class=buggy durability=100",
        "tUnE id=LOOP grip=+5 power=-5", "",
        run("LOOP", 1, "dry", 1), run("LOOP", 1, "wet", 2),
        "QUERY status=finished min_time=0 max_time=999999 sort=time order=asc",
        "QUERY class=buggy status=dnf limit=5",
        "LEADERBOARD stage=1 limit=1", "", "REPORT id=LOOP",
        "rollback n=0", "QUERY", "exit"), "Loop guards, case folding, blank-line continue and EXIT."))

    cases.append(("17_err_syntax_args", "error_handling", join(
        "REGISTER id", "REGISTER id=A id=B", "REGISTER id=A =7",
        "REGISTER id=A torque=9", "TUNE id=A", "RUN id=A stage=x weather=dry "
        "surface=1", "RUN id=A stage=1 weather=dry", "NITRO",
        "REGISTER id=SAFE", "RUN id=SAFE stage=1 weather=dry surface=2",
        "REPORT id=SAFE", "QUIT"), "Malformed tokens, duplicate keys and unknown arguments recover cleanly."))

    cases.append(("18_err_domain_recovery", "error_handling", join(
        "RUN id=NONE stage=1 weather=dry surface=1",
        "REGISTER id=OK class=rocket",
        "REGISTER id=OK class=truck",
        "REGISTER id=OK class=truck durability=100",
        "REGISTER id=OK class=rally durability=100",
        "RUN id=OK stage=0 weather=hail surface=1",
        "RUN id=OK stage=2 weather=hail surface=6",
        run("OK", 2, "snow", 2),
        "QUERY status=lost", "QUERY sort=colour", "QUERY order=sideways",
        "QUERY min_time=80000 max_time=70000",
        "QUERY limit=0", "ROLLBACK n=0", "ROLLBACK n=99",
        "LEADERBOARD stage=2 class=rally", "REPORT id=OK",
        "REPORT id=NOPE", "QUIT"), "Domain, range and query errors followed by state-preserving valid recovery."))

    return cases


def build_stress_scale(rng):
    """Build a broad 610-command scale workload."""
    lines = []
    cars = []
    classes = ["buggy", "truck", "rally"]
    weathers = ["dry", "wet", "mud", "snow"]
    for index in range(30):
        ident = "S%02d" % index
        cars.append(ident)
        lines.append(register(
            ident, **{"class": classes[index % 3],
                      "grip": rng.randint(30, 95),
                      "power": rng.randint(25, 95),
                      "mass": rng.randint(20, 90),
                      "durability": rng.randint(38, 100)}))
    for _ in range(550):
        ident = cars[rng.randrange(len(cars))]
        stage = rng.randint(1, 12)
        weather = weathers[rng.randrange(4)]
        surface = rng.randint(1, 5)
        lines.append(run(ident, stage, weather, surface))
    for index in range(30):
        kind = index % 6
        if kind == 0:
            lines.append("QUERY sort=time limit=12")
        elif kind == 1:
            lines.append("QUERY class=buggy status=finished limit=15")
        elif kind == 2:
            lines.append("QUERY stage=%d sort=id order=desc limit=8"
                         % (index % 12 + 1))
        elif kind == 3:
            lines.append("LEADERBOARD stage=%d limit=6" % (index % 12 + 1))
        elif kind == 4:
            lines.append("REPORT id=" + cars[index])
        else:
            lines.append("QUERY weather=%s min_time=60000 max_time=78000"
                         % weathers[index % 4])
    lines.append("QUIT")
    return join(*lines)


def build_stress_churn(rng):
    """Build an interleaved create/update/run/undo workload."""
    lines = []
    cars = ["C%02d" % index for index in range(12)]
    for ident in cars:
        lines.append(register(ident, **{"class": "rally", "durability": 100,
                                        "mass": 50}))
    for cycle in range(120):
        ident = cars[cycle % len(cars)]
        if cycle % 3 == 0:
            lines.append("TUNE id=%s grip=%+d power=%+d mass=%+d durability=%+d"
                         % (ident, rng.randint(-6, 6), rng.randint(-6, 6),
                            rng.randint(-4, 4), rng.randint(-3, 3)))
        elif cycle % 3 == 1:
            lines.append(run(ident, cycle % 12 + 1,
                             ["dry", "wet", "mud", "snow"][cycle % 4],
                             cycle % 5 + 1))
        else:
            lines.append("QUERY stage=%d sort=time limit=6"
                         % (cycle % 12 + 1))
        if cycle % 7 == 6:
            lines.append("ROLLBACK n=%d" % (rng.randint(1, 3)))
        if cycle % 29 == 28:
            lines.append("LEADERBOARD stage=%d limit=4" % (cycle % 12 + 1))
    lines.extend(["REPORT id=C00", "REPORT id=C11", "QUERY limit=20",
                  "ROLLBACK n=1", "QUIT"])
    return join(*lines)


def main():
    rng = random.Random(SEED)
    cases = build_fixed()
    cases.append(("19_stress_scale", "stress", build_stress_scale(rng),
                  "610-command deterministic mixed read/write scale workload."))
    cases.append(("20_stress_adversarial_churn", "stress",
                  build_stress_churn(rng),
                  "Interleaved tuning, racing, queries and rollback churn."))
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for ident, tag, content, description in cases:
        (CASES_DIR / (ident + ".in")).write_text(content, encoding="utf-8")
        manifest_cases.append({
            "id": ident,
            "tag": tag,
            "in_file": "cases/" + ident + ".in",
            "out_file": "cases/" + ident + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p044_turbo_rally",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    path = ROOT / "tests" / "manifest.json"
    path.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases with seed %d" % (len(cases), SEED))


if __name__ == "__main__":
    main()
