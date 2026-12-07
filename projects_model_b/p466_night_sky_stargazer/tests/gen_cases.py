"""Deterministic protocol corpus generator for Night Sky Stargazer."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
KINDS = ("STAR", "PLANET", "GALAXY", "NEBULA")
CASE_SPECS = []


def add(case_id, tag, lines, description):
    """Register one input transcript and its manifest metadata."""
    CASE_SPECS.append((case_id, tag, list(lines), description))


def record(prefix, index, kind, mag, ra, dec, constellation):
    """Render a valid REGISTER command."""
    return f"REGISTER {prefix}{index} {kind} {mag} {ra} {dec} {constellation}"


add("01_smoke_basic", "smoke", [
    record("sirius", 1, "STAR", 150, 10150, -1670, "CANIS_MAJOR"),
    "FILTER", "LEADERBOARD 1", "REPORT", "EXIT",
], "Single discovery, empty-context query set and report.")

add("02_smoke_workflow", "smoke", [
    record("orion_a", 1, "STAR", 220, 8300, 500, "ORION"),
    record("mars", 1, "PLANET", 80, 4500, 1200, "ARIES"),
    "UPDATE orion_a1 magnitude=180 ra=8400",
    "FILTER constellation=ORION", "REMOVE mars1", "FILTER", "REPORT",
], "Register, update, scoped filter, remove and aggregate.")

add("03_func_register_update", "functional", [
    record("vega", 1, "STAR", 30, 18300, 3800, "LYRA"),
    "UPDATE vega1 magnitude=25 constellation=CYGNUS",
    "FILTER constellation=CYGNUS", "REPORT",
    "UPDATE vega1 kind=PLANET", "FILTER kind=PLANET", "REPORT",
], "Kind and multi-field updates alter indexed lookup.")

add("04_func_filter_kind", "functional", [
    record("a", 1, "STAR", 100, 10, 10, "ORION"),
    record("b", 1, "PLANET", 200, 20, -10, "ORION"),
    record("c", 1, "GALAXY", 300, 30, 20, "ANDROMEDA"),
    record("d", 1, "NEBULA", 400, 40, -20, "ORION"),
    "FILTER kind=STAR", "FILTER kind=PLANET", "FILTER kind=GALAXY",
    "FILTER kind=NEBULA", "FILTER kind=STAR constellation=ORION",
], "Every kind branch and a two-predicate conjunction.")

add("05_func_filter_ranges", "functional", [
    record("m0", 1, "STAR", 0, 0, -9000, "A"),
    record("m1", 1, "STAR", 500, 9000, -4500, "B"),
    record("m2", 1, "GALAXY", 1000, 18000, 0, "C"),
    record("m3", 1, "NEBULA", 1500, 27000, 4500, "D"),
    "FILTER mag_min=500 mag_max=1500",
    "FILTER ra_min=9000 ra_max=27000",
    "FILTER dec_min=-9000 dec_max=0",
    "FILTER mag_min=500 ra_max=18000 dec_max=4500",
    "FILTER mag_min=2000", "FILTER constellation=D ra_min=1",
], "Inclusive numeric ranges and impossible intersections.")

add("06_func_leaderboard_ties", "functional", [
    record("zeta", 1, "STAR", 100, 1, 1, "A"),
    record("alpha", 1, "STAR", 100, 2, 2, "B"),
    record("beta", 1, "PLANET", 100, 3, 3, "C"),
    record("bright", 1, "STAR", 10, 4, 4, "D"),
    "LEADERBOARD 2", "LEADERBOARD 10", "FILTER mag_max=100", "LEADERBOARD 1",
], "Brightness ordering with identifier tie-breaks.")

add("07_func_rollback_chain", "functional", [
    record("one", 1, "STAR", 100, 1, 1, "A"),
    record("two", 1, "PLANET", 200, 2, 2, "B"),
    "UPDATE one1 magnitude=50",
    "ROLLBACK 1", "FILTER", "ROLLBACK 2", "FILTER", "REPORT",
    "ROLLBACK 9",
], "Chained undo restores pre-mutation snapshots and errors cleanly.")

add("08_func_report_metrics", "functional", [
    record("a", 1, "STAR", 10, 1, 1, "A"),
    record("b", 1, "STAR", 20, 2, 2, "A"),
    record("c", 1, "PLANET", 30, 3, -1, "B"),
    record("d", 1, "GALAXY", 40, 4, 0, "C"),
    record("e", 1, "NEBULA", 100, 5, -2, "D"),
    "REPORT", "REMOVE c1", "REPORT",
], "Odd/even medians, mean, north count and kind totals.")

add("09_func_combined_state", "functional", [
    record("s1", 1, "STAR", 120, 100, 300, "ORION"),
    record("s2", 1, "STAR", 80, 200, -300, "ORION"),
    record("p1", 1, "PLANET", 40, 300, 0, "MARS"),
    "UPDATE s21 constellation=ORION magnitude=70",
    "FILTER constellation=ORION", "FILTER kind=PLANET",
    "LEADERBOARD 3", "ROLLBACK 1", "FILTER constellation=ORION",
    "REPORT",
], "Cross-command state, ranking and snapshot interaction.")

add("10_func_update_multifield", "functional", [
    record("mix", 1, "STAR", 900, 1000, 100, "OLD"),
    "UPDATE mix1 magnitude=0 ra=35999 dec=-9000 constellation=NEW-HOME",
    "UPDATE mix1 kind=NEBULA magnitude=3000",
    "FILTER constellation=NEW-HOME", "REMOVE mix1", "REPORT",
], "Boundary assignments through UPDATE and removal.")

add("11_edge_empty", "boundary", [
    "", "FILTER", "LEADERBOARD 5", "REPORT", "ROLLBACK 0", "ROLLBACK 1", "",
    "EXIT", "",
], "Empty catalog queries, zero undo and unavailable undo.")

add("12_edge_thresholds", "boundary", [
    record("zero", 1, "STAR", 0, 0, 0, "Z"),
    record("top", 1, "STAR", 3000, 35999, 9000, "Z"),
    record("low", 1, "PLANET", 999, 1, -1, "A"),
    record("equal", 1, "PLANET", 1000, 2, 1, "A"),
    record("high", 1, "NEBULA", 1001, 3, -2, "A"),
    "FILTER mag_min=1000 mag_max=1000",
    "FILTER mag_min=3000 mag_max=3000",
    "FILTER ra_min=35999 ra_max=35999",
    "FILTER dec_min=-9000 dec_max=-9000",
    "LEADERBOARD 0", "ROLLBACK 129", "REPORT",
], "Exact inclusive boundaries, zero and over-limit arguments.")

add("13_edge_zero_neg_extremes", "boundary", [
    record("zero", 1, "STAR", 0, 0, -9000, "SOUTH"),
    record("neg", 1, "PLANET", 3000, 1, -1, "SOUTH"),
    record("eq", 1, "GALAXY", 1500, 18000, 0, "MID"),
    record("pos", 1, "NEBULA", 1500, 35999, 1, "NORTH"),
    "FILTER dec_min=-9000 dec_max=-1", "FILTER mag_min=3000",
    "UPDATE zero1 magnitude=3000 dec=9000 ra=35999 constellation=URSA_MAJOR",
    "FILTER mag_max=1500", "REPORT", "UPDATE zero1 magnitude=-1", "REPORT",
], "Negative declinations, zero magnitudes and extreme assignments.")

add("14_edge_single_and_ties", "boundary", [
    record("only", 1, "STAR", 500, 100, 100, "SOLO"),
    "LEADERBOARD 128", "FILTER", "REPORT",
    record("tie_b", 1, "PLANET", 500, 2, 2, "T"),
    record("tie_a", 1, "GALAXY", 500, 3, 3, "T"),
    record("tie_c", 1, "NEBULA", 500, 4, 4, "T"),
    "FILTER constellation=T", "LEADERBOARD 3", "REPORT",
], "Single record, oversized top-K request and full tie ordering.")

add("15_cf_early_exits", "control_flow", [
    "BOGUS ignored",
    record("keep", 1, "STAR", 10, 1, 1, "A"),
    "REPORT", "EXIT", record("never", 1, "STAR", 0, 0, 0, "X"), "REPORT",
], "EXIT stops input immediately after earlier recoverable error.")

add("16_cf_loop_continue_break", "control_flow", [
    "", record("c1", 1, "STAR", 10, 0, 0, "A"), "",
    "FILTER kind=STAR", record("c2", 1, "PLANET", 20, 1, 1, "B"),
    "ROLLBACK 0", "FILTER mag_max=15", "LEADERBOARD 1",
    "REMOVE c11", "FILTER", "QUIT", record("ignored", 1, "STAR", 0, 0, 0, "Z"),
], "Blank-line skipping, repeated queries and QUIT termination.")

add("17_err_syntax_args", "error_handling", [
    record("good", 1, "STAR", 100, 100, 100, "LYRA"),
    "REGISTER short STAR 1 2",
    "REGISTER bad! STAR 1 2 3 LYRA",
    "REGISTER badkind COMET 1 2 3 LYRA",
    "UPDATE good1 magnitude=-1",
    "UPDATE good1 bogus=2",
    "REMOVE",
    "REMOVE good1 extra",
    "LEADERBOARD x",
    "LEADERBOARD 0",
    "FILTER nope=1",
    "ROLLBACK -1",
    "BOGUS",
    "UPDATE good1 magnitude=50 ra=35999",
    "FILTER constellation=LYRA", "REPORT",
], "Malformed syntax and values, then valid recovery commands.")

add("18_err_domain_recovery", "error_handling", [
    record("a", 1, "STAR", 100, 100, 100, "ORION"),
    record("b", 1, "PLANET", 200, 200, -200, "ORION"),
    record("a", 1, "STAR", 300, 300, 300, "ORION"),
    "REMOVE ghost", "UPDATE ghost magnitude=1",
    "UPDATE a1 magnitude=999 ra=10",
    "UPDATE a1 kind=MOON",
    "FILTER constellation=ORION",
    "ROLLBACK 1", "FILTER constellation=ORION",
    "ROLLBACK 99", "REPORT",
], "Duplicate/missing identifiers, atomic update rejection and undo recovery.")


def stress_scale():
    """Generate a 500+ command mixed workload."""
    rng = random.Random(7777)
    lines = []
    for i in range(80):
        kind = KINDS[i % 4]
        con = f"C{i % 10}"
        lines.append(record("obj", i, kind, (i * 37) % 3001, (i * 457) % 36000,
                            (i * 211) % 18001 - 9000, con))
    for i in range(280):
        ident = f"obj{rng.randrange(80)}"
        choice = i % 6
        if choice == 0:
            lines.append(f"UPDATE {ident} magnitude={(i * 97) % 3001}")
        elif choice == 1:
            lines.append(f"UPDATE {ident} ra={(i * 613) % 36000}")
        elif choice == 2:
            lines.append(f"UPDATE {ident} dec={(i * 271) % 18001 - 9000}")
        elif choice == 3:
            lines.append(f"UPDATE {ident} kind={KINDS[i % 4]}")
        elif choice == 4:
            lines.append(f"UPDATE {ident} constellation=C{i % 10}")
        else:
            lines.append(f"UPDATE {ident} magnitude={(i * 43) % 3001} ra={(i * 71) % 36000}")
    for i in range(70):
        mode = i % 3
        if mode == 0:
            lines.append(f"FILTER kind={KINDS[i % 4]}")
        elif mode == 1:
            lines.append(f"FILTER constellation=C{i % 10} mag_max={(i * 29) % 2000}")
        else:
            lines.append(f"FILTER mag_min={(i * 31) % 1500} mag_max={(i * 67) % 3000}")
    for i in range(40):
        lines.append(f"LEADERBOARD {(i % 8) + 1}")
    for _ in range(40):
        lines.append("REPORT")
    for _ in range(20):
        lines.append("ROLLBACK 2")
    lines.append("EXIT")
    return lines


add("19_stress_scale", "stress", stress_scale(),
    "531-command register/update/filter/rank/report workload.")


def stress_churn():
    """Generate interleaved mutation and rollback cycles."""
    lines = []
    for i in range(80):
        lines.append(record("churn", i, KINDS[i % 4], (i * 101) % 3001,
                            (i * 211) % 36000, (i * 307) % 18001 - 9000,
                            f"CL{i % 12}"))
    for cycle in range(80):
        ident = f"churn{(cycle * 37) % 80}"
        lines.append(f"UPDATE {ident} magnitude={(cycle * 53) % 3001} dec={(cycle * 41) % 18001 - 9000}")
        lines.append(f"REMOVE {ident}")
        lines.append(f"ROLLBACK {1 if cycle % 2 else 2}")
        lines.append("FILTER kind=NEBULA")
        lines.append("LEADERBOARD 4")
        lines.append("REPORT")
    lines.append("FILTER")
    lines.append("EXIT")
    return lines


add("20_stress_adversarial_churn", "stress", stress_churn(),
    "560-command create/update/remove/undo/query churn.")


def main():
    """Write all .in files and the exact manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p466_night_sky_stargazer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, lines, description in CASE_SPECS:
        path = CASES / f"{case_id}.in"
        path.write_text("\n".join(lines) + "\n", encoding="utf-8")
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                         encoding="utf-8")
    print(f"generated {len(CASE_SPECS)} cases")


if __name__ == "__main__":
    main()
