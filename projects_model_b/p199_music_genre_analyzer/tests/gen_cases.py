#!/usr/bin/env python3
"""Deterministic Model-B case generator (fixed seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
GENRES = ("rock", "pop", "jazz", "electronic", "hiphop", "classical", "folk", "ambient")
CASES = []


def add(case_id, tag, lines, description):
    """Append one input case to the manifest plan."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "lines": lines,
        "description": description,
    })


def valid_register(ident, genre=None, confidence=None, energy=None, tempo=None):
    """Build a syntactically valid REGISTER command."""
    genre = genre or RNG.choice(GENRES)
    confidence = RNG.randint(0, 10000) if confidence is None else confidence
    energy = RNG.randint(0, 100) if energy is None else energy
    tempo = RNG.randint(40, 300) if tempo is None else tempo
    return f"REGISTER id={ident} genre={genre} confidence={confidence} energy={energy} tempo={tempo}"


def add_basic_cases():
    """Smoke and broad functional coverage."""
    add("01_smoke_basic", "smoke", [
        "REGISTER id=t_alpha genre=rock confidence=8200 energy=74 tempo=128",
        "REGISTER id=t_beta genre=jazz confidence=6600 energy=39 tempo=96",
        "FILTER",
        "INSPECT id=t_alpha",
        "LEADERBOARD metric=confidence limit=2",
        "INSPECT summary=1",
        "EXIT",
    ], "Register two tracks and exercise filter, inspect, ranking, summary, and exit.")
    add("02_smoke_workflow", "smoke", [
        "REGISTER id=work_1 genre=pop confidence=7300 energy=88 tempo=118",
        "UPDATE id=work_1 confidence=9100 tempo=126",
        "REGISTER id=work_2 genre=ambient confidence=5100 energy=12 tempo=70",
        "FILTER genre=pop sort=confidence order=desc",
        "ROLLBACK",
        "INSPECT summary=1",
        "QUIT",
    ], "A compact cross-command workflow with update, filter, rollback, and quit.")
    add("03_func_register_genres", "functional", [
        valid_register("g_rock", "rock", 7000, 90, 140),
        valid_register("g_pop", "pop", 8800, 75, 118),
        valid_register("g_jazz", "jazz", 6200, 35, 92),
        valid_register("g_elec", "electronic", 9900, 96, 128),
        valid_register("g_hip", "hiphop", 5600, 80, 102),
        valid_register("g_class", "classical", 4300, 18, 60),
        valid_register("g_folk", "folk", 3700, 28, 84),
        valid_register("g_amb", "ambient", 8100, 10, 55),
        "FILTER sort=id order=asc",
        "INSPECT summary=1",
        "EXIT",
    ], "Register every symbolic genre and inspect ordered registry output.")
    add("04_func_update_paths", "functional", [
        valid_register("u_one", "rock", 5000, 50, 100),
        "UPDATE id=u_one confidence=9000 energy=99",
        "UPDATE id=u_one tempo=260",
        "UPDATE id=u_one confidence=6499",
        "INSPECT id=u_one",
        "FILTER min_confidence=6499 max_confidence=6499",
        "EXIT",
    ], "Repeated partial updates, boundary tier crossing, and exact range lookup.")
    add("05_func_remove_readd", "functional", [
        "REGISTER id=gone genre=folk confidence=4000 energy=22 tempo=77",
        "REGISTER id=stay genre=jazz confidence=7100 energy=44 tempo=95",
        "REMOVE id=gone",
        "FILTER",
        "REGISTER id=gone genre=electronic confidence=9300 energy=91 tempo=130",
        "INSPECT id=gone",
        "ROLLBACK",
        "REMOVE id=gone",
        "EXIT",
    ], "Remove, filter, re-register the same id, then undo and remove again.")
    add("06_func_rollback_chain", "functional", [
        "REGISTER id=r1 genre=rock confidence=6000 energy=60 tempo=110",
        "REGISTER id=r2 genre=pop confidence=7000 energy=70 tempo=120",
        "UPDATE id=r1 confidence=9500",
        "REMOVE id=r2",
        "ROLLBACK",
        "ROLLBACK",
        "ROLLBACK",
        "INSPECT summary=1",
        "ROLLBACK",
        "EXIT",
    ], "LIFO rollback chain ending in an empty-history recovery error.")
    add("07_func_filter_matrix", "functional", [
        "REGISTER id=f_a genre=rock confidence=5000 energy=20 tempo=80",
        "REGISTER id=f_b genre=rock confidence=8000 energy=70 tempo=150",
        "REGISTER id=f_c genre=jazz confidence=7000 energy=55 tempo=95",
        "REGISTER id=f_d genre=jazz confidence=9000 energy=90 tempo=190",
        "FILTER genre=rock sort=confidence order=desc limit=2",
        "FILTER min_confidence=7000 max_energy=60 sort=tempo order=desc",
        "FILTER max_tempo=100 sort=energy order=asc limit=1",
        "FILTER min_confidence=8000 min_energy=80",
        "EXIT",
    ], "Intersect genre and numeric predicates across several sort orders.")
    add("08_func_leaderboards", "functional", [
        "REGISTER id=l_a genre=pop confidence=7000 energy=40 tempo=100",
        "REGISTER id=l_b genre=pop confidence=9000 energy=80 tempo=200",
        "REGISTER id=l_c genre=rock confidence=7000 energy=65 tempo=140",
        "LEADERBOARD metric=confidence limit=3",
        "LEADERBOARD metric=energy genre=pop limit=2",
        "LEADERBOARD metric=tempo limit=1",
        "EXIT",
    ], "Rank by confidence, filtered energy, and tempo with defaults exercised.")
    add("09_func_inspect_summary", "functional", [
        valid_register("s_1", "rock", 3000, 30, 90),
        valid_register("s_2", "pop", 6500, 50, 110),
        valid_register("s_3", "jazz", 8500, 70, 130),
        valid_register("s_4", "folk", 10000, 90, 150),
        valid_register("s_5", "ambient", 0, 10, 60),
        "INSPECT summary=1",
        "FILTER min_confidence=6500",
        "EXIT",
    ], "Aggregate mean, lower median, p90, and high-tier counters.")
    add("10_func_cross_state", "functional", [
        "REGISTER id=x_1 genre=rock confidence=7500 energy=77 tempo=125",
        "UPDATE id=x_1 confidence=8600",
        "REGISTER id=x_2 genre=electronic confidence=8600 energy=88 tempo=128",
        "FILTER min_confidence=8600 sort=id order=desc limit=1",
        "LEADERBOARD metric=confidence limit=2",
        "REMOVE id=x_1",
        "ROLLBACK",
        "FILTER genre=rock sort=tempo order=asc",
        "EXIT",
    ], "Cross-command state changes, ties, removal, and restoration.")


def add_boundary_cases():
    """Exact thresholds, empty state, and extreme values."""
    add("11_edge_empty", "boundary", [
        "",
        "FILTER",
        "LEADERBOARD metric=energy limit=3",
        "INSPECT summary=1",
        "ROLLBACK",
        "FILTER genre=jazz",
        "EXIT",
    ], "All query forms over an empty registry, plus empty rollback.")
    add("12_edge_thresholds", "boundary", [
        "REGISTER id=th_lo genre=rock confidence=6499 energy=0 tempo=40",
        "REGISTER id=th_mid genre=pop confidence=6500 energy=100 tempo=300",
        "REGISTER id=th_hi0 genre=jazz confidence=8499 energy=1 tempo=41",
        "REGISTER id=th_hi1 genre=folk confidence=8500 energy=99 tempo=299",
        "FILTER min_confidence=6499 max_confidence=6499",
        "FILTER min_confidence=6500 max_confidence=8499",
        "FILTER min_energy=100 max_energy=100",
        "FILTER max_tempo=40",
        "LEADERBOARD metric=confidence limit=4",
        "EXIT",
    ], "Sweep inclusive confidence, energy, and tempo boundaries including tier edges.")
    add("13_edge_zero_neg_extremes", "boundary", [
        "REGISTER id=zero genre=ambient confidence=0 energy=0 tempo=40",
        "REGISTER id=max genre=rock confidence=10000 energy=100 tempo=300",
        "UPDATE id=zero confidence=-1",
        "UPDATE id=max tempo=301",
        "REGISTER id=bad genre=jazz confidence=10001 energy=5 tempo=90",
        "REGISTER id=bad2 genre=pop confidence=0 energy=101 tempo=90",
        "FILTER max_confidence=0 sort=id",
        "INSPECT id=zero",
        "LEADERBOARD metric=confidence limit=2",
        "EXIT",
    ], "Zero and maximum legal values isolated from negative and out-of-range rejects.")
    add("14_edge_single_and_ties", "boundary", [
        "REGISTER id=z genre=rock confidence=7000 energy=70 tempo=120",
        "REGISTER id=a genre=rock confidence=7000 energy=70 tempo=120",
        "REGISTER id=m genre=pop confidence=7000 energy=70 tempo=120",
        "FILTER sort=confidence order=desc",
        "FILTER sort=confidence order=asc limit=2",
        "LEADERBOARD metric=energy limit=3",
        "INSPECT id=z",
        "REMOVE id=a",
        "INSPECT summary=1",
        "EXIT",
    ], "Identical primary metrics force deterministic id tie-breaking.")


def add_control_cases():
    """Early-stop and loop-guard behavior."""
    add("15_cf_early_exits", "control_flow", [
        "REGISTER id=e_1 genre=pop confidence=6000 energy=50 tempo=100",
        "EXIT",
        "REGISTER id=ignored genre=rock confidence=9000 energy=90 tempo=120",
        "REMOVE id=e_1",
    ], "EXIT terminates immediately; later protocol text must not be processed.")
    add("16_cf_loop_continue_break", "control_flow", [
        "",
        "NOPE sample=1",
        "REGISTER id=loop_a genre=jazz confidence=5000 energy=20 tempo=80",
        "",
        "UPDATE id=loop_a confidence=8800",
        "BOGUS",
        "FILTER limit=2 sort=confidence order=desc",
        "QUIT",
        "REGISTER id=after genre=folk confidence=1000 energy=1 tempo=60",
    ], "Blank, unknown, and valid lines interleave before an early QUIT.")


def add_error_cases():
    """Syntax/argument failures followed by clean recovery."""
    add("17_err_syntax_args", "error_handling", [
        "WAT id=a",
        "REGISTER id=a genre=rock confidence=1 energy=2",
        "REGISTER id=a genre=rock confidence=x energy=2 tempo=100",
        "REGISTER id=a genre=metal confidence=10 energy=2 tempo=100",
        "REGISTER id=a genre=rock confidence=10 energy=2 tempo=100 extra=4",
        "FILTER sort=bogus",
        "LEADERBOARD limit=0",
        "INSPECT id=none",
        "REGISTER id=good genre=pop confidence=5000 energy=50 tempo=120",
        "INSPECT summary=1",
        "EXIT",
    ], "Malformed syntax, missing/extra args, bad enums, and recovery.")
    add("18_err_domain_recovery", "error_handling", [
        "UPDATE id=missing confidence=100",
        "REMOVE id=missing",
        "REGISTER id=dup genre=rock confidence=4000 energy=30 tempo=90",
        "REGISTER id=dup genre=jazz confidence=9000 energy=90 tempo=160",
        "UPDATE id=dup energy=101",
        "ROLLBACK extra=1",
        "REMOVE id=dup",
        "ROLLBACK",
        "UPDATE id=dup confidence=9000",
        "FILTER",
        "EXIT",
    ], "Domain-level misses and duplicates recover into valid mutation flows.")


def add_stress_cases():
    """Deterministic scale and adversarial churn."""
    scale = []
    for index in range(500):
        ident = f"tr{index:03d}"
        scale.append(valid_register(ident, GENRES[index % len(GENRES)],
                                    (index * 37) % 10001, index % 101,
                                    40 + (index * 13) % 261))
    for index in range(35):
        scale.append(f"FILTER min_confidence={(index * 250) % 10000} sort=confidence order=desc limit=3")
    for index in range(20):
        scale.append(f"LEADERBOARD metric=confidence genre={GENRES[index % len(GENRES)]} limit=4")
    for index in range(20):
        scale.append("INSPECT summary=1")
    for index in range(20):
        scale.append(f"UPDATE id=tr{index * 7:03d} confidence={(index * 401) % 10001}")
    for index in range(5):
        scale.append(f"REMOVE id=tr{index * 11 + 1:03d}")
    scale.append("EXIT")
    add("19_stress_scale", "stress", scale,
        f"Deterministic scale run with {len(scale)} commands over 500 tracks.")

    churn = []
    for index in range(100):
        churn.append(valid_register(f"ch{index:03d}", GENRES[index % len(GENRES)],
                                    (index * 91) % 10001, (index * 3) % 101,
                                    40 + (index * 17) % 261))
    for cycle in range(90):
        target = f"ch{(cycle * 7) % 100:03d}"
        action = cycle % 9
        if action == 0:
            churn.append(f"UPDATE id={target} confidence={(cycle * 503) % 10001}")
        elif action == 1:
            churn.append(f"FILTER genre={GENRES[cycle % len(GENRES)]} limit=2")
        elif action == 2:
            churn.append("ROLLBACK")
        elif action == 3:
            churn.append(f"REMOVE id={target}")
        elif action == 4:
            churn.append(f"LEADERBOARD metric=energy limit=3")
        elif action == 5:
            churn.append(f"REGISTER id=new{cycle:03d} genre=rock confidence={cycle * 97 % 10001} energy={cycle % 101} tempo={40 + cycle % 261}")
        elif action == 6:
            churn.append("INSPECT summary=1")
        elif action == 7:
            churn.append(f"UPDATE id={target} tempo={40 + (cycle * 11) % 261}")
        else:
            churn.append(f"FILTER min_confidence={cycle * 111 % 10000} sort=tempo order=desc limit=2")
    churn.append("EXIT")
    add("20_stress_adversarial_churn", "stress", churn,
        f"Interleaved create/update/remove/rollback/query churn with {len(churn)} commands.")


def write_cases():
    """Materialize .in files and the exact manifest schema."""
    add_basic_cases()
    add_boundary_cases()
    add_control_cases()
    add_error_cases()
    add_stress_cases()
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p199_music_genre_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        in_name = f"{case['id']}.in"
        path = CASES_DIR / in_name
        path.write_text("\n".join(case["lines"]) + "\n", encoding="utf-8")
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": f"cases/{in_name}",
            "out_file": f"cases/{case['id']}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(CASES)} cases")


if __name__ == "__main__":
    write_cases()
