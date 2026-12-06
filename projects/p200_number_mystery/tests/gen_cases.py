"""Deterministic generator for the Number Mystery test suite (20 cases)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
MOD_SEQ = 1000003
MOD_PROD = 1000000007
ENTRIES = []


def build_seq(gen, a, b, n):
    if gen == "LIN":
        seq = []
        cur = a % MOD_SEQ
        for _ in range(n):
            seq.append(cur)
            cur = (cur + b) % MOD_SEQ
        return seq
    if gen == "ALT":
        seq = []
        for i in range(n):
            half = i // 2
            val = a + half * b if i % 2 == 0 else a - (half + 1) * b
            seq.append(abs(val) % MOD_SEQ)
        return seq
    if gen == "GEO":
        seq = []
        cur = a % MOD_SEQ
        mult = b % 97 + 1
        for _ in range(n):
            seq.append(cur)
            cur = (cur * mult) % MOD_SEQ
        return seq
    first = a % MOD_SEQ
    second = (a + b) % MOD_SEQ
    if n == 1:
        return [first]
    seq = [first, second]
    for i in range(2, n):
        seq.append((seq[i - 1] + seq[i - 2]) % MOD_SEQ)
    return seq


def answer(op, seq):
    if op == "SUM":
        return sum(seq)
    if op == "PRODX":
        prod = 1
        for value in seq:
            prod = (prod * value) % MOD_PROD
        return prod
    if op == "MAXGAP":
        gaps = [abs(seq[i] - seq[i - 1]) for i in range(1, len(seq))]
        return max(gaps) if gaps else 0
    return sum(1 for value in seq if value % 2 == 0)


def truth(gen, op, a, b, n):
    return answer(op, build_seq(gen, a, b, n))


def lv(lid, gen, op, a, b, n):
    return "LEVEL %s %s %s %d %d %d" % (lid, gen, op, a, b, n)


def hit(lid, gen, op, a, b, n, delta=0):
    return "ANSWER %s %d" % (lid, truth(gen, op, a, b, n) + delta)


def emit(cid, tag, body, desc):
    path = os.path.join(CASES, cid + ".in")
    text = "\n".join(body) + "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    ENTRIES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def case_smoke_basic():
    spec = ("A1", "LIN", "SUM", 3, 4, 5)
    body = [lv(*spec), "SHOW A1", "STATS", "QUIT"]
    emit("01_smoke_basic", "smoke", body, "Create one linear puzzle, render it and query stats")


def case_smoke_workflow():
    spec = ("B1", "GEO", "CNTEVEN", 2, 3, 6)
    body = [lv(*spec), "HINT B1", hit(*spec), "TOP 3", "STATS", "QUIT"]
    emit("02_smoke_workflow", "smoke", body, "Hint, solve and rank one geometric puzzle")


def case_func_level_show():
    specs = [("R1", "LIN", "SUM", 7, 3, 6), ("R2", "ALT", "MAXGAP", 12, 5, 7),
             ("R3", "GEO", "PRODX", 3, 9, 5), ("R4", "FIB", "CNTEVEN", 2, 1, 9)]
    body = [lv(*spec) for spec in specs]
    body += ["SHOW R1", "SHOW R2", "SHOW R3", "SHOW R4", "show r1", "STATS", "QUIT"]
    emit("03_func_level_show", "functional", body, "All four sequence generators rendered via SHOW")


def case_func_answer_ops():
    specs = [("O1", "LIN", "SUM", 5, 4, 9), ("O2", "ALT", "PRODX", 11, 3, 8),
             ("O3", "GEO", "MAXGAP", 6, 7, 6), ("O4", "FIB", "CNTEVEN", 3, 2, 10)]
    body = [lv(*spec) for spec in specs]
    body += [hit(*spec) for spec in specs]
    body += ["LIST SOLVED", "TOP 4", "STATS", "QUIT"]
    emit("04_func_answer_ops", "functional", body, "Each reduction operator solved correctly")


def case_func_wrong_then_correct():
    spec = ("W1", "ALT", "SUM", 9, 4, 4)
    body = [lv(*spec), hit(*spec, 1), hit(*spec, 2), hit(*spec, 3), hit(*spec),
            "SHOW W1", "STATS", "QUIT"]
    emit("05_func_wrong_then_correct", "functional", body, "Three failed attempts reduce solve points")


def case_func_hints_three():
    spec = ("H1", "FIB", "PRODX", 5, 6, 7)
    body = [lv(*spec), "HINT H1", "HINT H1", "HINT H1", "HINT H1",
            "SHOW H1", hit(*spec), "SHOW H1", "STATS", "QUIT"]
    emit("06_func_hints_three", "functional", body, "Progressive hints capped at three per level")


def case_func_undo_level():
    body = [lv("U1", "LIN", "SUM", 3, 2, 4), lv("U2", "GEO", "MAXGAP", 8, 5, 6),
            "UNDO", "SHOW U2", "LIST ALL", lv("U2", "LIN", "CNTEVEN", 1, 3, 5),
            "SHOW U2", "STATS", "QUIT"]
    emit("07_func_undo_level", "functional", body, "Undo removes the most recent level, then recreate")


def case_func_undo_answer():
    spec = ("V1", "LIN", "SUM", 4, 3, 5)
    body = [lv(*spec), hit(*spec, 5), "SHOW V1", "UNDO", "SHOW V1", hit(*spec),
            "UNDO", "SHOW V1", "STATS", "QUIT"]
    emit("08_func_undo_answer", "functional", body, "Undo restores attempts, solve state and score")


def case_func_list_filters():
    specs = [("F1", "LIN", "SUM", 4, 5, 6), ("F2", "LIN", "CNTEVEN", 7, 2, 5),
             ("F3", "ALT", "MAXGAP", 9, 3, 4), ("F4", "GEO", "PRODX", 2, 4, 6),
             ("F5", "GEO", "SUM", 10, 1, 3), ("F6", "FIB", "CNTEVEN", 3, 7, 8)]
    body = [lv(*spec) for spec in specs]
    for spec in (specs[0], specs[2], specs[3]):
        body.append(hit(*spec))
    body += ["LIST ALL", "LIST SOLVED", "LIST UNSOLVED", "LIST LIN", "LIST ALT",
             "LIST GEO", "LIST FIB", "TOP 10", "STATS", "QUIT"]
    emit("09_func_list_filters", "functional", body, "Status and generator filters with mixed solving")


def case_func_top_ties():
    body = []
    for lid in ("T_B", "T_A", "T_D", "T_C"):
        body.append(lv(lid, "LIN", "SUM", 3, 2, 5))
    for lid in ("T_B", "T_A", "T_D", "T_C"):
        body.append(hit(lid, "LIN", "SUM", 3, 2, 5))
    body += ["TOP 2", "TOP 1", "TOP 50", "TOP 3", "STATS", "QUIT"]
    emit("10_func_top_ties", "functional", body, "Equal scores ordered by ascending identifier")


def case_edge_empty():
    body = ["", "   ", "\t", "  \t  ", lv("Z1", "LIN", "SUM", 5, 0, 1),
            "   show   z1   ", "answer z1 5", "STATS", "QUIT"]
    emit("11_edge_empty", "boundary", body, "Blank and whitespace-only lines ignored, padded tokens")


def case_edge_thresholds():
    specs = [("T1", "LIN", "SUM", 0, 0, 1), ("T2", "GEO", "PRODX", 1000, 1000, 60),
             ("T3", "ALT", "MAXGAP", 1000, 0, 60), ("T4", "FIB", "CNTEVEN", 0, 1000, 2)]
    body = [lv(*spec) for spec in specs]
    for spec in specs:
        body += ["SHOW %s" % spec[0], hit(*spec)]
    body += ["LEVEL T5 LIN SUM 1001 0 5", "LEVEL T6 LIN SUM 0 1001 5",
             "LEVEL T7 LIN SUM 0 0 0", "LEVEL T8 LIN SUM 0 0 61",
             "LEVEL T9 LIN SUM 0 0 1 extra", "LEVEL THIS_ID_IS_TOO_LONG_X LIN SUM 0 0 1",
             "TOP 0", "TOP 51", "TOP 50", "STATS", "QUIT"]
    emit("12_edge_thresholds", "boundary", body, "Inclusive parameter bounds versus just-out-of-range")


def case_edge_zero_neg_extremes():
    body = [lv("Z1", "LIN", "SUM", 0, 0, 3), "SHOW Z1", "ANSWER Z1 0",
            lv("Z2", "LIN", "MAXGAP", 0, 0, 1), "ANSWER Z2 -7", "ANSWER Z2 -0",
            lv("Z3", "GEO", "PRODX", 0, 0, 4), "SHOW Z3",
            "ANSWER NOPE 5", "ANSWER Z3 999999999999999999",
            "ANSWER Z3 +%d" % truth("GEO", "PRODX", 0, 0, 4), "STATS", "QUIT"]
    emit("13_edge_zero_neg_extremes", "boundary", body, "Zero sequences, negative and oversized values")


def case_edge_single_and_ties():
    body = []
    for gen in ("LIN", "ALT", "GEO", "FIB"):
        body.append(lv("S_" + gen, gen, "MAXGAP", 5, 5, 1))
    body.append(lv("S_T1", "LIN", "SUM", 0, 0, 1))
    body.append(lv("S_T2", "FIB", "CNTEVEN", 0, 0, 2))
    for gen in ("LIN", "ALT", "GEO", "FIB"):
        body.append(hit("S_" + gen, gen, "MAXGAP", 5, 5, 1))
    body.append(hit("S_T1", "LIN", "SUM", 0, 0, 1))
    body.append(hit("S_T2", "FIB", "CNTEVEN", 0, 0, 2))
    body += ["LIST SOLVED", "TOP 50", "STATS", "QUIT"]
    emit("14_edge_single_and_ties", "boundary", body, "Single-element sequences and identical scores")


def case_cf_early_exits():
    body = [lv("E1", "LIN", "SUM", 2, 3, 4), "SHOW E1", "STATS", "SHOW E9",
            "ANSWER E1", "TOP abc", "STATS", "QUIT", "STATS", lv("E2", "LIN", "SUM", 1, 1, 1), "FOO"]
    emit("15_cf_early_exits", "control_flow", body, "Guard-clause errors and QUIT short-circuiting later lines")


def case_cf_loop_continue_break():
    body = []
    for i in range(12):
        gen = ("LIN", "ALT", "GEO", "FIB")[i % 4]
        op = ("SUM", "PRODX", "MAXGAP", "CNTEVEN")[i % 4]
        spec = ("G%02d" % i, gen, op, i * 3 % 500, i * 7 % 900, i % 5 + 1)
        body.append(lv(*spec))
        if i % 3 == 0:
            body.append("")
        if i % 3 == 1:
            body.append(hit(*spec))
        if i % 4 == 2:
            body.append("HINT G%02d" % i)
    body += ["LIST LIN", "LIST GEO", "LIST UNSOLVED", "LIST SOLVED", "LIST ALT",
             "TOP 5", "STATS", "UNDO", "UNDO", "LIST ALL", "STATS", "QUIT"]
    emit("16_cf_loop_continue_break", "control_flow", body, "Loop-driven generation with skip/continue style branches")


def case_err_syntax_args():
    body = ["LEVEL", "LEVEL X1 LIN SUM 4 2", "LEVEL X1 LIN 4 2 5",
            "LEVEL X1 XXX SUM 4 2 5", "SHOW", "SHOW X Y", "ANSWER X1",
            "ANSWER X1 3 4", "TOP", "TOP abc", "LIST", "LIST BOGUS",
            "STATS 1", "UNDO x", "FOO bar", "LEVEL X1 LIN SUM 4 2 5",
            "SHOW X1", "STATS", "QUIT"]
    emit("17_err_syntax_args", "error_handling", body, "Bad arity, bad types and unknown commands then recovery")


def case_err_domain_recovery():
    d2 = ("D2", "GEO", "PRODX", 4, 5, 7)
    body = [lv("D1", "ALT", "SUM", 10, 3, 5), lv("d1", "LIN", "SUM", 1, 1, 2), lv(*d2),
            "HINT D2", "HINT D2", "HINT D2", "HINT D2", hit(*d2, 4), hit(*d2, 9),
            hit(*d2), "HINT D2", hit(*d2), "ANSWER D9 5", "SHOW D9",
            "LEVEL D3 LIN SUM -1 0 3", "LEVEL D4 LIN SUM 0 1001 3",
            "LEVEL D5 LIN SUM 0 0 0", "LEVEL D5 LIN SUM 0 0 61",
            "SHOW D1", "LIST ALL", "TOP 5", "STATS", "QUIT"]
    emit("18_err_domain_recovery", "error_handling", body, "Duplicate ids, hint limits, solved guards, range errors")


def case_stress_scale():
    rng = random.Random(2026)
    gens = ("LIN", "ALT", "GEO", "FIB")
    ops = ("SUM", "PRODX", "MAXGAP", "CNTEVEN")
    live = []
    body = []
    counter = 0
    for step in range(600):
        action = rng.randrange(100)
        if action < 18 and len(live) < 40:
            counter += 1
            lid = "S%03d" % counter
            spec = (lid, gens[rng.randrange(4)], ops[rng.randrange(4)],
                    rng.randrange(0, 1001), rng.randrange(0, 1001), rng.randrange(1, 61))
            body.append(lv(*spec))
            live.append(spec)
        elif action < 42 and live:
            spec = live[rng.randrange(len(live))]
            delta = 0 if rng.randrange(10) < 7 else rng.randrange(1, 50)
            body.append(hit(*spec, delta))
        elif action < 52 and live:
            body.append("HINT %s" % live[rng.randrange(len(live))][0])
        elif action < 62 and live:
            body.append("SHOW %s" % live[rng.randrange(len(live))][0])
        elif action < 67:
            body.append("UNDO")
        elif action < 75:
            body.append("LIST %s" % rng.choice(("ALL", "SOLVED", "UNSOLVED", "LIN", "GEO")))
        elif action < 85:
            body.append("TOP %d" % rng.randrange(1, 51))
        elif action < 94:
            body.append("STATS")
        elif action < 97:
            body.append("ANSWER S001 abc")
        else:
            body.append("LEVEL ZZ%d LIN SUM 0 0 1" % step)
    body.append("STATS")
    body.append("QUIT")
    emit("19_stress_scale", "stress", body, "600 mixed commands over a bounded live level pool")


def case_stress_adversarial_churn():
    specs = [("C1", "ALT", "SUM", 7, 3, 6), ("C2", "GEO", "PRODX", 9, 4, 5),
             ("C3", "FIB", "CNTEVEN", 4, 2, 9), ("C4", "LIN", "MAXGAP", 11, 6, 7),
             ("C5", "GEO", "SUM", 5, 8, 4), ("C6", "ALT", "PRODX", 13, 2, 8)]
    body = [lv(*spec) for spec in specs]
    for spec in specs:
        body += ["HINT %s" % spec[0], hit(*spec, 1), "UNDO", "SHOW %s" % spec[0],
                 "HINT %s" % spec[0], "UNDO", hit(*spec), "UNDO", "UNDO"]
    for i in range(6):
        body += [lv("X%d" % i, "LIN", "SUM", i, i + 1, 3),
                 lv("Y%d" % i, "GEO", "MAXGAP", i, 5, 2),
                 "UNDO", "ANSWER X%d %d" % (i, truth("LIN", "SUM", i, i + 1, 3)),
                 "LIST UNSOLVED", "TOP 7", "STATS", "UNDO", "UNDO"]
    body += ["LIST ALL", "STATS", "QUIT"]
    emit("20_stress_adversarial_churn", "stress", body, "Interleaved create, hint, undo and query churn")


def main():
    os.makedirs(CASES, exist_ok=True)
    case_smoke_basic()
    case_smoke_workflow()
    case_func_level_show()
    case_func_answer_ops()
    case_func_wrong_then_correct()
    case_func_hints_three()
    case_func_undo_level()
    case_func_undo_answer()
    case_func_list_filters()
    case_func_top_ties()
    case_edge_empty()
    case_edge_thresholds()
    case_edge_zero_neg_extremes()
    case_edge_single_and_ties()
    case_cf_early_exits()
    case_cf_loop_continue_break()
    case_err_syntax_args()
    case_err_domain_recovery()
    case_stress_scale()
    case_stress_adversarial_churn()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p200_number_mystery",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(ENTRIES))


if __name__ == "__main__":
    main()
