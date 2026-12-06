"""Deterministic case generator for p236_budgetoptimizer."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(2026)
CATS = ["food", "rent", "travel", "misc", "fun", "utils"]


def w(name, lines):
    path = os.path.join(CASES, name + ".in")
    with open(path, "w") as f:
        f.write("\n".join(lines) + ("\n" if lines else ""))


def base():
    return [
        "INCOME i1 500000",
        "INCOME i2 120000",
        "EXPENSE e1 rent 200000",
        "EXPENSE e2 food 90000",
        "EXPENSE e3 food 30000",
        "EXPENSE e4 travel 60000",
        "EXPENSE e5 fun 15000",
        "SETGOAL food 150000",
        "SETGOAL rent 180000",
        "SETGOAL fun 20000",
    ]


def gen():
    L = {}
    L["01_smoke_basic"] = ["INCOME i1 500000", "EXPENSE e1 food 12000", "LIST", "REPORT", "STATS", "QUIT"]
    L["02_smoke_workflow"] = base() + ["REPORT", "SUGGEST 2", "OPTIMIZE 100000", "STATS"]
    L["03_func_crud_list"] = base() + ["LIST", "LIST food", "DEL e4", "DEL e5", "LIST", "STATS"]
    L["04_func_report_goals"] = base() + ["SETGOAL travel 60000", "SETGOAL misc 5000", "EXPENSE e6 misc 1000", "REPORT",
                                          "SETGOAL food 150000", "REPORT"]
    L["05_func_optimize_cut"] = base() + ["OPTIMIZE 5000", "OPTIMIZE 290000", "OPTIMIZE 400000", "OPTIMIZE 1000000"]
    L["06_func_suggest_rank"] = base() + ["EXPENSE e6 travel 5000", "SUGGEST 10", "SUGGEST 1", "SUGGEST 3"]
    L["07_func_undo_chain"] = base() + ["DEL e2", "UNDO", "UNDO", "UNDO", "UNDO", "SETGOAL misc 1", "UNDO", "REPORT",
                                        "INCOME i3 7000", "UNDO", "STATS"]
    L["08_func_tiebreak_sort"] = ["EXPENSE a2 travel 5000", "EXPENSE a1 food 5000", "EXPENSE b1 misc 5000",
                                  "INCOME z1 1000", "INCOME a1x 1000", "LIST", "OPTIMIZE 5000", "SUGGEST 3", "REPORT"]
    L["09_func_cross_state"] = base() + ["OPTIMIZE 200000", "DEL e1", "DEL e2", "DEL e3", "REPORT", "SUGGEST 2",
                                         "UNDO", "UNDO", "UNDO", "REPORT", "STATS", "LIST food"]
    L["10_func_mixed"] = ["INCOME a 2000", "EXPENSE x food 2000", "EXPENSE y fun 1", "SETGOAL food 2000",
                          "SETGOAL fun 1", "REPORT", "EXPENSE z utils 3", "UNDO", "DEL x", "OPTIMIZE 1", "LIST"]
    L["11_edge_empty"] = []
    L["12_edge_thresholds"] = ["INCOME a 10000", "EXPENSE x food 9999", "SETGOAL food 10000", "REPORT",
                               "EXPENSE y food 1", "REPORT", "EXPENSE z food 1", "REPORT",
                               "OPTIMIZE 0", "OPTIMIZE 1", "OPTIMIZE 30000", "OPTIMIZE 30000", "OPTIMIZE 29999", "OPTIMIZE 29999",
                               "OPTIMIZE 10000", "SUGGEST 1", "STATS"]
    L["13_edge_zero_neg_extremes"] = ["INCOME z 0", "EXPENSE n food 0", "INCOME nz -5", "EXPENSE nz misc -3",
                                      "INCOME big 999999999999999", "EXPENSE small fun 1", "SETGOAL food -1",
                                      "REPORT", "STATS", "SUGGEST 2"]
    L["14_edge_single_and_ties"] = ["EXPENSE s1 food 100", "EXPENSE s2 food 100", "EXPENSE s3 misc 100",
                                    "EXPENSE s4 travel 100", "INCOME t1 100", "LIST", "SUGGEST 2", "OPTIMIZE 150",
                                    "OPTIMIZE 150", "OPTIMIZE 100", "OPTIMIZE 101"]
    L["15_cf_early_exits"] = ["QUIT trailing", "INCOME a 5", "SETGOAL food 9", "EXPENSE e food 20", "e1 x 1",
                              "DEL e", "DEL e", "UNDO", "UNDO", "UNDO", "UNDO", "STATS", "REPORT"]
    L["16_cf_loop_continue_break"] = chunks()
    L["17_err_syntax_args"] = ["FOO", "income i1 5", "INCOME", "INCOME i1", "INCOME i1 5 6", "EXPENSE e1 food",
                               "LIST a b", "REPORT x", "SUGGEST x", "OPTIMIZE", "UNDO extra", "STATS extra",
                               "INCOME i1 5x", "EXPENSE e1 foo! 10", "DEL", "SETGOAL food 1.5", "", "  ",
                               "INCOME ok1 100", "REPORT", "STATS"]
    L["18_err_domain_recovery"] = ["INCOME i1 -1", "INCOME i1 10", "INCOME i1 20", "EXPENSE e1 food 0",
                                   "EXPENSE e1 food 5", "EXPENSE k1 toolongcategoryname12 5", "SETGOAL food 0",
                                   "OPTIMIZE -5", "SUGGEST 0", "DEL nope", "INCOME okk 1000", "EXPENSE okk food 30",
                                   "UNDO", "UNDO", "UNDO", "REPORT", "OK", "STATS"]
    L["19_stress_scale"] = stress(700)
    L["20_stress_adversarial_churn"] = churn(260)
    return L


def chunks():
    L = []
    for i in range(1, 9):
        L.append("EXPENSE c%d %s %d" % (i, CATS[i % len(CATS)], 1000 * i))
        if i % 3 == 0:
            L.append("SETGOAL %s %d" % (CATS[i % len(CATS)], 3000))
        if i % 2 == 0:
            L.append("UNDO")
        L.append("LIST")
    L += ["REPORT", "SUGGEST 4", "OPTIMIZE 9000", "STATS"]
    return L


def stress(n):
    L = []
    for k in range(n):
        r = RNG.random()
        iid = "id%d" % RNG.randint(0, 40)
        if r < 0.35:
            L.append("EXPENSE %s %s %d" % (iid + "x", RNG.choice(CATS), RNG.randint(1, 9000)))
        elif r < 0.5:
            L.append("INCOME %s %d" % (iid, RNG.randint(0, 50000)))
        elif r < 0.6:
            L.append("DEL %s" % (iid + "x"))
        elif r < 0.7:
            L.append("UNDO")
        elif r < 0.8:
            L.append("SETGOAL %s %d" % (RNG.choice(CATS), RNG.randint(1, 40000)))
        elif r < 0.85:
            L.append("OPTIMIZE %d" % RNG.randint(1, 50000))
        elif r < 0.9:
            L.append("SUGGEST %d" % RNG.randint(1, 6))
        elif r < 0.95:
            L.append("REPORT")
        else:
            L.append("LIST " + RNG.choice(CATS))
    L.append("STATS")
    return L


def churn(n):
    L = ["INCOME base 100000"]
    for k in range(n):
        r = RNG.randint(0, 9)
        iid = "c%d" % k
        if r < 4:
            L.append("EXPENSE %s %s %d" % (iid, RNG.choice(CATS), RNG.randint(100, 8000)))
        elif r < 5:
            L.append("DEL %s" % ("c%d" % (k - RNG.randint(1, 5))))
        elif r < 7:
            L.append("UNDO")
        elif r < 8:
            L.append("REPORT")
        elif r < 9:
            L.append("SUGGEST 3")
        else:
            L.append("STATS")
    return L


def main():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    data = gen()
    cases = []
    tagmap = {}
    for cid in ["01_smoke_basic", "02_smoke_workflow"]:
        tagmap[cid] = "smoke"
    for cid in sorted(data):
        w(cid, data[cid])
        if cid.startswith("1"):
            tag = "functional"
        elif cid.startswith("2"):
            tag = "stress" if "stress" in cid else "boundary"
        elif cid.startswith("3"):
            tag = "control_flow"
        elif cid.startswith("4"):
            tag = "error_handling"
        else:
            tag = "smoke"
        tagmap[cid] = tag
        cases.append({"id": cid, "tag": tagmap[cid], "in_file": "cases/%s.in" % cid,
                      "out_file": "cases/%s.out" % cid, "expected_exit_code": 0,
                      "timeout_ms": 2000, "description": cid.replace("_", " ")})
    manifest = {"schema_version": "2.0", "task_id": "p236_budgetoptimizer", "default_timeout_ms": 2000,
                "float_tol": None, "cases": cases}
    with open(os.path.join(HERE, "manifest.json"), "w") as f:
        json.dump(manifest, f, indent=2)
    print("cases", len(cases))


main()
