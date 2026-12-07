"""Deterministic generator for the p365 semantic-preservation suite."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
KINDS = ["UNIT", "EDGE", "ERR", "PERF"]
WEIGHTS = [1, 2, 500, 1000, 2500, 4000, 7500, 9999, 10000]

CASES_SPEC = []


def add_case(cid, tag, desc, lines, timeout=2000):
    CASES_SPEC.append({
        "id": cid,
        "tag": tag,
        "description": desc,
        "lines": lines,
        "timeout_ms": timeout,
    })


def args(n, base):
    out = []
    for j in range(n):
        out.append(str(base + j * 3))
    return out


def crud_lines():
    lines = ["SUITE crud 2 -10 10"]
    for i in range(4):
        lines.append("ADD crud " + KINDS[i] + " " + str(200 + i * 100) + " " + " ".join(args(2, i)))
    lines.append("QUERY crud LIST")
    lines.append("UPD crud C2 EDGE 4200 -10 10")
    lines.append("QUERY crud LIST")
    lines.append("DEL crud C3")
    lines.append("DEL crud C3")
    lines.append("QUERY crud LIST")
    lines.append("ADD crud UNIT 700 4 -4")
    return lines


def ranking_lines():
    lines = ["SUITE rank 1 0 5"]
    for i in range(12):
        lines.append("ADD rank UNIT 500 " + str(i % 6))
    for i in range(3):
        lines.append("ADD rank EDGE 500 " + str(i + 1))
    lines.append("QUERY rank TOP 4")
    lines.append("QUERY rank LIST UNIT")
    lines.append("QUERY rank TOP 20")
    return lines


def find_lines():
    lines = ["SUITE find 2 -20 20", "GEN find UNIT 6"]
    lines.append("ADD find EDGE 9000 -20 20")
    lines.append("ADD find ERR 100 -20 0")
    lines.append("ADD find PERF 2500 20 -20")
    lines.append("QUERY find FIND UNIT 0")
    lines.append("QUERY find FIND UNIT 2500")
    lines.append("QUERY find FIND EDGE 5000")
    lines.append("QUERY find FIND PERF 0")
    lines.append("QUERY find FIND ERR 10000")
    lines.append("QUERY find LIST")
    return lines


def export_lines():
    lines = ["SUITE exp 3 -2 2"]
    lines.append("ADD exp UNIT 900 1 2 3")
    lines.append("ADD exp EDGE 100 -2 0 2")
    lines.append("ADD exp ERR 5000 -2 -1 0")
    lines.append("QUERY exp EXPORT CSV")
    lines.append("QUERY exp EXPORT JSON")
    lines.append("SUITE blank 1 0 0")
    lines.append("QUERY blank EXPORT CSV")
    lines.append("QUERY blank EXPORT JSON")
    lines.append("QUERY exp EXPORT XML")
    return lines


def multi_lines():
    lines = ["SUITE alpha 1 -5 5", "SUITE beta 3 -1 1", "SUITE gamma 4 0 9"]
    lines.append("GEN beta EDGE 4")
    lines.append("ADD alpha ERR 800 -5")
    lines.append("ADD gamma PERF 1200 0 1 2 3")
    lines.append("QUERY beta TOP 3")
    lines.append("QUERY alpha STATS")
    lines.append("QUERY gamma LIST")
    lines.append("UPD gamma C1 UNIT 10000 9 8 7 6")
    lines.append("QUERY gamma TOP 1")
    lines.append("GEN alpha UNIT 12")
    lines.append("QUERY alpha STATS")
    return lines


def median_lines():
    lines = ["SUITE even 1 0 0"]
    for w in [100, 400, 900, 1600]:
        lines.append("ADD even UNIT " + str(w) + " 0")
    lines.append("QUERY even STATS")
    lines.append("SUITE odd 1 0 0")
    for w in [10, 20, 30, 40, 1000]:
        lines.append("ADD odd EDGE " + str(w) + " 0")
    lines.append("QUERY odd STATS")
    lines.append("DEL odd C3")
    lines.append("QUERY odd STATS")
    return lines


def threshold_lines():
    lines = ["SUITE th 1 -1000 1000"]
    lines.append("ADD th UNIT 1 -1000")
    lines.append("ADD th ERR 10000 1000")
    lines.append("ADD th EDGE 9999 0")
    lines.append("ADD th UNIT 0 0")
    lines.append("ADD th UNIT 10001 0")
    lines.append("QUERY th FIND UNIT 0")
    lines.append("QUERY th FIND UNIT 10000")
    lines.append("QUERY th TOP 1")
    lines.append("QUERY th TOP 10000")
    lines.append("SUITE pin 4 0 0")
    lines.append("GEN pin PERF 12")
    lines.append("GEN pin UNIT 13")
    lines.append("QUERY pin STATS")
    return lines


def extreme_lines():
    lines = ["SUITE ext 3 -1000 1000"]
    lines.append("ADD ext UNIT 777 -1000 1000 0")
    lines.append("ADD ext EDGE 888 1000 -1000 -1000")
    lines.append("ADD ext ERR 999 -1 1 -999")
    lines.append("GEN ext EDGE 9")
    lines.append("QUERY ext STATS")
    lines.append("QUERY ext TOP 5")
    lines.append("QUERY ext LIST")
    return lines


def single_lines():
    lines = ["SUITE solo 1 -3 3", "ADD solo PERF 4242 -3"]
    lines.append("QUERY solo TOP 5")
    lines.append("QUERY solo LIST")
    lines.append("QUERY solo STATS")
    lines.append("QUERY solo TOP 1")
    lines.append("ADD solo PERF 4242 3")
    lines.append("QUERY solo TOP 2")
    return lines


def early_lines():
    lines = ["ADD ghost UNIT 100 0"]
    lines.append("SUITE early 2 0 9")
    lines.append("UPD early C7 UNIT 10 0 0")
    lines.append("DEL early C7")
    lines.append("GEN early EDGE 2")
    lines.append("QUERY early TOP 2")
    lines.append("QUIT")
    lines.append("ADD early UNIT 50 8 8")
    lines.append("QUERY early LIST")
    return lines


def loop_lines():
    lines = ["SUITE lp 1 0 12"]
    for i in range(12):
        lines.append("ADD lp " + KINDS[i % 4] + " " + str(100 + i * 700) + " " + str(i))
    lines.append("QUERY lp LIST")
    lines.append("QUERY lp FIND UNIT 5000")
    lines.append("QUERY lp TOP 1")
    lines.append("QUERY lp TOP 30")
    lines.append("QUERY lp STATS")
    lines.append("GEN lp ERR 5")
    lines.append("QUERY lp STATS")
    return lines


def error_syntax_lines():
    return [
        "SUITE",
        "SUITE s",
        "SUITE s 2 5 -5",
        "SUITE s 9 0 5",
        "SUITE bad!name 1 0 1",
        "BOGUS FOO BAR",
        "QUERY",
        "QUERY s",
        "QUERY s LIST UNIT extra",
        "QUERY s TOP abc",
        "UNDO extra",
        "QUERY nope STATS",
        "SUITE ok 2 0 4",
        "ADD ok NOPE 100 1 2",
        "ADD ok UNIT abc 1 2",
        "ADD ok UNIT 100 1",
        "ADD ok UNIT 100 1 2 3",
        "ADD ok UNIT 100 5000 2",
        "QUERY ok TOP 1",
        "QUIT",
    ]


def error_domain_lines():
    return [
        "SUITE dom 2 -3 3",
        "ADD dom UNIT 100 -3 3",
        "ADD dom ERROR 100 0 0",
        "ADD dom EDGE 0 0 0",
        "ADD dom EDGE 10001 0 0",
        "UPD dom C9 UNIT 100 0 0",
        "DEL dom C9",
        "UPD dom C1 NOPE 100 0 0",
        "UPD dom C1 UNIT 900 1 1",
        "ADD dom ERR 200 -3",
        "GEN dom ERR 0",
        "GEN dom ERR 13",
        "QUERY dom FIND NOPE 0",
        "QUERY dom EXPORT YAML",
        "QUERY dom STATS",
        "QUERY dom LIST",
        "UNDO",
        "QUERY dom STATS",
        "SUITE dom 1 0 0",
        "QUERY dom STATS",
    ]


def stress_scale(rng):
    lines = ["SUITE big 3 -100 100", "GEN big PERF 12"]
    for i in range(560):
        r = rng.randrange(100)
        kind = KINDS[rng.randrange(4)]
        if r < 18:
            vals = [str(rng.randrange(-100, 101)) for _ in range(3)]
            lines.append("ADD big " + kind + " " + str(WEIGHTS[rng.randrange(len(WEIGHTS))]) + " " + " ".join(vals))
        elif r < 34:
            cid = "C" + str(rng.randrange(1, 14))
            vals = [str(rng.randrange(-100, 101)) for _ in range(3)]
            lines.append("UPD big " + cid + " " + kind + " " + str(WEIGHTS[rng.randrange(len(WEIGHTS))]) + " " + " ".join(vals))
        elif r < 46:
            lines.append("DEL big C" + str(rng.randrange(1, 14)))
        elif r < 60:
            lines.append("GEN big " + kind + " " + str(rng.randrange(1, 7)))
        elif r < 70:
            lines.append("UNDO")
        elif r < 86:
            lines.append("QUERY big TOP " + str(rng.randrange(1, 9)))
        elif r < 95:
            lines.append("QUERY big STATS")
        else:
            lines.append("QUERY big FIND " + kind + " " + str(WEIGHTS[rng.randrange(len(WEIGHTS))]))
    lines.append("QUERY big STATS")
    lines.append("QUERY big EXPORT CSV")
    return lines


def stress_churn(rng):
    lines = ["SUITE churn 2 0 40", "GEN churn UNIT 8"]
    for i in range(260):
        r = rng.randrange(100)
        cid = "C" + str(rng.randrange(1, 9))
        if r < 25:
            lines.append("ADD churn " + KINDS[rng.randrange(4)] + " " + str(rng.randrange(1, 10001)) + " " + str(rng.randrange(40)) + " " + str(rng.randrange(40)))
        elif r < 45:
            lines.append("UPD churn " + cid + " " + KINDS[rng.randrange(4)] + " " + str(rng.randrange(1, 10001)) + " " + str(rng.randrange(40)) + " " + str(rng.randrange(40)))
        elif r < 62:
            lines.append("DEL churn " + cid)
        elif r < 75:
            lines.append("UNDO")
        elif r < 88:
            lines.append("QUERY churn STATS")
        else:
            lines.append("QUERY churn LIST")
    lines.append("QUERY churn STATS")
    lines.append("QUERY churn TOP 5")
    return lines


def build_spec():
    add_case("01_smoke_basic", "smoke", "create a suite, insert two cases, list and aggregate", [
        "SUITE calc 2 -10 10",
        "ADD calc UNIT 500 1 2",
        "ADD calc EDGE 1500 -10 10",
        "QUERY calc LIST",
        "QUERY calc STATS",
    ])
    add_case("02_smoke_workflow", "smoke", "generate, rank, mutate, undo and export", [
        "SUITE w 2 0 20",
        "GEN w EDGE 5",
        "ADD w UNIT 800 7 3",
        "QUERY w TOP 4",
        "UPD w C1 ERR 9900 5 5",
        "QUERY w LIST ERR",
        "UNDO",
        "QUERY w STATS",
        "QUERY w EXPORT CSV",
    ])
    add_case("03_func_crud_lifecycle", "functional", "full add/update/delete lifecycle with duplicate delete", crud_lines())
    add_case("04_func_gen_coverage", "functional", "batch generation for all four kinds and coverage bp", [
        "SUITE cov 3 -7 7",
        "GEN cov UNIT 3",
        "GEN cov EDGE 3",
        "GEN cov ERR 3",
        "GEN cov PERF 3",
        "QUERY cov STATS",
        "QUERY cov TOP 5",
        "QUERY cov LIST",
    ])
    add_case("05_func_ranking_tiebreak", "functional", "equal weights order by numeric case id", ranking_lines())
    add_case("06_func_undo_chain", "functional", "chained undo, history exhaustion and re-add", [
        "SUITE hist 1 0 3",
        "ADD hist UNIT 100 0",
        "ADD hist UNIT 200 1",
        "ADD hist UNIT 300 2",
        "ADD hist UNIT 400 3",
        "UNDO",
        "QUERY hist LIST",
        "UNDO",
        "UNDO",
        "QUERY hist TOP 2",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY hist LIST",
        "ADD hist EDGE 500 0",
        "QUERY hist STATS",
    ])
    add_case("07_func_find_filters", "functional", "predicate filters across kinds and weights", find_lines())
    add_case("08_func_export_formats", "functional", "CSV/JSON export including empty suite and bad mode", export_lines())
    add_case("09_func_multi_suite", "functional", "independent suites with different arity and domains", multi_lines())
    add_case("10_func_stats_median", "functional", "integer mean and median for even and odd counts", median_lines())
    add_case("11_edge_empty", "boundary", "blank/whitespace-only stdin yields no output", ["", "   ", "\t", ""])
    add_case("12_edge_thresholds", "boundary", "weight, domain, generator-count and top-k thresholds", threshold_lines())
    add_case("13_edge_zero_neg_extremes", "boundary", "extreme signed args and zero domain handling", extreme_lines())
    add_case("14_edge_single_and_ties", "boundary", "single-case suite, k beyond size, tie ordering", single_lines())
    add_case("15_cf_early_exits", "control_flow", "guard-clause failures and QUIT stops trailing input", early_lines())
    add_case("16_cf_loop_continue_break", "control_flow", "sorted filtering, early top-k break, repeated generation", loop_lines())
    add_case("17_err_syntax_args", "error_handling", "malformed syntax, arity and argument types", error_syntax_lines())
    add_case("18_err_domain_recovery", "error_handling", "invalid kind/weight/id followed by valid recovery", error_domain_lines())
    rng = random.Random(2026)
    add_case("19_stress_scale", "stress", "560 deterministic mixed mutations and queries", stress_scale(rng), 5000)
    add_case("20_stress_adversarial_churn", "stress", "interleaved churn of add/update/delete/undo/query", stress_churn(rng), 5000)


def main():
    os.makedirs(CASES, exist_ok=True)
    build_spec()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p365_test_case_generator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for spec in CASES_SPEC:
        in_name = spec["id"] + ".in"
        out_name = spec["id"] + ".out"
        body = "\n".join(spec["lines"])
        if body:
            body += "\n"
        with open(os.path.join(CASES, in_name), "w", encoding="utf-8") as fh:
            fh.write(body)
        manifest["cases"].append({
            "id": spec["id"],
            "tag": spec["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": spec["timeout_ms"],
            "description": spec["description"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated", len(CASES_SPEC), "cases")


if __name__ == "__main__":
    main()
