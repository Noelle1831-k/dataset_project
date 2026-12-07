"""Generate the deterministic 22-case Model-B conformance suite (seed 7777)."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def make_case(case_id, tag, commands, description):
    return {"id": case_id, "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": description, "_commands": commands}


def manual_cases():
    cases = []
    cases.append(make_case("01_smoke_basic", "smoke", [
        "REGISTER Q1 500 10,20,30",
        "ADVANCE Q1 1 10",
        "ADVANCE Q1 2 20",
        "ADVANCE Q1 3 30",
        "COMPLETE Q1",
        "REPORT",
        "EXIT"], "Register, complete and report one three-step quest."))
    cases.append(make_case("02_smoke_workflow", "smoke", [
        "REGISTER Q1 120 4,4",
        "REGISTER Q2 80 5",
        "ADVANCE Q1 1 2",
        "ADVANCE Q1 2 1",
        "FILTER status=ACTIVE sort=progress dir=desc",
        "LEADERBOARD 2",
        "REPORT",
        "EXIT"], "Two-quest workflow with filtered query and ranking."))
    cases.append(make_case("03_func_register_advance", "functional", [
        "REGISTER A 300 8,12",
        "REGISTER B 150 5",
        "REGISTER C 0 10",
        "ADVANCE A 1 3",
        "ADVANCE A 1 5",
        "ADVANCE B 1 2",
        "ADVANCE C 1 9",
        "FILTER sort=id dir=asc",
        "EXIT"], "Registration variants and capped partial progress."))
    cases.append(make_case("04_func_multi_objective", "functional", [
        "REGISTER M1 250 40,30,20,10",
        "ADVANCE M1 1 39",
        "ADVANCE M1 2 30",
        "ADVANCE M1 3 20",
        "ADVANCE M1 4 10",
        "ADVANCE M1 1 1",
        "FILTER status=READY",
        "REPORT",
        "EXIT"], "Four objectives reached in interleaved order with an alert."))
    cases.append(make_case("05_func_complete", "functional", [
        "REGISTER C1 300 2,3",
        "REGISTER C2 450 1",
        "ADVANCE C1 1 2",
        "ADVANCE C1 2 1",
        "ADVANCE C1 2 2",
        "COMPLETE C1",
        "ADVANCE C2 1 1",
        "COMPLETE C2",
        "COMPLETE C1",
        "REPORT",
        "EXIT"], "Reward accumulation, completion gating and repeated completion."))
    cases.append(make_case("06_func_filter_sorting", "functional", [
        "REGISTER F1 200 10",
        "REGISTER F2 100 10",
        "REGISTER F3 300 10",
        "REGISTER F4 200 10",
        "ADVANCE F1 1 4",
        "ADVANCE F2 1 9",
        "ADVANCE F3 1 1",
        "FILTER min=150 max=300 sort=reward dir=desc limit=3",
        "FILTER status=ACTIVE sort=progress dir=asc limit=2",
        "FILTER status=READY sort=id dir=desc",
        "FILTER min=100 max=100 sort=reward dir=desc",
        "EXIT"], "Inclusive reward windows, all sort keys and a tie break."))
    cases.append(make_case("07_func_leaderboard_ties", "functional", [
        "REGISTER Z1 500 10",
        "REGISTER A1 500 10",
        "REGISTER M1 500 10",
        "REGISTER B1 700 10",
        "ADVANCE Z1 1 2",
        "ADVANCE A1 1 8",
        "ADVANCE B1 1 1",
        "LEADERBOARD 3",
        "LEADERBOARD 1",
        "FILTER sort=id dir=desc limit=2",
        "EXIT"], "Reward ties resolved by ascending id at the top of the board."))
    cases.append(make_case("08_func_rollback_chain", "functional", [
        "REGISTER R1 100 4",
        "ADVANCE R1 1 2",
        "ADVANCE R1 1 2",
        "COMPLETE R1",
        "REPORT",
        "ROLLBACK 1",
        "REPORT",
        "ROLLBACK 2",
        "FILTER",
        "ROLLBACK 10",
        "REPORT",
        "EXIT"], "Chained rollback from completed state to an empty registry."))
    cases.append(make_case("09_func_cross_state", "functional", [
        "REGISTER X1 50 3",
        "ADVANCE X1 1 1",
        "FILTER status=ACTIVE",
        "ROLLBACK 1",
        "REGISTER X1 90 6",
        "ADVANCE X1 1 6",
        "COMPLETE X1",
        "ROLLBACK 2",
        "ADVANCE X1 1 2",
        "REPORT",
        "EXIT"], "Rollback removing a quest, re-registration and restored state."))
    cases.append(make_case("10_func_report_metrics", "functional", [
        "REGISTER P1 0 4",
        "REGISTER P2 100 4",
        "REGISTER P3 200 4",
        "REGISTER P4 300 4",
        "REGISTER P5 900 4",
        "ADVANCE P1 1 4",
        "ADVANCE P2 1 2",
        "ADVANCE P3 1 4",
        "ADVANCE P4 1 4",
        "ADVANCE P5 1 4",
        "COMPLETE P1",
        "COMPLETE P3",
        "COMPLETE P4",
        "COMPLETE P5",
        "REPORT",
        "EXIT"], "Odd-count median, completion basis points and reward outlier."))
    cases.append(make_case("11_edge_empty", "boundary", [
        "FILTER sort=id",
        "LEADERBOARD 5",
        "REPORT",
        "ROLLBACK 1",
        "COMPLETE GHOST",
        "",
        "EXIT"], "Every query and rollback against a pristine empty engine."))
    cases.append(make_case("12_edge_thresholds", "boundary", [
        "REGISTER T1 100000 1",
        "REGISTER T2 0 1000",
        "ADVANCE T1 1 1",
        "COMPLETE T1",
        "ADVANCE T1 1 1",
        "ADVANCE T2 1 999",
        "ADVANCE T2 1 1000",
        "ADVANCE T2 1 1",
        "FILTER status=READY sort=progress",
        "REPORT",
        "EXIT"], "Exact target, cap, terminal status and numeric maximums."))
    cases.append(make_case("13_edge_zero_neg_extremes", "boundary", [
        "REGISTER Z1 -1 5",
        "REGISTER Z2 0 1",
        "ADVANCE Z2 1 0",
        "ADVANCE Z2 1 -4",
        "ADVANCE Z2 2 1",
        "REGISTER Z3 1 0",
        "REGISTER Z4 999999 5",
        "ADVANCE Z2 1 1001",
        "ADVANCE Z2 1 1",
        "COMPLETE Z2",
        "REPORT",
        "EXIT"], "Zero reward, negative tokens and out-of-range numeric extremes."))
    cases.append(make_case("14_edge_single_and_ties", "boundary", [
        "REGISTER A 100 3",
        "REGISTER B 100 3",
        "REGISTER C 100 3",
        "REGISTER D 100 3",
        "FILTER limit=1",
        "FILTER limit=2 sort=reward dir=desc",
        "LEADERBOARD 10",
        "ADVANCE A 1 1",
        "ADVANCE B 1 2",
        "FILTER status=ACTIVE sort=progress dir=desc limit=2",
        "REPORT",
        "EXIT"], "Single-record limits, all-equal rewards and id tie breakers."))
    cases.append(make_case("15_cf_early_exits", "control_flow", [
        "COMPLETE NOPE",
        "",
        "EXIT trailing",
        "REGISTER E1 10 2",
        "ADVANCE E1 1 2",
        "report",
        "QUIT",
        "REGISTER NEVER 1 1"], "Blank-line continue, bad exit guard and lowercase command."))
    cases.append(make_case("16_cf_loop_continue_break", "control_flow", [
        "ADVANCE GHOST 1 2",
        "REGISTER L1 40 3",
        "REGISTER L1 50 3",
        "ADVANCE L1 9 1",
        "ADVANCE L1 1 3",
        "ADVANCE L1 2 1",
        "FILTER status=READY",
        "QUIT extra",
        "ADVANCE L1 3 2",
        "FILTER status=READY",
        "EXIT"], "Errors continue the loop; an invalid QUIT does not break it."))
    cases.append(make_case("21_cf_alternating_branches", "control_flow", [
        "REGISTER A 10 2",
        "ADVANCE A 1 1",
        "FILTER status=ACTIVE",
        "ADVANCE A 1 1",
        "FILTER status=READY",
        "COMPLETE A",
        "FILTER status=COMPLETED",
        "ADVANCE A 1 1",
        "FILTER status=READY",
        "FILTER status=ACTIVE min=9 max=9",
        "FILTER status=COMPLETED sort=id dir=desc",
        "EXIT"], "Alternating ACTIVE, READY and COMPLETED branch coverage."))
    cases.append(make_case("17_err_syntax_args", "error_handling", [
        "WARP",
        "REGISTER",
        "REGISTER X 10",
        "REGISTER X 10 1,2,3,4,5",
        "REGISTER X 10 five",
        "REGISTER X 100001 10",
        "REGISTER bad! 10 1",
        "ADVANCE X one 1",
        "FILTER mode=x",
        "FILTER sort=foo",
        "LEADERBOARD 0",
        "REPORT extra",
        "ROLLBACK 1",
        "EXIT"], "Unknown command plus malformed arity, ids, types and filters."))
    cases.append(make_case("18_err_domain_recovery", "error_handling", [
        "REGISTER G1 80 2",
        "REGISTER G1 90 2",
        "ADVANCE GHOST 1 1",
        "COMPLETE G1",
        "ADVANCE G1 1 2",
        "FILTER status=BOGUS",
        "ADVANCE G1 2 2",
        "COMPLETE G1",
        "ADVANCE G1 1 1",
        "FILTER status=COMPLETED",
        "REPORT",
        "EXIT"], "Duplicate, missing, early-complete and terminal-state recovery."))
    cases.append(make_case("22_err_rollback_pressure", "error_handling", [
        "REGISTER R 50 4",
        "ROLLBACK 0",
        "ADVANCE R 1 2",
        "ROLLBACK nope",
        "ROLLBACK 101",
        "ROLLBACK 99",
        "FILTER status=ACTIVE",
        "ADVANCE R 1 2",
        "COMPLETE R",
        "ROLLBACK 1",
        "REPORT",
        "EXIT"], "Rollback bounds, token errors, clamping and post-recovery mutation."))
    return cases


def stress_scale():
    commands = []
    for index in range(1, 31):
        qid = "Q%02d" % index
        reward = (index * 137) % 9000
        targets = [RNG.randint(20, 100) for _ in range(4)]
        commands.append("REGISTER %s %d %s" % (qid, reward, ",".join(map(str, targets))))
    for _ in range(560):
        qid = "Q%02d" % RNG.randint(1, 30)
        objective = RNG.randint(1, 4)
        amount = RNG.randint(1, 60)
        commands.append("ADVANCE %s %d %d" % (qid, objective, amount))
    for index in range(12):
        status = ("ACTIVE", "READY", "COMPLETED")[index % 3]
        sort = ("reward", "progress", "id")[index % 3]
        direction = "desc" if index % 2 else "asc"
        commands.append("FILTER status=%s sort=%s dir=%s limit=%d" %
                        (status, sort, direction, (index % 5) + 2))
    for index in range(6):
        commands.append("LEADERBOARD %d" % ((index % 4) + 1))
    for _ in range(5):
        commands.append("REPORT")
    for _ in range(8):
        commands.append("COMPLETE Q%02d" % RNG.randint(1, 30))
    commands.append("EXIT")
    return make_case("19_stress_scale", "stress", commands,
                    "Thirty four-step quests and 560 capped advances with queries.")


def stress_churn():
    commands = []
    for index in range(1, 19):
        commands.append("REGISTER C%02d %d %s" %
                        (index, RNG.randint(0, 5000),
                         ",".join(str(RNG.randint(2, 40)) for _ in range(3))))
    for _ in range(540):
        qid = "C%02d" % RNG.randint(1, 18)
        mode = RNG.randint(0, 4)
        if mode == 0:
            commands.append("REGISTER %s %d %s" %
                            (qid, RNG.randint(0, 5000),
                             ",".join(str(RNG.randint(2, 40)) for _ in range(3))))
        elif mode == 1:
            commands.append("ADVANCE %s %d %d" %
                            (qid, RNG.randint(1, 3), RNG.randint(1, 45)))
        elif mode == 2:
            commands.append("ROLLBACK %d" % RNG.randint(1, 7))
        elif mode == 3:
            commands.append("COMPLETE %s" % qid)
        else:
            direction = "desc" if RNG.randint(0, 1) else "asc"
            commands.append("FILTER status=%s sort=reward dir=%s limit=%d" %
                            (("ACTIVE", "READY", "COMPLETED")[RNG.randint(0, 2)],
                             direction, RNG.randint(1, 5)))
    for index in range(9):
        commands.append("LEADERBOARD %d" % ((index % 5) + 1))
        commands.append("REPORT")
    commands.append("QUIT")
    return make_case("20_stress_adversarial_churn", "stress", commands,
                    "Interleaved create, advance, rollback, complete and query cycles.")


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = manual_cases()
    cases.append(stress_scale())
    cases.append(stress_churn())
    cases.sort(key=lambda item: item["id"])
    manifest_cases = []
    for case in cases:
        text = "\n".join(case.pop("_commands")) + "\n"
        (CASES / (case["id"] + ".in")).write_text(text, encoding="utf-8")
        manifest_cases.append(case)
    manifest = {"schema_version": "2.0",
                "task_id": "p193_quest_progress_visualization",
                "default_timeout_ms": 2000, "float_tol": None,
                "cases": manifest_cases}
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2, sort_keys=False) + "\n", encoding="utf-8")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
