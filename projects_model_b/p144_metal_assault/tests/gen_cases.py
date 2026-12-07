"""Deterministic case generator for the Metal Assault Model-B cohort."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 7777
ROLES = ("ASSAULT", "RECON", "SUPPORT")
CASES.mkdir(exist_ok=True)


def add(case_id, tag, lines, description):
    """Write one input file and return its manifest record."""
    name = case_id + ".in"
    (CASES / name).write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def stress_scale(rng):
    """Generate a long but state-safe battle sequence."""
    lines = ["INIT capacity=120"]
    ids = []
    for step in range(650):
        pick = rng.randrange(100)
        if pick < 27 or not ids:
            uid = "S%03d" % len(ids)
            if len(ids) < 90:
                role = ROLES[rng.randrange(3)]
                hp = rng.randrange(20, 901)
                atk = rng.randrange(10, 451)
                lines.append("REGISTER %s %s %d %d" % (uid, role, hp, atk))
                ids.append(uid)
            else:
                lines.append("REPORT top=%d" % rng.randrange(0, 6))
        elif pick < 66:
            first = ids[rng.randrange(len(ids))]
            second = ids[rng.randrange(len(ids))]
            lines.append("ENGAGE %s %s %d" % (first, second, rng.randrange(0, 401)))
        elif pick < 76:
            lines.append("REMOVE " + ids[rng.randrange(len(ids))])
            ids.pop(rng.randrange(len(ids))) if False else None
        elif pick < 85:
            lines.append("ROLLBACK %d" % rng.randrange(1, 7))
        elif pick < 96:
            role = ROLES[rng.randrange(3)]
            lines.append("REPORT role=%s top=%d" % (role, rng.randrange(0, 7)))
        else:
            lines.append("REPORT")
    lines.append("EXIT")
    return lines


def stress_churn(rng):
    """Create, strike, remove and roll back in tight interleaved cycles."""
    lines = ["INIT capacity=64"]
    ids = []
    for cycle in range(70):
        uid = "C%03d" % cycle
        lines.append("REGISTER %s %s %d %d" % (
            uid, ROLES[cycle % 3], 80 + cycle % 31, 15 + cycle % 47))
        ids.append(uid)
        if cycle % 4 == 1:
            lines.append("ENGAGE %s %s %d" % (
                ids[cycle % len(ids)], "SENTINEL", 20 + cycle % 60))
        elif cycle % 4 == 2:
            lines.append("ENGAGE %s %s %d" % (
                ids[cycle % len(ids)], ids[(cycle + 1) % len(ids)], 30))
        elif cycle % 4 == 3:
            lines.append("REMOVE " + ids[rng.randrange(len(ids))])
        lines.append("REPORT role=%s top=%d" % (
            ROLES[rng.randrange(3)], rng.randrange(0, 5)))
        lines.append("ROLLBACK %d" % (1 + cycle % 3))
    lines.append("EXIT")
    return lines


def main():
    """Build all twenty cases, including two deterministic stress sweeps."""
    rng = random.Random(SEED)
    records = []
    records.append(add("01_smoke_basic", "smoke", [
        "INIT",
        "REGISTER A01 ASSAULT 120 40",
        "REGISTER R01 RECON 90 55",
        "REPORT top=2",
        "",
        "EXIT",
    ], "Basic init, two registrations and summary report."))
    records.append(add("02_smoke_workflow", "smoke", [
        "INIT capacity=8",
        "REGISTER VANGUARD ASSAULT 200 60",
        "REGISTER GHOST RECON 110 75",
        "ENGAGE VANGUARD GHOST 40",
        "REPORT top=3",
        "ROLLBACK 1",
        "REPORT top=3",
        "EXIT",
    ], "Complete strike followed by a rollback and re-report."))
    records.append(add("03_func_register", "functional", [
        "INIT capacity=10",
        "REGISTER A1 assault 100 20",
        "REGISTER A1 ASSAULT 100 20",
        "REGISTER B2 RECON 350 44",
        "REGISTER C3 SUPPORT 700 99",
        "REPORT top=5",
        "EXIT",
    ], "Role normalization, duplicate detection and mixed roster."))
    records.append(add("04_func_engage", "functional", [
        "INIT capacity=16",
        "REGISTER HITTER ASSAULT 300 120",
        "REGISTER TARGET SUPPORT 260 20",
        "ENGAGE HITTER TARGET 40",
        "ENGAGE HITTER TARGET 100",
        "ENGAGE HITTER TARGET 500",
        "ENGAGE TARGET HITTER 0",
        "ENGAGE HITTER TARGET 1",
        "EXIT",
    ], "Exact damage, kill transition and post-kill rejection."))
    records.append(add("05_func_remove", "functional", [
        "INIT capacity=12",
        "REGISTER ALPHA ASSAULT 10 300",
        "REGISTER BRAVO RECON 500 50",
        "REGISTER CHARLIE SUPPORT 400 60",
        "REMOVE ALPHA",
        "REMOVE ALPHA",
        "REMOVE CHARLIE",
        "REPORT top=4",
        "ROLLBACK 1",
        "REPORT top=4",
        "EXIT",
    ], "Removal errors followed by report and restoration."))
    records.append(add("06_func_rollback", "functional", [
        "INIT capacity=20",
        "REGISTER U1 ASSAULT 100 20",
        "REGISTER U2 RECON 200 30",
        "ENGAGE U1 U2 10",
        "REMOVE U2",
        "ROLLBACK 1",
        "ROLLBACK 2",
        "ROLLBACK 99",
        "ROLLBACK 1",
        "REPORT",
        "EXIT",
    ], "Rollback chain including clamping to empty journal."))
    records.append(add("07_func_report_filter", "functional", [
        "INIT capacity=9",
        "REGISTER A ASSAULT 100 20",
        "REGISTER B RECON 200 30",
        "REGISTER C SUPPORT 300 40",
        "REPORT role=RECON top=2",
        "REPORT role=support",
        "REPORT role=ASSAULT top=0",
        "REPORT top=9",
        "EXIT",
    ], "Role-filtered summaries and top-K variations."))
    records.append(add("08_func_leaderboard", "functional", [
        "INIT capacity=9",
        "REGISTER TIE_A ASSAULT 100 20",
        "REGISTER TIE_B ASSAULT 100 20",
        "REGISTER TIE_C ASSAULT 100 21",
        "REGISTER LOW RECON 2 1",
        "REPORT top=10",
        "EXIT",
    ], "Multi-key leaderboard ties broken by attack then id."))
    records.append(add("09_func_capacity", "functional", [
        "INIT capacity=2",
        "REGISTER ONE ASSAULT 100 20",
        "REGISTER TWO RECON 100 20",
        "REGISTER THREE SUPPORT 100 20",
        "REMOVE ONE",
        "REGISTER THREE SUPPORT 300 30",
        "REPORT top=3",
        "EXIT",
    ], "Capacity rejection and reuse after a removal."))
    records.append(add("10_func_workflow", "functional", [
        "INIT capacity=12",
        "REGISTER SIERRA ASSAULT 500 80",
        "REGISTER KILO RECON 220 95",
        "REGISTER MEDIC SUPPORT 180 25",
        "ENGAGE SIERRA KILO 20",
        "ENGAGE KILO SIERRA 250",
        "REPORT role=RECON top=3",
        "REMOVE MEDIC",
        "ROLLBACK 3",
        "REPORT top=4",
        "EXIT",
    ], "Cross-command state with kills, removal and deep rollback."))
    records.append(add("11_edge_empty", "boundary", [
        "",
        "INIT",
        "REPORT",
        "REPORT role=SUPPORT top=0",
        "ROLLBACK 1",
        "EXIT",
    ], "Empty roster reports and empty-journal rollback."))
    records.append(add("12_edge_thresholds", "boundary", [
        "INIT capacity=512",
        "REGISTER MIN ASSAULT 1 1",
        "REGISTER MAX SUPPORT 1000 500",
        "ENGAGE MAX MIN 0",
        "ENGAGE MIN MAX 500",
        "ROLLBACK 0",
        "REPORT top=0",
        "REPORT top=10",
        "EXIT",
    ], "Minimum, maximum and zero boundary sweeps."))
    records.append(add("13_edge_zero_neg_extremes", "boundary", [
        "INIT capacity=0",
        "INIT capacity=513",
        "INIT -1",
        "REGISTER Z ASSAULT 0 10",
        "REGISTER N RECON -5 10",
        "REGISTER P SUPPORT 10 -1",
        "ROLLBACK -2",
        "REPORT top=-1",
        "INIT capacity=1",
        "REGISTER SOLO ASSAULT 1 1",
        "EXIT",
    ], "Negative, zero, and out-of-range argument recovery."))
    records.append(add("14_edge_single_and_ties", "boundary", [
        "INIT capacity=5",
        "REGISTER X RECON 50 50",
        "REPORT top=3",
        "REGISTER Y RECON 50 50",
        "REGISTER W RECON 50 50",
        "REPORT top=3",
        "EXIT",
    ], "Single-unit median and three-way identifier tie."))
    records.append(add("15_cf_early_exits", "control_flow", [
        "INIT capacity=4",
        "REGISTER A ASSAULT 10 10",
        "QUIT",
        "REGISTER B RECON 20 20",
        "REPORT",
    ], "QUIT short-circuits every later command."))
    records.append(add("16_cf_loop_continue_break", "control_flow", [
        "INIT capacity=6",
        "REGISTER LOOP ASSAULT 100 25",
        "REGISTER HOLD SUPPORT 200 5",
        "REMOVE MISSING",
        "REPORT role=ASSAULT top=1",
        "REMOVE HOLD",
        "REPORT top=0",
        "ROLLBACK 1",
        "REPORT role=SUPPORT top=1",
        "EXIT",
    ], "Blank-tolerant loop with error continues and exit break."))
    records.append(add("17_err_syntax_args", "error_handling", [
        "INIT capacity=8 extra",
        "REGISTER",
        "REGISTER A",
        "REGISTER A ASSAULT 10",
        "ENGAGE A",
        "REMOVE",
        "ROLLBACK",
        "REPORT top=99",
        "REPORT bogus=1",
        "NOPE",
        "EXIT",
    ], "Wrong arity, unknown command and option errors."))
    records.append(add("18_err_domain_recovery", "error_handling", [
        "REGISTER A ASSAULT 100 20",
        "REGISTER A ASSAULT 100 20",
        "REGISTER B WIZARD 100 20",
        "ENGAGE A A 20",
        "ENGAGE A MISSING 10",
        "REMOVE MISSING",
        "INIT capacity=4",
        "REGISTER A ASSAULT 100 20",
        "REGISTER B RECON 100 20",
        "ENGAGE A B 100",
        "ENGAGE A B 1",
        "REPORT top=2",
        "EXIT",
    ], "Domain failures followed by valid recovery mutations."))
    records.append(add("19_stress_scale", "stress", stress_scale(rng),
                      "650 deterministic commands over a large roster."))
    records.append(add("20_stress_adversarial_churn", "stress", stress_churn(rng),
                      "Interleaved create, strike, remove, rollback and query churn."))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p144_metal_assault",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(records))


if __name__ == "__main__":
    main()
