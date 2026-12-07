"""Generate the deterministic TeamBuilderX Model-B acceptance corpus."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)
SPORTS = ("basketball", "football", "baseball", "hockey")
ROLES = ("guard", "forward", "center", "pitcher", "goalie", "striker")
CASES.mkdir(parents=True, exist_ok=True)


def write_case(case_id, tag, description, lines):
    """Write one .in file and return its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    text = "\n".join(lines).rstrip("\n") + "\n"
    path.write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def stress_scale():
    """Build a 20-roster plus 560-command deterministic load case."""
    lines = []
    for index in range(20):
        ident = "S{:03d}".format(index)
        lines.append("SIGN {} {} {} {} {}".format(
            ident,
            RNG.choice(SPORTS),
            RNG.choice(ROLES),
            RNG.randint(45, 95),
            RNG.randint(0, 2500),
        ))
    for _ in range(560):
        ident = "S{:03d}".format(RNG.randrange(20))
        kind = RNG.randrange(6)
        if kind == 0:
            lines.append("TRAIN {} {}".format(ident, RNG.randint(1, 10)))
        elif kind == 1:
            lines.append("TRADE {} {}".format(ident, RNG.randint(0, 5000)))
        elif kind == 2:
            lines.append("MATCH {} {}".format(RNG.choice(SPORTS), RNG.randint(30, 130)))
        elif kind == 3:
            lines.append("REPORT {} {}".format(RNG.choice(SPORTS), RNG.randint(1, 5)))
        elif kind == 4:
            lines.append("ROLLBACK {}".format(RNG.randint(1, 4)))
        else:
            ident = "S{:03d}".format(RNG.randrange(30))
            lines.append("SIGN {} {} {} {} {}".format(
                ident, RNG.choice(SPORTS), RNG.choice(ROLES),
                RNG.randint(40, 99), RNG.randint(0, 3000),
            ))
    lines.append("EXIT")
    return lines


def stress_churn():
    """Build 100 six-step create/update/query/remove/rollback cycles."""
    lines = []
    for cycle in range(100):
        ident = "C{:03d}".format(cycle)
        sport = SPORTS[cycle % len(SPORTS)]
        lines.append("SIGN {} {} {} {} {}".format(
            ident, sport, ROLES[cycle % len(ROLES)],
            50 + cycle % 45, 300 + cycle * 3,
        ))
        lines.append("TRAIN {} {}".format(ident, 1 + cycle % 7))
        lines.append("MATCH {} {}".format(sport, 50 + (cycle * 11) % 80))
        lines.append("REPORT {} 2".format(sport))
        lines.append("TRADE {} {}".format(ident, 100 + cycle * 2))
        lines.append("ROLLBACK {}".format(1 + cycle % 3))
    lines.append("EXIT")
    return lines


def build_manifest():
    """Create all 20 protocol cases spanning the six required tags."""
    cases = []
    cases.append(write_case("01_smoke_basic", "smoke", "Minimal recruit and empty-report flow", [
        "SIGN K01 basketball guard 70 1500", "REPORT", "EXIT"]))
    cases.append(write_case("02_smoke_workflow", "smoke", "Cross-command roster workflow", [
        "SIGN F01 football striker 68 2000",
        "SIGN B01 baseball pitcher 77 1800",
        "TRAIN F01 4",
        "MATCH football 75",
        "TRADE B01 1200",
        "ROLLBACK 2",
        "REPORT",
        "EXIT"]))
    cases.append(write_case("03_func_sign_roster", "functional", "Valid signings and duplicate rejection", [
        "SIGN A01 basketball guard 72 1200",
        "SIGN B02 hockey goalie 65 800",
        "REPORT",
        "SIGN A01 football forward 80 0",
        "EXIT"]))
    cases.append(write_case("04_func_training", "functional", "Training cost, cap, and sessions", [
        "SIGN T01 baseball pitcher 74 900",
        "TRAIN T01 3",
        "TRAIN T01 4",
        "TRAIN T01 8",
        "REPORT baseball 2",
        "TRAIN T99 1",
        "EXIT"]))
    cases.append(write_case("05_func_trade", "functional", "Transfer credit and removal semantics", [
        "SIGN X01 football winger 66 700",
        "SIGN X02 football defender 58 600",
        "TRADE X01 2400",
        "REPORT football",
        "TRADE X01 100",
        "EXIT"]))
    cases.append(write_case("06_func_match_results", "functional", "Strict win/draw/loss power comparisons", [
        "SIGN M01 hockey goalie 70 0",
        "MATCH hockey 71",
        "MATCH hockey 72",
        "MATCH hockey 73",
        "REPORT hockey",
        "EXIT"]))
    cases.append(write_case("07_func_rollback_chain", "functional", "Snapshot replay across four mutation types", [
        "SIGN R01 basketball center 77 1000",
        "TRAIN R01 2",
        "SIGN R02 basketball guard 60 500",
        "TRADE R02 900",
        "ROLLBACK 2",
        "ROLLBACK 1",
        "REPORT basketball",
        "ROLLBACK 9",
        "EXIT"]))
    cases.append(write_case("08_func_filtered_report", "functional", "Sport filters, aggregate fields, and top sizing", [
        "SIGN P01 basketball guard 55 100",
        "SIGN P02 basketball center 91 900",
        "SIGN P03 football striker 83 700",
        "SIGN P04 football defender 61 300",
        "REPORT basketball",
        "REPORT football 1",
        "REPORT 4",
        "EXIT"]))
    cases.append(write_case("09_func_leaderboard_ties", "functional", "Rating and session tie-breaking by id", [
        "SIGN Z09 baseball catcher 75 100",
        "SIGN Z01 baseball catcher 75 100",
        "SIGN Z05 baseball catcher 75 100",
        "TRAIN Z09 1",
        "REPORT baseball 2",
        "REPORT baseball 9",
        "EXIT"]))
    cases.append(write_case("10_func_cross_state", "functional", "Budget and roster state survive report and replay", [
        "SIGN C01 football forward 80 2400",
        "TRAIN C01 5",
        "MATCH football 100",
        "ROLLBACK 1",
        "MATCH football 100",
        "TRADE C01 1800",
        "REPORT",
        "ROLLBACK 1",
        "REPORT",
        "EXIT"]))
    cases.append(write_case("11_edge_empty", "boundary", "Blank input and an empty roster report", [
        "", "   ", "REPORT", "REPORT basketball 1", "EXIT"]))
    cases.append(write_case("12_edge_thresholds", "boundary", "Rating cap, exact funds, and match equality", [
        "SIGN U01 basketball center 98 1000",
        "TRAIN U01 1",
        "TRAIN U01 5",
        "SIGN U02 basketball guard 50 99000",
        "TRAIN U02 2",
        "TRAIN U02 1",
        "MATCH basketball 73",
        "REPORT basketball 2",
        "EXIT"]))
    cases.append(write_case("13_edge_zero_neg_extremes", "boundary", "Zero values, negatives, and oversized ids", [
        "SIGN Z01 hockey goalie 1 0",
        "TRAIN Z01 -1",
        "TRAIN Z01 0",
        "TRADE Z01 0",
        "REPORT",
        "SIGN ABCDEFGHIJKLM hockey goalie 99 50000",
        "SIGN OK hockey goalie 99 999999",
        "EXIT"]))
    cases.append(write_case("14_edge_single_and_ties", "boundary", "Odd/even medians and full tie ordering", [
        "SIGN TIE2 basketball guard 50 0",
        "SIGN TIE1 basketball guard 50 0",
        "SIGN TIE3 basketball guard 50 0",
        "REPORT basketball 1",
        "TRADE TIE2 0",
        "REPORT basketball 2",
        "EXIT"]))
    cases.append(write_case("15_cf_early_exits", "control_flow", "EXIT short-circuits all trailing input", [
        "BOGUS", "SIGN E01 basketball guard 70 1000", "EXIT",
        "SIGN E02 baseball pitcher 80 0", "REPORT", "EXIT"]))
    cases.append(write_case("16_cf_loop_continue_break", "control_flow", "Blank/error continuation and QUIT break", [
        "", "TRAIN MISSING 2", "SIGN L01 football winger 62 300", "",
        "REPORT football", "TRAIN L01 nope", "TRADE L01 250", "QUIT", "REPORT"]))
    cases.append(write_case("17_err_syntax_args", "error_handling", "Wrong arity, types, bounds, and commands", [
        "SIGN", "SIGN A basketball guard 70", "TRAIN", "TRAIN A 0",
        "REPORT basketball 0", "REPORT basketball 11", "EXIT now",
        "BOGUS", "EXIT"]))
    cases.append(write_case("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery", [
        "SIGN Q01 basketball guard 70 60000",
        "SIGN Q01 basketball guard 70 0",
        "TRAIN Q02 2",
        "SIGN Q02 baseball wizard 70 0",
        "SIGN Q02 baseball pitcher 70 50000",
        "TRAIN Q01 2",
        "TRADE Q02 400",
        "REPORT",
        "EXIT"]))
    cases.append(write_case("19_stress_scale", "stress", "580 deterministic mixed commands over 30 ids", stress_scale()))
    cases.append(write_case("20_stress_adversarial_churn", "stress", "600 interleaved mutation/query/rollback cycles", stress_churn()))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p058_teambuilderx",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )


if __name__ == "__main__":
    build_manifest()
    print("generated {} cases".format(len(json.loads((HERE / "manifest.json").read_text())["cases"])))
