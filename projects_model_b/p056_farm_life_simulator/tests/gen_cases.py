"""Deterministic case generator for the Farm Life Simulator CLI (seed 7777)."""

import json
import os
import random

TASK_ID = "p056_farm_life_simulator"
SEED = 7777
HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
CROPS = ["barley", "wheat", "corn", "pumpkin"]
ANIMALS = ["chicken", "goat", "cow"]
ITEMS = CROPS + ["egg", "milk", "goatmilk"]


def stress_scale():
    """600 deterministic mixed operations over a large farm."""
    rng = random.Random(SEED)
    lines = ["INIT cash=100000 plots=6 pens=6"]
    for _ in range(600):
        roll = rng.randint(0, 11)
        plot_id = rng.randint(1, 6)
        pen_id = rng.randint(1, 6)
        if roll < 3:
            lines.append("PLANT plot=%d crop=%s"
                         % (plot_id, rng.choice(CROPS)))
        elif roll < 5:
            lines.append("ADVANCE ticks=%d" % rng.randint(1, 6))
        elif roll < 7:
            lines.append("SELL item=%s qty=%d"
                         % (rng.choice(ITEMS), rng.randint(1, 40)))
        elif roll < 8:
            lines.append("FILTER kind=%s sort=%s limit=%d"
                         % (rng.choice(["crop", "animal"]),
                            rng.choice(["id", "name", "value"]),
                            rng.randint(0, 6)))
        elif roll < 9:
            lines.append("REPORT")
        elif roll < 10:
            lines.append("RAISE pen=%d animal=%s"
                         % (pen_id, rng.choice(ANIMALS)))
        elif roll < 11:
            lines.append("TEND pen=%d amount=%d"
                         % (pen_id, rng.randint(1, 20)))
        else:
            lines.append("ROLLBACK steps=%d" % rng.randint(1, 3))
    lines.append("EXIT")
    return lines


def stress_churn():
    """320 interleaved create / update / sell / rollback / query cycles."""
    rng = random.Random(SEED + 1)
    lines = ["INIT cash=20000 plots=5 pens=4"]
    for step in range(320):
        cycle = step % 8
        plot_id = rng.randint(1, 5)
        pen_id = rng.randint(1, 4)
        if cycle == 0:
            lines.append("PLANT plot=%d crop=%s" % (plot_id, rng.choice(CROPS)))
        elif cycle == 1:
            lines.append("RAISE pen=%d animal=%s" % (pen_id, rng.choice(ANIMALS)))
        elif cycle == 2:
            lines.append("TEND pen=%d amount=%d" % (pen_id, rng.randint(1, 12)))
        elif cycle == 3:
            lines.append("ADVANCE ticks=%d" % rng.randint(1, 4))
        elif cycle == 4:
            lines.append("SELL item=%s qty=%d"
                         % (rng.choice(ITEMS), rng.randint(1, 25)))
            lines.append("PLANT plot=9 crop=wheat")
        elif cycle == 5:
            lines.append("FILTER kind=%s sort=%s min=%d"
                         % (rng.choice(["crop", "animal"]),
                            rng.choice(["id", "name", "value"]),
                            rng.randint(0, 3)))
        elif cycle == 6:
            lines.append("ROLLBACK steps=%d" % rng.randint(1, 2))
            lines.append("ADVANCE ticks=1")
        else:
            lines.append("REPORT")
            lines.append("BOGUS key=value")
    lines.append("EXIT")
    return lines


def build_cases():
    """Assemble the 20 spec cases in tag order."""
    cases = []
    cases.append(("01_smoke_basic", "smoke", "init, plant, advance, report, exit",
                  ["INIT cash=1000 plots=3 pens=2",
                   "PLANT plot=1 crop=wheat",
                   "PLANT plot=2 crop=barley",
                   "RAISE pen=1 animal=chicken",
                   "TEND pen=1 amount=4",
                   "ADVANCE ticks=2",
                   "REPORT",
                   "EXIT"]))
    cases.append(("02_smoke_workflow", "smoke", "full farm loop with a sale",
                  ["INIT cash=800 plots=2 pens=1",
                   "PLANT plot=1 crop=barley",
                   "RAISE pen=1 animal=chicken",
                   "TEND pen=1 amount=6",
                   "ADVANCE ticks=6",
                   "SELL item=barley qty=6",
                   "SELL item=egg qty=5",
                   "REPORT",
                   "EXIT"]))
    cases.append(("03_func_init_plant", "functional", "plant guards and plot capacity",
                  ["INIT cash=500 plots=2 pens=1",
                   "PLANT plot=1 crop=wheat",
                   "PLANT plot=2 crop=barley",
                   "PLANT plot=2 crop=corn",
                   "PLANT plot=3 crop=corn",
                   "PLANT plot=1 crop=rice",
                   "PLANT crop=corn",
                   "REPORT",
                   "EXIT"]))
    cases.append(("04_func_raise_tend", "functional", "livestock purchase and feeding guards",
                  ["INIT cash=2000 plots=3 pens=3",
                   "RAISE pen=1 animal=chicken",
                   "RAISE pen=2 animal=cow",
                   "RAISE pen=1 animal=goat",
                   "RAISE pen=4 animal=cow",
                   "RAISE pen=3 animal=horse",
                   "TEND pen=1 amount=20",
                   "TEND pen=2 amount=5",
                   "TEND pen=3 amount=5",
                   "ADVANCE ticks=6",
                   "REPORT"]))
    cases.append(("05_func_growth_seasons", "functional", "growth across season boundaries",
                  ["INIT cash=1200 plots=4 pens=1",
                   "PLANT plot=1 crop=barley",
                   "PLANT plot=2 crop=wheat",
                   "PLANT plot=3 crop=corn",
                   "PLANT plot=4 crop=pumpkin",
                   "ADVANCE ticks=10",
                   "ADVANCE ticks=10",
                   "ADVANCE ticks=10",
                   "ADVANCE ticks=10",
                   "REPORT"]))
    cases.append(("06_func_market_sell", "functional", "price shifts with season and weather",
                  ["INIT cash=900 plots=3 pens=1",
                   "PLANT plot=1 crop=wheat",
                   "PLANT plot=2 crop=corn",
                   "ADVANCE ticks=10",
                   "SELL item=wheat qty=5",
                   "SELL item=corn qty=8",
                   "ADVANCE ticks=4",
                   "SELL item=wheat qty=5",
                   "ADVANCE ticks=8",
                   "SELL item=corn qty=8",
                   "REPORT"]))
    cases.append(("07_func_filter_sort", "functional", "filter predicates and every sort mode",
                  ["INIT cash=1500 plots=5 pens=3",
                   "PLANT plot=1 crop=wheat",
                   "PLANT plot=2 crop=corn",
                   "PLANT plot=3 crop=barley",
                   "PLANT plot=5 crop=pumpkin",
                   "RAISE pen=1 animal=chicken",
                   "RAISE pen=2 animal=cow",
                   "ADVANCE ticks=4",
                   "FILTER kind=crop sort=id",
                   "FILTER kind=crop sort=name",
                   "FILTER kind=crop sort=value",
                   "FILTER kind=crop sort=value min=2 limit=2",
                   "FILTER kind=animal sort=value",
                   "FILTER kind=animal sort=name limit=1"]))
    cases.append(("08_func_report_metrics", "functional", "report rollups over mixed state",
                  ["INIT cash=2500 plots=4 pens=3",
                   "PLANT plot=1 crop=barley",
                   "PLANT plot=2 crop=wheat",
                   "PLANT plot=3 crop=corn",
                   "RAISE pen=1 animal=cow",
                   "RAISE pen=2 animal=goat",
                   "TEND pen=1 amount=12",
                   "ADVANCE ticks=5",
                   "REPORT",
                   "SELL item=barley qty=6",
                   "REPORT",
                   "TEND pen=2 amount=9",
                   "ADVANCE ticks=7",
                   "REPORT"]))
    cases.append(("09_func_rollback_chain", "functional", "nested rollback chains and replay",
                  ["INIT cash=3000 plots=3 pens=2",
                   "PLANT plot=1 crop=wheat",
                   "PLANT plot=2 crop=corn",
                   "RAISE pen=1 animal=goat",
                   "TEND pen=1 amount=8",
                   "ADVANCE ticks=3",
                   "ROLLBACK steps=2",
                   "REPORT",
                   "PLANT plot=3 crop=pumpkin",
                   "ADVANCE ticks=4",
                   "ROLLBACK steps=1",
                   "ROLLBACK steps=3",
                   "SELL item=wheat qty=4",
                   "REPORT"]))
    cases.append(("10_func_cross_state", "functional", "cross-command state interaction",
                  ["INIT cash=4000 plots=4 pens=4",
                   "PLANT plot=1 crop=barley",
                   "RAISE pen=1 animal=chicken",
                   "TEND pen=1 amount=5",
                   "ADVANCE ticks=3",
                   "SELL item=barley qty=6",
                   "PLANT plot=1 crop=pumpkin",
                   "RAISE pen=2 animal=cow",
                   "TEND pen=2 amount=4",
                   "ADVANCE ticks=5",
                   "FILTER kind=animal sort=value",
                   "REPORT",
                   "ROLLBACK steps=1",
                   "REPORT"]))
    cases.append(("11_edge_empty", "boundary", "empty farm queries and zero-tick report",
                  ["INIT cash=0 plots=1 pens=1",
                   "",
                   "REPORT",
                   "FILTER kind=crop",
                   "FILTER kind=animal",
                   "TEND pen=1 amount=1",
                   "SELL item=wheat qty=1",
                   "ROLLBACK steps=1",
                   "EXIT"]))
    cases.append(("12_edge_thresholds", "boundary", "exact bound sweeps for every ranged argument",
                  ["INIT cash=100000 plots=6 pens=6",
                   "PLANT plot=1 crop=barley",
                   "ADVANCE ticks=1",
                   "ADVANCE ticks=0",
                   "ADVANCE ticks=60",
                   "ADVANCE ticks=61",
                   "PLANT plot=6 crop=pumpkin",
                   "PLANT plot=7 crop=pumpkin",
                   "TEND pen=1 amount=1",
                   "TEND pen=1 amount=50",
                   "TEND pen=1 amount=51",
                   "FILTER kind=crop limit=50",
                   "FILTER kind=crop limit=51",
                   "SELL item=barley qty=1",
                   "SELL item=barley qty=999",
                   "ROLLBACK steps=1",
                   "ROLLBACK steps=64"]))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "zero and negative numeric rejection",
                  ["INIT cash=0 plots=1 pens=1",
                   "INIT cash=-5 plots=1 pens=1",
                   "INIT cash=100000 plots=1 pens=1",
                   "PLANT plot=0 crop=wheat",
                   "PLANT plot=-1 crop=wheat",
                   "PLANT plot=1 crop=wheat",
                   "SELL item=wheat qty=0",
                   "SELL item=wheat qty=-3",
                   "FILTER kind=crop min=-1",
                   "FILTER kind=crop min=0",
                   "REPORT"]))
    cases.append(("14_edge_single_and_ties", "boundary", "single entity and identical-value ties",
                  ["INIT cash=1000 plots=2 pens=2",
                   "PLANT plot=1 crop=barley",
                   "PLANT plot=2 crop=barley",
                   "RAISE pen=1 animal=chicken",
                   "RAISE pen=2 animal=chicken",
                   "ADVANCE ticks=2",
                   "FILTER kind=crop sort=value",
                   "FILTER kind=animal sort=name",
                   "FILTER kind=animal sort=id limit=1",
                   "REPORT"]))
    cases.append(("15_cf_early_exits", "control_flow", "EXIT and QUIT short-circuit the loop",
                  ["INIT cash=600 plots=2 pens=1",
                   "PLANT plot=1 crop=wheat",
                   "REPORT",
                   "EXIT",
                   "PLANT plot=2 crop=corn",
                   "REPORT"]))
    cases.append(("16_cf_loop_continue_break", "control_flow", "guard clauses and continue paths",
                  ["INIT plots=2 pens=2",
                   "PLANT plot=1 crop=wheat",
                   "PLANT plot=2 crop=barley",
                   "BADTOKEN",
                   "ADVANCE ticks=3",
                   "FILTER kind=crop min=99",
                   "FILTER kind=animal sort=value",
                   "REPORT",
                   "QUIT"]))
    cases.append(("17_err_syntax_args", "error_handling", "syntax and argument failures then recovery",
                  ["INIT cash=500 plots=2 pens=2",
                   "PLANT",
                   "PLANT plot=abc crop=wheat",
                   "PLANT plot=1",
                   "PLANT plot=1 crop=wheat extra=1=2",
                   "PLANT plot=1 crop=wheat crop=corn",
                   "RAISE pen=1 animal=chicken",
                   "ADVANCE ticks=xyz",
                   "SELL item=wheat",
                   "FILTER kind=soil",
                   "FILTER kind=crop sort=price",
                   "REPORT",
                   "EXIT"]))
    cases.append(("18_err_domain_recovery", "error_handling", "domain rejections followed by valid work",
                  ["INIT cash=300 plots=2 pens=2",
                   "PLANT plot=1 crop=pumpkin",
                   "PLANT plot=1 crop=corn",
                   "PLANT plot=2 crop=corn",
                   "SELL item=milk qty=2",
                   "ADVANCE ticks=2",
                   "RAISE pen=1 animal=cow",
                   "TEND pen=1 amount=4",
                   "ADVANCE ticks=5",
                   "SELL item=milk qty=5",
                   "ROLLBACK steps=9",
                   "REPORT"]))
    cases.append(("19_stress_scale", "stress", "600 deterministic mixed commands",
                  stress_scale()))
    cases.append(("20_stress_adversarial_churn", "stress", "320 interleaved churn cycles",
                  stress_churn()))
    return cases


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    built = build_cases()
    entries = []
    for case_id, tag, description, lines in built:
        path = os.path.join(CASES_DIR, case_id + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {"schema_version": "2.0", "task_id": TASK_ID,
                "default_timeout_ms": 2000, "float_tol": None, "cases": entries}
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
