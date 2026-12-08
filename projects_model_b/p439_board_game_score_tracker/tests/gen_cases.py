"""Deterministic generator for the Model-B score-tracker case suite.

Creates tests/cases/*.in plus tests/manifest.json with 22 cases spanning
smoke, functional, boundary, control_flow, error_handling and stress tags.
"""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES = os.path.join(ROOT, "tests", "cases")
RNG = random.Random(7777)


def case_defs():
    """Return (name, tag, description, list-of-lines) tuples."""
    defs = []
    defs.append(("01_smoke_basic", "smoke", "tiny register/score/read cycle", [
        "REGISTER 1 ana chess", "REGISTER 2 bo chess", "UPDATE 1 40",
        "UPDATE 2 25", "FILTER chess 0", "LEADERBOARD chess 2",
        "REPORT chess", "EXIT"]))
    defs.append(("02_smoke_workflow", "smoke", "two games, rollback and exit", [
        "REGISTER 10 kim go", "REGISTER 11 lee go", "REGISTER 12 max darts",
        "UPDATE 10 30", "UPDATE 11 55", "UPDATE 12 12", "REMOVE 12",
        "ROLLBACK 1", "REPORT go", "FILTER darts 0", "EXIT"]))

    defs.append(("03_func_register_update", "functional", "registration plus clamp and alert fields", [
        "REGISTER 101 ada chess", "UPDATE 101 480", "UPDATE 101 480",
        "UPDATE 101 -500", "LEADERBOARD chess 5", "REPORT chess", "EXIT"]))
    defs.append(("04_func_remove_rollback", "functional", "remove then rollback recreates row", [
        "REGISTER 201 eve chess", "UPDATE 201 90", "REMOVE 201",
        "FILTER chess 0", "ROLLBACK 2", "FILTER chess 0", "REPORT chess", "EXIT"]))
    defs.append(("05_func_filter_ordering", "functional", "score ties broken by name then id", [
        "REGISTER 31 zoe chess", "REGISTER 32 amy chess", "REGISTER 33 amy chess",
        "REGISTER 34 bob chess", "UPDATE 31 70", "UPDATE 32 70", "UPDATE 33 70",
        "UPDATE 34 70", "FILTER chess 70", "FILTER chess 71", "EXIT"]))
    defs.append(("06_func_leaderboard_topk", "functional", "top-K truncation and rank positions", [
        "REGISTER 41 d chess", "REGISTER 42 c chess", "REGISTER 43 b chess",
        "REGISTER 44 a chess", "UPDATE 41 10", "UPDATE 42 40", "UPDATE 43 40",
        "UPDATE 44 30", "LEADERBOARD chess 2", "LEADERBOARD chess 9", "EXIT"]))
    defs.append(("07_func_report_stats", "functional", "even-count median and p90 rollup", [
        "REGISTER 51 p chess", "REGISTER 52 q chess", "REGISTER 53 r chess",
        "REGISTER 54 s chess", "UPDATE 51 10", "UPDATE 52 20",
        "UPDATE 53 60", "UPDATE 54 90", "REPORT chess", "EXIT"]))
    defs.append(("08_func_multi_game_isolation", "functional", "same-name buckets stay isolated", [
        "REGISTER 61 x chess", "REGISTER 62 y go", "REGISTER 63 z darts",
        "UPDATE 61 33", "UPDATE 62 44", "UPDATE 63 55",
        "REPORT chess", "REPORT go", "LEADERBOARD darts 1", "FILTER go 50", "EXIT"]))
    defs.append(("09_func_rollback_chain", "functional", "partial rollback followed by new work", [
        "REGISTER 71 t chess", "UPDATE 71 5", "UPDATE 71 6", "UPDATE 71 7",
        "ROLLBACK 2", "UPDATE 71 100", "ROLLBACK 1", "ROLLBACK 5",
        "REPORT chess", "EXIT"]))
    defs.append(("10_func_cross_state", "functional", "interleaved games and removals", [
        "REGISTER 81 aa chess", "REGISTER 82 bb go", "UPDATE 81 20",
        "UPDATE 82 30", "REMOVE 81", "REGISTER 81 cc chess",
        "UPDATE 81 15", "ROLLBACK 1", "ROLLBACK 1", "LEADERBOARD chess 3",
        "REPORT go", "EXIT"]))
    defs.append(("21_func_alert_edges", "functional", "alert only on first threshold crossing", [
        "REGISTER 91 a chess", "UPDATE 91 499", "UPDATE 91 499",
        "UPDATE 91 2", "UPDATE 91 -1000", "UPDATE 91 500",
        "UPDATE 91 500", "REPORT chess", "EXIT"]))

    defs.append(("11_edge_empty", "boundary", "queries on empty games and blank lines", [
        "", "   ", "FILTER chess 0", "LEADERBOARD chess 3", "REPORT chess",
        "ROLLBACK 1", "ROLLBACK 100", "EXIT"]))
    defs.append(("12_edge_thresholds", "boundary", "exact alert and clamp threshold sweeps", [
        "REGISTER 111 t chess", "UPDATE 111 500", "UPDATE 111 499",
        "UPDATE 111 1", "UPDATE 111 1", "UPDATE 111 500", "UPDATE 111 500",
        "UPDATE 111 500", "UPDATE 111 500", "UPDATE 111 500", "UPDATE 111 500",
        "UPDATE 111 500", "UPDATE 111 500", "UPDATE 111 500", "UPDATE 111 500",
        "UPDATE 111 500", "UPDATE 111 500", "UPDATE 111 500", "UPDATE 111 500",
        "UPDATE 111 500", "UPDATE 111 500", "UPDATE 111 1", "REPORT chess", "EXIT"]))
    defs.append(("13_edge_zero_neg_extremes", "boundary", "floor at zero and negative filters", [
        "REGISTER 121 n chess", "UPDATE 121 -500", "UPDATE 121 -500",
        "REPORT chess", "FILTER chess -10000", "FILTER chess 0", "FILTER chess 1",
        "UPDATE 121 500", "UPDATE 121 500", "REPORT chess", "EXIT"]))
    defs.append(("14_edge_single_and_ties", "boundary", "single row and duplicate names", [
        "REGISTER 131 only chess", "LEADERBOARD chess 1", "FILTER chess 0",
        "REPORT chess", "REGISTER 132 only chess", "UPDATE 132 0",
        "LEADERBOARD chess 5", "EXIT"]))

    defs.append(("15_cf_early_exits", "control_flow", "EXIT short-circuits remaining lines", [
        "REGISTER 141 a chess", "UPDATE 141 10", "EXIT",
        "UPDATE 141 10", "REMOVE 141", "FILTER chess 0", "EXIT"]))
    defs.append(("16_cf_loop_continue_break", "control_flow", "blank lines, repeated rollback, EOF end", [
        "", "REGISTER 151 a chess", "", "UPDATE 151 5", "   ",
        "ROLLBACK 1", "ROLLBACK 1", "ROLLBACK 1", "ROLLBACK 1",
        "UPDATE 151 7", "REMOVE 151", "ROLLBACK 2", "FILTER chess 0",
        "LEADERBOARD chess 2", ""]))
    defs.append(("22_cf_quit_alt", "control_flow", "QUIT alias and trailing junk ignored", [
        "REGISTER 161 a go", "UPDATE 161 25", "QUIT", "UPDATE 161 5", "EXIT"]))

    defs.append(("17_err_syntax_args", "error_handling", "unknown verbs, arity and type failures", [
        "BOGUS 1 2", "register", "REGISTER 171", "REGISTER 172 na",
        "REGISTER 173 na chess extra", "UPDATE 173 abc", "UPDATE 173 501",
        "UPDATE 173 -501", "FILTER chess", "LEADERBOARD chess 0",
        "LEADERBOARD chess 51", "REPORT", "ROLLBACK 0", "ROLLBACK 101",
        "REGISTER 1x3 na chess", "REGISTER 174 n? chess", "EXIT"]))
    defs.append(("18_err_domain_recovery", "error_handling", "duplicate/notfound errors then valid recovery", [
        "REGISTER 181 a chess", "REGISTER 181 b chess", "UPDATE 182 5",
        "REMOVE 182", "ROLLBACK 1", "UPDATE 181 20", "REPORT chess",
        "REGISTER 182 b chess", "UPDATE 181 30", "REMOVE 181",
        "ROLLBACK 2", "REPORT chess", "EXIT"]))

    lines = ["REGISTER %d %s %s" % (1000 + i, "p%d" % i, ("chess", "go", "darts")[i % 3])
             for i in range(1, 61)]
    for _ in range(520):
        pid = 1000 + RNG.randint(1, 60)
        choice = RNG.randint(0, 9)
        if choice < 7:
            lines.append("UPDATE %d %d" % (pid, RNG.randint(-500, 500)))
        elif choice == 7:
            lines.append("FILTER %s %d" % (("chess", "go", "darts")[RNG.randint(0, 2)],
                                           RNG.randint(0, 600)))
        elif choice == 8:
            lines.append("LEADERBOARD %s %d" % (("chess", "go", "darts")[RNG.randint(0, 2)],
                                                 RNG.randint(1, 20)))
        else:
            lines.append("REPORT %s" % ("chess", "go", "darts")[RNG.randint(0, 2)])
    lines.append("EXIT")
    defs.append(("19_stress_scale", "stress", "581-command scale run", lines))

    lines = ["REGISTER %d seed%d %s" % (2000 + i, i, ("chess", "go")[i % 2])
             for i in range(1, 26)]
    for cycle in range(60):
        pid = 2000 + RNG.randint(1, 25)
        action = RNG.randint(0, 5)
        if action == 0:
            lines.append("REGISTER %d %s %s" % (pid, "n%d" % RNG.randint(0, 40),
                                                ("chess", "go")[RNG.randint(0, 1)]))
        elif action == 1:
            lines.append("UPDATE %d %d" % (pid, RNG.randint(-500, 500)))
        elif action == 2:
            lines.append("REMOVE %d" % pid)
        elif action == 3:
            lines.append("ROLLBACK %d" % RNG.randint(1, 6))
        elif action == 4:
            lines.append("FILTER %s %d" % (("chess", "go")[RNG.randint(0, 1)],
                                           RNG.randint(-100, 500)))
        else:
            lines.append("LEADERBOARD %s %d" % (("chess", "go")[RNG.randint(0, 1)],
                                                 RNG.randint(1, 10)))
    lines.append("REPORT chess")
    lines.append("ROLLBACK 100")
    lines.append("REPORT chess")
    lines.append("EXIT")
    defs.append(("20_stress_adversarial_churn", "stress", "mixed create/update/remove/rollback churn", lines))
    return defs


def build_manifest(defs):
    """Emit case input files and the schema 2.0 manifest object."""
    os.makedirs(CASES, exist_ok=True)
    cases = []
    for name, tag, desc, lines in defs:
        in_file = "cases/%s.in" % name
        out_file = "cases/%s.out" % name
        path = os.path.join(CASES, name + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        cases.append({
            "id": name,
            "tag": tag,
            "in_file": in_file,
            "out_file": out_file,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    return {
        "schema_version": "2.0",
        "task_id": "p439_board_game_score_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }


def main():
    """Write every input file and the manifest."""
    defs = case_defs()
    manifest = build_manifest(defs)
    path = os.path.join(ROOT, "tests", "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    tags = {}
    for case in manifest["cases"]:
        tags[case["tag"]] = tags.get(case["tag"], 0) + 1
    print("cases=%d tags=%s" % (len(manifest["cases"]), json.dumps(tags, sort_keys=True)))


main()
