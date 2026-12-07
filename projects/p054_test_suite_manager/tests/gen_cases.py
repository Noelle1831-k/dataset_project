"""Deterministic generator for the 22 semantic-preservation cases of p054."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p054_test_suite_manager"
SEED = 2026

CASES = []


def entry(name, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    CASES.append({"id": name, "tag": tag, "description": description, "body": text})


def func_crud():
    entry(
        "03_func_crud_lifecycle",
        "functional",
        "create, update, delete and query one suite across the full CRUD lifecycle",
        [
            "SUITE core 5000",
            "CASE c_alpha core 4 250",
            "CASE c_beta core 2 900",
            "CASE c_gamma core 4 100",
            "QUERY core",
            "UPDATE c_beta 5 400",
            "QUERY core",
            "STATS",
            "DEL c_alpha",
            "QUERY core",
            "STATS",
        ],
    )


def func_ranking_ties():
    entry(
        "04_func_ranking_ties",
        "functional",
        "score ordering plus duration and identifier tie breakers",
        [
            "SUITE t 900",
            "CASE zeta t 3 500",
            "CASE alpha t 3 500",
            "CASE mid t 3 200",
            "CASE heavy t 5 100000",
            "CASE tiny t 1 1",
            "RANK 10",
            "RANK 2",
            "QUERY t",
        ],
    )


def func_schedule():
    entry(
        "05_func_schedule_packing",
        "functional",
        "greedy capacity packing with exact fits and skipped candidates",
        [
            "SUITE pack 1000",
            "CASE p1 pack 5 300",
            "CASE p2 pack 4 300",
            "CASE p3 pack 3 400",
            "CASE p4 pack 2 150",
            "CASE p5 pack 1 50",
            "SCHEDULE pack 600",
            "SCHEDULE pack 750",
            "SCHEDULE pack 0",
            "SCHEDULE pack 1000",
            "SCHEDULE pack 1000000",
        ],
    )


def func_undo():
    entry(
        "06_func_undo_chain",
        "functional",
        "five recorded transitions replayed backwards by successive UNDO calls",
        [
            "SUITE u 800",
            "CASE u1 u 2 100",
            "CASE u2 u 2 100",
            "UPDATE u1 4 120",
            "DEL u2",
            "QUERY u",
            "UNDO",
            "UNDO",
            "UNDO",
            "QUERY u",
            "UNDO",
            "QUERY u",
            "UNDO",
            "STATS",
        ],
    )


def func_multi_suite():
    entry(
        "07_func_multi_suite",
        "functional",
        "two suites share the store, over-budget detection is per suite",
        [
            "SUITE fast 500",
            "SUITE slow 5000",
            "CASE f1 fast 5 200",
            "CASE f2 fast 4 350",
            "CASE s1 slow 3 1200",
            "CASE s2 slow 2 700",
            "CASE s3 slow 1 3100",
            "QUERY fast",
            "QUERY slow",
            "STATS",
            "UPDATE f2 4 100",
            "STATS",
        ],
    )


def func_update_effect():
    entry(
        "08_func_update_effect",
        "functional",
        "an update reshuffles both the ranking and the greedy schedule",
        [
            "SUITE m 1000",
            "CASE a m 1 100",
            "CASE b m 2 100",
            "CASE c m 3 100",
            "RANK 3",
            "SCHEDULE m 250",
            "UPDATE a 5 400",
            "RANK 3",
            "SCHEDULE m 250",
            "UPDATE a 5 400",
            "UPDATE b 5 400",
            "RANK 3",
            "SCHEDULE m 500",
        ],
    )


def func_delete_restore():
    entry(
        "09_func_delete_restore",
        "functional",
        "deleted cases disappear from queries and return after UNDO",
        [
            "SUITE d 3000",
            "CASE k1 d 3 300",
            "CASE k2 d 2 200",
            "CASE k3 d 5 500",
            "RANK 5",
            "DEL k2",
            "DEL k3",
            "QUERY d",
            "STATS",
            "UNDO",
            "UNDO",
            "QUERY d",
            "STATS",
        ],
    )


def func_score_extremes():
    entry(
        "10_func_boundary_scores",
        "functional",
        "extreme legal priorities and durations keep scores non-negative",
        [
            "SUITE x 400000",
            "CASE lo x 1 100000",
            "CASE hi x 5 1",
            "CASE mid x 3 50000",
            "RANK 3",
            "QUERY x",
            "STATS",
            "UPDATE lo 5 100000",
            "RANK 3",
            "STATS",
        ],
    )


def edge_empty():
    entry(
        "11_edge_empty",
        "boundary",
        "blank and whitespace-only input yields no output and exit code 0",
        ["", "   ", "\t\t", "   \t  "],
    )


def edge_thresholds():
    entry(
        "12_edge_thresholds",
        "boundary",
        "priority, duration, budget, capacity and k swept across their exact limits",
        [
            "SUITE lim 0",
            "SUITE lim2 1000000",
            "CASE p0 lim 0 100",
            "CASE p6 lim 6 100",
            "CASE d0 lim 1 0",
            "CASE dmax lim 1 100000",
            "CASE dover lim 1 100001",
            "CASE ok lim 5 1",
            "QUERY lim",
            "STATS",
            "SCHEDULE lim 0",
            "SCHEDULE lim 1",
            "SCHEDULE lim 100000",
            "SCHEDULE lim 1000001",
            "RANK 0",
            "RANK 1",
            "RANK 50",
            "RANK 51",
            "SUITE lim3 1000001",
        ],
    )


def edge_zero_neg():
    entry(
        "13_edge_zero_neg_extremes",
        "boundary",
        "signed probes, redundant zeros and huge magnitudes must be rejected cleanly",
        [
            "SUITE z 0",
            "CASE z1 z 1 1",
            "CASE neg z -1 100",
            "CASE plus z +3 100",
            "CASE pad z 03 100",
            "CASE huge z 3 999999999999",
            "SUITE big 007",
            "SUITE over -5",
            "QUERY z",
            "STATS",
            "SCHEDULE z 0",
            "UPDATE z1 5 999999999",
            "UPDATE z1 5 2",
            "UNDO",
            "STATS",
        ],
    )


def edge_single_ties():
    entry(
        "14_edge_single_and_ties",
        "boundary",
        "one case, perfect score ties that fall back to identifier order",
        [
            "SUITE solo 100",
            "CASE only solo 3 50",
            "RANK 50",
            "QUERY solo",
            "STATS",
            "CASE b solo 2 40",
            "CASE a solo 2 40",
            "CASE c solo 2 40",
            "CASE d solo 2 41",
            "QUERY solo",
            "RANK 3",
        ],
    )


def cf_early_exits():
    entry(
        "15_cf_early_exits",
        "control_flow",
        "guard clauses and arity checks abort early while state stays intact",
        [
            "SUITE guard 900",
            "CASE g1 guard 4 200 extra",
            "CASE g1 guard 4",
            "CASE g1 guard 4 200",
            "UPDATE g1 4",
            "UPDATE g1 4 250",
            "QUERY",
            "QUERY guard extra",
            "QUERY guard",
            "DEL",
            "DEL g1",
            "UNDO",
            "QUERY guard",
            "RANK",
            "RANK 2",
            "STATS trailing",
        ],
    )


def cf_loop_continue_break():
    entry(
        "16_cf_loop_continue_break",
        "control_flow",
        "invalid inserts are skipped by the loop while later valid ones still apply",
        [
            "SUITE loop 2000",
            "CASE l1 loop 5 100",
            "CASE l2 loop 0 100",
            "CASE l3 loop 5 100",
            "CASE l1 loop 1 1",
            "CASE l4 loop 3 0",
            "CASE l5 loop 3 700",
            "CASE l6 loop 2 250",
            "CASE l7 loop 1 50",
            "QUERY loop",
            "SCHEDULE loop 800",
            "UPDATE l5 1 700",
            "SCHEDULE loop 800",
            "QUIT",
            "CASE never loop 5 10",
            "STATS",
        ],
    )


def err_syntax():
    entry(
        "17_err_syntax_args",
        "error_handling",
        "unknown verbs, malformed ids and bad integer syntax report ERR then recover",
        [
            "NOPE 1 2",
            "",
            "suite lower 100",
            "CASE bad$id lower 1 10",
            "CASE ok_id lower 1 10",
            "CASE a_b_c_d_e_f_g_h_i_j_k_l_m_n_o_p lower 1 10",
            "CASE x_y_z lower 0x10 10",
            "CASE x2 lower 1 1e3",
            "CASE x3 lower one 10",
            "UPDATE ok_id 2 20",
            "QUERY lower",
            "STATS",
        ],
    )


def err_domain():
    entry(
        "18_err_domain_recovery",
        "error_handling",
        "missing ids and range violations are followed by valid recovery commands",
        [
            "CASE ghost nosuch 1 10",
            "QUERY nosuch",
            "SCHEDULE nosuch 100",
            "DEL nosuch",
            "UPDATE nosuch 1 10",
            "SUITE real 1000",
            "CASE r1 real 6 10",
            "CASE r2 real 1 100001",
            "CASE r2 real 4 100",
            "CASE r3 real 5 200",
            "QUERY real",
            "STATS",
            "UNDO",
            "UNDO",
            "QUERY real",
            "STATS",
            "SUITE real 2000",
            "RANK 5",
        ],
    )


def func_batch_churn():
    entry(
        "21_func_batch_churn",
        "functional",
        "batch of creations followed by a burst of undos and one final report",
        [
            "SUITE batch 10000",
            "CASE b01 batch 1 10",
            "CASE b02 batch 2 20",
            "CASE b03 batch 3 30",
            "CASE b04 batch 4 40",
            "CASE b05 batch 5 50",
            "RANK 2",
            "UNDO",
            "UNDO",
            "UNDO",
            "QUERY batch",
            "UNDO",
            "UNDO",
            "QUERY batch",
            "UNDO",
            "STATS",
        ],
    )


def edge_limits():
    entry(
        "22_edge_limits",
        "boundary",
        "duplicate identifiers, empty ids and unknown suites are all rejected",
        [
            "SUITE dup 100",
            "SUITE dup 200",
            "CASE k dup 1 10",
            "CASE k dup 2 20",
            "CASE '' dup 1 10",
            "CASE k2 dup 1 10",
            "CASE k2 wrong 1 10",
            "QUERY dup",
            "SCHEDULE dup 10",
            "SCHEDULE dup 9",
            "STATS",
        ],
    )


def stress_scale(rng):
    lines = []
    for s in range(4):
        lines.append("SUITE s%d %d" % (s, 2000 + s * 700))
    next_id = 0
    for _ in range(520):
        roll = rng.randrange(100)
        if roll < 40:
            lines.append(
                "CASE c%03d s%d %d %d"
                % (next_id, rng.randrange(4), rng.randint(1, 5), rng.randint(1, 900))
            )
            next_id += 1
        elif roll < 55:
            lines.append(
                "UPDATE c%03d %d %d"
                % (rng.randrange(max(1, next_id)), rng.randint(1, 5), rng.randint(1, 900))
            )
        elif roll < 64:
            lines.append("DEL c%03d" % rng.randrange(max(1, next_id)))
        elif roll < 72:
            lines.append("UNDO")
        elif roll < 82:
            lines.append("QUERY s%d" % rng.randrange(4))
        elif roll < 90:
            lines.append(
                "SCHEDULE s%d %d" % (rng.randrange(4), rng.choice([0, 300, 1000, 2500, 5000]))
            )
        elif roll < 97:
            lines.append("RANK %d" % rng.randint(1, 20))
        else:
            lines.append("STATS")
    entry("19_stress_scale", "stress", "534 deterministic commands across four suites", lines)


def stress_churn(rng):
    lines = ["SUITE churn 4000", "SUITE churn2 900"]
    live = []
    next_id = 0
    for step in range(430):
        roll = rng.randrange(100)
        if roll < 34 or len(live) == 0:
            cid = "x%02d" % next_id
            next_id += 1
            lines.append(
                "CASE %s %s %d %d"
                % (
                    cid,
                    rng.choice(["churn", "churn", "churn2"]),
                    rng.randint(1, 5),
                    rng.randint(1, 700),
                )
            )
            live.append(cid)
        elif roll < 50:
            lines.append("UPDATE %s %d %d" % (rng.choice(live), rng.randint(1, 5), rng.randint(1, 700)))
        elif roll < 62:
            victim = live.pop(rng.randrange(len(live)))
            lines.append("DEL " + victim)
        elif roll < 72:
            lines.append("UNDO")
            live.append("x%02d" % next_id)
            next_id += 1
        elif roll < 84:
            lines.append("QUERY " + rng.choice(["churn", "churn2"]))
        elif roll < 92:
            lines.append("SCHEDULE churn %d" % rng.choice([250, 900, 2000, 4000]))
        else:
            lines.append("RANK %d" % rng.randint(1, 12))
    lines.append("STATS")
    entry("20_stress_adversarial_churn", "stress", "interleaved add/update/del/undo/query churn", lines)


def build_all():
    func_crud()
    func_ranking_ties()
    func_schedule()
    func_undo()
    func_multi_suite()
    func_update_effect()
    func_delete_restore()
    func_score_extremes()
    func_batch_churn()
    edge_empty()
    edge_thresholds()
    edge_zero_neg()
    edge_single_ties()
    edge_limits()
    cf_early_exits()
    cf_loop_continue_break()
    err_syntax()
    err_domain()
    rng = random.Random(SEED)
    stress_scale(rng)
    stress_churn(rng)


def smoke_cases():
    entry(
        "01_smoke_basic",
        "smoke",
        "single suite, one case, one query and one stats line",
        ["SUITE main 1000", "CASE c1 main 3 120", "QUERY main", "STATS"],
    )
    entry(
        "02_smoke_workflow",
        "smoke",
        "create, rank, schedule and undo in one short workflow",
        ["SUITE w 400", "CASE w1 w 5 100", "CASE w2 w 2 300", "RANK 2", "SCHEDULE w 350", "UNDO"],
    )


def main():
    smoke_cases()
    build_all()
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for item in CASES:
        in_name = item["id"] + ".in"
        out_name = item["id"] + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(item["body"])
        manifest_cases.append(
            {
                "id": item["id"],
                "tag": item["tag"],
                "in_file": "cases/" + in_name,
                "out_file": "cases/" + out_name,
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": item["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
