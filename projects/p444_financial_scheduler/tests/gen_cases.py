from pathlib import Path
import json
import random

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
CASES.mkdir(parents=True, exist_ok=True)
records = []


def add_case(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    records.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", "Basic add list summary undo", [
    "ADD salary INCOME 250000 1 employer",
    "ADD rent EXPENSE 120000 5 housing",
    "LIST 1 31",
    "SUMMARY 1 31",
    "UNDO",
    "LIST 1 31",
    "QUIT",
    "ADD ignored EXPENSE 1 1 nope",
])
add_case("02_smoke_workflow", "smoke", "Full command workflow", [
    "ADD a INCOME 90000 2 payroll",
    "ADD b EXPENSE 4500 3 utility",
    "ADD c EXPENSE 15000 7 food",
    "RANK 1 31 2 EXPENSE",
    "SUMMARY 1 31",
    "UPDATE b 5000 4 utility",
    "DELETE c",
    "UNDO",
    "UNDO",
    "LIST 1 31 INCOME",
])
add_case("03_func_crud", "functional", "Create read update delete", [
    "ADD alpha EXPENSE 1234 9 misc",
    "ADD beta INCOME 5000 10 gift",
    "LIST 9 10",
    "UPDATE alpha 4321 11 misc",
    "LIST 1 31",
    "DELETE beta",
    "LIST 1 31",
    "UNDO",
    "LIST 1 31 INCOME",
])
add_case("04_func_list_filters", "functional", "Range and kind filters", [
    "ADD a EXPENSE 10 1 one",
    "ADD b INCOME 20 5 two",
    "ADD c EXPENSE 30 10 three",
    "ADD d INCOME 40 20 four",
    "ADD e EXPENSE 50 31 five",
    "LIST 1 31",
    "LIST 5 20 INCOME",
    "LIST 6 9",
    "LIST 31 31",
    "LIST 1 31 EXPENSE",
])
add_case("05_func_rank_ties", "functional", "Ranking ties and top-k", [
    "ADD z EXPENSE 700 8 zed",
    "ADD y EXPENSE 700 8 why",
    "ADD x EXPENSE 700 4 ex",
    "ADD w EXPENSE 900 12 dub",
    "ADD i INCOME 900 2 inc",
    "RANK 1 31 4 EXPENSE",
    "RANK 1 31 2 INCOME",
    "RANK 1 31 2",
    "RANK 5 9 10 EXPENSE",
])
add_case("06_func_summary_stats", "functional", "Aggregate averages medians categories", [
    "ADD i1 INCOME 10000 1 pay",
    "ADD i2 INCOME 20000 15 pay",
    "ADD e1 EXPENSE 100 2 home",
    "ADD e2 EXPENSE 300 4 food",
    "ADD e3 EXPENSE 500 6 home",
    "ADD e4 EXPENSE 900 8 food",
    "SUMMARY 1 31",
    "SUMMARY 2 6",
    "SUMMARY 10 20",
    "UPDATE e2 301 4 food",
    "SUMMARY 1 31",
])
add_case("07_func_undo_chain", "functional", "Undo add update delete sequence", [
    "ADD base INCOME 100 2 job",
    "ADD temp EXPENSE 50 3 trial",
    "UPDATE base 200 4 job",
    "DELETE temp",
    "LIST 1 31",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "LIST 1 31",
])
add_case("08_func_cross_state", "functional", "State changes visible to all queries", [
    "ADD a EXPENSE 1000 1 bills",
    "ADD b INCOME 2000 2 salary",
    "ADD c EXPENSE 3000 3 bills",
    "LIST 1 2",
    "RANK 1 31 3 EXPENSE",
    "SUMMARY 1 31",
    "UPDATE c 500 4 travel",
    "DELETE a",
    "SUMMARY 1 31",
    "RANK 1 31 1",
])
add_case("09_func_update_delete", "functional", "Update kind preservation and delete restoration", [
    "ADD keep INCOME 77 7 cat",
    "UPDATE keep 88 8 cat",
    "LIST 1 31",
    "DELETE keep",
    "SUMMARY 1 31",
    "UNDO",
    "SUMMARY 1 31",
    "UPDATE keep 99 9 cat",
    "UNDO",
    "LIST 1 31",
])
add_case("10_func_multi_ranges", "functional", "Overlapping ranges and repeated ranking", [
    "ADD p EXPENSE 400 10 a",
    "ADD q EXPENSE 200 10 b",
    "ADD r INCOME 600 10 c",
    "ADD s EXPENSE 100 20 d",
    "RANK 1 15 10",
    "RANK 10 10 2",
    "SUMMARY 1 10",
    "SUMMARY 10 10",
    "LIST 10 20",
    "LIST 20 10",
])
add_case("11_edge_empty", "boundary", "Empty and whitespace input", ["", "   ", "\t"])
add_case("12_edge_thresholds", "boundary", "Inclusive boundaries and zero values", [
    "ADD first EXPENSE 0 1 zero",
    "ADD last EXPENSE 999999999 31 max",
    "ADD mid INCOME 1 15 one",
    "LIST 1 1",
    "LIST 31 31",
    "LIST 15 15",
    "RANK 1 31 1",
    "SUMMARY 1 31",
    "UPDATE first 0 1 zero",
])
add_case("13_edge_zero_neg_extremes", "boundary", "Negative numbers rejected gracefully", [
    "ADD neg EXPENSE -1 1 bad",
    "ADD day0 EXPENSE 1 0 bad",
    "ADD day32 EXPENSE 1 32 bad",
    "ADD ok EXPENSE 0 31 zero",
    "UPDATE ok -5 1 bad",
    "UPDATE ok 5 -1 bad",
    "LIST -1 31",
    "RANK 1 31 0",
    "SUMMARY 31 1",
])
add_case("14_edge_single_and_ties", "boundary", "Single row and full ties", [
    "ADD only EXPENSE 500 12 solo",
    "LIST 12 12",
    "RANK 12 12 5",
    "SUMMARY 12 12",
    "DELETE only",
    "UNDO",
    "ADD b EXPENSE 500 12 solo",
    "ADD c EXPENSE 500 12 solo",
    "RANK 1 31 3",
])
add_case("15_cf_early_exits", "control_flow", "Blank lines and QUIT early exit", [
    "",
    "ADD one EXPENSE 10 1 c",
    "",
    "LIST 1 31",
    "QUIT",
    "ADD two EXPENSE 20 2 c",
    "BOGUS",
])
add_case("16_cf_loop_continue_break", "control_flow", "Filtered scans and alternating paths", [
    "ADD a EXPENSE 5 1 alpha",
    "ADD b INCOME 50 2 alpha",
    "ADD c EXPENSE 15 3 beta",
    "ADD d EXPENSE 25 4 beta",
    "ADD e INCOME 100 5 gamma",
    "LIST 1 2 EXPENSE",
    "LIST 3 5 INCOME",
    "RANK 1 4 2 EXPENSE",
    "SUMMARY 2 4",
    "DELETE b",
    "LIST 1 31 INCOME",
    "ADD b INCOME 60 2 alpha",
])
add_case("17_err_syntax_args", "error_handling", "Arity and type failures", [
    "ADD",
    "ADD x EXPENSE",
    "ADD x BONUS 1 1 c",
    "ADD x EXPENSE nope 1 c",
    "UPDATE",
    "UPDATE missing 1 1 c",
    "DELETE",
    "LIST",
    "RANK",
    "SUMMARY",
    "UNDO now",
    "NOPE a b",
    "QUIT now",
])
add_case("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery", [
    "ADD dup EXPENSE 10 2 c",
    "ADD dup INCOME 20 3 c",
    "UPDATE absent 1 1 c",
    "DELETE absent",
    "LIST 20 1",
    "RANK 20 1 2",
    "SUMMARY 20 1",
    "ADD valid INCOME 500 4 pay",
    "LIST 20 1",
    "LIST 1 31",
    "SUMMARY 20 1",
    "SUMMARY 1 31",
])
rng = random.Random(2026)
scale_lines = []
for i in range(150):
    amount = rng.randrange(0, 100000)
    day = rng.randrange(1, 32)
    kind = "INCOME" if i % 3 == 0 else "EXPENSE"
    cat = "cat" + str(i % 6)
    scale_lines.append(f"ADD e{i:03d} {kind} {amount} {day} {cat}")
active = set(f"e{i:03d}" for i in range(150))
extra = 0
for step in range(450):
    choice = rng.randrange(7)
    if choice == 0 and active:
        ident = rng.choice(sorted(active))
        scale_lines.append(f"UPDATE {ident} {rng.randrange(0, 100000)} {rng.randrange(1, 32)} cat{rng.randrange(6)}")
    elif choice == 1 and active:
        ident = rng.choice(sorted(active))
        scale_lines.append("DELETE " + ident)
        active.discard(ident)
    elif choice == 2:
        ident = f"x{step:03d}"
        scale_lines.append(f"ADD {ident} EXPENSE {rng.randrange(0, 50000)} {rng.randrange(1, 32)} cat{rng.randrange(6)}")
        active.add(ident)
    elif choice == 3:
        low = rng.randrange(1, 32)
        high = rng.randrange(low, 32)
        scale_lines.append(f"LIST {low} {high}")
    elif choice == 4:
        low = rng.randrange(1, 32)
        high = rng.randrange(low, 32)
        scale_lines.append(f"RANK {low} {high} {rng.randrange(1, 8)}")
    elif choice == 5:
        low = rng.randrange(1, 32)
        high = rng.randrange(low, 32)
        scale_lines.append(f"SUMMARY {low} {high}")
    else:
        scale_lines.append("UNDO")
add_case("19_stress_scale", "stress", "600 deterministic mixed operations", scale_lines)

churn_lines = []
churn_active = set()
for i in range(40):
    ident = f"p{i:03d}"
    churn_lines.append(f"ADD {ident} EXPENSE {rng.randrange(100, 9000)} {rng.randrange(1, 32)} c{i % 4}")
    churn_active.add(ident)
for step in range(460):
    choice = rng.randrange(6)
    if choice == 0 and churn_active:
        ident = rng.choice(sorted(churn_active))
        churn_lines.append(f"UPDATE {ident} {rng.randrange(0, 9000)} {rng.randrange(1, 32)} c{rng.randrange(4)}")
    elif choice == 1 and churn_active:
        ident = rng.choice(sorted(churn_active))
        churn_lines.append("DELETE " + ident)
        churn_active.discard(ident)
    elif choice == 2:
        ident = f"q{step:03d}"
        churn_lines.append(f"ADD {ident} INCOME {rng.randrange(0, 9000)} {rng.randrange(1, 32)} c{rng.randrange(4)}")
        churn_active.add(ident)
    elif choice == 3:
        churn_lines.append(f"RANK 1 31 {rng.randrange(1, 12)} EXPENSE")
    elif choice == 4:
        churn_lines.append("UNDO")
    else:
        low = rng.randrange(1, 32)
        churn_lines.append(f"LIST {low} {min(31, low + rng.randrange(0, 8))} INCOME")
add_case("20_stress_adversarial_churn", "stress", "500 interleaved mutations queries and undo", churn_lines)

manifest = {
    "schema_version": "2.0",
    "task_id": "p444_financial_scheduler",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": records,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2), encoding="utf-8")
print("generated", len(records), "cases")
print("scale_commands", len(scale_lines), "churn_commands", len(churn_lines))
