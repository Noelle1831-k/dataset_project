"""Generate the deterministic 20-case protocol corpus for Office Space Utilizer."""
import json
import random
from pathlib import Path

SEED = 7777
BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
MANIFEST = BASE / "manifest.json"


def write_case(case_id, tag, description, lines, timeout_ms=2000):
    """Persist one input file and return its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": timeout_ms,
        "description": description,
    }


def stress_scale(rng):
    """Build 600 mixed protocol commands with deterministic pseudo-random state."""
    zones = ["north", "south", "east", "west", "central"]
    lines = []
    for _ in range(600):
        roll = rng.random()
        wid = f"W{rng.randrange(35)}"
        if roll < 0.48:
            seats = rng.randint(1, 50)
            lines.append(
                f"REGISTER {wid} {rng.choice(zones)} {seats} {rng.randint(0, seats)}"
            )
        elif roll < 0.70:
            field = rng.choice(["occupied", "seats", "zone"])
            value = rng.choice(zones) if field == "zone" else str(rng.randint(0, 50))
            lines.append(f"UPDATE {wid} {field}={value}")
        elif roll < 0.80:
            lines.append(f"REMOVE {wid}")
        elif roll < 0.90:
            low = rng.randint(0, 10000)
            lines.append(f"FILTER min_util={low} max_util={rng.randint(low, 10000)}")
        elif roll < 0.96:
            lines.append(f"LEADERBOARD {rng.randint(1, 10)}")
        else:
            lines.append("REPORT")
    lines.append("EXIT")
    return lines


def stress_churn(rng):
    """Build 560 interleaved mutation, rollback, and query cycles."""
    zones = ["north", "south", "east", "west"]
    lines = []
    for index in range(560):
        wid = f"C{rng.randrange(28)}"
        roll = rng.random()
        if roll < 0.35:
            seats = rng.randint(1, 40)
            lines.append(f"REGISTER {wid} {rng.choice(zones)} {seats} {rng.randint(0, seats)}")
        elif roll < 0.58:
            seat = rng.randint(1, 40)
            lines.append(f"UPDATE {wid} seats={seat} occupied={rng.randint(0, seat)}")
        elif roll < 0.69:
            lines.append(f"REMOVE {wid}")
        elif roll < 0.80:
            lines.append("ROLLBACK" if index % 3 else f"ROLLBACK {rng.randint(1, 4)}")
        elif roll < 0.91:
            lines.append(f"FILTER zone={rng.choice(zones)}")
        elif roll < 0.97:
            lines.append(f"LEADERBOARD {rng.randint(1, 6)}")
        else:
            lines.append("REPORT")
    lines.append("EXIT")
    return lines


def main():
    """Write all cases and the 20-entry manifest atomically by completion."""
    rng = random.Random(SEED)
    cases = []
    cases.append(write_case("01_smoke_basic", "smoke", "Register, inspect, rank, and report.", [
        "", "REGISTER A101 north 20 10", "REGISTER B202 east 10 8", "REPORT",
        "FILTER", "LEADERBOARD 2", "EXIT",
    ]))
    cases.append(write_case("02_smoke_workflow", "smoke", "Mutation followed by rollback and filtering.", [
        "REGISTER alpha west 8 2", "UPDATE alpha occupied=6", "REMOVE alpha",
        "ROLLBACK 1", "FILTER zone=west", "EXIT",
    ]))
    cases.append(write_case("03_func_register_filter", "functional", "Registration plus zone, seat, and utilization filters.", [
        "REGISTER D-101 north 12 4", "REGISTER D-102 north 6 4",
        "REGISTER D-201 south 9 9", "REGISTER D-202 east 5 1",
        "FILTER zone=north", "FILTER min_seats=8 max_seats=12",
        "FILTER max_util=4000", "EXIT",
    ]))
    cases.append(write_case("04_func_update_paths", "functional", "Partial updates across every mutable field.", [
        "REGISTER R1 west 10 2", "UPDATE R1 seats=20", "UPDATE R1 occupied=15",
        "UPDATE R1 zone=east", "UPDATE R1 seats=16 occupied=4",
        "UPDATE R1 zone=north seats=30 occupied=29", "FILTER", "REPORT", "EXIT",
    ]))
    cases.append(write_case("05_func_remove_rollback", "functional", "Remove, undo, then undo a two-step chain.", [
        "REGISTER A north 10 3", "REGISTER B south 9 5", "REGISTER C east 7 7",
        "REMOVE B", "ROLLBACK", "FILTER", "REMOVE A", "ROLLBACK 2", "FILTER", "REPORT", "EXIT",
    ]))
    cases.append(write_case("06_func_rollback_chain", "functional", "Long rollback restores all prior snapshots.", [
        "REGISTER x west 10 4", "UPDATE x occupied=8", "UPDATE x seats=20 zone=east",
        "REGISTER y north 4 4", "ROLLBACK 3", "FILTER", "REPORT", "ROLLBACK 1", "FILTER", "EXIT",
    ]))
    cases.append(write_case("07_func_range_filters", "functional", "Inclusive and exclusive filter boundaries.", [
        "REGISTER F1 north 10 0", "REGISTER F2 north 9 3", "REGISTER F3 south 12 8",
        "REGISTER F4 east 7 7", "FILTER min_util=4000 max_util=9000",
        "FILTER min_seats=9 max_seats=10", "FILTER zone=north min_util=2000",
        "FILTER min_util=10000", "EXIT",
    ]))
    cases.append(write_case("08_func_leaderboard_ties", "functional", "Ranking tie-breakers and explicit top-K.", [
        "REGISTER T1 north 10 5", "REGISTER T2 south 20 10", "REGISTER T3 east 10 5",
        "REGISTER T4 west 10 6", "REGISTER T5 central 30 15",
        "LEADERBOARD", "LEADERBOARD 5", "EXIT",
    ]))
    cases.append(write_case("09_func_report_stats", "functional", "Mean, lower median, p90, and alert counters.", [
        "REGISTER M1 north 10 0", "REGISTER M2 south 10 4",
        "REGISTER M3 east 10 8", "REGISTER M4 west 10 10",
        "REPORT", "FILTER", "LEADERBOARD 4", "EXIT",
    ]))
    cases.append(write_case("10_func_cross_state", "functional", "Queries observe mutations and rollback state.", [
        "REGISTER C1 north 12 3", "REGISTER C2 south 8 4", "UPDATE C1 occupied=10",
        "REMOVE C2", "FILTER", "LEADERBOARD 1", "ROLLBACK 2", "REPORT",
        "FILTER zone=north", "EXIT",
    ]))

    cases.append(write_case("11_edge_empty", "boundary", "Empty-state queries and rollback diagnostics.", [
        "", "   ", "FILTER", "REPORT", "LEADERBOARD", "ROLLBACK",
        "FILTER zone=null", "EXIT",
    ]))
    cases.append(write_case("12_edge_thresholds", "boundary", "Policy thresholds at 4000 and 9000 basis points.", [
        "REGISTER T3900 north 100 39", "REGISTER T4000 north 100 40",
        "REGISTER T8990 south 100 89", "REGISTER T9000 south 100 90",
        "REGISTER T10000 east 100 100", "REPORT",
        "FILTER min_util=4000 max_util=9000", "FILTER max_util=3999",
        "FILTER min_util=9000", "EXIT",
    ]))
    cases.append(write_case("13_edge_zero_neg_extremes", "boundary", "Zero occupancy and invalid numeric extremes.", [
        "REGISTER Z0 north 1 0", "REGISTER ZMAX south 1000 1000",
        "REGISTER bad1 north 0 0", "REGISTER bad2 north 1 -1",
        "REGISTER bad3 north 1001 0", "REGISTER bad4 north 2 3",
        "UPDATE Z0 occupied=-1", "UPDATE Z0 seats=0",
        "FILTER", "REPORT", "LEADERBOARD 10", "EXIT",
    ]))
    cases.append(write_case("14_edge_single_and_ties", "boundary", "Single-record statistics and equal-value ranking.", [
        "REGISTER S1 north 4 1", "REPORT", "LEADERBOARD 3",
        "UPDATE S1 occupied=0", "REPORT", "LEADERBOARD",
        "FILTER min_util=0 max_util=0", "ROLLBACK", "FILTER", "EXIT",
    ]))

    cases.append(write_case("15_cf_early_exits", "control_flow", "EXIT short-circuits all trailing input.", [
        "", "FILTER", "EXIT", "REGISTER ghost north 10 10", "REPORT",
    ]))
    cases.append(write_case("16_cf_loop_continue_break", "control_flow", "Guard clauses, short-circuit filters, and default limits.", [
        "REGISTER A north 10 4", "REGISTER B south 10 9", "REGISTER C north 10 0",
        "FILTER zone=north min_util=4000 max_util=4000",
        "FILTER zone=south min_util=5000", "LEADERBOARD 1", "ROLLBACK",
        "FILTER zone=north", "LEADERBOARD 10", "EXIT",
    ]))

    cases.append(write_case("17_err_syntax_args", "error_handling", "Malformed commands followed by successful recovery.", [
        "FOO", "REGISTER", "REGISTER bad.id north 10 2", "REGISTER OK north abc 3",
        "REGISTER OK north 10 11", "REGISTER OK north 10 2", "UPDATE", "UPDATE OK",
        "UPDATE OK bad=1", "FILTER min_util=x", "FILTER min_util=10000 max_util=0",
        "LEADERBOARD 0", "ROLLBACK 0", "ROLLBACK 99", "FILTER zone=bad.zone",
        "REGISTER R north 4 3", "REPORT", "EXIT",
    ]))
    cases.append(write_case("18_err_domain_recovery", "error_handling", "Duplicate, missing, inverted, and atomic-invalid recovery.", [
        "REGISTER E1 north 10 5", "REGISTER E1 east 5 2", "UPDATE missing zone=north",
        "REMOVE missing", "ROLLBACK 3", "FILTER min_seats=10 max_seats=2",
        "FILTER min_util=-1", "REGISTER E2 north 3 4", "UPDATE E1 occupied=11",
        "UPDATE E1 seats=2", "UPDATE E1 seats=6 occupied=5", "REPORT",
        "ROLLBACK 2", "FILTER", "EXIT",
    ]))

    cases.append(write_case("19_stress_scale", "stress", "600 deterministic mixed commands at scale.", stress_scale(rng)))
    cases.append(write_case("20_stress_adversarial_churn", "stress", "560 interleaved create/update/remove/rollback/query cycles.", stress_churn(rng)))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p431_office_space_utilizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} cases")


if __name__ == "__main__":
    main()
