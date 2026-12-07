"""Deterministic generator for the Air Combat Squadron semantic test suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
RNG = random.Random(2026)

CLASSES = ["interceptor", "bomber", "stealth"]
FIELDS = ["atk", "def", "speed"]
QOPS = ["lt", "le", "eq", "ge", "gt", "ne"]
QFIELDS = ["atk", "def", "speed", "power", "missions", "kills", "damage"]

CASES = []


def add_case(cid, tag, description, lines):
    body = "\n".join(lines)
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
            "body": body,
        }
    )


def smoke_basic():
    add_case(
        "01_smoke_basic",
        "smoke",
        "Initialize, add one jet, rank, stats and state.",
        [
            "INIT alpha 1000 500",
            "ADD f1 interceptor 40 20 60 200",
            "RANK",
            "STATS",
            "STATE",
            "QUIT",
        ],
    )


def smoke_workflow():
    add_case(
        "02_smoke_workflow",
        "smoke",
        "Full create-upgrade-fight-undo workflow.",
        [
            "INIT bravo 1200 400",
            "ADD f1 interceptor 40 20 60 200",
            "ADD f2 bomber 55 30 25 250",
            "UPGRADE f1 atk 5",
            "MISSION f2 120 25 15",
            "RANK 2",
            "UNDO",
            "STATE",
            "QUIT",
        ],
    )


def func_add_roster():
    add_case(
        "03_func_add_roster",
        "functional",
        "Every aircraft class, duplicate ids and credit exhaustion on ADD.",
        [
            "INIT roster 900 300",
            "ADD i1 interceptor 50 10 80 120",
            "ADD b1 bomber 80 40 20 300",
            "ADD s1 stealth 30 10 95 250",
            "ADD i1 bomber 10 10 10 10",
            "ADD i2 interceptor 999 0 0 100",
            "ADD i3 interceptor 0 999 0 100",
            "ADD i4 interceptor 0 0 0 1",
            "ADD i5 interceptor 0 0 0 500",
            "STATE",
            "QUIT",
        ],
    )


def func_upgrade_caps():
    add_case(
        "04_func_upgrade_caps",
        "functional",
        "Field upgrades, per-field caps and upgrade pricing.",
        [
            "INIT up 2000 200",
            "ADD u1 interceptor 10 10 10 100",
            "UPGRADE u1 atk 20",
            "UPGRADE u1 def 20",
            "UPGRADE u1 speed 20",
            "UPGRADE u1 atk 20",
            "UPGRADE u1 nope 5",
            "UPGRADE ghost atk 5",
            "UPGRADE u1 atk 0",
            "UPGRADE u1 atk 21",
            "STATS",
            "QUIT",
        ],
    )


def func_mission_win():
    add_case(
        "05_func_mission_win",
        "functional",
        "Strong jet destroys a light enemy inside the round limit.",
        [
            "INIT strike 500 300",
            "ADD k1 interceptor 90 30 70 150",
            "MISSION k1 100 20 10",
            "MISSION k1 260 30 20",
            "MISSION k1 900 0 0",
            "MISSION nope 100 10 10",
            "STATE",
            "STATS",
            "QUIT",
        ],
    )


def func_mission_lose():
    add_case(
        "06_func_mission_lose",
        "functional",
        "Interceptors with weak hulls lose and still record damage.",
        [
            "INIT fallback 400 300",
            "ADD w1 interceptor 5 0 10 50",
            "ADD w2 bomber 20 60 15 80",
            "MISSION w1 800 100 90",
            "MISSION w2 950 100 100",
            "MISSION w2 400 40 5",
            "STATS",
            "STATE",
            "QUIT",
        ],
    )


def func_rank_ties():
    add_case(
        "07_func_rank_ties",
        "functional",
        "Ranking tie-breaks by power, then speed, then id.",
        [
            "INIT ties 3000 300",
            "ADD a1 interceptor 40 20 60 100",
            "ADD b1 bomber 45 15 40 100",
            "ADD c1 stealth 30 30 55 100",
            "ADD d1 bomber 40 10 30 100",
            "ADD d0 bomber 40 10 30 100",
            "RANK 5",
            "RANK 1",
            "RANK 50",
            "QUIT",
        ],
    )


def func_query_filters():
    add_case(
        "08_func_query_filters",
        "functional",
        "All comparison operators over stat and derived fields.",
        [
            "INIT scan 3000 300",
            "ADD q1 interceptor 40 20 60 100",
            "ADD q2 bomber 80 40 20 100",
            "ADD q3 stealth 30 10 95 100",
            "ADD q4 bomber 60 60 10 100",
            "ADD q5 interceptor 0 0 0 100",
            "QUERY atk ge 60",
            "QUERY speed lt 30",
            "QUERY def eq 60",
            "QUERY power gt 300",
            "QUERY power le 100",
            "QUERY missions ne 0",
            "QUERY kills eq 0",
            "QUERY damage gt 50",
            "QUERY atk ge 40",
            "QUERY speed ne 10",
            "QUIT",
        ],
    )


def func_undo_chain():
    add_case(
        "09_func_undo_chain",
        "functional",
        "Undo restores credits, roster and turn across a mutation chain.",
        [
            "INIT rewind 1000 500",
            "ADD r1 interceptor 40 20 60 100",
            "ADD r2 bomber 50 30 20 200",
            "UPGRADE r1 speed 10",
            "MISSION r2 200 40 20",
            "STATE",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATE",
            "ADD r3 stealth 20 20 90 50",
            "STATE",
            "QUIT",
        ],
    )


def func_cross_state():
    add_case(
        "10_func_cross_state",
        "functional",
        "Mission rewards fund later purchases while fuel drains.",
        [
            "INIT economy 150 60",
            "ADD e1 interceptor 60 20 50 100",
            "MISSION e1 150 30 10",
            "MISSION e1 150 30 10",
            "STATE",
            "ADD e2 bomber 40 40 20 90",
            "UPGRADE e2 def 5",
            "MISSION e2 60 10 5",
            "STATE",
            "MISSION e2 600 80 40",
            "STATS",
            "QUIT",
        ],
    )


def func_stats_aggregate():
    add_case(
        "11_func_stats_aggregate",
        "functional",
        "Mean, lower median, extremes and outlier detection.",
        [
            "INIT stats 4000 400",
            "ADD s1 interceptor 10 10 10 100",
            "ADD s2 interceptor 20 20 20 100",
            "ADD s3 bomber 30 30 30 100",
            "ADD s4 bomber 40 40 40 100",
            "ADD s5 stealth 60 60 60 100",
            "ADD s6 stealth 200 200 200 100",
            "ADD s7 interceptor 0 0 0 100",
            "STATS",
            "MISSION s6 300 10 10",
            "UPGRADE s1 atk 20",
            "STATS",
            "QUIT",
        ],
    )


def edge_empty():
    add_case(
        "12_edge_empty",
        "boundary",
        "Whitespace-only stdin exits cleanly with no output.",
        ["", "   ", "\t", "", ""],
    )


def edge_thresholds():
    add_case(
        "13_edge_thresholds",
        "boundary",
        "Exact equality boundaries for caps, credits, fuel and ranges.",
        [
            "INIT edge 2000 22",
            "ADD t1 interceptor 180 0 0 300",
            "UPGRADE t1 atk 20",
            "UPGRADE t1 atk 1",
            "MISSION t1 100 5 5",
            "MISSION t1 100 5 5",
            "INIT edge2 500 40",
            "ADD e1 bomber 200 200 200 1",
            "ADD e2 bomber 200 200 200 499",
            "ADD e3 bomber 200 200 200 500",
            "QUERY atk eq 200",
            "QUERY def ge 200",
            "STATS",
            "QUIT",
        ],
    )


def edge_zero_neg():
    add_case(
        "14_edge_zero_neg_extremes",
        "boundary",
        "Zero stats, negative query bounds and 24-round attrition caps.",
        [
            "INIT zero 500 500",
            "ADD z1 interceptor 0 0 0 1",
            "ADD z2 stealth 1 1 1 1",
            "QUERY atk lt 0",
            "QUERY power ge -100000",
            "MISSION z1 1000 100 100",
            "MISSION z2 1000 100 100",
            "STATE",
            "STATS",
            "QUIT",
        ],
    )


def edge_single_ties():
    add_case(
        "15_edge_single_and_ties",
        "boundary",
        "Single-plane roster with identical-power ties and RANK bounds.",
        [
            "INIT solo 700 60",
            "ADD one interceptor 25 25 25 100",
            "RANK 1",
            "RANK 50",
            "RANK 0",
            "RANK 51",
            "STATS",
            "ADD two bomber 25 25 25 100",
            "ADD three stealth 25 25 25 100",
            "RANK 3",
            "UNDO",
            "RANK 2",
            "QUIT",
        ],
    )


def cf_early_exits():
    add_case(
        "16_cf_early_exits",
        "control_flow",
        "Guard clauses reject bad input and the router keeps accepting commands.",
        [
            "ADD ghost interceptor 10 10 10 5",
            "MISSION ghost 10 10 10",
            "UNDO",
            "STATS",
            "RANK",
            "QUERY atk ge",
            "UPGRADE ghost atk 5",
            "INIT guards 800 100",
            "ADD g1 interceptor 20 10 10 50",
            "UPGRADE g1 atk 5",
            "UPGRADE g1 atk 100",
            "MISSION g1 100 10 10",
            "ADD g1 bomber 5 5 5 5",
            "ADD g2 bomber 5 5 5 5",
            "STATS",
            "QUIT",
        ],
    )


def cf_loop_break():
    add_case(
        "17_cf_loop_continue_break",
        "control_flow",
        "Loops stop on enemy death, 24-round cap, filters and rank truncation.",
        [
            "INIT loops 2400 300",
            "ADD l1 interceptor 100 0 10 100",
            "ADD l2 stealth 1 100 1 100",
            "ADD l3 bomber 200 0 0 100",
            "MISSION l1 3 100 0",
            "MISSION l1 1000 0 100",
            "MISSION l2 1000 1 0",
            "MISSION l3 10 100 100",
            "QUERY speed gt 5",
            "QUERY missions eq 2",
            "QUERY kills ge 1",
            "QUERY damage lt 0",
            "RANK 2",
            "MISSION l2 300 2 1",
            "STATS",
            "QUIT",
        ],
    )


def err_syntax():
    add_case(
        "18_err_syntax_args",
        "error_handling",
        "Malformed tokens, arity errors and unknown commands.",
        [
            "INIT",
            "INIT zz 12x 40",
            "ADD q1",
            "ADD q1 interceptor 10 10",
            "ADD q1 plane 10 10 10 10",
            "ADD q1 interceptor 1.5 10 10 10",
            "ADD q1 interceptor +10 10 10 10",
            "ADD q1 interceptor -5 10 10 10",
            "QUERY atk xx 10",
            "QUERY atk eq 1e3",
            "QUERY nope eq 10",
            "RANK x",
            "RANK -3",
            "STATE extra",
            "BOGUS a b",
            "",
            "init ok 100 100",
            "add f1 interceptor 10 10 10 10",
            "STATE",
            "QUIT",
        ],
    )


def err_recovery():
    add_case(
        "19_err_domain_recovery",
        "error_handling",
        "Domain errors followed by successful recovery commands.",
        [
            "INIT rec 100 20",
            "ADD p1 interceptor 10 10 10 90",
            "ADD p1 bomber 10 10 10 5",
            "ADD p2 bomber 10 10 10 11",
            "UPGRADE p1 atk 20",
            "UPGRADE p2 def 3",
            "MISSION p1 200 50 20",
            "MISSION p2 200 50 20",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATE",
            "ADD p3 stealth 20 20 20 10",
            "MISSION p1 40 10 5",
            "QUERY atk gt 0",
            "STATS",
            "QUIT",
        ],
    )


def stress_scale():
    lines = ["INIT stress 800000 400000"]
    ids = ["p%03d" % i for i in range(40)]
    for step in range(620):
        pick = RNG.randrange(100)
        pid = ids[RNG.randrange(len(ids))]
        if pick < 45:
            lines.append(
                "ADD %s %s %d %d %d %d"
                % (
                    pid,
                    RNG.choice(CLASSES),
                    RNG.randrange(0, 201),
                    RNG.randrange(0, 201),
                    RNG.randrange(0, 201),
                    RNG.randrange(1, 401),
                )
            )
        elif pick < 65:
            lines.append(
                "UPGRADE %s %s %d"
                % (pid, RNG.choice(FIELDS), RNG.randrange(1, 21))
            )
        elif pick < 85:
            lines.append(
                "MISSION %s %d %d %d"
                % (
                    pid,
                    RNG.randrange(1, 1001),
                    RNG.randrange(0, 101),
                    RNG.randrange(0, 101),
                )
            )
        elif pick < 92:
            lines.append("UNDO")
        elif pick < 97:
            lines.append(
                "QUERY %s %s %d"
                % (
                    RNG.choice(QFIELDS),
                    RNG.choice(QOPS),
                    RNG.randrange(-50, 800),
                )
            )
        else:
            lines.append("RANK %d" % RNG.randrange(1, 51))
    lines.append("STATS")
    lines.append("QUIT")
    add_case(
        "20_stress_scale",
        "stress",
        "620 deterministic mixed commands over a 40-jet roster.",
        lines,
    )


def stress_churn():
    lines = ["INIT churn 600000 300000"]
    ids = ["c%02d" % i for i in range(12)]
    for step in range(360):
        pid = ids[RNG.randrange(len(ids))]
        lines.append(
            "ADD %s %s %d %d %d %d"
            % (
                pid,
                RNG.choice(CLASSES),
                RNG.randrange(0, 201),
                RNG.randrange(0, 201),
                RNG.randrange(0, 201),
                RNG.randrange(1, 200),
            )
        )
        if step % 3 == 0:
            lines.append("UPGRADE %s speed %d" % (pid, RNG.randrange(1, 6)))
        if step % 4 == 0:
            lines.append("MISSION %s %d %d %d" % (pid, RNG.randrange(1, 400), RNG.randrange(0, 60), RNG.randrange(0, 60)))
        if step % 5 == 0:
            lines.append("UNDO")
            lines.append("UNDO")
        if step % 7 == 0:
            lines.append("QUERY %s %s %d" % (RNG.choice(QFIELDS), RNG.choice(QOPS), RNG.randrange(0, 400)))
            lines.append("RANK 5")
        if step % 11 == 0:
            lines.append("STATS")
    lines.append("STATE")
    lines.append("QUIT")
    add_case(
        "21_stress_adversarial_churn",
        "stress",
        "Interleaved add/upgrade/mission/undo/query churn with repeated ids.",
        lines,
    )


def build_manifest():
    entries = []
    for case in CASES:
        entries.append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": case["in_file"],
                "out_file": "cases/%s.out" % case["id"],
                "expected_exit_code": case["expected_exit_code"],
                "timeout_ms": case["timeout_ms"],
                "description": case["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p378_air_combat_squadron",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    return manifest


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    smoke_basic()
    smoke_workflow()
    func_add_roster()
    func_upgrade_caps()
    func_mission_win()
    func_mission_lose()
    func_rank_ties()
    func_query_filters()
    func_undo_chain()
    func_cross_state()
    func_stats_aggregate()
    edge_empty()
    edge_thresholds()
    edge_zero_neg()
    edge_single_ties()
    cf_early_exits()
    cf_loop_break()
    err_syntax()
    err_recovery()
    stress_scale()
    stress_churn()
    for case in CASES:
        path = os.path.join(BASE, case["in_file"])
        with open(path, "w", encoding="utf-8") as handle:
            text = case["body"]
            if len(text) > 0:
                text = text + "\n"
            handle.write(text)
    manifest = build_manifest()
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
