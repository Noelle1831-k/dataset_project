"""Generate the deterministic Model-B case corpus and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES_DIR = ROOT / "tests" / "cases"
RNG = random.Random(7777)
CASE_ROWS = []


def add_case(case_id, tag, body, description):
    """Materialize one input file and append its manifest record."""
    text = "\n".join(body).rstrip("\n") + "\n"
    path = CASES_DIR / (case_id + ".in")
    path.write_text(text, encoding="utf-8")
    CASE_ROWS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_basic_cases():
    add_case("01_smoke_basic", "smoke", [
        "INIT",
        "DEPLOY id=S1",
        "FIRE target=S1 power=4",
        "REPORT limit=5",
        "EXIT",
    ], "Initialize, deploy one target, fire and report.")

    add_case("02_smoke_workflow", "smoke", [
        "INIT callsign=VEGA weapon=mk3 hull=150 shield=80 energy=60 credits=200",
        "DEPLOY id=W1 hull=80 threat=3 bounty=40",
        "DEPLOY id=W2 hull=20 threat=1 bounty=15",
        "STEP ticks=3",
        "BOOST kind=energy amount=20",
        "FIRE target=W2 power=2",
        "REPORT filter=alive sort=hull order=asc",
        "UNDO count=1",
        "EXIT",
    ], "Core deploy, tick, upgrade, attack and rollback loop.")


def build_functional_cases():
    add_case("03_func_all_commands", "functional", [
        "INIT callsign=ACE weapon=mk1",
        "DEPLOY id=A1 hull=25 threat=1 bounty=10",
        "FIRE target=A1 power=2",
        "BOOST kind=shield amount=5",
        "STEP ticks=1",
        "REPORT filter=all sort=id",
        "UNDO count=3",
        "REPORT",
        "EXIT",
    ], "Every command family participates in one stateful sequence.")

    add_case("04_func_weapon_profiles", "functional", [
        "INIT weapon=mk1 energy=300",
        "DEPLOY id=M1 hull=60 threat=1 bounty=10",
        "FIRE target=M1 power=5",
        "INIT weapon=mk2 energy=300",
        "DEPLOY id=M2 hull=80 threat=2 bounty=20",
        "FIRE target=M2 power=5",
        "INIT weapon=mk3 energy=300",
        "DEPLOY id=M3 hull=100 threat=3 bounty=30",
        "FIRE target=M3 power=5",
        "REPORT sort=id",
        "EXIT",
    ], "Exercise mk1, mk2 and mk3 damage factors.")

    add_case("05_func_boost_profiles", "functional", [
        "INIT credits=400 shield=10 energy=10 hull=20",
        "BOOST kind=shield amount=30",
        "BOOST kind=energy amount=50",
        "BOOST kind=hull amount=25",
        "REPORT sort=id",
        "BOOST kind=shield amount=100",
        "BOOST kind=energy amount=100",
        "REPORT sort=id",
        "EXIT",
    ], "Boost all three attributes and observe credit spending.")

    add_case("06_func_step_and_fire", "functional", [
        "INIT hull=140 shield=40 energy=80 credits=60",
        "DEPLOY id=F1 hull=45 threat=2 bounty=25",
        "DEPLOY id=F2 hull=20 threat=4 bounty=50",
        "STEP ticks=4",
        "FIRE target=F1 power=3",
        "FIRE target=F2 power=9",
        "REPORT filter=alive sort=threat order=desc",
        "STEP ticks=2",
        "EXIT",
    ], "Shield-first tick damage, energy regeneration and focus fire.")

    add_case("07_func_report_filters_sort", "functional", [
        "INIT",
        "DEPLOY id=A1 hull=10 threat=2 bounty=30",
        "DEPLOY id=A2 hull=5 threat=1 bounty=30",
        "DEPLOY id=A3 hull=6 threat=1 bounty=10",
        "DEPLOY id=A4 hull=100 threat=5 bounty=10",
        "DEPLOY id=A5 hull=2 threat=0 bounty=50",
        "REPORT filter=critical limit=10",
        "REPORT filter=alive sort=hull order=desc limit=3",
        "REPORT filter=alive sort=bounty order=desc limit=4",
        "REPORT filter=all sort=threat order=asc limit=5",
        "EXIT",
    ], "All filter modes plus numeric sort and tie-break paths.")

    add_case("08_func_undo_chain", "functional", [
        "INIT hull=100 shield=100 energy=120 credits=100",
        "DEPLOY id=U1 hull=50 threat=2 bounty=20",
        "DEPLOY id=U2 hull=60 threat=1 bounty=30",
        "FIRE target=U1 power=4",
        "BOOST kind=hull amount=10",
        "STEP ticks=3",
        "REPORT filter=all sort=id",
        "UNDO",
        "UNDO count=2",
        "REPORT filter=all sort=id",
        "UNDO count=9",
        "EXIT",
    ], "Single-step and multi-step rollback plus oversized undo.")

    add_case("09_func_reset_journal", "functional", [
        "DEPLOY id=R1",
        "REPORT",
        "UNDO",
        "INIT callsign=RESET shield=0 energy=0 credits=0",
        "UNDO",
        "DEPLOY id=R2 hull=70 threat=2 bounty=30",
        "INIT callsign=SECOND",
        "REPORT",
        "UNDO",
        "DEPLOY id=R3",
        "EXIT",
    ], "State guards and INIT journal clearing are observable.")

    add_case("10_func_metrics_cross_state", "functional", [
        "INIT callsign=STAT hull=200 shield=50 energy=200 credits=100",
        "DEPLOY id=H1 hull=200 threat=1 bounty=7",
        "DEPLOY id=H2 hull=20 threat=3 bounty=11",
        "DEPLOY id=H3 hull=20 threat=0 bounty=5",
        "DEPLOY id=H4 hull=10 threat=2 bounty=50",
        "FIRE target=H4 power=9",
        "REPORT filter=all sort=hull order=desc",
        "REPORT filter=destroyed",
        "EXIT",
    ], "Destroyed records remain indexed while metrics use live hulls.")


def build_boundary_cases():
    add_case("11_edge_empty", "boundary", [
        "",
        "   ",
        "INIT",
        "REPORT",
        "UNDO",
        "REPORT filter=destroyed",
        "STEP ticks=1",
        "EXIT",
    ], "Empty registry, empty lines and an empty undo history.")

    add_case("12_edge_thresholds", "boundary", [
        "INIT shield=300 energy=300 hull=200 credits=999",
        "BOOST kind=shield amount=1",
        "BOOST kind=hull amount=1",
        "DEPLOY id=T1 hull=5 threat=1 bounty=0",
        "DEPLOY id=T2 hull=6 threat=1 bounty=0",
        "REPORT filter=critical limit=5",
        "STEP ticks=1",
        "FIRE target=T1 power=9",
        "FIRE target=T2 power=9",
        "REPORT filter=destroyed",
        "UNDO",
        "EXIT",
    ], "Exact cap and critical-predicate comparisons.")

    add_case("13_edge_zero_neg_extremes", "boundary", [
        "INIT hull=1 shield=0 energy=0 credits=0",
        "DEPLOY id=Z1 hull=1 threat=0 bounty=0",
        "STEP ticks=1",
        "FIRE target=Z1 power=9",
        "BOOST kind=energy amount=5",
        "REPORT filter=all",
        "INIT shield=-1",
        "INIT hull=999",
        "DEPLOY id=9BAD",
        "DEPLOY id=Z2 hull=-5",
        "DEPLOY id=Z2 threat=99",
        "REPORT filter=alive",
        "EXIT",
    ], "Zero values, negatives and upper bounds after recovery.")

    add_case("14_edge_single_and_ties", "boundary", [
        "INIT",
        "DEPLOY id=S1 hull=15 threat=2 bounty=25",
        "REPORT filter=all sort=id",
        "DEPLOY id=B1 hull=15 threat=2 bounty=25",
        "DEPLOY id=B2 hull=15 threat=2 bounty=25",
        "REPORT sort=bounty order=desc",
        "REPORT sort=bounty order=asc",
        "REPORT sort=id order=desc",
        "REPORT filter=critical",
        "EXIT",
    ], "One-row statistics and equal-key ordering.")


def build_control_cases():
    add_case("15_cf_early_exits", "control_flow", [
        "",
        "INIT",
        "REPORT filter=alive limit=4",
        "EXIT ignored=1",
        "FIRE target=GHOST power=9",
        "THIS MUST NOT RUN",
    ], "EXIT short-circuits the input loop; trailing lines are ignored.")

    add_case("16_cf_loop_continue_break", "control_flow", [
        "BOGUS alpha=1",
        "INIT hull=120 shield=60 energy=40",
        "FIRE target=NONE",
        "DEPLOY id=C1 hull=20 threat=1 bounty=10",
        "FIRE target=C1 power=0",
        "BOOST kind=warp amount=3",
        "STEP ticks=0",
        "REPORT sort=bad",
        "DEPLOY id=C2 hull=40 threat=2 bounty=20",
        "STEP ticks=1",
        "FIRE target=C1 power=2",
        "REPORT filter=alive",
        "QUIT",
        "DEPLOY id=LATE",
    ], "Guard clauses, invalid branches and QUIT termination.")


def build_error_cases():
    add_case("17_err_syntax_args", "error_handling", [
        "INIT callsign=ACE callsign=BOLT",
        "INIT callsign=",
        "INIT hull=10x",
        "INIT hull=+10",
        "INIT hull=--5",
        "INIT callsign=GOOD hull=90",
        "DEPLOY id=ERR1 hull=30 threat=1 bounty=5",
        "FIRE target=ERR1 power=0",
        "FIRE target=ERR1",
        "BOOST kind=laser amount=4",
        "REPORT sort=color",
        "DANCE speed=9",
        "REPORT filter=alive",
        "EXIT",
    ], "Lexer, duplicate-key, numeric and enum failures followed by recovery.")

    add_case("18_err_domain_recovery", "error_handling", [
        "DEPLOY id=X1",
        "FIRE target=X1 power=3",
        "INIT energy=0 credits=0",
        "DEPLOY id=X1",
        "DEPLOY id=X1",
        "FIRE target=X1 power=2",
        "FIRE target=X9 power=2",
        "INIT energy=40 credits=0 hull=50",
        "DEPLOY id=X2 hull=5 threat=1 bounty=1",
        "FIRE target=X2 power=9",
        "FIRE target=X2 power=1",
        "BOOST kind=hull amount=100",
        "UNDO count=9",
        "INIT",
        "DEPLOY id=X3",
        "EXIT",
    ], "Domain error codes and live-state recovery across resets.")


def build_stress_cases():
    body = ["INIT callsign=STRESS weapon=mk3 hull=200 shield=300 energy=300 credits=1000"]
    for index in range(1, 41):
        body.append("DEPLOY id=E%02d hull=%d threat=%d bounty=%d"
                    % (index, 30 + (index * 7) % 70, 1 if index == 1 else 0,
                       5 + (index * 11) % 60))
    step = 0
    while len(body) < 600:
        phase = len(body) % 10
        if phase in (0, 1, 2, 3, 4, 5):
            target = "E%02d" % (1 + step % 40)
            body.append("FIRE target=%s power=%d" % (target, 1 + (step * 3) % 9))
            step += 1
        elif phase == 6:
            body.append("STEP ticks=2")
        elif phase == 7:
            body.append("REPORT filter=alive sort=hull order=desc limit=5")
        elif phase == 8:
            body.append("BOOST kind=energy amount=20")
        else:
            body.append("UNDO")
    body.append("EXIT")
    add_case("19_stress_scale", "stress", body,
             "A 600-command deterministic combat and reporting workload.")

    churn = ["INIT callsign=CHURN weapon=mk2 hull=200 shield=300 energy=300 credits=1000"]
    ids = ["Q%02d" % index for index in range(1, 31)]
    for index in range(180):
        operation = RNG.randrange(6)
        ident = RNG.choice(ids)
        if operation == 0:
            churn.append("DEPLOY id=%s hull=%d threat=%d bounty=%d"
                         % (ident, 5 + RNG.randrange(90), RNG.randrange(5),
                            5 + RNG.randrange(80)))
        elif operation == 1:
            churn.append("FIRE target=%s power=%d" % (ident, 1 + RNG.randrange(9)))
        elif operation == 2:
            kind = RNG.choice(("shield", "energy", "hull"))
            churn.append("BOOST kind=%s amount=%d" % (kind, 1 + RNG.randrange(30)))
        elif operation == 3:
            churn.append("STEP ticks=%d" % (1 + RNG.randrange(5)))
        elif operation == 4:
            churn.append("REPORT filter=%s sort=%s order=%s limit=%d"
                         % (RNG.choice(("all", "alive", "destroyed", "critical")),
                            RNG.choice(("id", "hull", "threat", "bounty")),
                            RNG.choice(("asc", "desc")), 1 + RNG.randrange(12)))
        else:
            churn.append("UNDO count=%d" % (1 + RNG.randrange(3)))
    churn.append("EXIT")
    add_case("20_stress_adversarial_churn", "stress", churn,
             "Interleaved create, attack, upgrade, tick, report and rollback cycles.")


def write_manifest():
    manifest = {
        "schema_version": "2.0",
        "task_id": "p127_ultra_blaster",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASE_ROWS,
    }
    path = ROOT / "tests" / "manifest.json"
    path.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    build_basic_cases()
    build_functional_cases()
    build_boundary_cases()
    build_control_cases()
    build_error_cases()
    build_stress_cases()
    write_manifest()
    print("generated %d cases" % len(CASE_ROWS))


if __name__ == "__main__":
    main()
