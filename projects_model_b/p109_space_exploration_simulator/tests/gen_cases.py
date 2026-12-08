"""Generate the deterministic Model-B case corpus for the space simulator."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 7777

CASES.mkdir(parents=True, exist_ok=True)


def emit(case_id, tag, description, commands, timeout=2000):
    """Write one input file and return a manifest entry."""
    text = "\n".join(commands)
    if text:
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    }


cases = []
cases.append(emit("01_smoke_basic", "smoke", "Blank-line handling, two colonies, scan, ranking, report.",
                   ["", "REGISTER aurora rocky 70 10 60", "   ",
                    "REGISTER zephyr gas 55 72 40", "FILTER civ ge 40",
                    "LEADERBOARD score 3", "REPORT", "EXIT"]))
cases.append(emit("02_smoke_workflow", "smoke", "Register-upgrade-remove-rollback cross-command flow.",
                   ["REGISTER ember ice 35 15 20", "REGISTER nova gas 80 45 65",
                    "UPGRADE ember resource 12", "UPGRADE nova tech 4",
                    "REMOVE ember", "ROLLBACK 2", "FILTER fleet ge 6",
                    "LEADERBOARD score 2", "REPORT"]))
cases.append(emit("03_func_registry_kinds", "functional", "All planet kinds, defaults, duplicates, and counters.",
                   ["REGISTER rocky1 rocky 40 30 25", "REGISTER gas01 gas 65 20 55",
                    "REGISTER ice_01 ice 25 10 15", "REGISTER rocky1 gas 10 0 10",
                    "LEADERBOARD fleet 3", "LEADERBOARD tech 3", "REPORT", "EXIT"]))
cases.append(emit("04_func_upgrade_branches", "functional", "Every upgrade field and status transition path.",
                   ["REGISTER ember rocky 10 5 15", "UPGRADE ember resource 15",
                    "UPGRADE ember civ 10", "UPGRADE ember fleet 20",
                    "UPGRADE ember tech 7", "UPGRADE ember danger 3",
                    "UPGRADE ember danger 18", "UPGRADE ember resource 20",
                    "FILTER tech eq 8", "REPORT"]))
cases.append(emit("05_func_remove_readd", "functional", "Removal, missing removal, and recreation of an id.",
                   ["REGISTER drift ice 50 20 45", "UPGRADE drift tech 6",
                    "REMOVE drift", "REMOVE drift", "REGISTER drift gas 90 55 70",
                    "FILTER civ eq 70", "FILTER resource gt 80", "ROLLBACK 1", "EXIT"]))
cases.append(emit("06_func_filter_operators", "functional", "All five comparison operators on resource.",
                   ["REGISTER alpha rocky 10 0 10", "REGISTER bravo gas 30 0 10",
                    "REGISTER charlie ice 50 0 10", "REGISTER delta rocky 70 0 10",
                    "REGISTER echo gas 90 0 10", "FILTER resource lt 50",
                    "FILTER resource le 50", "FILTER resource gt 50",
                    "FILTER resource ge 50", "FILTER resource eq 50", "EXIT"]))
cases.append(emit("07_func_leaderboard_ties", "functional", "Descending metrics, lexical id tie-break, k slicing.",
                   ["REGISTER aa1 rocky 50 0 50", "REGISTER aa2 rocky 50 0 50",
                    "REGISTER aa3 gas 50 0 50", "REGISTER bb1 ice 50 0 50",
                    "LEADERBOARD resource 1", "LEADERBOARD resource 3",
                    "LEADERBOARD resource 5", "LEADERBOARD score 2", "EXIT"]))
cases.append(emit("08_func_rollback_chain", "functional", "Nested rollback chain, empty restore, then new history.",
                   ["REGISTER base rocky 40 20 30", "REGISTER probe ice 20 10 15",
                    "UPGRADE base resource 10", "REMOVE probe", "ROLLBACK 1",
                    "ROLLBACK 2", "REPORT", "ROLLBACK 1", "ROLLBACK 1",
                    "REGISTER fresh gas 60 15 55", "FILTER resource ge 0", "EXIT"]))
cases.append(emit("09_func_report_metrics", "functional", "Odd-count median, p90, status mixture, outlier choice.",
                   ["REGISTER m00 rocky 0 0 0", "REGISTER m20 ice 20 5 20",
                    "REGISTER m40 gas 40 20 40", "REGISTER m60 rocky 60 30 60",
                    "REGISTER m100 ice 100 80 100", "REPORT", "UPGRADE m00 fleet 20",
                    "REPORT", "EXIT"]))
cases.append(emit("10_func_cross_state", "functional", "State changed by scans, upgrades, removal and replay.",
                   ["REGISTER sol gas 75 35 70", "REGISTER luna rocky 45 10 40",
                    "REGISTER mars ice 30 90 20", "FILTER resource ge 45",
                    "UPGRADE luna civ 20", "UPGRADE mars danger 10",
                    "REMOVE sol", "LEADERBOARD score 3", "REPORT", "ROLLBACK 3",
                    "FILTER fleet eq 8", "REPORT", "EXIT"]))
cases.append(emit("11_edge_empty", "boundary", "Empty repository report, filter, and leaderboard.",
                   ["", "REPORT", "FILTER score ge 0", "LEADERBOARD score 1",
                    "FILTER danger lt 100", "EXIT"]))
cases.append(emit("12_edge_thresholds", "boundary", "Exact inclusive status boundaries for danger, resource, civ.",
                   ["REGISTER hz_low rocky 60 69 50", "REGISTER hz_hit gas 100 70 100",
                    "REGISTER thrive_lo ice 60 10 50", "REGISTER res_below rocky 59 10 50",
                    "REGISTER civ_below gas 60 10 49", "REGISTER frag_res ice 19 10 50",
                    "REGISTER frag_civ rocky 50 10 19", "REGISTER stable_lo gas 20 10 50",
                    "FILTER danger eq 70", "FILTER resource eq 60", "FILTER civ eq 50",
                    "REPORT", "EXIT"]))
cases.append(emit("13_edge_zero_neg_extremes", "boundary", "Zero and maximum bounds plus rejected extremes.",
                   ["REGISTER zero ice 0 0 0", "REGISTER full gas 100 100 100",
                    "REGISTER mid rocky 50 50 50", "UPGRADE zero tech 19",
                    "UPGRADE zero tech 20", "UPGRADE full danger 20",
                    "UPGRADE mid resource -1", "UPGRADE mid fleet 999",
                    "FILTER resource eq 0", "FILTER tech eq 20", "REPORT", "EXIT"]))
cases.append(emit("14_edge_single_and_ties", "boundary", "Single colony median, oversized k, tie at zero.",
                   ["REGISTER solo rocky 80 5 75", "LEADERBOARD score 1",
                    "LEADERBOARD score 9", "REPORT", "REMOVE solo", "REPORT",
                    "FILTER resource eq 0", "EXIT"]))
cases.append(emit("15_cf_early_exits", "control_flow", "EXIT short-circuits trailing malformed commands.",
                   ["REGISTER final gas 30 10 20", "FILTER fleet gt 0", "EXIT",
                    "REGISTER never rocky 1 2 3", "REPORT", "GARBAGE"]))
cases.append(emit("16_cf_loop_continue_break", "control_flow", "Blank lines, invalid guards, and alternating recovery paths.",
                   ["", "REGISTER loop1 rocky 45 20 35", "", "UPGRADE missing tech 9",
                    "FILTER danger eq 0", "REGISTER loop2 gas 80 35 60", "",
                    "FILTER score gt 0", "INVALID", "UPGRADE loop1 fleet 2",
                    "REMOVE loop2", "REPORT", "EXIT"]))
cases.append(emit("17_err_syntax_args", "error_handling", "Unknown command, arities, identifiers, kinds, fields, operators.",
                   ["FROBNICATE", "REGISTER", "REGISTER A rocky 1 2 3",
                    "REGISTER ok rocky 1 2", "REGISTER okx cloud 4 5 6",
                    "REGISTER q1 rocky -1 2 3", "REGISTER q2 rocky 999 2 3",
                    "REGISTER q3 rocky x 2 3", "REGISTER q4 rocky 1 2 3 extra",
                    "UPGRADE q4 warp 3", "FILTER resource between 4",
                    "LEADERBOARD score 0", "REPORT all", "EXIT"]))
cases.append(emit("18_err_domain_recovery", "error_handling", "Domain failures followed by valid state recovery.",
                   ["REGISTER persist rocky 50 10 40", "REGISTER persist gas 30 5 20",
                    "UPGRADE absent tech 2", "UPGRADE persist tech 25",
                    "UPGRADE persist danger 80", "REMOVE absent", "ROLLBACK 1",
                    "FILTER resource eq 50", "UPGRADE persist resource 15",
                    "UPGRADE persist civ 10", "REMOVE persist", "ROLLBACK 6",
                    "REGISTER recover ice 65 20 55", "REPORT", "EXIT"]))
rng = random.Random(SEED)
stress = []
ids = ["p%03d" % index for index in range(80)]
for index, pid in enumerate(ids):
    kind = ("rocky", "gas", "ice")[index % 3]
    stress.append("REGISTER %s %s %d %d %d" % (
        pid, kind, (index * 17) % 101, (index * 23) % 101, (index * 29) % 101))
fields = ["resource", "danger", "civ", "fleet", "tech"]
ops = ["lt", "le", "gt", "ge", "eq"]
for _ in range(500):
    branch = rng.randrange(6)
    pid = rng.choice(ids)
    if branch == 0:
        stress.append("UPGRADE %s %s %d" % (
            pid, rng.choice(fields), rng.randint(1, 20)))
    elif branch == 1:
        stress.append("FILTER %s %s %d" % (
            rng.choice(fields), rng.choice(ops), rng.randint(0, 100)))
    elif branch == 2:
        stress.append("LEADERBOARD %s %d" % (
            rng.choice(fields), rng.randint(1, 8)))
    elif branch == 3:
        stress.append("REPORT")
    elif branch == 4:
        stress.append("ROLLBACK %d" % rng.randint(1, 5))
    else:
        if rng.random() < 0.5:
            stress.append("REMOVE %s" % pid)
        else:
            stress.append("REGISTER %s %s %d %d %d" % (
                pid, rng.choice(["rocky", "gas", "ice"]),
                rng.randint(0, 100), rng.randint(0, 100), rng.randint(0, 100)))
stress.extend(["REPORT", "EXIT"])
cases.append(emit("19_stress_scale", "stress", "582 deterministic commands mixing every stateful branch.",
                   stress, 5000))

churn = []
churn_ids = ["c%02d" % index for index in range(24)]
for index, pid in enumerate(churn_ids):
    churn.append("REGISTER %s %s %d %d %d" % (
        pid, ("rocky", "gas", "ice")[index % 3], 10 + index * 3,
        5 + index * 2, 15 + index * 2))
for cycle in range(6):
    for index in range(12):
        pid = churn_ids[(cycle * 7 + index) % len(churn_ids)]
        churn.append("UPGRADE %s resource 8" % pid)
        churn.append("FILTER score %s %d" % (
            ("ge", "lt")[index % 2], 300 + cycle * 20))
        churn.append("REMOVE %s" % pid)
        churn.append("REGISTER %s gas %d %d %d" % (
            pid, 30 + cycle * 5, 20 + index, 35 + cycle * 4))
        churn.append("ROLLBACK %d" % (1 + index % 3))
        churn.append("LEADERBOARD fleet %d" % (1 + cycle % 5))
churn.extend(["REPORT", "FILTER tech eq 1", "EXIT"])
cases.append(emit("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback/query cycles.",
                   churn, 5000))

cases.append(emit("21_func_sort_ties", "functional", "Multiple metric ties exercise id ordering and all-field ranking.",
                   ["REGISTER tie_a rocky 50 20 40", "REGISTER tie_b gas 50 20 40",
                    "REGISTER tie_c ice 50 20 40", "REGISTER high gas 90 10 80",
                    "LEADERBOARD resource 4", "LEADERBOARD score 4",
                    "LEADERBOARD fleet 4", "LEADERBOARD danger 4", "EXIT"]))
cases.append(emit("22_func_filter_boundaries", "functional", "Inclusive scan boundaries for each metric and score.",
                   ["REGISTER low rocky 0 0 0", "REGISTER mid gas 50 50 50",
                    "REGISTER high ice 100 100 100", "FILTER resource ge 0",
                    "FILTER resource le 100", "FILTER danger gt 99",
                    "FILTER civ le 50", "FILTER fleet eq 6", "FILTER tech ge 1",
                    "FILTER score gt 500", "EXIT"]))

manifest = {
    "schema_version": "2.0",
    "task_id": "p109_space_exploration_simulator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(cases))
