"""Generate the deterministic Model-B case corpus and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"


def emit(case_id, tag, lines, description):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines).rstrip() + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    (CASES / (case_id + ".out")).write_text("", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def base_cases():
    cases = []
    cases.append(emit("01_smoke_basic", "smoke", [
        "OPEN S1 north 500000", "BUY S1 APPLE 20 100", "PRICE S1 APPLE 250",
        "STEP 3", "REPORT STORE S1", "EXIT",
    ], "Open one store, buy, price, sell and inspect."))
    cases.append(emit("02_smoke_workflow", "smoke", [
        "OPEN S1 west 600000", "OPEN S2 east 450000", "BUY S1 APPLE 30 100",
        "PRICE S1 APPLE 240", "BUY S2 PEAR 10 300", "PRICE S2 PEAR 900",
        "CAMPAIGN S2 20000 1000 5", "STEP 2", "REPORT ALL", "REPORT RANK 2",
        "EXIT",
    ], "Two-store campaign and sales workflow."))
    cases.append(emit("03_func_open_buy", "functional", [
        "OPEN B1 central 400000", "BUY B1 TEA 50 120", "BUY B1 COFFEE 20 400",
        "BUY B1 TEA 10 150", "PRICE B1 TEA 400", "PRICE B1 COFFEE 900",
        "REPORT STORE B1", "EXIT",
    ], "Weighted average inventory across repeated buys."))
    cases.append(emit("04_func_price_sales", "functional", [
        "OPEN P1 south 300000", "BUY P1 RICE 100 100", "PRICE P1 RICE 150",
        "STEP 1", "PRICE P1 RICE 900", "STEP 1", "REPORT STORE P1", "EXIT",
    ], "Price sensitivity and two selling turns."))
    cases.append(emit("05_func_campaign", "functional", [
        "OPEN C1 north 500000", "BUY C1 MUG 40 200", "PRICE C1 MUG 500",
        "CAMPAIGN C1 30000 1200 2", "STEP 1", "STEP 1", "STEP 1",
        "REPORT STORE C1", "EXIT",
    ], "Campaign lift expires after its configured days."))
    cases.append(emit("06_func_step_multi", "functional", [
        "OPEN M2 east 350000", "OPEN M1 east 350000", "OPEN M3 west 350000",
        "BUY M1 AA 12 100", "PRICE M1 AA 280", "BUY M2 BB 8 250",
        "PRICE M2 BB 700", "BUY M3 CC 5 3000", "PRICE M3 CC 3900",
        "STEP 2", "REPORT ALL", "EXIT",
    ], "Multi-store stepping with canonical report ordering."))
    cases.append(emit("07_func_undo", "functional", [
        "OPEN U1 west 500000", "BUY U1 ITEM 20 100", "PRICE U1 ITEM 300",
        "STEP 2", "UNDO 1", "REPORT ALL", "UNDO 1", "REPORT ALL",
        "UNDO 5", "REPORT STATS", "EXIT",
    ], "Rollback chain and over-range recovery."))
    cases.append(emit("08_func_report", "functional", [
        "OPEN R1 north 300000", "OPEN R2 north 300000", "OPEN R3 south 300000",
        "BUY R1 A 10 100", "PRICE R1 A 260", "BUY R2 B 4 500",
        "PRICE R2 B 1000", "STEP 2", "REPORT ALL", "REPORT STORE R1",
        "REPORT REGION north", "REPORT STATS", "EXIT",
    ], "All report renderers in one state."))
    cases.append(emit("09_func_rank", "functional", [
        "OPEN T1 r 300000", "OPEN T2 r 300000", "OPEN T3 r 300000",
        "BUY T1 A 10 100", "BUY T1 B 10 200", "PRICE T1 A 100",
        "PRICE T1 B 200", "BUY T2 C 10 300", "PRICE T2 C 300",
        "BUY T3 D 10 400", "PRICE T3 D 400", "STEP 1", "REPORT RANK 3",
        "EXIT",
    ], "Leaderboard tie-breaks by revenue and id."))
    cases.append(emit("10_func_region", "functional", [
        "OPEN G1 west 200000", "OPEN G2 east 200000", "OPEN G3 west 200000",
        "BUY G1 A 10 100", "PRICE G1 A 250", "BUY G2 B 5 200",
        "PRICE G2 B 600", "BUY G3 C 7 50", "PRICE G3 C 80", "STEP 2",
        "REPORT REGION west", "REPORT REGION north", "EXIT",
    ], "Region filter with populated and empty matches."))
    cases.append(emit("11_func_inventory_cycle", "functional", [
        "OPEN I1 east 250000", "BUY I1 X 10 100", "PRICE I1 X 200",
        "STEP 1", "BUY I1 X 10 300", "STEP 1", "BUY I1 X 2 999",
        "REPORT STORE I1", "EXIT",
    ], "Sell-then-rebuy inventory valuation cycle."))
    return cases


def boundary_cases():
    cases = []
    cases.append(emit("12_edge_empty", "boundary", [
        "", "   ", "REPORT ALL", "REPORT STATS", "REPORT RANK",
        "UNDO", "UNKNOWN", "REPORT STORE Z9", "EXIT",
    ], "Empty and absent-state reports plus empty undo."))
    cases.append(emit("13_edge_thresholds", "boundary", [
        "OPEN E1 r 9999", "OPEN E1 r 10000", "BUY E1 A 0 100",
        "BUY E1 A 501 100", "PRICE E1 A 0", "PRICE E1 A 10000001",
        "CAMPAIGN E1 99 100 1", "CAMPAIGN E1 100 4001 1",
        "CAMPAIGN E1 100 4000 0", "STEP 0", "STEP 31", "STEP 30",
        "REPORT STORE E1", "EXIT",
    ], "Inclusive and exclusive numeric thresholds."))
    cases.append(emit("14_edge_zero_neg_extremes", "boundary", [
        "OPEN Z1 r 100000", "OPEN Z2 r 1000000000", "BUY Z1 X 1 1",
        "PRICE Z1 X 1", "STEP 5", "BUY Z2 Y 500 1000000",
        "PRICE Z2 Y 10000000", "CAMPAIGN Z2 100 0 1", "STEP 3",
        "REPORT STORE Z1", "REPORT STORE Z2", "REPORT ALL", "EXIT",
    ], "Tiny and huge integer values with zero campaign lift."))
    cases.append(emit("15_edge_single_and_ties", "boundary", [
        "OPEN T1 r 100000", "BUY T1 A 10 100", "PRICE T1 A 100",
        "STEP 1", "REPORT STATS", "REPORT RANK 20", "REPORT REGION r",
        "EXIT",
    ], "Single-store statistics and oversized top-K request."))
    return cases


def control_cases():
    cases = []
    cases.append(emit("16_cf_early_exits", "control_flow", [
        "OPEN X1 north 500000", "OPEN X1 north 500000", "REPORT STATS",
        "EXIT", "OPEN AFTER north 500000", "REPORT ALL", "QUIT",
    ], "EXIT stops parsing before later commands are consumed."))
    cases.append(emit("17_cf_loop_continue_break", "control_flow", [
        "", "STEP 1", "FROBNICATE z", "   ", "OPEN L1 west 200000",
        "BUY L1 A bad 10", "BUY L1 A 5 100", "REPORT STORE L1", "UNDO 1",
        "REPORT ALL", "REPORT", "EXIT", "REPORT ALL",
    ], "Blank and invalid lines skipped while the loop continues."))
    return cases


def error_cases():
    cases = []
    cases.append(emit("18_err_syntax_args", "error_handling", [
        "WHAT", "OPEN A B C D E", "OPEN", "BUY S9 A 1", "PRICE S9 A",
        "CAMPAIGN S9 1 2", "STEP", "STEP 1 2", "UNDO -1", "UNDO 0",
        "REPORT NOPE", "EXIT",
    ], "Syntax, arity and numeric token rejection."))
    cases.append(emit("19_err_domain_recovery", "error_handling", [
        "OPEN D1 r 100000", "OPEN D1 r 100000", "OPEN D2 r 5000",
        "BUY D1 X 10 1000", "BUY D1 X 1000 1000000", "PRICE D1 X 0",
        "PRICE D1 NOPE 100", "CAMPAIGN D1 200000 500 2", "UNDO 1",
        "BUY D1 X 5 100", "PRICE D1 X 300", "STEP 2", "REPORT STORE D1",
        "EXIT",
    ], "Domain failures followed by successful recovery commands."))
    return cases


def stress_cases():
    rng = random.Random(7777)
    cases = []
    scale = []
    stores = ["S%02d" % i for i in range(1, 13)]
    skus = ["K1", "K2", "K3", "K4", "K5"]
    for sid in stores:
        scale.append("OPEN %s r%d 1000000" % (sid, rng.randint(1, 4)))
    while len(scale) < 720:
        sid = rng.choice(stores)
        sku = rng.choice(skus)
        pick = rng.randint(0, 7)
        if pick == 0:
            scale.append("BUY %s %s %d %d" % (sid, sku, rng.randint(1, 80),
                                               rng.randint(40, 600)))
        elif pick == 1:
            scale.append("PRICE %s %s %d" % (sid, sku, rng.randint(80, 1600)))
        elif pick == 2:
            scale.append("STEP %d" % rng.randint(1, 3))
        elif pick == 3:
            scale.append("CAMPAIGN %s %d %d %d" % (sid, rng.randint(100, 4000),
                                                    rng.randint(0, 2000),
                                                    rng.randint(1, 8)))
        elif pick == 4:
            scale.append("UNDO 1")
        elif pick == 5:
            scale.append("REPORT RANK 5")
        elif pick == 6:
            scale.append("REPORT STATS")
        else:
            scale.append("REPORT STORE %s" % sid)
    scale.append("REPORT ALL")
    scale.append("EXIT")
    cases.append(emit("20_stress_scale", "stress", scale,
                      "720 deterministic mixed operations over twelve stores."))

    churn = []
    for cycle in range(70):
        sid = "C%02d" % (cycle % 20)
        sku = "Z%d" % (cycle % 6 + 1)
        churn.append("OPEN %s r 300000" % sid)
        churn.append("BUY %s %s %d %d" % (sid, sku, cycle % 40 + 2,
                                          cycle % 500 + 50))
        churn.append("PRICE %s %s %d" % (sid, sku, cycle % 1200 + 100))
        churn.append("STEP %d" % (cycle % 3 + 1))
        churn.append("CAMPAIGN %s %d %d %d" % (sid, cycle % 3000 + 100,
                                                cycle % 1800, cycle % 8 + 1))
        churn.append("UNDO %d" % (cycle % 2 + 1))
        churn.append("REPORT RANK 2")
        churn.append("REPORT STORE %s" % sid)
    churn.append("REPORT STATS")
    churn.append("EXIT")
    cases.append(emit("21_stress_adversarial_churn", "stress", churn,
                      "560 interleaved create/update/sell/campaign/undo cycles."))
    return cases


def main():
    cases = base_cases() + boundary_cases() + control_cases() + error_cases()
    cases += stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p324_retail_empire",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated=%d" % len(cases))


if __name__ == "__main__":
    main()
