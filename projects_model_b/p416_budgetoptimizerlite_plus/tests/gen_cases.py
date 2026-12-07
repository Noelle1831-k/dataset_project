"""Generate deterministic Model-B budget protocol cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(7777)
ENTRIES = []


def add(case_id, tag, description, lines):
    """Write one input file and append its manifest record."""
    text = "\n".join(lines).rstrip("\n") + "\n"
    path = CASES / (case_id + ".in")
    path.write_text(text, encoding="utf-8")
    ENTRIES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + path.name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


add(
    "01_smoke_basic",
    "smoke",
    "Register one plan, post entries, and inspect the report.",
    [
        "REGISTER id=alice income=250000 goal=50000",
        "RECORD id=alice kind=expense category=housing amount=90000",
        "RECORD id=alice kind=expense category=food amount=30000",
        "RECORD id=alice kind=income category=freelance amount=15000",
        "REPORT id=alice",
        "RANK metric=remaining limit=3",
        "EXIT",
    ],
)
add(
    "02_smoke_workflow",
    "smoke",
    "Exercise create, mutate, report, rollback, remove, and quit.",
    [
        "REGISTER id=main income=180000 goal=40000",
        "RECORD id=main kind=expense category=rent amount=70000",
        "UPDATE id=main goal=60000",
        "REPORT id=main",
        "ROLLBACK steps=1",
        "REPORT id=main",
        "REMOVE id=main",
        "REPORT id=main",
        "RANK metric=remaining",
        "QUIT",
    ],
)
add(
    "03_func_register_record",
    "functional",
    "Base income plus ledger income and expenses feed the report.",
    [
        "REGISTER id=adventurer income=120000 goal=30000",
        "RECORD id=adventurer kind=expense category=gear amount=15000",
        "RECORD id=adventurer kind=expense category=food amount=9000",
        "RECORD id=adventurer kind=income category=quest amount=25000",
        "RECORD id=adventurer kind=expense category=travel amount=12000",
        "REPORT id=adventurer",
        "EXIT",
    ],
)
add(
    "04_func_update_remove",
    "functional",
    "Update one and both budget fields, then remove a plan.",
    [
        "REGISTER id=one income=90000 goal=20000",
        "REGISTER id=two income=40000 goal=8000",
        "REGISTER id=three income=75000 goal=15000",
        "UPDATE id=one income=110000 goal=25000",
        "UPDATE id=two goal=12000",
        "RECORD id=two kind=expense category=food amount=5000",
        "REPORT id=one",
        "REMOVE id=three",
        "REPORT id=two",
        "RANK metric=remaining limit=2",
        "EXIT",
    ],
)
add(
    "05_func_report_categories",
    "functional",
    "Category aggregation is sorted and expense-only.",
    [
        "REGISTER id=house income=200000 goal=45000",
        "RECORD id=house kind=expense category=utility amount=12000",
        "RECORD id=house kind=expense category=food amount=23000",
        "RECORD id=house kind=expense category=rent amount=50000",
        "RECORD id=house kind=expense category=food amount=7000",
        "RECORD id=house kind=income category=refund amount=3000",
        "RECORD id=house kind=income category=refund amount=2000",
        "REPORT id=house",
        "EXIT",
    ],
)
add(
    "06_func_rank_metrics",
    "functional",
    "Rankings over every supported metric with mixed plans.",
    [
        "REGISTER id=p1 income=90000 goal=30000",
        "RECORD id=p1 kind=expense category=a amount=20000",
        "REGISTER id=p2 income=50000 goal=10000",
        "RECORD id=p2 kind=expense category=b amount=45000",
        "REGISTER id=p3 income=120000 goal=0",
        "REGISTER id=p4 income=0 goal=5000",
        "RECORD id=p4 kind=expense category=c amount=1000",
        "RANK metric=remaining limit=4",
        "RANK metric=expenses limit=3",
        "RANK metric=savings limit=4",
        "RANK metric=utilization limit=4",
        "EXIT",
    ],
)
add(
    "07_func_rank_order_range",
    "functional",
    "Ascending order and inclusive min/max range predicates.",
    [
        "REGISTER id=a income=100000 goal=20000",
        "RECORD id=a kind=expense category=x amount=10000",
        "REGISTER id=b income=100000 goal=20000",
        "RECORD id=b kind=expense category=x amount=45000",
        "REGISTER id=c income=100000 goal=20000",
        "RECORD id=c kind=expense category=x amount=85000",
        "REGISTER id=d income=100000 goal=20000",
        "RECORD id=d kind=expense category=x amount=99000",
        "RANK metric=remaining order=asc limit=10",
        "RANK metric=expenses min=50000 max=90000 order=desc",
        "RANK metric=utilization min=5000 max=9000 order=asc limit=2",
        "RANK metric=remaining min=-100 max=-1",
        "EXIT",
    ],
)
add(
    "08_func_rollback_chain",
    "functional",
    "Nested snapshot restore and clamping of oversized rollback.",
    [
        "REGISTER id=chain income=100000 goal=20000",
        "RECORD id=chain kind=expense category=a amount=10000",
        "UPDATE id=chain goal=40000",
        "RECORD id=chain kind=income category=b amount=5000",
        "ROLLBACK steps=2",
        "REPORT id=chain",
        "ROLLBACK steps=9",
        "RANK metric=remaining",
        "ROLLBACK",
        "EXIT",
    ],
)
add(
    "09_func_rollback_sequence",
    "functional",
    "Rollback also restores the next record sequence counter.",
    [
        "REGISTER id=seq income=50000 goal=10000",
        "RECORD id=seq kind=expense category=a amount=100",
        "RECORD id=seq kind=expense category=b amount=200",
        "RECORD id=seq kind=income category=c amount=300",
        "RECORD id=seq kind=expense category=d amount=400",
        "ROLLBACK steps=2",
        "RECORD id=seq kind=expense category=e amount=500",
        "REPORT id=seq",
        "EXIT",
    ],
)
add(
    "10_func_cross_state",
    "functional",
    "Income updates combine with later entries and savings metrics.",
    [
        "REGISTER id=mix income=100000 goal=50000",
        "RECORD id=mix kind=expense category=food amount=20000",
        "RECORD id=mix kind=income category=bonus amount=30000",
        "UPDATE id=mix income=150000 goal=60000",
        "RECORD id=mix kind=expense category=travel amount=40000",
        "REPORT id=mix",
        "UPDATE id=mix goal=0",
        "REPORT id=mix",
        "RANK metric=savings limit=1",
        "EXIT",
    ],
)
add(
    "11_edge_empty",
    "boundary",
    "Empty state, blank input, zero budget, and missing rollback history.",
    [
        "",
        "RANK metric=remaining",
        "",
        "REPORT id=ghost",
        "ROLLBACK",
        "REGISTER id=empty income=0 goal=0",
        "REPORT id=empty",
        "RANK metric=expenses limit=0",
        "EXIT",
    ],
)
add(
    "12_edge_thresholds",
    "boundary",
    "Exact warning, goal, over-budget, and zero-income thresholds.",
    [
        "REGISTER id=near income=100000 goal=50000",
        "RECORD id=near kind=expense category=x amount=79999",
        "REGISTER id=warn income=100000 goal=50000",
        "RECORD id=warn kind=expense category=x amount=80000",
        "REGISTER id=met income=100000 goal=20000",
        "RECORD id=met kind=expense category=x amount=80000",
        "REGISTER id=miss income=100000 goal=20001",
        "RECORD id=miss kind=expense category=x amount=80000",
        "REGISTER id=over income=100000 goal=0",
        "RECORD id=over kind=expense category=x amount=100001",
        "REGISTER id=zero income=0 goal=100",
        "RECORD id=zero kind=expense category=x amount=1",
        "REPORT id=near",
        "REPORT id=warn",
        "REPORT id=met",
        "REPORT id=miss",
        "REPORT id=over",
        "REPORT id=zero",
        "EXIT",
    ],
)
add(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Maximum cents, zero updates, negative remaining, and negative range.",
    [
        "REGISTER id=max income=1000000000000 goal=0",
        "RECORD id=max kind=expense category=all amount=1000000000000",
        "RECORD id=max kind=expense category=all amount=0",
        "REGISTER id=none income=0 goal=0",
        "RECORD id=none kind=expense category=tiny amount=1",
        "REPORT id=max",
        "REPORT id=none",
        "RANK metric=remaining min=-2000000000000 max=-1 order=asc",
        "UPDATE id=none income=5",
        "REPORT id=none",
        "EXIT",
    ],
)
add(
    "14_edge_single_and_ties",
    "boundary",
    "Tie-breaking, single-plan limits, and invalid rank filters.",
    [
        "REGISTER id=zeta income=100000 goal=20000",
        "RECORD id=zeta kind=expense category=t amount=20000",
        "REGISTER id=alpha income=100000 goal=20000",
        "RECORD id=alpha kind=expense category=t amount=20000",
        "REGISTER id=mike income=100000 goal=20000",
        "RECORD id=mike kind=expense category=t amount=20000",
        "REGISTER id=delta income=100000 goal=20000",
        "RECORD id=delta kind=expense category=t amount=30000",
        "RANK metric=remaining limit=2",
        "RANK metric=expenses order=asc limit=10",
        "RANK metric=expenses limit=0",
        "RANK metric=missing",
        "RANK metric=remaining min=5 max=1",
        "REPORT id=delta",
        "EXIT",
    ],
)
add(
    "15_cf_early_exits",
    "control_flow",
    "Invalid early-exit forms recover before a valid QUIT.",
    [
        "REGISTER id=flow income=80000 goal=20000",
        "REPORT id=flow",
        "EXIT extra",
        "REPORT id=missing",
        "QUIT now",
        "RECORD id=flow kind=expense category=a amount=1000",
        "REPORT id=flow",
        "QUIT",
    ],
)
add(
    "16_cf_loop_continue_break",
    "control_flow",
    "Alternating guard failures and valid commands inside the line loop.",
    [
        "REGISTER id=cf income=100000 goal=30000",
        "RECORD id=cf kind=expense category=food amount=1000",
        "",
        "RECORD id=cf kind=expense category=food amount=-1",
        "RECORD id=cf kind=expense category=food amount=9000",
        "UPDATE id=cf goal=abc",
        "UPDATE id=cf goal=25000",
        "RANK metric=remaining limit=1",
        "REPORT id=cf",
        "EXIT",
    ],
)
add(
    "17_err_syntax_args",
    "error_handling",
    "Malformed tokens, duplicate keys, bad numbers, and valid recovery.",
    [
        "BOGUS id=x",
        "REGISTER id=x",
        "REGISTER id=x income=1 goal=1 income=2",
        "REGISTER id=x income=abc goal=1",
        "REGISTER id=x income=-1 goal=1",
        "REGISTER id=x income=1 goal=1 extra=7",
        "REGISTER id=bad! income=1 goal=1",
        "REGISTER id=x income=1 goal=1",
        "RECORD id=x kind=refund category=food amount=5",
        "RECORD id=x kind=expense category=! amount=5",
        "RECORD id=x kind=expense category=food amount=0",
        "RECORD id=x kind=expense category=food amount=1.5",
        "RECORD id=x kind=expense category=food amount=99999999999999",
        "REPORT id=x",
        "EXIT",
    ],
)
add(
    "18_err_domain_recovery",
    "error_handling",
    "Domain failures followed by valid recovery and snapshot rollback.",
    [
        "RECORD id=ghost kind=expense category=food amount=10",
        "UPDATE id=ghost income=5",
        "REMOVE id=ghost",
        "REPORT id=ghost",
        "ROLLBACK",
        "REGISTER id=ghost income=1000 goal=100",
        "RECORD id=ghost kind=expense category=food amount=50",
        "UPDATE id=ghost income=-1",
        "UPDATE id=ghost",
        "REPORT id=ghost",
        "ROLLBACK steps=0",
        "ROLLBACK steps=abc",
        "ROLLBACK steps=2",
        "REPORT id=ghost",
        "REGISTER id=safe income=50000 goal=10000",
        "REPORT id=safe",
        "EXIT",
    ],
)

stress_19 = []
for index in range(8):
    stress_19.append(
        "REGISTER id=p%d income=%d goal=%d"
        % (index, 100000 + index * 5000, 10000 + index * 1000)
    )
for index in range(600):
    plan = "p%d" % (index % 8)
    category = ("food", "rent", "travel", "gear", "utility")[index % 5]
    amount = (index * 137) % 5000 + 1
    kind = "income" if index % 9 == 0 else "expense"
    stress_19.append(
        "RECORD id=%s kind=%s category=%s amount=%d"
        % (plan, kind, category, amount)
    )
for index in range(8):
    stress_19.append("REPORT id=p%d" % index)
stress_19.append("RANK metric=remaining limit=4")
stress_19.append("RANK metric=utilization order=asc limit=3")
stress_19.append("EXIT")
add("19_stress_scale", "stress", "Eight plans with six hundred ledger entries.", stress_19)

stress_20 = []
for index in range(6):
    stress_20.append(
        "REGISTER id=c%d income=%d goal=%d"
        % (index, 60000 + index * 7000, 5000 + index * 500)
    )
for index in range(680):
    base = "c%d" % (index % 6)
    mode = index % 12
    if mode == 0:
        stress_20.append(
            "REGISTER id=n%d income=%d goal=%d"
            % (index, 20000 + (index * 13) % 80000, (index * 7) % 15000)
        )
    elif mode == 1:
        stress_20.append(
            "RECORD id=%s kind=expense category=cat%d amount=%d"
            % (base, index % 4, (index * 31) % 4000 + 1)
        )
    elif mode == 2:
        stress_20.append(
            "UPDATE id=%s income=%d goal=%d"
            % (base, 50000 + (index * 101) % 90000, (index * 17) % 20000)
        )
    elif mode == 3:
        stress_20.append("REPORT id=%s" % base)
    elif mode == 4:
        stress_20.append("REMOVE id=%s" % base)
    elif mode == 5:
        stress_20.append("ROLLBACK")
    elif mode == 6:
        stress_20.append("RANK metric=savings limit=%d" % (index % 9 + 1))
    elif mode == 7:
        stress_20.append("REGISTER id=c%d income=1 goal=1" % (index % 6))
    elif mode == 8:
        stress_20.append("RECORD id=missing%d kind=expense category=x amount=1" % index)
    elif mode == 9:
        stress_20.append("UPDATE id=c%d income=%d" % (index % 6, 1000 + index))
    elif mode == 10:
        stress_20.append("REPORT id=absent%d" % index)
    else:
        stress_20.append("ROLLBACK steps=2")
stress_20.append("EXIT")
add("20_stress_adversarial_churn", "stress", "Interleaved CRUD, rollback, rank, and error churn.", stress_20)

manifest = {
    "schema_version": "2.0",
    "task_id": "p416_budgetoptimizerlite_plus",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
)
print("generated cases=%d" % len(ENTRIES))
