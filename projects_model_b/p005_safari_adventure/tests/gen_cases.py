"""Deterministic case generator for the Safari Adventure parity suite."""
import json
import random
from pathlib import Path

SEED = 7777
SPECIES = ("LION", "ELEPHANT", "RHINO", "CHEETAH", "GIRAFFE", "ZEBRA", "HIPPO")
ZONES = ("NORTH", "SOUTH", "EAST", "WEST")
ROOT = Path(__file__).resolve().parents[1]
TESTS = ROOT / "tests"
CASES_DIR = TESTS / "cases"
CASES = []
RNG = random.Random(SEED)


def add(case_id, tag, lines, description):
    """Write one input case and append its manifest descriptor."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    in_name = "cases/%s.in" % case_id
    payload = "\n".join(lines) + "\n"
    (TESTS / in_name).write_text(payload, encoding="utf-8")
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": in_name,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


add("01_smoke_basic", "smoke", [
    "INIT",
    "REGISTER id=1 species=LION zone=NORTH count=2 distance=12",
    "REPORT",
    "QUIT",
    "REGISTER id=2 species=ZEBRA zone=SOUTH count=1 distance=4",
], "Default initialization, one sighting, report, and a clean early quit.")

add("02_smoke_workflow", "smoke", [
    "INIT energy=90 supplies=30 days=6",
    "REGISTER id=4 species=ELEPHANT zone=WEST count=3 distance=8",
    "ACT PHOTO id=4 shots=2",
    "ACT CONSERVE id=4 effort=1",
    "QUERY zone=WEST",
    "REPORT",
], "The core register-photo-conserve-query-report workflow.")

add("03_func_init_register", "functional", [
    "INIT energy=200 supplies=60 days=20",
    "REGISTER id=1 species=LION zone=NORTH count=1 distance=0",
    "REGISTER id=2 species=ELEPHANT zone=SOUTH count=2 distance=10",
    "REGISTER id=3 species=RHINO zone=EAST count=3 distance=20",
    "REGISTER id=4 species=CHEETAH zone=WEST count=4 distance=30",
    "REGISTER id=5 species=GIRAFFE zone=NORTH count=5 distance=40",
    "REGISTER id=6 species=ZEBRA zone=SOUTH count=6 distance=50",
    "REGISTER id=7 species=HIPPO zone=EAST count=7 distance=60",
    "QUERY sort=id order=asc",
    "REPORT",
], "Register every species and inspect all deterministic values.")

add("04_func_photo_scoring", "functional", [
    "INIT energy=60 supplies=40 days=8",
    "REGISTER id=10 species=RHINO zone=EAST count=2 distance=5",
    "REGISTER id=11 species=ZEBRA zone=WEST count=4 distance=60",
    "ACT PHOTO id=10 shots=1",
    "ACT PHOTO id=10 shots=3",
    "ACT PHOTO id=11 shots=2",
    "QUERY sort=value order=desc",
    "REPORT",
], "Photo revenue accumulates from exact integer sighting values.")

add("05_func_conserve", "functional", [
    "INIT energy=80 supplies=40 days=10",
    "REGISTER id=20 species=LION zone=SOUTH count=2 distance=20",
    "REGISTER id=21 species=HIPPO zone=NORTH count=5 distance=21",
    "ACT CONSERVE id=20 effort=1",
    "ACT CONSERVE id=20 effort=3",
    "ACT CONSERVE id=21 effort=2",
    "QUERY sort=conservation order=desc",
    "REPORT",
], "Conservation thresholds differ at distance 20 versus 21.")

add("06_func_query_filters", "functional", [
    "INIT energy=150 supplies=80 days=20",
    "REGISTER id=31 species=LION zone=NORTH count=2 distance=7",
    "REGISTER id=32 species=LION zone=SOUTH count=5 distance=30",
    "REGISTER id=33 species=ZEBRA zone=NORTH count=1 distance=12",
    "REGISTER id=34 species=RHINO zone=EAST count=4 distance=90",
    "REGISTER id=35 species=LION zone=EAST count=3 distance=20",
    "REGISTER id=36 species=ZEBRA zone=WEST count=6 distance=50",
    "QUERY species=LION",
    "QUERY zone=NORTH min_count=2",
    "QUERY min_count=4 min_value=20 sort=count order=desc",
    "QUERY min_value=1000",
], "Predicate combinations, empty matches, and range boundaries.")

add("07_func_ranking_ties", "functional", [
    "INIT energy=100 supplies=50 days=12",
    "REGISTER id=9 species=ZEBRA zone=NORTH count=2 distance=40",
    "REGISTER id=3 species=ZEBRA zone=NORTH count=2 distance=40",
    "REGISTER id=7 species=ZEBRA zone=NORTH count=2 distance=40",
    "REGISTER id=5 species=RHINO zone=EAST count=1 distance=0",
    "QUERY sort=value order=desc",
    "QUERY sort=species order=asc limit=3",
    "QUERY sort=count order=desc mode=leaderboard limit=2",
], "Stable ascending-id tie breaks under descending and ascending keys.")

add("08_func_rollback_chain", "functional", [
    "INIT energy=120 supplies=50 days=12",
    "REGISTER id=41 species=GIRAFFE zone=SOUTH count=3 distance=15",
    "ACT PHOTO id=41 shots=2",
    "ACT CONSERVE id=41 effort=2",
    "ROLLBACK steps=1",
    "REPORT",
    "ROLLBACK steps=2",
    "REPORT",
    "QUERY",
], "Nested rollback restores credits, conservation, photos, and turns.")

add("09_func_report_median", "functional", [
    "INIT energy=120 supplies=60 days=15",
    "REGISTER id=51 species=ZEBRA zone=WEST count=1 distance=30",
    "REGISTER id=52 species=ZEBRA zone=WEST count=2 distance=30",
    "REGISTER id=53 species=ZEBRA zone=WEST count=3 distance=30",
    "REGISTER id=54 species=ZEBRA zone=WEST count=4 distance=30",
    "REPORT",
    "ACT PHOTO id=51 shots=1",
    "REPORT",
], "Even-count floor median and single-photo aggregate reporting.")

add("10_func_photo_capacity", "functional", [
    "INIT energy=90 supplies=60 days=10",
    "REGISTER id=61 species=HIPPO zone=SOUTH count=2 distance=10",
    "ACT PHOTO id=61 shots=2",
    "ACT PHOTO id=61 shots=2",
    "ACT PHOTO id=61 shots=1",
    "QUERY",
    "REPORT",
], "Photo capacity equals twice the herd count and rejects overflow.")

add("11_func_cross_state", "functional", [
    "INIT energy=70 supplies=30 days=7",
    "REGISTER id=71 species=CHEETAH zone=EAST count=3 distance=12",
    "ACT PHOTO id=71 shots=1",
    "INIT energy=55 supplies=25 days=5",
    "REGISTER id=71 species=LION zone=WEST count=1 distance=0",
    "ROLLBACK steps=1",
    "QUERY",
    "REPORT",
], "INIT clears history and reuses ids while cross-command state stays coherent.")

add("12_func_leaderboard_limit", "functional", [
    "INIT energy=140 supplies=70 days=18",
    "REGISTER id=81 species=LION zone=NORTH count=1 distance=30",
    "REGISTER id=82 species=RHINO zone=SOUTH count=1 distance=30",
    "REGISTER id=83 species=CHEETAH zone=EAST count=2 distance=0",
    "REGISTER id=84 species=ELEPHANT zone=WEST count=3 distance=50",
    "REGISTER id=85 species=GIRAFFE zone=NORTH count=5 distance=80",
    "QUERY mode=leaderboard limit=3",
    "QUERY sort=count order=asc limit=2",
    "QUERY sort=id order=desc limit=1",
], "Leaderboard defaults and top-K slicing across different sort keys.")

add("13_edge_empty", "boundary", [
    "",
    "INIT",
    "QUERY",
    "REPORT",
    "ROLLBACK",
    "ROLLBACK steps=100",
    "QUERY min_count=50",
], "Empty registry, empty history, and a blank input line.")

add("14_edge_thresholds", "boundary", [
    "INIT energy=6 supplies=6 days=2",
    "REGISTER id=1 species=ZEBRA zone=EAST count=2 distance=20",
    "QUERY min_count=2",
    "QUERY min_count=3",
    "ACT PHOTO id=1 shots=2",
    "REPORT",
    "ACT PHOTO id=1 shots=1",
    "ACT CONSERVE id=1 effort=1",
    "ROLLBACK steps=1",
    "REPORT",
], "Exact resource, count-filter, and distance threshold sweeps.")

add("15_edge_extremes", "boundary", [
    "INIT energy=999999 supplies=999999 days=999999",
    "REGISTER id=1 species=LION zone=NORTH count=1 distance=0",
    "REGISTER id=9999 species=RHINO zone=WEST count=50 distance=99",
    "REGISTER id=0 species=LION zone=NORTH count=1 distance=0",
    "REGISTER id=2 species=LION zone=NORTH count=51 distance=0",
    "REGISTER id=3 species=LION zone=NORTH count=1 distance=-1",
    "ACT PHOTO id=1 shots=5",
    "ACT PHOTO id=9999 shots=5",
    "QUERY min_count=50 min_value=0",
    "REPORT",
], "Minimum and maximum identifiers, counts, distances, and resources.")

add("16_edge_single_ties", "boundary", [
    "INIT energy=50 supplies=20 days=5",
    "REGISTER id=3 species=ZEBRA zone=NORTH count=1 distance=30",
    "REGISTER id=1 species=ZEBRA zone=NORTH count=1 distance=30",
    "REGISTER id=2 species=ZEBRA zone=NORTH count=1 distance=30",
    "QUERY sort=value order=desc",
    "QUERY sort=value order=asc limit=2",
    "REGISTER id=1 species=LION zone=SOUTH count=1 distance=0",
    "REPORT",
], "One repeated value, three ids, and duplicate identity rejection.")

add("17_cf_early_exits", "control_flow", [
    "REPORT",
    "QUERY ???",
    "NOPE id=1",
    "INIT energy=20 supplies=10 days=3",
    "EXIT extra=1",
    "REGISTER id=1 species=ZEBRA zone=NORTH count=1 distance=1",
    "EXIT",
    "REPORT",
], "Guard clauses, invalid pre-init commands, and early EXIT short-circuiting.")

add("18_cf_filters_loops", "control_flow", [
    "INIT energy=90 supplies=40 days=10",
    "REGISTER id=1 species=LION zone=NORTH count=2 distance=5",
    "REGISTER id=2 species=LION zone=SOUTH count=1 distance=9",
    "REGISTER id=3 species=ZEBRA zone=EAST count=3 distance=10",
    "REGISTER id=4 species=ZEBRA zone=WEST count=4 distance=30",
    "QUERY species=LION min_count=1",
    "QUERY species=LION min_count=2",
    "QUERY min_value=1000",
    "QUERY zone=WEST sort=count order=desc",
    "ROLLBACK steps=1",
    "ROLLBACK steps=1",
    "QUERY",
    "REPORT",
], "Filter continue paths, no-match short circuits, and repeated rollback.")

add("19_err_syntax_args", "error_handling", [
    "",
    "INIT energy=100 supplies=30 days=10",
    "REGISTER id=1 species=LION zone=NORTH count=2 distance=5 extra=1",
    "REGISTER id=2 species=LION zone=NORTH count=2",
    "REGISTER id=3 species=LION zone=NORTH count=abc distance=5",
    "REGISTER id=4 species=LION zone=NORTH count=1 distance=5 distance=6",
    "REGISTER id=5 species=LION zone=NORTH count=1 distance=5 trailing",
    "QUERY sort=bad",
    "QUERY min_count=-1",
    "INIT energy=0 supplies=0 days=0",
    "REGISTER id=6 species=LION zone=NORTH count=1 distance=5",
    "REPORT",
], "Malformed options, duplicate keys, bare tokens, and recovery.")

add("20_err_domain_recovery", "error_handling", [
    "INIT energy=10 supplies=8 days=4",
    "REGISTER id=1 species=DRAGON zone=NORTH count=1 distance=0",
    "REGISTER id=2 species=LION zone=UP count=1 distance=0",
    "REGISTER id=3 species=LION zone=SOUTH count=0 distance=0",
    "REGISTER id=4 species=LION zone=SOUTH count=1 distance=100",
    "REGISTER id=5 species=ZEBRA zone=EAST count=2 distance=0",
    "REGISTER id=5 species=ZEBRA zone=EAST count=2 distance=0",
    "ACT PHOTO id=9 shots=1",
    "ACT PHOTO id=5 shots=6",
    "ACT PHOTO id=5 shots=1",
    "ACT PHOTO id=5 shots=5",
    "ACT CONSERVE id=9 effort=1",
    "QUERY species=DRAGON",
    "ROLLBACK steps=0",
    "QUERY",
    "REPORT",
], "Domain vocabulary, bounds, capacity, and missing-id recovery.")

scale = ["INIT energy=100000 supplies=100000 days=800"]
for index in range(200):
    ident = index + 1
    species = RNG.choice(SPECIES)
    zone = RNG.choice(ZONES)
    count = RNG.randint(1, 6)
    distance = RNG.randint(0, 99)
    scale.append(
        "REGISTER id=%d species=%s zone=%s count=%d distance=%d"
        % (ident, species, zone, count, distance)
    )
for index in range(200):
    ident = index + 1
    shots = RNG.randint(1, 2)
    scale.append("ACT PHOTO id=%d shots=%d" % (ident, shots))
for index in range(100):
    if index % 25 == 0:
        scale.append("REPORT")
    elif index % 3 == 0:
        scale.append("QUERY zone=%s limit=5" % RNG.choice(ZONES))
    else:
        scale.append("QUERY sort=value order=desc limit=4")
add("21_stress_scale", "stress", scale, "602 deterministic commands over 200 sightings.")

churn = ["INIT energy=100000 supplies=100000 days=1000"]
for index in range(100):
    ident = 3000 + index
    species = RNG.choice(SPECIES)
    zone = RNG.choice(ZONES)
    count = RNG.randint(2, 5)
    distance = RNG.randint(0, 80)
    churn.append(
        "REGISTER id=%d species=%s zone=%s count=%d distance=%d"
        % (ident, species, zone, count, distance)
    )
    churn.append("ACT PHOTO id=%d shots=1" % ident)
    churn.append("QUERY mode=leaderboard limit=2")
    churn.append("ACT CONSERVE id=%d effort=1" % ident)
    if index % 10 == 9:
        churn.append("REPORT")
    if index % 7 == 6:
        churn.append("ROLLBACK steps=1")
    if index % 11 == 10:
        churn.append("ROLLBACK steps=2")
add("22_stress_churn", "stress", churn, "Interleaved create, photo, conserve, query, and rollback churn.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p005_safari_adventure",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(TESTS / "manifest.json").write_text(
    json.dumps(manifest, indent=2, sort_keys=False) + "\n", encoding="utf-8"
)
print("generated %d cases" % len(CASES))
