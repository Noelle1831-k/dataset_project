"""Generate the deterministic 20-case suite for Financial Advisor."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
RNG = random.Random(7777)
CASES_LIST = []


def emit(cid, tag, description, lines):
    """Write one .in file and append its manifest entry."""
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES_LIST.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def register(cid, name, budget, risk):
    return "REGISTER client={0} name={1} budget={2} risk={3}".format(cid, name, budget, risk)


def advise(cid, product, amount):
    return "ADVISE client={0} product={1} amount={2}".format(cid, product, amount)


emit("01_smoke_basic", "smoke", "Single client register, advice, report and rank.",
     [register("C001", "Alice", 200000, "mid"),
      advise("C001", "fund", 50000),
      "REPORT client=C001",
      "LEADERBOARD k=5",
      "EXIT"])

emit("02_smoke_workflow", "smoke", "Three-client advisory workflow with undo and filter.",
     [register("C001", "Alice", 200000, "mid"),
      register("C002", "Bob", 50000, "low"),
      register("C003", "Carol", 900000, "high"),
      advise("C001", "bond", 40000),
      advise("C002", "cash", 20000),
      advise("C003", "equity", 300000),
      advise("C003", "bond", 100000),
      "FILTER",
      "LEADERBOARD k=3",
      "ROLLBACK steps=1",
      "REPORT client=C003",
      "FILTER risk=high",
      "EXIT"])

emit("03_func_register", "functional", "Identifier, name and budget variants including zero.",
     [register("Z_01", "Alpha-1", 0, "low"),
      register("Z_02", "Beta_2", 123456789, "mid"),
      register("Z_03", "Gamma", 1000000000000, "high"),
      register("Z_04", "Delta-4", 900, "low"),
      "REPORT client=Z_01",
      "REPORT client=Z_03",
      "FILTER sort=budget",
      "EXIT"])

emit("04_func_advise_products", "functional", "Every catalog product and projected gain math.",
     [register("A1", "Alloc", 1000000, "high"),
      advise("A1", "cash", 100000),
      advise("A1", "bond", 200000),
      advise("A1", "fund", 300000),
      advise("A1", "equity", 400000),
      "REPORT client=A1",
      "LEADERBOARD k=1",
      "EXIT"])

emit("05_func_report", "functional", "Reports for empty, partial and fully allocated clients.",
     [register("R1", "Empty", 500000, "low"),
      register("R2", "Partial", 500000, "mid"),
      register("R3", "Full", 500000, "high"),
      advise("R2", "cash", 50000),
      advise("R2", "fund", 100000),
      advise("R3", "bond", 500000),
      "REPORT client=R1",
      "REPORT client=R2",
      "REPORT client=R3",
      "EXIT"])

emit("06_func_filter_sort", "functional", "Sort modes, limits and canonical row order.",
     [register("F1", "One", 100000, "low"),
      register("F2", "Two", 300000, "mid"),
      register("F3", "Three", 200000, "high"),
      register("F4", "Four", 400000, "low"),
      advise("F1", "cash", 10000),
      advise("F2", "fund", 150000),
      advise("F3", "equity", 100000),
      advise("F4", "bond", 400000),
      "FILTER sort=id",
      "FILTER sort=budget limit=2",
      "FILTER sort=score limit=3",
      "FILTER sort=score",
      "EXIT"])

emit("07_func_filter_predicates", "functional", "Combined risk, product and budget predicates.",
     [register("P1", "LowCash", 100000, "low"),
      register("P2", "MidFund", 250000, "mid"),
      register("P3", "HighEq", 700000, "high"),
      register("P4", "LowEmpty", 90000, "low"),
      advise("P1", "cash", 60000),
      advise("P2", "fund", 125000),
      advise("P3", "equity", 350000),
      "FILTER risk=low",
      "FILTER product=fund",
      "FILTER min_budget=150000 max_budget=500000",
      "FILTER risk=high product=equity min_budget=500000 limit=1",
      "FILTER min_budget=800000",
      "EXIT"])

emit("08_func_leaderboard", "functional", "Top-K ranks, score ties and aggregate stats.",
     [register("L1", "TieA", 100000, "low"),
      register("L2", "TieB", 100000, "low"),
      register("L3", "Top", 500000, "high"),
      advise("L3", "equity", 200000),
      "LEADERBOARD k=2",
      "LEADERBOARD k=10",
      "FILTER sort=score",
      "EXIT"])

emit("09_func_rollback_chain", "functional", "Nested undo chain, capped undo and empty journal.",
     [register("B1", "Base", 300000, "mid"),
      advise("B1", "bond", 100000),
      advise("B1", "fund", 50000),
      "ROLLBACK steps=2",
      "REPORT client=B1",
      "ADVISE client=B1 product=fund amount=70000",
      "ROLLBACK steps=10",
      "REPORT client=B1",
      "ROLLBACK",
      "REGISTER client=B2 name=Next budget=10 risk=low",
      "EXIT"])

emit("10_func_cross_state", "functional", "Rollback then reuse identifiers and cross-command state.",
     [register("X1", "Cross", 400000, "high"),
      advise("X1", "equity", 80000),
      advise("X1", "fund", 120000),
      "ROLLBACK steps=1",
      "FILTER sort=score",
      "LEADERBOARD k=2",
      "ROLLBACK steps=2",
      "REGISTER client=X1 name=Reuse budget=250000 risk=mid",
      "ADVISE client=X1 product=fund amount=100000",
      "REPORT client=X1",
      "FILTER product=fund",
      "EXIT"])

emit("11_edge_empty", "boundary", "Queries and undo on an empty registry.",
     ["FILTER",
      "FILTER risk=high",
      "LEADERBOARD",
      "REPORT client=GHOST",
      "ROLLBACK",
      "ROLLBACK steps=5",
      "EXIT"])

emit("12_edge_thresholds", "boundary", "Exact 79/80 percent, zero budget and equality bounds.",
     [register("T1", "Thresh", 1000, "low"),
      advise("T1", "cash", 790),
      advise("T1", "cash", 10),
      advise("T1", "cash", 200),
      advise("T1", "cash", 1),
      register("T0", "Zero", 0, "low"),
      "ADVISE client=T0 product=cash amount=1",
      "FILTER min_budget=1000 max_budget=1000",
      "FILTER min_budget=1001",
      "EXIT"])

emit("13_edge_zero_neg_extremes", "boundary", "Negative, zero, leading-zero and maximum numerics.",
     [register("E0", "ZeroBudget", 0, "low"),
      "ADVISE client=E0 product=cash amount=0",
      "ADVISE client=E0 product=cash amount=-5",
      register("E1", "Bad", -1, "low"),
      register("E2", "Huge", 1000000000001, "low"),
      register("E3", "Lead", "0005", "low"),
      register("MAX", "Limit", 1000000000000, "high"),
      "REPORT client=MAX",
      "FILTER min_budget=0",
      "FILTER min_budget=-1",
      "EXIT"])

emit("14_edge_single_and_ties", "boundary", "Single client, equal scores and ID tie-breaks.",
     [register("S1", "Same1", 100000, "low"),
      register("S2", "Same2", 100000, "low"),
      register("S3", "Same3", 100000, "low"),
      "LEADERBOARD k=1",
      "LEADERBOARD k=5",
      "FILTER sort=score",
      "REPORT client=S2",
      "ROLLBACK steps=1",
      "LEADERBOARD k=2",
      "EXIT"])

emit("15_cf_early_exits", "control_flow", "Exit guards, invalid EXIT payload and ignored trailing input.",
     ["FILTER",
      "EXIT junk=1",
      register("E1", "Early", 10, "low"),
      "EXIT",
      register("E2", "Never", 20, "low"),
      "REPORT client=E2"])

emit("16_cf_loop_continue_break", "control_flow", "Blank lines, lowercase guards and recovery loops.",
     ["FILTER",
      "",
      "LEADERBOARD",
      "",
      "report client=NONE",
      "BOGUS",
      register("L1", "Loop", 80000, "mid"),
      "ADVISE client=L1 product=equity amount=5000",
      "",
      "ADVISE client=L1 product=bond amount=30000",
      "REPORT client=L1",
      "ROLLBACK steps=1",
      "LEADERBOARD k=1",
      "QUIT",
      "FILTER"])

emit("17_err_syntax_args", "error_handling", "Malformed syntax followed by a valid recovery.",
     ["NOPE",
      "REGISTER client=Q1 name=NoBudget risk=low",
      "REGISTER client=Q1 name=BadKey budget=10 risk=low extra=1",
      "REGISTER client=Q1 name=BadKey budget=10 budget=20 risk=low",
      "REGISTER client=Q1 name=Bad budget=ten risk=low",
      "REGISTER client=Q1 name=Bad budget=10 risk=unknown",
      "REGISTER client=Q-1 name=Bad budget=10 risk=low",
      "REGISTER client=Q2 name=Good budget=1000 risk=low",
      "ADVISE client=Q2 product=cash amount=10 extra",
      "ADVISE client=Q2 product=cash amount=01",
      "REPORT client=Q2",
      "EXIT"])

emit("18_err_domain_recovery", "error_handling", "Domain failures followed by successful commands.",
     [register("D1", "Dup", 100000, "low"),
      "REGISTER client=D1 name=Again budget=1 risk=low",
      "ADVISE client=GHOST product=cash amount=10",
      "ADVISE client=D1 product=gold amount=10",
      "ADVISE client=D1 product=equity amount=10",
      "ADVISE client=D1 product=cash amount=100001",
      "ADVISE client=D1 product=cash amount=40000",
      "ADVISE client=D1 product=cash amount=9999",
      "REPORT client=D1",
      "FILTER",
      "LEADERBOARD k=1",
      "ROLLBACK steps=2",
      "REPORT client=D1",
      "EXIT"])

scale = [register("C{0}".format(i), "Client-{0}".format(i), 1000000, "high") for i in range(60)]
for _ in range(450):
    pick = RNG.randrange(60)
    product = RNG.choice(["cash", "bond", "fund", "equity"])
    amount = RNG.randint(1, 20000)
    scale.append(advise("C{0}".format(pick), product, amount))
scale.append("FILTER sort=score limit=20")
scale.append("LEADERBOARD k=20")
for i in range(0, 60, 6):
    scale.append("REPORT client=C{0}".format(i))
scale.append("EXIT")
emit("19_stress_scale", "stress", "523-command scale run over 60 clients.", scale)

churn = []
for cycle in range(42):
    cid = "U{0}".format(cycle)
    p1, p2, p3 = (RNG.choice(["cash", "bond", "fund", "equity"]) for _ in range(3))
    a1, a2, a3 = (RNG.randint(100, 90000) for _ in range(3))
    churn.append(register(cid, "Churn-{0}".format(cycle), 1000000, "high"))
    churn.append(advise(cid, p1, a1))
    churn.append(advise(cid, p2, a2))
    churn.append("ROLLBACK steps=1")
    churn.append("REPORT client=" + cid)
    churn.append("FILTER limit=5")
    churn.append("LEADERBOARD k=5")
    churn.append("ROLLBACK steps=2")
    churn.append(register(cid, "Fresh-{0}".format(cycle), 500000, "high"))
    churn.append(advise(cid, p3, a3 % 200000 + 1))
    churn.append("FILTER risk=high limit=3")
    churn.append("LEADERBOARD k=3")
churn.append("FILTER")
churn.append("EXIT")
emit("20_stress_adversarial_churn", "stress", "504-command create/advise/undo/query churn.", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p246_financial_advisor",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES_LIST,
}

os.makedirs(CASES, exist_ok=True)
with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
print("generated", len(CASES_LIST), "cases")
