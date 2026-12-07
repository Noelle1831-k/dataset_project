"""Generate the deterministic 20-case quest-analyzer conformance suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
rng = random.Random(7777)
CASES = []


def add(case_id: str, tag: str, lines, description: str) -> None:
    """Register one case with canonical relative paths and metadata."""
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "_text": text,
    })


def token_line(*parts: object) -> str:
    """Render a canonical positional command line."""
    return " ".join(str(part) for part in parts)


def functional_cases() -> None:
    """Exercise every command, mutation branch and cross-command state."""
    add("03_func_register_eval", "functional", [
        "REGISTER alpha 20 120 2 900 5",
        "REGISTER beta 60 600 5 420 40",
        "REGISTER gamma 90 900 8 120 80",
        "EVAL alpha", "EVAL beta", "EVAL gamma",
        "LEADERBOARD 3", "REPORT", "EXIT",
    ], "Registers several quests, evaluates each tier and prints the board.")
    add("04_func_update", "functional", [
        "REGISTER forge 55 300 3 600 15",
        "EVAL forge",
        "UPDATE forge 750 6 240",
        "EVAL forge",
        "UPDATE forge 0 0 1440", "EVAL forge",
        "UPDATE forge 1001 0 100", "REPORT", "EXIT",
    ], "Updates dynamic quest fields and verifies immediate rescoring.")
    add("05_func_remove", "functional", [
        "REGISTER keep 35 200 2 720 10",
        "REGISTER drop 70 500 4 360 30",
        "REMOVE drop", "EVAL drop", "LEADERBOARD 5",
        "REPORT", "ROLLBACK 1", "EVAL drop", "REPORT", "EXIT",
    ], "Removes an entity, observes absence, then restores it by undo.")
    add("06_func_leaderboard_ties", "functional", [
        "REGISTER zeta 50 0 0 720 0",
        "REGISTER alpha 50 0 0 720 0",
        "REGISTER beta 50 0 0 720 0",
        "REGISTER omega 51 0 0 720 0",
        "LEADERBOARD 1", "LEADERBOARD 3", "LEADERBOARD 9", "EXIT",
    ], "Checks multi-key ordering, id tie-breaks and oversized K requests.")
    add("07_func_report_rollup", "functional", [
        "REGISTER r1 10 20 0 1000 5",
        "REGISTER r2 25 100 1 800 10",
        "REGISTER r3 45 350 3 600 25",
        "REGISTER r4 75 700 6 300 60",
        "REGISTER r5 100 1000 10 60 100",
        "REPORT", "REMOVE r2", "ROLLBACK 1", "REPORT", "EXIT",
    ], "Covers aggregate mean, median, p90, tier totals and restoration.")
    add("08_func_rollback_chain", "functional", [
        "REGISTER a 20 50 1 900 0",
        "REGISTER b 40 150 2 700 10",
        "UPDATE a 400 4 300",
        "UPDATE b 800 7 120",
        "REMOVE b",
        "ROLLBACK 1", "EVAL b", "ROLLBACK 2", "EVAL a",
        "REPORT", "ROLLBACK 9", "ROLLBACK 2", "REPORT", "EXIT",
    ], "Runs a multi-step undo chain plus a no-history rejection.")
    add("09_func_cross_state", "functional", [
        "REGISTER x 30 100 1 720 0",
        "UPDATE x 600 5 300",
        "REMOVE x",
        "REGISTER x 90 900 8 120 75",
        "EVAL x", "ROLLBACK 1", "EVAL x",
        "ROLLBACK 1", "EVAL x", "REGISTER y 1 0 0 1440 0",
        "LEADERBOARD 2", "EXIT",
    ], "Reuses an id across remove/register and unwinds successive snapshots.")
    add("10_func_policy_advice", "functional", [
        "REGISTER ready 10 10 0 1000 0",
        "REGISTER prep 50 300 3 720 30",
        "REGISTER defer 95 900 9 30 90",
        "EVAL ready", "EVAL prep", "EVAL defer",
        "LEADERBOARD 3", "REPORT", "EXIT",
    ], "Checks readiness advice and alert policy across the score range.")


def boundary_cases() -> None:
    """Probe empty input, exact tier cutoffs, extremes and singleton ties."""
    add("11_edge_empty", "boundary", [
        "", "   ", "\t", "REPORT", "LEADERBOARD 1", "ROLLBACK 1",
        "", "EXIT",
    ], "Empty registry reports, boards and undo attempts stay graceful.")
    add("12_edge_thresholds", "boundary", [
        "REGISTER e1499 89 203 0 720 0",
        "REGISTER e1500 90 200 0 720 0",
        "REGISTER m2999 89 703 0 720 0",
        "REGISTER m3000 90 700 0 720 0",
        "REGISTER h4499 96 999 6 720 1",
        "REGISTER h4500 90 1000 6 720 30",
        "REGISTER s5999 100 999 10 169 0",
        "REGISTER s6000 100 1000 10 270 100",
        "EVAL e1499", "EVAL e1500", "EVAL m2999", "EVAL m3000",
        "EVAL h4499", "EVAL h4500", "EVAL s5999", "EVAL s6000",
        "LEADERBOARD 3", "REPORT", "EXIT",
    ], "Scores exactly below and on every tier and alert threshold.")
    add("13_edge_zero_neg_extremes", "boundary", [
        "", "REGISTER lo 1 0 0 1440 0",
        "REGISTER hi 100 1000 10 1 100",
        "EVAL lo", "EVAL hi",
        "REGISTER neg 1 -1 0 720 0",
        "REGISTER above 101 0 0 720 0",
        "REGISTER zero 0 0 0 720 0",
        "UPDATE lo -1 0 1", "REGISTER skills 1 0 11 720 0",
        "REGISTER time 1 0 0 0 0", "EVAL lo", "REPORT", "EXIT",
    ], "Combines minimum/maximum entities with signed and out-of-range args.")
    add("14_edge_single_and_ties", "boundary", [
        "REGISTER solo 10 0 0 720 0", "EVAL solo", "REPORT",
        "REGISTER zeta 50 0 0 720 0",
        "REGISTER alpha 50 0 0 720 0",
        "REGISTER beta 50 0 0 720 0",
        "LEADERBOARD 1", "LEADERBOARD 3", "REPORT",
        "REMOVE alpha", "LEADERBOARD 3", "REPORT", "EXIT",
    ], "Covers a one-element rollup and equal-score identifier ties.")


def control_cases() -> None:
    """Exercise blank-line continuation, guard returns and explicit exits."""
    add("15_cf_early_exits", "control_flow", [
        "", "REPORT", "EXIT extra", "REGISTER live 20 30 1 600 0",
        "EVAL live", "QUIT", "REGISTER hidden 1 1 1 1 1",
        "EVAL hidden", "REPORT",
    ], "Bad exit arity continues, then QUIT short-circuits trailing commands.")
    add("16_cf_loop_continue_break", "control_flow", [
        "EVAL ghost", "REGISTER path 25 250 2 500 10",
        "UPDATE absent 1 1 1", "UPDATE path 550 4 240",
        "ROLLBACK 3", "LEADERBOARD 0", "LEADERBOARD 5",
        "REPORT extra", "REPORT", "REGISTER path 1 1 1 1 1",
        "REMOVE absent", "ROLLBACK 1", "REPORT", "EXIT",
    ], "Alternates failing guards with successful continuations.")


def error_cases() -> None:
    """Verify syntax, identifier, range and state errors without termination."""
    add("17_err_syntax_args", "error_handling", [
        "DANCE", "REGISTER", "REGISTER a 1 2 3 720",
        "REGISTER b x 2 3 720 0", "REGISTER A 1 2 3 720 0",
        "REGISTER reserved-id 1 2 3 720 0",
        "UPDATE onlyid", "REMOVE", "ROLLBACK minus",
        "LEADERBOARD -2", "LEADERBOARD 101", "REPORT trailing",
        "EVAL", "EVAL a", "", "EXIT",
    ], "Bad command shapes, identifiers and numerals produce stable errors.")
    add("18_err_domain_recovery", "error_handling", [
        "REGISTER q 40 200 2 600 10",
        "REGISTER q 40 200 2 600 10",
        "UPDATE missing 200 2 600", "ROLLBACK 2", "EVAL missing",
        "REGISTER bad 5 99 0 720 101", "UPDATE q 950 7 120",
        "EVAL q", "REMOVE q", "EVAL q",
        "REGISTER q 20 50 1 900 5", "ROLLBACK 1",
        "REPORT", "ROLLBACK 1", "REPORT", "EXIT",
    ], "Domain failures are followed by valid mutations and recovery queries.")


def stress_cases() -> None:
    """Build two deterministic large command streams for scale and churn."""
    lines = []
    names = [f"q{i:03d}" for i in range(90)]
    for qid in names:
        lines.append(token_line("REGISTER", qid, rng.randint(1, 100),
                                rng.randint(0, 1000), rng.randint(0, 10),
                                rng.randint(1, 1440), rng.randint(0, 100)))
    for index in range(240):
        qid = names[rng.randrange(len(names))]
        lines.append(token_line("UPDATE", qid, rng.randint(0, 1000),
                                rng.randint(0, 10), rng.randint(1, 1440)))
        if index % 3 == 0:
            lines.append(token_line("EVAL", qid))
        if index % 40 == 0:
            lines.append(token_line("LEADERBOARD", rng.randint(1, 12)))
        if index % 24 == 0:
            lines.append("REPORT")
    for qid in names[:50]:
        lines.append(token_line("REMOVE", qid))
        if qid[-1] in "02468":
            lines.append(token_line("EVAL", qid))
    for _ in range(100):
        qid = names[rng.randrange(50, len(names))]
        lines.append(token_line("EVAL", qid))
    lines.extend(["REPORT", "LEADERBOARD 10", "EXIT"])
    add("19_stress_scale", "stress", lines,
        "Registers 90 quests and runs hundreds of interleaved mutations.")

    lines = []
    churn_names = [f"c{i:03d}" for i in range(80)]
    for step in range(80):
        qid = churn_names[step]
        lines.append(token_line("REGISTER", qid, (step % 100) + 1,
                                (step * 37) % 1001, step % 11,
                                (step * 13) % 1440 + 1,
                                (step * 41) % 101))
        lines.append(token_line("UPDATE", qid, (step * 73) % 1001,
                                (step * 7) % 11, (step * 17) % 1440 + 1))
        lines.append(token_line("EVAL", qid))
        lines.append("ROLLBACK 1")
        lines.append(token_line("REMOVE", qid))
        lines.append(token_line("EVAL", qid))
        if step % 2 == 0:
            lines.append("REPORT")
        if step % 5 == 0:
            lines.append(token_line("LEADERBOARD", (step % 7) + 1))
        if step % 9 == 0:
            lines.append(token_line("ROLLBACK", 2))
    lines.extend(["REPORT", "LEADERBOARD 20", "EXIT"])
    add("20_stress_adversarial_churn", "stress", lines,
        "Cycles create/update/undo/remove with repeated queries and undo.")


def write_suite() -> None:
    """Write all inputs and the manifest, removing only stale oracle outputs."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    for stale in CASES_DIR.glob("*.out"):
        stale.unlink()
    manifest_cases = []
    for case in CASES:
        text = case.pop("_text")
        (CASES_DIR / f"{case['id']}.in").write_text(text, encoding="utf-8")
        manifest_cases.append(case)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p179_quest_difficulty_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


def main() -> None:
    """Assemble the six required tags in a stable declaration order."""
    add("01_smoke_basic", "smoke", [
        "REGISTER ember 45 320 3 600 20",
        "EVAL ember", "REPORT", "LEADERBOARD 3", "EXIT",
    ], "Single registration, eval, report and board.")
    add("02_smoke_workflow", "smoke", [
        "REGISTER spire 70 550 5 480 40",
        "REGISTER crypt 35 180 2 900 10",
        "EVAL spire", "EVAL crypt",
        "UPDATE crypt 400 4 300", "EVAL crypt",
        "LEADERBOARD 2", "REMOVE spire", "REPORT",
        "ROLLBACK 2", "REPORT", "QUIT",
    ], "Register-update-eval-remove-undo happy-path workflow.")
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    write_suite()
    print(f"generated {len(CASES)} cases under {CASES_DIR}")


if __name__ == "__main__":
    main()
