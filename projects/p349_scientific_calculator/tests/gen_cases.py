import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
rng = random.Random(2026)


def lines(*items):
    return "\n".join(items) + "\n"


def stress_scale():
    parts = []
    for i in range(120):
        parts.append("SET v%d (%d*13+7)%%101" % (i, i))
    for i in range(120):
        parts.append("GET v%d" % i)
    for i in range(120):
        parts.append("EVAL (v%d+%d)*2" % (i, i))
    for i in range(80):
        parts.append("SET v%d v%d+%d" % (i, i, i))
    parts.append("STATS")
    parts.append("TOP 15")
    for _ in range(40):
        parts.append("UNDO")
    parts.append("STATS")
    parts.append("TOP 5")
    return "\n".join(parts) + "\n"


def stress_churn():
    parts = []
    for step in range(100):
        base = step % 30
        parts.append("SET n%d (%d*17+11)%%97" % (base, step))
        parts.append("DEL n%d" % ((base + 7) % 30))
        parts.append("UNDO")
        parts.append("GET n%d" % ((base + 3) % 30))
        a = rng.randint(1, 80)
        b = rng.randint(1, 40)
        parts.append("EVAL (%d*%d+%d)%%31" % (a, b, step))
        parts.append("TOP %d" % (1 + step % 4))
    parts.append("SET final 2026")
    parts.append("STATS")
    parts.append("UNDO")
    parts.append("DEL final")
    parts.append("TOP 5")
    return "\n".join(parts) + "\n"


CASES = [
    ("01_smoke_basic", "smoke", "Basic algebra, reads, stats and ranking.",
     lines("SET x 2+3*4", "GET x", "EVAL x^2 - 10", "STATS", "TOP 2")),
    ("02_smoke_workflow", "smoke", "Create, mutate, delete, rank, undo and query.",
     lines("SET a 5", "SET b -3", "SET c 8", "STATS", "TOP 3", "DEL b", "TOP 2",
           "UNDO", "GET b", "EVAL ABS(a)+SQRT(81)")),
    ("03_func_algebra", "functional", "Precedence, associativity and signed division.",
     lines("EVAL 2+3*4", "EVAL (2+3)*4", "EVAL 2^3^2", "EVAL 17/5", "EVAL -17/5",
           "EVAL 17%5", "EVAL -17%5", "EVAL 10-2-3", "SET p 4", "EVAL p*3+1")),
    ("04_func_scientific", "functional", "Deterministic scientific functions.",
     lines("EVAL SIN(30)", "EVAL COS(60)", "EVAL TAN(45)", "EVAL SQRT(144)",
           "EVAL LOG(1024)", "EVAL EXP(3)", "EVAL ABS(-77)", "EVAL SIN(-30)+COS(120)")),
    ("05_func_store_crud", "functional", "Variable CRUD, capacity checks and restore.",
     lines("SET alpha 10", "GET alpha", "SET beta 20", "SET alpha 30", "GET alpha",
           "STATS", "DEL beta", "GET beta", "TOP 1", "UNDO", "GET beta", "DEL alpha", "STATS")),
    ("06_func_undo_rollback", "functional", "Nested undo and inverse state replay.",
     lines("SET x 1", "SET x 2", "SET x 3", "UNDO", "GET x", "UNDO", "UNDO", "UNDO",
           "EVAL x", "SET y 9", "DEL y", "UNDO", "UNDO", "GET y")),
    ("07_func_stats", "functional", "Mean, extrema and totals over negative values.",
     lines("SET a -5", "SET b 0", "SET c 7", "SET d 7", "SET e 20", "STATS", "DEL a", "STATS")),
    ("08_func_ranking_ties", "functional", "Deterministic value-descending, name-ascending ranking.",
     lines("SET z 5", "SET a 5", "SET m -2", "SET b 5", "SET c 12", "TOP 5", "TOP 2",
           "TOP 99", "DEL c", "TOP 2")),
    ("09_func_error_recovery_state", "functional", "Errors do not corrupt state or undo history.",
     lines("SET ok 4", "EVAL missing", "EVAL 1/0", "GET nope", "SET bad-name 7", "SET weird 1",
           "DEL weird", "UNDO", "GET weird", "EVAL SQRT(-1)", "SET ok 9", "STATS")),
    ("10_func_cross_command", "functional", "Cross-command state and rollback interaction.",
     lines("SET base 10", "SET inc 3", "SET total 0", "SET total total+inc",
           "SET total total+inc", "SET total total+inc", "GET total", "DEL inc",
           "SET total total+base", "UNDO", "GET total", "TOP 3")),
    ("11_edge_empty", "boundary", "Whitespace-only input produces no output.",
     "\n   \n\t\n"),
    ("12_edge_thresholds", "boundary", "Exact numeric limits, overflow and empty ranking.",
     lines("EVAL 1000000000", "EVAL 1000000000+1", "EVAL -1000000000",
           "EVAL -1000000000-1", "EVAL 1000000000/1", "EVAL 999999999*1",
           "EVAL 2^29", "EVAL 2^30", "EVAL 1000000000%7", "TOP 1")),
    ("13_edge_zero_neg_extremes", "boundary", "Zero, negative operands and truncation signs.",
     lines("EVAL 0/5", "EVAL 5/0", "EVAL 0^0", "EVAL (-2)^3", "EVAL -2^3",
           "EVAL (-2)^2", "EVAL 7/-2", "EVAL -7/-2", "EVAL -7%2", "EVAL 7%-2",
           "SET zero 0", "SET negative -99", "STATS", "TOP 2")),
    ("14_edge_single_and_ties", "boundary", "Single item, duplicate zeros and stable names.",
     lines("SET only 0", "TOP 3", "STATS", "SET other 0", "TOP 2", "EVAL only+other",
           "UNDO", "TOP 1", "GET other")),
    ("15_cf_early_exits", "control_flow", "QUIT stops the stream and guards reject trailing junk.",
     lines("SET a 1", "SET a 2", "EVAL a", "QUIT", "SET ignored 9", "GET ignored")),
    ("16_cf_loop_continue_break", "control_flow", "Nested expression loops and repeated reductions.",
     lines("EVAL ((1+2)*(3+4))/7", "EVAL 2^3^2", "EVAL ((((((((1+1))))))))",
           "EVAL 100/7*7", "EVAL 100*7/7", "EVAL 5%3+5%2", "EVAL (((10+2)*3)-6)/5",
           "SET x 0", "EVAL x+1+2+3+4+5+6+7+8+9", "EVAL (((((1+2)*(3+4))-(5*6))+70)/2)")),
    ("17_err_syntax_args", "error_handling", "Malformed commands, names, expressions and arguments.",
     lines("SET", "SET x", "SET 1x 3", "DEL", "GET a b", "EVAL", "EVAL 1+", "EVAL @",
           "TOP", "TOP 0", "TOP 2 3", "FOO", "STATS x", "UNDO x", "SET x 5", "GET x")),
    ("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery commands.",
     lines("EVAL SQRT(-4)", "EVAL TAN(90)", "EVAL LOG(0)", "EVAL EXP(-1)", "EVAL (-2)^-1",
           "SET x 1", "GET x", "EVAL SQRT(49)", "EVAL TAN(180)", "EVAL LOG(8)", "SET x 2", "STATS")),
    ("19_stress_scale", "stress", "120 tracked variables, 560 deterministic commands.", stress_scale()),
    ("20_stress_adversarial_churn", "stress", "Interleaved add, delete, undo, get, eval and top.", stress_churn()),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for case_id, tag, description, body in CASES:
        input_rel = "cases/" + case_id + ".in"
        output_rel = "cases/" + case_id + ".out"
        with open(os.path.join(ROOT, input_rel), "w", encoding="utf-8") as handle:
            handle.write(body)
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": input_rel,
            "out_file": output_rel,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p349_scientific_calculator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    main()
