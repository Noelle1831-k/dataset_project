"""Deterministic case generator for Calculator+ (p436_calculator)."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")


def j(lines):
    return "\n".join(lines) + "\n"


def stress_scale(rng):
    lines = []
    names = ["alpha", "beta", "gamma", "delta", "eps", "zeta", "eta", "theta"]
    for i in range(620):
        pick = i % 10
        name = names[rng.randrange(0, len(names))]
        val = rng.randint(-500000, 500000)
        if pick == 0:
            lines.append("SET " + name + " " + str(val))
        elif pick == 1:
            lines.append("CALC " + name + " ADD " + str(val) + " " + str(rng.randint(-9000, 9000)))
        elif pick == 2:
            lines.append("CALC " + name + " MUL " + str(rng.randint(-900, 900)) + " " + str(rng.randint(0, 40)))
        elif pick == 3:
            lines.append("DEL " + names[rng.randrange(0, len(names))])
        elif pick == 4:
            lines.append("UNDO")
        elif pick == 5:
            lines.append("STATS " + str(rng.randint(0, 5)))
        elif pick == 6:
            lines.append("HIST " + str(rng.randint(0, 6)))
        elif pick == 7:
            lines.append("CONV " + name + " " + rng.choice(["km", "m", "cm", "mm"]) + " " + rng.choice(["m", "cm", "mm", "km"]) + " " + str(rng.randint(-999, 999)))
        elif pick == 8:
            lines.append("CALC " + name + " " + rng.choice(["DIV", "MOD", "PCT", "SUB", "POW"]) + " " + str(rng.randint(-99, 99)) + " " + str(rng.randint(-12, 12)))
        else:
            lines.append("SET " + name + " " + str(rng.randint(-1000, 1000)))
    lines.append("STATS 8")
    lines.append("HIST 10")
    return j(lines)


def stress_churn(rng):
    lines = []
    tags = ["x", "y", "z"]
    for i in range(430):
        name = rng.choice(tags) + str(rng.randint(0, 5))
        action = rng.randint(0, 5)
        if action == 0:
            lines.append("SET " + name + " " + str(rng.randint(-12000, 12000)))
        elif action == 1:
            lines.append("CALC " + name + " " + rng.choice(["ADD", "SUB", "MUL", "DIV", "MOD", "PCT"]) + " " + name + " " + str(rng.randint(1, 30)))
        elif action == 2:
            lines.append("DEL " + name)
        elif action == 3:
            lines.append("UNDO")
        elif action == 4:
            lines.append("HIST " + str(rng.randint(0, 4)))
        else:
            lines.append("STATS " + str(rng.randint(0, 4)))
    lines.append("UNDO")
    lines.append("STATS")
    return j(lines)


def build():
    rng = random.Random(2026)
    cases = []

    def add(cid, tag, desc, body):
        cases.append({"id": cid, "tag": tag, "description": desc, "body": body})

    add("01_smoke_basic", "smoke", "define two variables, one calc, one conversion",
        j(["SET price 250", "SET qty 4", "CALC total MUL price qty",
           "CONV dist m cm 3", "STATS", "QUIT"]))
    add("02_smoke_workflow", "smoke", "workflow with history and undo",
        j(["SET a 12", "SET b 5", "CALC c ADD a b", "HIST",
           "UNDO", "STATS 2", "HIST 2", "QUIT"]))

    add("03_func_set_del", "functional", "create, overwrite and delete variables",
        j(["SET a 7", "SET a 9", "SET b -3", "DEL b", "SET b 11", "DEL a",
           "DEL b", "STATS", "HIST 3"]))
    add("04_func_calc_ops", "functional", "every arithmetic operator",
        j(["SET a 18", "SET b 7", "CALC r1 ADD a b", "CALC r2 SUB a b",
           "CALC r3 MUL a b", "CALC r4 DIV a b", "CALC r5 MOD a b",
           "CALC r6 POW 3 4", "CALC r7 PCT 15 b", "STATS 7",
           "CALC r8 DIV b a", "CALC r9 MOD b a"]))
    add("05_func_conv_units", "functional", "length, mass and time conversions",
        j(["CONV a1 km m 5", "CONV a2 in cm 12", "CONV a3 ft mm 3",
           "CONV a4 lb kg 2", "CONV a5 h min 2", "CONV a6 s ms 7",
           "CONV a7 oz g 4", "STATS 3"]))
    add("06_func_history_log", "functional", "history windows and details",
        j(["SET k 1", "CALC k MUL k 6", "SET m 3", "CONV n m mm 2",
           "HIST", "HIST 4", "HIST 1", "UNDO", "HIST 2"]))
    add("07_func_undo_rollback", "functional", "undo restores values and deletions",
        j(["SET a 5", "SET b 8", "DEL a", "CALC c ADD b 4",
           "UNDO", "STATS", "UNDO", "STATS", "UNDO", "STATS", "UNDO", "STATS"]))
    add("08_func_stats_aggregate", "functional", "mean and median for odd and even sizes",
        j(["SET a 3", "SET b 8", "SET c -2", "STATS",
           "SET d 15", "STATS", "SET e 4", "STATS",
           "STATS 5", "DEL c", "STATS"]))
    add("09_func_rank_ties", "functional", "tie-breaking by name and negative values",
        j(["SET aa 10", "SET ab 10", "SET ba -5", "SET bb -5",
           "SET cc 0", "STATS 5", "STATS 2", "SET aa 20", "STATS 3"]))
    add("10_func_cross_state", "functional", "results feed later expressions and conversions",
        j(["SET base 40", "CALC step1 ADD base 2", "CALC step2 MUL step1 3",
           "CALC step3 DIV step2 base", "CONV out m cm step3",
           "CALC base MOD base step3", "STATS 3", "HIST 3"]))
    add("11_func_pow_pct_matrix", "functional", "power and percentage matrix",
        j(["CALC p1 POW 2 0", "CALC p2 POW 2 10", "CALC p3 POW -2 9",
           "CALC p4 POW 10 9", "CALC p5 PCT 250 40", "CALC p6 PCT -250 40",
           "CALC p7 PCT 7 0", "CALC p8 PCT 1000000 100",
           "STATS 8", "STATS 3"]))

    add("12_edge_empty", "boundary", "empty stdin is a clean exit",
        "")
    add("13_edge_thresholds", "boundary", "limit and exponent boundary sweeps",
        j(["SET hi 1000000000", "SET lo -1000000000", "SET one 1",
           "CALC x1 ADD hi one", "CALC x2 SUB lo one", "CALC x3 DIV hi hi",
           "CALC x4 POW 2 12", "CALC x5 POW 2 13", "CALC x6 PCT hi 100",
           "CALC x7 MUL hi 2", "CALC x8 ADD hi -1", "STATS 3"]))
    add("14_edge_zero_neg_extremes", "boundary", "zero, negative zero and sign rules",
        j(["SET z 0", "SET nz -0", "CALC d1 DIV -7 3", "CALC d2 DIV 7 -3",
           "CALC d3 MOD -7 3", "CALC d4 MOD 7 -3", "CALC d5 DIV -7 -3",
           "CALC d6 MOD -7 -3", "SET big -1000000000", "CALC d7 MUL big 0",
           "STATS"]))
    add("15_edge_single_and_ties", "boundary", "single variable and full tie sets",
        j(["SET only -3", "STATS", "STATS 1", "STATS 0",
           "SET a 5", "SET b 5", "SET c 5", "STATS 3", "STATS 0", "STATS 100"]))
    add("16_edge_history_window", "boundary", "history window bounds",
        j(["SET a 1", "SET b 2", "SET c 3", "HIST 0", "HIST 1", "HIST 3",
           "HIST 4", "HIST 99", "UNDO", "UNDO", "UNDO", "UNDO", "HIST"]))

    add("17_cf_early_exits", "control_flow", "quit and comment guards short-circuit the loop",
        j(["# leading comment", "SET a 4", "", "   ",
           "CALC a MUL a 2", "# trailing note", "QUIT", "SET never 1",
           "STATS"]))
    add("18_cf_loop_continue_break", "control_flow", "invalid lines are skipped while state continues",
        j(["SET a 9", "CALC a DIV a 0", "SET b 3", "CALC a SUB a b",
           "CONV a m kg 4", "CALC a ADD a b", "HIST 0", "HIST",
           "STATS 2", "UNDO", "UNDO", "STATS", "EOF", "SET late 2"]))

    add("19_err_syntax_args", "error_handling", "malformed commands and arguments",
        j(["SET", "SET a", "SET a 1 2", "SET 1a 3", "SET a abc",
           "DEL", "CALC a", "CALC a ADD 1", "CALC a NOPE 1 2",
           "UNDO x", "HIST 1 2", "STATS 1 2", "STATS abc", "STATS 101",
           "NOPE", "STATS"]))
    add("20_err_domain_recovery", "error_handling", "domain errors then valid recovery",
        j(["SET a 10", "CALC b DIV a 0", "CALC b MOD a 0", "CALC b POW 2 20",
           "CALC b ADD a 1000000000", "STATS", "CALC b ADD a 5",
           "CONV c km kg 2", "CONV c zz m 2", "CONV c m mm 2",
           "STATS", "HIST 4"]))
    add("21_err_units_and_names", "error_handling", "unknown identifiers and operands",
        j(["CALC q ADD missing 3", "CALC q ADD 9x 3", "SET _a 4",
           "SET averylongvariablename 5", "CONV q lb ft 9",
           "DEL missing", "CALC q2 POW 2 -1", "CALC q3 DIV 1 -0",
           "STATS", "UNDO"]))

    add("22_stress_scale", "stress", "620 deterministic mixed commands",
        stress_scale(rng))
    add("23_stress_adversarial_churn", "stress", "430 interleaved churn commands",
        stress_churn(rng))
    return cases


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = build()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p436_calculator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in cases:
        in_name = case["id"] + ".in"
        out_name = case["id"] + ".out"
        with open(os.path.join(CASES, in_name), "w", encoding="utf-8") as handle:
            handle.write(case["body"])
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases:", len(cases))


if __name__ == "__main__":
    main()
