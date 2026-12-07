"""Deterministic generator for the Turbo Rally semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
SEED = 2026

SURFACES = ("tarmac", "gravel", "snow")
WEATHERS = ("dry", "wet", "storm")
TIRES = ("soft", "medium", "hard")


def build_cases(rng):
    """Return (id, tag, description, input text) tuples in suite order."""
    cases = []
    cases.append(("01_smoke_basic", "smoke",
                  "Stage setup, one vehicle and inspection.",
                  "INIT gravel wet 1200\n"
                  "ADD v1 RidgeRunner 320 1400 soft\n"
                  "QUERY v1\nSTATS\nQUIT\n"))
    cases.append(("02_smoke_workflow", "smoke",
                  "Two vehicles race a short snow stage.",
                  "INIT snow storm 600\n"
                  "ADD alpha SnowCat 410 1600 medium\n"
                  "ADD beta IceFox 280 1200 hard\n"
                  "RUN alpha 60 2\nSTATS\nRANK 2\nQUERY beta\nQUIT\n"))

    cases.append(("03_func_add_query", "functional",
                  "Garage creation and full vehicle description.",
                  "INIT tarmac dry 900\n"
                  "ADD rally_1 DustDevil 550 1800 soft\n"
                  "ADD rally_2 MudHawk 300 2100 hard\n"
                  "QUERY rally_1\nQUERY rally_2\nRANK\n"))
    cases.append(("04_func_run_finish", "functional",
                  "Multi-step run reaching the finish line.",
                  "INIT tarmac dry 500\n"
                  "ADD comet Comet 700 1500 soft\n"
                  "RUN comet 70 2\nRUN comet 65 3\n"
                  "QUERY comet\nSTATS\n"))
    cases.append(("05_func_rank_ties", "functional",
                  "Identical cars tie on time and break by identifier.",
                  "INIT gravel dry 700\n"
                  "ADD ccc Twin 400 1500 medium\n"
                  "ADD aaa Twin 400 1500 medium\n"
                  "ADD bbb Twin 400 1500 medium\n"
                  "RUN aaa 50 2\nRUN bbb 50 2\nRUN ccc 50 2\n"
                  "RANK 3\nSTATS\n"))
    cases.append(("06_func_undo_basic", "functional",
                  "Undo restores the garage after an add and a run.",
                  "INIT gravel wet 800\n"
                  "ADD ghost Phantom 380 1300 soft\n"
                  "RUN ghost 80 2\nUNDO 1\nQUERY ghost\n"
                  "UNDO 1\nQUERY ghost\nRANK\n"))
    cases.append(("07_func_undo_multi", "functional",
                  "Multi-step rollback across independent edits.",
                  "INIT snow dry 900\n"
                  "ADD n1 One 300 1500 medium\n"
                  "ADD n2 Two 330 1500 medium\n"
                  "ADD n3 Three 360 1500 medium\n"
                  "RUN n2 40 3\nDEL n1\nUNDO 3\nRANK\nSTATS\n"))
    cases.append(("08_func_del_cycle", "functional",
                  "Deletion, recreation and identifier reuse.",
                  "INIT tarmac wet 1000\n"
                  "ADD car A 450 1600 hard\n"
                  "DEL car\nRANK\n"
                  "ADD car B 500 1700 soft\n"
                  "QUERY car\nDEL car\nDEL car\nRANK\n"))
    cases.append(("09_func_stats_mixed", "functional",
                  "Statistics over finished and retired vehicles.",
                  "INIT snow storm 400\n"
                  "ADD fin1 Fast 800 1200 soft\n"
                  "RUN fin1 100 4\n"
                  "ADD ret1 Doomed 120 2400 hard\n"
                  "RUN ret1 100 4\nRUN ret1 100 4\n"
                  "STATS\nRANK 1\n"))
    cases.append(("10_func_init_reset", "functional",
                  "A new INIT clears the previous garage and history.",
                  "INIT gravel dry 600\n"
                  "ADD old Timer 360 1500 soft\n"
                  "RUN old 50 2\n"
                  "INIT snow wet 900\n"
                  "QUERY old\nRANK\nUNDO\nSTATS\n"
                  "ADD new Timer 360 1500 soft\nRUN new 45 3\nRANK\n"))

    cases.append(("11_edge_empty", "boundary",
                  "Empty and whitespace-only input produces no output.",
                  "\n   \n\t\n \n"))
    cases.append(("12_edge_thresholds", "boundary",
                  "Inclusive and exclusive bounds on every numeric field.",
                  "INIT tarmac dry 100\n"
                  "ADD t1 Edge 50 2500 hard\n"
                  "RUN t1 100 1\n"
                  "INIT gravel wet 99\n"
                  "INIT gravel wet 100001\n"
                  "ADD t2 Edge2 49 500 soft\n"
                  "ADD t3 Edge3 901 500 soft\n"
                  "ADD t4 Edge4 900 2501 soft\n"
                  "ADD t5 Edge5 900 500 soft\n"
                  "RUN t5 0 20\nRUN t5 -1 1\nRUN t5 101 1\n"
                  "RANK 48\nRANK 49\nSTATS\n"))
    cases.append(("13_edge_zero_neg_extremes", "boundary",
                  "Signed input extremes rejected or clamped.",
                  "INIT tarmac dry 100\n"
                  "ADD z1 Zero 100 1000 soft\n"
                  "RUN z1 0 1\n"
                  "RUN z1 -5 2\n"
                  "ADD z2 Neg -50 1000 soft\n"
                  "ADD z3 Neg 100 -500 soft\n"
                  "INIT tarmac dry -100\n"
                  "UNDO 0\nUNDO 99\n"
                  "QUERY z1\nSTATS\n"))
    cases.append(("14_edge_single_and_ties", "boundary",
                  "Single-entry reports and equal-key ordering.",
                  "INIT gravel storm 300\n"
                  "ADD solo Solo 300 1400 medium\n"
                  "RUN solo 55 1\nSTATS\nRANK 1\n"
                  "ADD solo2 Solo 300 1400 medium\n"
                  "QUERY solo2\nRANK\nSTATS\n"))

    cases.append(("15_cf_early_exits", "control_flow",
                  "Guard clauses, early QUIT and ignored trailing lines.",
                  "ADD before_stage Bad 100 1000 soft\n"
                  "RUN before_stage 10 1\n"
                  "QUERY missing\n"
                  "INIT gravel dry 600\n"
                  "ADD q1 Quick 500 1500 soft\n"
                  "QUIT\n"
                  "ADD q2 Never 500 1500 soft\n"
                  "STATS\n"))
    cases.append(("16_cf_loop_continue_break", "control_flow",
                  "Segmented loops that break on retirement.",
                  "INIT snow storm 800\n"
                  "ADD break1 Brittle 900 2600 hard\n"
                  "RUN break1 100 8\n"
                  "RUN break1 100 8\n"
                  "QUERY break1\n"
                  "ADD steady Steady 300 1400 medium\n"
                  "RUN steady 30 8\n"
                  "RUN steady 30 8\n"
                  "RANK\nSTATS\n"))

    cases.append(("17_err_syntax_args", "error_handling",
                  "Malformed arity, unknown keywords and bad integers.",
                  "INIT\nINIT tarmac dry\nINIT lava dry 500\n"
                  "INIT tarmac fog 500\nINIT tarmac dry 50x\n"
                  "INIT tarmac dry 500\n"
                  "ADD x\nADD x N 1 2 extra soft\n"
                  "ADD x N 100 1000 soft\n"
                  "ADD 123 N 100 1000 soft\n"
                  "ADD 123 N 100 1000 soft\n"
                  "ADD dup Dup 100 1000 soft\nADD dup Dup 100 1000 soft\n"
                  "RUN dup 1 2 3\nQUERY\nQUERY dup extra\n"
                  "RANK abc\nRANK 0\nRANK 1 2\nUNDO x\nSTATS 1\n"
                  "FROBNICATE a b\n"))
    cases.append(("18_err_domain_recovery", "error_handling",
                  "Domain errors followed by valid recovery commands.",
                  "INIT gravel wet 400\n"
                  "ADD r1 Racer 100 1000 soft\n"
                  "RUN r1 50 5\n"
                  "INIT gravel wet 400\n"
                  "ADD r1 Racer 100 1000 soft\n"
                  "RUN r1 50 5\n"
                  "RUN r1 50 5\n"
                  "UNDO 5\nQUERY r1\n"
                  "RUN r1 20 1\nRUN r1 20 1\n"
                  "DEL r1\nQUERY r1\n"
                  "ADD r2 Reborn 600 1600 medium\n"
                  "RUN r2 60 4\nSTATS\nRANK\n"))

    cases.append(("19_stress_scale", "stress",
                  "Six hundred deterministic mixed commands.",
                  stress_scale(rng)))
    cases.append(("20_stress_adversarial_churn", "stress",
                  "Interleaved add/run/delete/undo/query churn.",
                  stress_churn(rng)))
    cases.append(("21_func_capacity_guard", "functional",
                  "Garage capacity boundary at forty-eight vehicles.",
                  capacity_case()))
    cases.append(("22_func_status_timeline", "functional",
                  "Ready to racing to finished status transitions.",
                  "INIT tarmac dry 300\n"
                  "ADD step Step 500 1500 soft\n"
                  "QUERY step\nRUN step 50 1\nQUERY step\n"
                  "RUN step 50 1\nQUERY step\nRUN step 50 1\n"
                  "QUERY step\nRUN step 50 1\nSTATS\n"))
    return cases


def stress_scale(rng):
    lines = ["INIT gravel wet 2400"]
    garages = []
    for i in range(14):
        vid = "s%d" % i
        lines.append("ADD %s Car%d %d %d %s" % (
            vid, i, rng.randint(120, 820), rng.randint(900, 2300),
            rng.choice(TIRES)))
        garages.append(vid)
    count = 16
    while count < 600:
        op = rng.randint(0, 9)
        if op <= 3 and garages:
            vid = rng.choice(garages)
            lines.append("RUN %s %d %d" % (vid, rng.randint(0, 100), rng.randint(1, 6)))
        elif op == 4 and len(garages) < 44:
            vid = "s%d" % len(garages)
            lines.append("ADD %s Car%d %d %d %s" % (
                vid, len(garages), rng.randint(120, 820), rng.randint(900, 2300),
                rng.choice(TIRES)))
            garages.append(vid)
        elif op == 5 and garages:
            lines.append("QUERY " + rng.choice(garages))
        elif op == 6:
            lines.append("RANK %d" % rng.randint(1, 48))
        elif op == 7:
            lines.append("STATS")
        elif op == 8:
            lines.append("UNDO %d" % rng.randint(1, 3))
        else:
            lines.append("INIT %s %s %d" % (rng.choice(SURFACES),
                                            rng.choice(WEATHERS),
                                            rng.randint(200, 5000)))
        count += 1
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def stress_churn(rng):
    lines = ["INIT snow storm 1000"]
    live = []
    for step in range(260):
        op = rng.randint(0, 7)
        if op <= 2:
            vid = "c%d" % step
            lines.append("ADD %s Churn%d %d %d %s" % (
                vid, step, rng.randint(100, 850), rng.randint(800, 2400),
                rng.choice(TIRES)))
            live.append(vid)
        elif op == 3 and live:
            lines.append("RUN %s %d %d" % (rng.choice(live), rng.randint(0, 100),
                                           rng.randint(1, 4)))
        elif op == 4 and live:
            vid = rng.choice(live)
            lines.append("DEL " + vid)
            live.remove(vid)
        elif op == 5:
            lines.append("UNDO %d" % rng.randint(1, 2))
        elif op == 6 and live:
            lines.append("QUERY " + rng.choice(live))
        else:
            lines.append("STATS")
    lines.append("RANK 6")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def capacity_case():
    lines = ["INIT tarmac dry 500"]
    for i in range(50):
        lines.append("ADD cap%d Cap%d %d 1500 soft" % (i, i, 200 + i))
    lines.append("RANK 3")
    lines.append("STATS")
    return "\n".join(lines) + "\n"


def main():
    rng = random.Random(SEED)
    os.makedirs(CASES, exist_ok=True)
    cases = build_cases(rng)
    entries = []
    for cid, tag, desc, text in cases:
        name = cid + ".in"
        with open(os.path.join(CASES, name), "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + name,
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p044_turbo_rally",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(entries))


if __name__ == "__main__":
    main()
