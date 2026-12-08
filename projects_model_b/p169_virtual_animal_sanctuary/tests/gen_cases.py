"""Deterministic case generator for the sanctuary CLI (seed 7777)."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
SEED = 7777
TIMEOUT_MS = 2000

MANIFEST = {
    "schema_version": "2.0",
    "task_id": "p169_virtual_animal_sanctuary",
    "default_timeout_ms": TIMEOUT_MS,
    "float_tol": None,
    "cases": [],
}


def emit(case_id, tag, lines, description):
    """Write one .in file and append its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    body = "\n".join(lines) + "\n"
    (CASES / (case_id + ".in")).write_text(body, encoding="utf-8")
    MANIFEST["cases"].append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": TIMEOUT_MS,
        "description": description,
    })


def rescue(ident, species="owl", habitat="aviary", health=70):
    return "RESCUE id=%s species=%s habitat=%s health=%d" % (
        ident, species, habitat, health)


def care(ident, kind="feed", units=3):
    return "CARE id=%s kind=%s units=%d" % (ident, kind, units)


def build_core_cases():
    """Cases 01-10: smoke plus functional coverage."""
    emit("01_smoke_basic", "smoke", [
        "STATS",
        "",
        rescue("alpha", "owl", "aviary", 80),
        care("alpha", "feed", 2),
        "STATS",
        "EXIT",
    ], "Empty rollup, one rescue, one care session, final rollup.")

    emit("02_smoke_workflow", "smoke", [
        rescue("alpha", "owl", "aviary", 100),
        rescue("bravo", "fox", "forest", 90),
        rescue("charlie", "otter", "wetland", 75),
        care("alpha", "enrich", 9),
        care("charlie", "heal", 2),
        "RELEASE id=alpha",
        "LEADERBOARD top=3",
        "FILTER status=active",
        "STATS",
        "QUIT",
    ], "Full happy-path workflow across rescue, care, release and queries.")

    emit("03_func_rescue_care", "functional", [
        rescue("ash", "owl", "aviary", 40),
        rescue("birch", "turtle", "burrow", 65),
        rescue("cedar", "bear", "forest", 95),
        care("ash", "feed", 4),
        care("birch", "heal", 5),
        care("cedar", "enrich", 1),
        "FILTER species=bear",
        "STATS",
        "EXIT",
    ], "Every species family enters and receives each care kind.")

    emit("04_func_release_policy", "functional", [
        rescue("delta", "otter", "wetland", 100),
        care("delta", "enrich", 2),
        "RELEASE id=delta",
        "RELEASE id=delta",
        "STATS",
        "EXIT",
    ], "Wellbeing floor 80 gate plus repeat-release refusal.")

    emit("05_func_filter_predicates", "functional", [
        rescue("e1", "owl", "aviary", 100),
        rescue("e2", "owl", "forest", 20),
        rescue("e3", "fox", "forest", 60),
        rescue("e4", "bear", "burrow", 30),
        care("e1", "enrich", 9),
        "RELEASE id=e1",
        "FILTER species=owl",
        "FILTER species=owl status=active",
        "FILTER habitat=forest min_wellness=50",
        "FILTER status=released",
        "FILTER min_wellness=100",
        "EXIT",
    ], "Conjunction of species, habitat, status and wellbeing predicates.")

    emit("06_func_leaderboard_sort", "functional", [
        rescue("f1", "owl", "aviary", 100),
        rescue("f2", "fox", "forest", 100),
        rescue("f3", "otter", "wetland", 80),
        care("f1", "heal", 1),
        care("f2", "enrich", 1),
        "LEADERBOARD top=2",
        "LEADERBOARD top=10",
        "LEADERBOARD top=1",
        "EXIT",
    ], "Score ranking with identifier tie-breaks and top clamp.")

    emit("07_func_rollback_chain", "functional", [
        rescue("g1", "owl", "aviary", 50),
        care("g1", "feed", 3),
        rescue("g2", "fox", "forest", 70),
        "ROLLBACK steps=1",
        "STATS",
        "ROLLBACK steps=2",
        "STATS",
        "ROLLBACK steps=1",
        "EXIT",
    ], "Chained rollback restores pre-mutation snapshots in order.")

    emit("08_func_stats_rollup", "functional", [
        rescue("h1", "owl", "aviary", 100),
        rescue("h2", "fox", "forest", 0),
        rescue("h3", "otter", "wetland", 55),
        rescue("h4", "bear", "burrow", 20),
        "STATS",
        care("h2", "heal", 9),
        "STATS",
        "EXIT",
    ], "Even and odd cohort means, medians, p90 and outlier counts.")

    emit("09_func_capacity_pressure", "functional", [
        rescue("i1", "owl", "aviary", 60),
        rescue("i2", "owl", "aviary", 60),
        rescue("i3", "owl", "aviary", 60),
        rescue("i4", "owl", "aviary", 60),
        rescue("i5", "owl", "aviary", 60),
        "FILTER habitat=aviary",
        care("i1", "enrich", 9),
        "RELEASE id=i1",
        rescue("i6", "owl", "aviary", 60),
        "STATS",
        "EXIT",
    ], "Aviary capacity of four, refusal on overflow, release frees a slot.")

    emit("10_func_cross_command_state", "functional", [
        rescue("j1", "turtle", "burrow", 90),
        care("j1", "heal", 4),
        rescue("j2", "bear", "forest", 75),
        "LEADERBOARD top=2",
        "ROLLBACK steps=1",
        "FILTER status=active",
        care("j2", "enrich", 8),
        "RELEASE id=j2",
        "FILTER status=released",
        "STATS",
        "EXIT",
    ], "State survives interleaved mutations, queries and rollbacks.")


def build_edge_cases():
    """Cases 11-14: boundaries and degenerate cohorts."""
    emit("11_edge_empty", "boundary", [
        "",
        "STATS",
        "FILTER",
        "LEADERBOARD top=1",
        "ROLLBACK steps=1",
        "FILTER min_wellness=0",
        "EXIT",
    ], "Every query on an empty sanctuary returns a defined shape.")

    emit("12_edge_thresholds", "boundary", [
        rescue("k0", "owl", "aviary", 0),
        rescue("k100", "fox", "forest", 100),
        care("k0", "enrich", 9),
        care("k100", "enrich", 9),
        "RELEASE id=k0",
        "RELEASE id=k100",
        "FILTER min_wellness=100",
        "FILTER min_wellness=0",
        "STATS",
        "EXIT",
    ], "Exact 79 versus 80 wellbeing floor and 0/100 range endpoints.")

    emit("13_edge_zero_neg_extremes", "boundary", [
        "RESCUE id=z1 species=owl habitat=aviary health=-1",
        "RESCUE id=z2 species=owl habitat=aviary health=101",
        "RESCUE id=z3 species=owl habitat=aviary health=000",
        "CARE id=z3 kind=feed units=0",
        "CARE id=z3 kind=feed units=10",
        "FILTER min_wellness=-5",
        "LEADERBOARD top=0",
        rescue("z4", "owl", "aviary", 0),
        "CARE id=z4 kind=enrich units=9",
        "STATS",
        "EXIT",
    ], "Negative, oversized, padded and zero values are rejected safely.")

    emit("14_edge_single_and_ties", "boundary", [
        rescue("m1", "owl", "aviary", 100),
        "LEADERBOARD top=1",
        "STATS",
        rescue("m2", "owl", "aviary", 100),
        "LEADERBOARD top=2",
        "FILTER status=active",
        "RELEASE id=m1",
        "LEADERBOARD top=2",
        "EXIT",
    ], "Single resident then an exact score tie resolved by identifier.")


def build_flow_cases():
    """Cases 15-16: control flow and recovery behaviour."""
    emit("15_cf_early_exits", "control_flow", [
        rescue("n1", "owl", "aviary", 60),
        "EXIT",
        rescue("n2", "fox", "forest", 60),
        "STATS",
        "LEADERBOARD top=1",
    ], "EXIT short-circuits the stream, so trailing commands never run.")

    emit("16_cf_loop_continue_break", "control_flow", [
        "",
        "BOGUS",
        "",
        rescue("o1", "owl", "aviary", 60),
        care("o1", "feed", 9),
        care("ghost", "feed", 1),
        "",
        "FILTER habitat=aviary",
        "LEADERBOARD top=4",
        "ROLLBACK steps=9",
        "STATS",
        "QUIT",
        "STATS",
    ], "Blank lines and failures fall through; the loop continues then breaks.")

    emit("17_err_syntax_args", "error_handling", [
        "RESCUE id",
        "RESCUE id==x species=owl habitat=aviary health=10",
        "RESCUE id=x species=owl habitat=aviary",
        "RESCUE id=x species=owl habitat=aviary health=10 extra=1",
        "RESCUE id=x id=y species=owl habitat=aviary health=10",
        "CARE id=x kind=feed units=1 units=2",
        "STATS junk=1",
        "NOPE",
        rescue("p1", "owl", "aviary", 60),
        "FILTER",
        "EXIT",
    ], "Malformed tokens, missing keys, duplicates and unknown commands.")

    emit("18_err_domain_recovery", "error_handling", [
        "RESCUE id=Bad_ID species=owl habitat=aviary health=50",
        "RESCUE id=q1 species=dragon habitat=aviary health=50",
        "RESCUE id=q1 species=owl habitat=volcano health=50",
        "CARE id=missing kind=feed units=2",
        "RELEASE id=missing",
        rescue("q1", "owl", "aviary", 55),
        "RESCUE id=q1 species=fox habitat=forest health=50",
        "CARE id=q1 kind=heal units=9",
        "RELEASE id=q1",
        "STATS",
        "EXIT",
    ], "Domain rejections followed by successful recovery commands.")


def build_stress_cases():
    """Cases 19-20: deterministic high-volume and churn workloads."""
    rng = random.Random(SEED)
    species = ["owl", "fox", "otter", "turtle", "bear"]
    habitats = ["aviary", "wetland", "forest", "burrow"]
    kinds = ["feed", "heal", "enrich"]

    lines = []
    for index in range(600):
        roll = rng.randint(0, 99)
        if roll < 38:
            ident = "s%03d" % (index % 90)
            lines.append(rescue(ident, species[index % 5], habitats[index % 4],
                                rng.randint(20, 100)))
        elif roll < 62:
            ident = "s%03d" % rng.randint(0, 89)
            lines.append(care(ident, kinds[rng.randint(0, 2)], rng.randint(1, 9)))
        elif roll < 72:
            lines.append("RELEASE id=s%03d" % rng.randint(0, 89))
        elif roll < 86:
            lines.append("FILTER species=%s" % species[rng.randint(0, 4)])
        elif roll < 94:
            lines.append("LEADERBOARD top=%d" % rng.randint(1, 20))
        elif roll < 97:
            lines.append("ROLLBACK steps=%d" % rng.randint(1, 3))
        else:
            lines.append("STATS")
    lines.append("EXIT")
    emit("19_stress_scale", "stress", lines,
         "600 deterministic mixed commands over a recycled resident pool.")

    churn = []
    for cycle in range(40):
        base = "c%02d" % cycle
        churn.append(rescue(base, species[cycle % 5], habitats[cycle % 4],
                            rng.randint(30, 100)))
        churn.append(care(base, kinds[cycle % 3], rng.randint(1, 9)))
        churn.append("RELEASE id=%s" % base)
        churn.append("ROLLBACK steps=1")
        churn.append("FILTER status=active")
        churn.append("LEADERBOARD top=5")
        churn.append("ROLLBACK steps=2")
        churn.append("STATS")
    churn.append("EXIT")
    emit("20_stress_adversarial_churn", "stress", churn,
         "Interleaved create, care, release, double rollback and query cycles.")


def main():
    build_core_cases()
    build_edge_cases()
    build_flow_cases()
    build_stress_cases()
    manifest_path = BASE / "manifest.json"
    manifest_path.write_text(json.dumps(MANIFEST, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(MANIFEST["cases"]))


if __name__ == "__main__":
    main()
