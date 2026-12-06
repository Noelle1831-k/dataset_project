import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
TYPES = ("INVOICE", "RECEIPT", "PAYMENT", "TAX")
DATES = ("20240131", "20251231", "20260101", "20260228", "20261231", "20270229", "21001231")


def stress_scale():
    rng = random.Random(2026)
    cmds = []
    for step in range(650):
        pick = rng.randint(0, 99)
        doc_id = "S%03d" % (step % 180)
        dtype = TYPES[rng.randint(0, 3)]
        amount = rng.randint(0, 500000)
        due = DATES[rng.randint(0, len(DATES) - 1)]
        tag = "batch_%d" % (step % 7)
        if pick < 45:
            cmds.append("ADD %s %s %d %s %s" % (doc_id, dtype, amount, due, tag))
        elif pick < 65:
            cmds.append("UPDATE %s %d %s %s" % (doc_id, amount, due, tag))
        elif pick < 77:
            cmds.append("DELETE %s" % doc_id)
        elif pick < 85:
            cmds.append("UNDO")
        elif pick < 91:
            status = "ACTIVE" if rng.randint(0, 1) == 0 else "EXPIRED"
            cmds.append("LIST %s %s" % (TYPES[rng.randint(0, 3)], status))
        elif pick < 95:
            cmds.append("TOP 5 %s" % ("ALL" if rng.randint(0, 2) == 0 else dtype))
        else:
            cmds.append("STATS %s" % ("ALL" if rng.randint(0, 1) == 0 else dtype))
    cmds.append("STATS ALL")
    cmds.append("QUIT")
    return "\n".join(cmds) + "\n"


def stress_churn():
    rng = random.Random(2027)
    cmds = []
    for step in range(600):
        pick = rng.randint(0, 99)
        slot = rng.randint(0, 90)
        doc_id = "C%02d" % slot
        dtype = TYPES[rng.randint(0, 3)]
        amount = rng.randint(0, 900000)
        due = DATES[rng.randint(0, len(DATES) - 1)]
        tag = "x%d" % (step % 11)
        if pick < 38:
            cmds.append("ADD %s %s %d %s %s" % (doc_id, dtype, amount, due, tag))
        elif pick < 56:
            cmds.append("UPDATE %s %d %s %s" % (doc_id, amount, due, tag))
        elif pick < 68:
            cmds.append("DELETE %s" % doc_id)
        elif pick < 79:
            cmds.append("UNDO")
        elif pick < 88:
            cmds.append("LIST %s ALL" % dtype)
        elif pick < 94:
            cmds.append("TOP %d %s" % (rng.randint(1, 7), dtype))
        else:
            cmds.append("STATS %s" % ("ALL" if rng.randint(0, 2) == 0 else dtype))
    cmds.append("STATS ALL")
    cmds.append("QUIT")
    return "\n".join(cmds) + "\n"


INPUTS = {
    "01_smoke_basic": """ADD INV001 INVOICE 125000 20261231 q4
ADD RCP001 RECEIPT 5000 20251231 ops
LIST ALL ALL
STATS ALL
QUIT
""",
    "02_smoke_workflow": """ADD w1 INVOICE 100 20260101 alpha
ADD w2 TAX 250 20260201 beta
UPDATE w1 300 20260301 alpha
DELETE w2
LIST INVOICE ALL
TOP 3 ALL
STATS ALL
UNDO
LIST INVOICE ALL
STATS ALL
QUIT
""",
    "03_func_add_list": """ADD f1 INVOICE 10000 20261001 north
ADD f2 RECEIPT 250 20260210 south
ADD f3 PAYMENT 9900 20241231 west
ADD f4 TAX 1 20260101 east
LIST ALL ALL
LIST RECEIPT ALL
TOP 2 INVOICE
STATS INVOICE
QUIT
""",
    "04_func_update_history": """ADD u1 INVOICE 1000 20260101 old
ADD u2 TAX 500 20260501 old
ADD u3 PAYMENT 700 20260101 old
UPDATE u1 9000 20270101 fresh
UPDATE u2 1500 20251231 archived
UPDATE u3 750 20260201 newer
LIST ALL ALL
TOP 2 ALL
STATS ALL
UNDO
LIST PAYMENT ALL
UNDO
STATS ALL
QUIT
""",
    "05_func_delete_undo": """ADD d1 RECEIPT 400 20260601 keep
ADD d2 INVOICE 800 20251201 remove
ADD d3 TAX 1200 20260101 hold
DELETE d2
DELETE d3
LIST ALL ALL
STATS ALL
UNDO
STATS ALL
UNDO
LIST ALL ALL
DELETE missing
UNDO
STATS ALL
QUIT
""",
    "06_func_list_filters": """ADD q1 INVOICE 10 20251231 old
ADD q2 INVOICE 20 20260101 current
ADD q3 PAYMENT 30 20241231 old
ADD q4 PAYMENT 40 21001231 future
ADD q5 TAX 0 20260102 current
LIST ALL ACTIVE
LIST ALL EXPIRED
LIST PAYMENT EXPIRED
LIST TAX ACTIVE
LIST BOND ALL
STATS PAYMENT
QUIT
""",
    "07_func_top_ranking_ties": """ADD b1 PAYMENT 500 20250201 tb
ADD a1 PAYMENT 500 20250201 ta
ADD c1 PAYMENT 500 20250101 tc
ADD e1 INVOICE 500 20250101 te
ADD d1 TAX 900 20251231 td
TOP 4 PAYMENT
TOP 10 ALL
TOP 2 TAX
STATS ALL
QUIT
""",
    "08_func_stats_aggregates": """ADD a1 INVOICE 100 20250101 x
ADD a2 INVOICE 200 20260101 x
ADD a3 INVOICE 300 20251231 x
ADD a4 INVOICE 400 20260101 x
ADD a5 INVOICE 500 20241231 x
ADD b1 TAX 101 20251231 y
ADD b2 TAX 200 20260101 y
ADD b3 TAX 302 20260101 y
STATS INVOICE
STATS TAX
STATS ALL
STATS RECEIPT
QUIT
""",
    "09_func_history_limit_rollback": "\n".join(
        ["ADD H%02d INVOICE %d 20261231 t%d" % (i, i * 10, i) for i in range(70)]
        + ["UNDO"] * 64
        + ["LIST ALL ALL", "STATS ALL", "UNDO"]
    ) + "\nQUIT\n",
    "10_func_cross_command": """ADD x1 INVOICE 50 20251231 base
ADD x2 RECEIPT 60 20260101 base
ADD x3 TAX 70 20260201 base
UPDATE x1 500 20260301 changed
TOP 3 ALL
DELETE x2
STATS ALL
UNDO
UPDATE x3 700 20240101 late
LIST ALL ALL
TOP 2 ALL
UNDO
UNDO
STATS ALL
QUIT
""",
    "11_edge_empty": "   \n\n\t\nQUIT\n",
    "12_edge_thresholds": """ADD t1 INVOICE 0 20251231 old
ADD t2 INVOICE 0 20260101 edge
ADD t3 INVOICE 0 20260102 new
LIST ALL ACTIVE
LIST ALL EXPIRED
STATS ALL
TOP 1 ALL
STATS INVOICE
QUIT
""",
    "13_edge_zero_neg_extremes": """ADD z0 TAX 0 20260101 zero
ADD z1 TAX 1000000000 21001231 huge
ADD z2 INVOICE -1 20260101 bad
ADD z3 INVOICE 1000000001 20260101 bad
ADD z4 INVOICE 5 20260230 bad
ADD z5 INVOICE 5 20250229 bad
ADD z6 INVOICE 5 20240229 leap
ADD z7 INVOICE 5 20000101 floor
TOP 0 ALL
LIST ALL ALL
STATS TAX
STATS ALL
QUIT
""",
    "14_edge_single_and_ties": """ADD o1 INVOICE 777 20260101 only
ADD o2 TAX 777 20260101 second
ADD o3 TAX 777 20260101 third
TOP 5 ALL
TOP 5 INVOICE
LIST TAX ALL
STATS RECEIPT
STATS TAX
QUIT
""",
    "15_cf_early_exits": """ADD e1 INVOICE 10 20260101 first
FROB e1
QUIT
ADD e2 INVOICE 20 20260101 ignored
LIST ALL ALL
STATS ALL
""",
    "16_cf_loop_continue_break": """

ADD c1 INVOICE 10 20260101 one

ADD c2 TAX 20 20260201 two
UPDATE c1 70 20250101 three
DELETE c2
UNDO
DELETE c1
UNDO
UNDO
UNDO
LIST ALL ALL
STATS ALL
QUIT
""",
    "17_err_syntax_args": """ADD
ADD a INVOICE 100 20260101
ADD a INVOICE 100 20260101 tag extra
UPDATE a 100
DELETE
UNDO x
LIST ALL
TOP ALL ALL
STATS
FOO a b
ADD a INVOICE 100 20260101 tag
ADD a INVOICE 100 20260101 tag
LIST ALL ALL
QUIT
""",
    "18_err_domain_recovery": """ADD bad/c INVOICE 10 20260101 t
ADD g1 BOND 10 20260101 t
ADD g2 INVOICE 10 20261301 t
ADD g3 INVOICE 10 20260229 t
ADD g4 INVOICE 10 20260101 t!
ADD bad-id INVOICE 10 20260101 t
ADD g5 INVOICE -5 20260101 t
ADD g6 INVOICE 2000000000 20260101 t
UPDATE ghost 10 20260101 t
DELETE ghost
ADD good1 INVOICE 100 20260101 ok
UPDATE good1 200 20251231 moved
LIST ALL ALL
UNDO
STATS ALL
QUIT
""",
    "19_stress_scale": stress_scale(),
    "20_stress_adversarial_churn": stress_churn(),
}

DESCRIPTIONS = {
    "01_smoke_basic": "Add two documents, list all, and aggregate totals.",
    "02_smoke_workflow": "Update and delete with undo across mixed document types.",
    "03_func_add_list": "Every document type plus filtered listing and top ranking.",
    "04_func_update_history": "Successive updates and reverse-order rollback.",
    "05_func_delete_undo": "Delete failures, cascading deletes, and restoration.",
    "06_func_list_filters": "Type and expiration filters around the reference date.",
    "07_func_top_ranking_ties": "Ranking tie-breakers by amount, due date, then ID.",
    "08_func_stats_aggregates": "Odd and even medians, means, extrema, and active counts.",
    "09_func_history_limit_rollback": "History cap retains the latest 64 mutations.",
    "10_func_cross_command": "Interleaved mutations, rankings, stats, and multi-undo.",
    "11_edge_empty": "Empty and whitespace-only input exits cleanly.",
    "12_edge_thresholds": "Reference-date boundary and zero amount semantics.",
    "13_edge_zero_neg_extremes": "Zero, maximum, negative, invalid dates, and k=0.",
    "14_edge_single_and_ties": "Single-record lists, ties, and empty type stats.",
    "15_cf_early_exits": "QUIT stops processing immediately; prior error still reported.",
    "16_cf_loop_continue_break": "Blank-line skipping, recovery, and stacked undo.",
    "17_err_syntax_args": "Wrong arity, unknown commands, and duplicate IDs.",
    "18_err_domain_recovery": "Domain validation errors followed by valid recovery.",
    "19_stress_scale": "650 deterministic mixed commands at scale.",
    "20_stress_adversarial_churn": "600 churn commands with updates, deletes, and undo.",
}


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for index, case_id in enumerate(INPUTS, start=1):
        text = INPUTS[case_id]
        input_path = CASES / (case_id + ".in")
        input_path.write_text(text, encoding="utf-8")
        tag = case_id.split("_", 1)[1]
        if case_id.startswith("01_") or case_id.startswith("02_"):
            tag = "smoke"
        elif case_id.startswith("03_") or case_id.startswith("04_") or case_id.startswith("05_"):
            tag = "functional"
        elif case_id.startswith("06_") or case_id.startswith("07_") or case_id.startswith("08_"):
            tag = "functional"
        elif case_id.startswith("09_") or case_id.startswith("10_"):
            tag = "functional"
        elif case_id.startswith("11_") or case_id.startswith("12_") or case_id.startswith("13_"):
            tag = "boundary"
        elif case_id.startswith("14_"):
            tag = "boundary"
        elif case_id.startswith("15_") or case_id.startswith("16_"):
            tag = "control_flow"
        elif case_id.startswith("17_") or case_id.startswith("18_"):
            tag = "error_handling"
        else:
            tag = "stress"
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": DESCRIPTIONS[case_id],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p136_financial_document_manager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
