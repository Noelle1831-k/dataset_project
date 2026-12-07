"""Deterministic case generator for the Vendor Management System (Model-B)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
SEED = 7777

CATS = ["IT", "HR", "LOGISTICS", "FACILITIES", "FINANCE", "SECURITY"]


def block(text):
    """Normalize a literal command body into a newline terminated blob."""
    lines = [line.strip() for line in text.strip().splitlines() if line.strip()]
    return "\n".join(lines) + "\n"


def build_cases():
    """Return the full (id, tag, description, body) case list."""
    cases = []
    cases.append(("01_smoke_basic", "smoke", "register three vendors, rate, filter and report", block("""
REGISTER id=V001 name=Northwind tier=2 category=LOGISTICS spend=120000
REGISTER id=V002 name=Contoso tier=1 category=IT spend=450000
REGISTER id=V003 name=Fabrikam tier=3 category=FACILITIES spend=80000
RATE V001 score=90
RATE V002 score=76
RATE V003 score=58
FILTER status = ACTIVE sort=spend dir=desc limit=2
REPORT
EXIT
""")))
    cases.append(("02_smoke_workflow", "smoke", "probation, suspension and rollback lifecycle", block("""
REGISTER id=V010 name=Globex tier=4 category=STAFFING spend=100000

RATE V010 score=35
RATE V010 score=30
REPORT group=status
UPDATE V010 status=PROBATION
RATE V010 score=72
UPDATE V010 status=ACTIVE reason=recovered
ROLLBACK n=1
FILTER tier = 4 sort=perf dir=asc
QUIT
""")))
    cases.append(("03_func_register_matrix", "functional", "registration matrix across tiers and duplicate guard", block("""
REGISTER id=A01 name=Alpha tier=1 category=IT spend=0
REGISTER id=A02 name=Beta tier=2 category=IT spend=50000
REGISTER id=A03 name=Gamma tier=3 category=HR spend=99999
REGISTER id=A04 name=Delta tier=4 category=HR spend=100000
REGISTER id=A05 name=Epsilon tier=1 category=LOGISTICS spend=1000000
REGISTER id=A01 name=Zeta tier=1 category=IT spend=1
FILTER tier = 1 sort=id
FILTER category = HR sort=spend dir=desc
REPORT group=tier
EXIT
""")))
    cases.append(("04_func_update_fields", "functional", "whitelisted field updates and status transitions", block("""
REGISTER id=B01 name=Initech tier=1 category=IT spend=10000
UPDATE B01 name=InitechLabs tier=3 category=FINANCE spend=250000
UPDATE B01 status=PROBATION
UPDATE B01 status=SUSPENDED reason=audit_failure
UPDATE B01 status=ACTIVE
RATE B01 score=81
FILTER id = B01
REPORT
EXIT
""")))
    cases.append(("05_func_remove_journal", "functional", "remove followed by single and chained rollback replay", block("""
REGISTER id=C01 name=One tier=1 category=IT spend=1000
REGISTER id=C02 name=Two tier=2 category=IT spend=2000
REGISTER id=C03 name=Three tier=3 category=IT spend=3000
REGISTER id=C04 name=Four tier=4 category=IT spend=4000
REMOVE C02
FILTER status = ACTIVE sort=id
ROLLBACK n=1
FILTER status = ACTIVE sort=id
REMOVE C02
REMOVE C02
ROLLBACK n=2
REPORT
EXIT
""")))
    cases.append(("06_func_rate_policy", "functional", "rating thresholds drive probation and suspension alerts", block("""
REGISTER id=D01 name=Umbrella tier=2 category=SECURITY spend=100000
RATE D01 score=39
RATE D01 score=60
RATE D01 score=59
REPORT group=status
REGISTER id=D02 name=Wayne tier=3 category=SECURITY spend=99999
RATE D02 score=12
RATE D02 score=13
RATE D02 score=99
ROLLBACK n=1
REPORT
EXIT
""")))
    cases.append(("07_func_rollback_chain", "functional", "rollback depth accounting with mixed mutations", block("""
REGISTER id=E01 name=East tier=1 category=FINANCE spend=100000
REGISTER id=E02 name=West tier=2 category=FINANCE spend=100000
REGISTER id=E03 name=South tier=3 category=FINANCE spend=100000
RATE E01 score=90
UPDATE E01 spend=200000
ROLLBACK n=1
FILTER id = E01
ROLLBACK n=2
FILTER sort=id
ROLLBACK n=5
REPORT
EXIT
""")))
    cases.append(("08_func_filter_ops", "functional", "every filter operator on numeric and text fields", block("""
REGISTER id=F01 name=Ana tier=1 category=IT spend=10000
REGISTER id=F02 name=Bob tier=2 category=IT spend=60000
REGISTER id=F03 name=Cid tier=3 category=HR spend=120000
REGISTER id=F04 name=Dee tier=4 category=HR spend=240000
RATE F01 score=95
RATE F02 score=74
RATE F03 score=41
RATE F04 score=18
FILTER tier <= 2 sort=spend
FILTER spend >= 120000 sort=risk dir=desc
FILTER risk > 30 sort=id
FILTER perf != 74 sort=perf dir=desc
FILTER status = ACTIVE sort=name
FILTER category = HR
FILTER name = Cid
FILTER id = F04 limit=1
FILTER tier >= 3 limit=1 sort=spend dir=desc
EXIT
""")))
    cases.append(("09_func_sort_tiebreak", "functional", "equal sort keys must fall back to id ascending", block("""
REGISTER id=G04 name=Delta tier=2 category=IT spend=50000
REGISTER id=G02 name=Beta tier=2 category=IT spend=50000
REGISTER id=G03 name=Gamma tier=2 category=IT spend=50000
REGISTER id=G01 name=Alpha tier=2 category=IT spend=50000
RATE G01 score=50
RATE G02 score=50
RATE G03 score=50
RATE G04 score=50
FILTER tier = 2 sort=spend dir=desc
FILTER tier = 2 sort=status dir=desc
FILTER tier = 2 sort=name dir=desc
FILTER tier = 2 sort=perf dir=desc limit=3
REGISTER id=G05 name=Echo tier=2 category=IT spend=50000
FILTER tier = 2 sort=perf dir=desc limit=3
EXIT
""")))
    cases.append(("10_func_report_groups", "functional", "grouped statistical report with top-k trimming", block("""
REGISTER id=H01 name=Hawk tier=1 category=IT spend=10000
REGISTER id=H02 name=Heron tier=1 category=IT spend=20000
REGISTER id=H03 name=Ibis tier=2 category=HR spend=30000
REGISTER id=H04 name=Jay tier=3 category=HR spend=40000
REGISTER id=H05 name=Kite tier=4 category=FINANCE spend=50000
RATE H01 score=88
RATE H02 score=77
RATE H03 score=66
RATE H04 score=55
RATE H05 score=44
REPORT group=category
REPORT group=tier top=2
REPORT group=status top=1
REPORT
EXIT
""")))
    cases.append(("11_edge_empty", "boundary", "all commands against a pristine empty registry", block("""
REPORT
FILTER tier = 1
ROLLBACK n=1
REMOVE ZZZ
UPDATE ZZZ spend=1
RATE ZZZ score=50
REPORT group=status
REGISTER id=Z01 name=Solo tier=1 category=IT spend=0
REPORT
EXIT
""")))
    cases.append(("12_edge_thresholds", "boundary", "exact comparison boundaries for scores, spend and limits", block("""
REGISTER id=T01 name=Low tier=1 category=IT spend=99999
REGISTER id=T02 name=High tier=2 category=IT spend=100000
RATE T01 score=39
RATE T01 score=40
RATE T01 score=59
RATE T01 score=60
RATE T02 score=40
RATE T02 score=39
RATE T02 score=40
RATE T02 score=39
FILTER spend <= 99999 sort=id
FILTER spend > 99999 sort=id
FILTER spend >= 100000 sort=id
FILTER risk == 12 sort=id
FILTER perf < 45 sort=id
FILTER perf >= 45 sort=id
FILTER tier < 2 sort=id
FILTER tier <= 2 sort=id
FILTER tier != 1 sort=id
FILTER tier = 2 limit=1
REPORT group=status
EXIT
""")))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "zero, negative and maximum magnitude arguments", block("""
REGISTER id=N01 name=Zero tier=1 category=IT spend=0
RATE N01 score=0
REGISTER id=N02 name=Neg tier=2 category=IT spend=-1
REGISTER id=N03 name=Big tier=3 category=IT spend=10000000
REGISTER id=N04 name=Over tier=4 category=IT spend=10000001
RATE N01 score=-5
RATE N01 score=101
UPDATE N01 tier=0
UPDATE N01 tier=5
UPDATE N01 spend=-100
FILTER spend >= 0 sort=spend dir=asc
FILTER risk >= 0 sort=risk dir=desc
REPORT group=tier
FILTER spend = 0
EXIT
""")))
    cases.append(("14_edge_single_and_ties", "boundary", "single element registry and full rollback to empty", block("""
REGISTER id=S01 name=Single tier=4 category=SECURITY spend=10000000
RATE S01 score=100
RATE S01 score=0
FILTER tier = 4 sort=perf dir=desc
REPORT group=status top=1
ROLLBACK n=1
REPORT
ROLLBACK n=1
REPORT group=tier
ROLLBACK n=1
REPORT
EXIT
""")))
    cases.append(("15_cf_early_exits", "control_flow", "blank lines, mid-stream EXIT and trailing garbage", block("""

REGISTER id=X01 name=ExitTest tier=1 category=IT spend=5000

RATE X01 score=70

EXIT
REGISTER id=X02 name=AfterStop tier=2 category=IT spend=1
FILTER tier = 1
""")))
    cases.append(("16_cf_loop_continue_break", "control_flow", "interleaved blanks, guard clauses and bounded windows", block("""
REGISTER id=Y01 name=Ay tier=1 category=IT spend=1000

REGISTER id=Y02 name=Bee tier=2 category=IT spend=2000

FILTER tier >= 1 sort=spend dir=asc limit=1

RATE Y02 score=80
FILTER tier >= 1 sort=id limit=1
RATE Y02 score=20
RATE Y02 score=20
REPORT group=status top=1
FILTER status = SUSPENDED
UPDATE Y02 status=PROBATION
UPDATE Y02 status=ACTIVE
FILTER status = ACTIVE sort=perf dir=desc limit=1
QUIT
""")))
    cases.append(("17_err_syntax_args", "error_handling", "syntax and argument faults followed by recovery", block("""
REGISTER V01 name=Pos tier=1 category=IT spend=1
REGISTER id=Q01 name=NoTier category=IT spend=1
REGISTER id=Q02 name=NoSpend tier=1 category=IT
REGISTER id=Q03 name=Bad tier=9 category=IT spend=1
REGISTER id=Q04 name=Bad tier=1 category=IT spend=1 spend=2
REGISTER id=Q05 name=Bad tier=1 category=IT spend=1 junk=3
UPDATE Q01
UPDATE Q01 tier=2 reason=why
UPDATE Q01 status=BROKEN
RATE Q01
RATE Q01 score=abc
ROLLBACK n=0
ROLLBACK
FILTER tier
FILTER morph = 1
FILTER tier @ 1
FILTER tier = 1 sort=morph
FILTER tier = 1 dir=sideways
FILTER tier = 1 limit=0
REPORT group=morph
REPORT top=0
REGISTER id=Q01 name=Good tier=2 category=IT spend=5000
RATE Q01 score=55
FILTER id = Q01
EXIT
""")))
    cases.append(("18_err_domain_recovery", "error_handling", "domain faults: duplicates, missing ids, policy and range", block("""
REGISTER id=R01 name=Recovery tier=2 category=IT spend=100000
REGISTER id=R01 name=Duplicate tier=2 category=IT spend=1
UPDATE R99 spend=1
REMOVE R99
RATE R99 score=50
UPDATE R01 spend=10000000
UPDATE R01 spend=10000001
RATE R01 score=20
RATE R01 score=21
RATE R01 score=99
RATE R01 score=50
UPDATE R01 status=SUSPENDED reason=short
UPDATE R01 status=SUSPENDED reason=compliance_hold
UPDATE R01 status=ACTIVE reason=cleared
RATE R01 score=70
ROLLBACK n=3
FILTER sort=risk dir=desc
REPORT
EXIT
""")))
    cases.append(("19_stress_scale", "stress", "600 deterministic mixed commands over 40 vendors", build_stress_scale()))
    cases.append(("20_stress_adversarial_churn", "stress", "interleaved create update remove rollback query churn", build_stress_churn()))
    return cases


def build_stress_scale():
    """600 command scale run with deterministic pseudo random choices."""
    rng = random.Random(7777)
    ids = ["V%03d" % i for i in range(1, 41)]
    lines = []
    for index in range(600):
        vid = rng.choice(ids)
        roll = rng.randrange(100)
        if roll < 28:
            lines.append("REGISTER id=" + vid + " name=N" + vid + " tier="
                         + str(rng.randrange(1, 5)) + " category="
                         + rng.choice(CATS) + " spend="
                         + str(rng.randrange(0, 200) * 1000))
        elif roll < 58:
            lines.append("RATE " + vid + " score=" + str(rng.randrange(0, 101)))
        elif roll < 72:
            lines.append("UPDATE " + vid + " spend="
                         + str(rng.randrange(0, 200) * 1000))
        elif roll < 80:
            lines.append("FILTER tier <= " + str(rng.randrange(1, 5))
                         + " sort=risk dir=desc limit=" + str(rng.randrange(1, 6)))
        elif roll < 88:
            lines.append("REPORT group=" + rng.choice(["tier", "status", "category"])
                         + " top=" + str(rng.randrange(1, 4)))
        elif roll < 94:
            lines.append("REMOVE " + vid)
        else:
            lines.append("ROLLBACK n=" + str(rng.randrange(1, 3)))
    lines.append("REPORT")
    lines.append("EXIT")
    return block("\n".join(lines))


def build_stress_churn():
    """Churn loop mixing creates, mutations, removals and rollbacks."""
    rng = random.Random(7777)
    lines = []
    for cycle in range(500):
        vid = "C%03d" % (cycle % 25)
        phase = cycle % 5
        if phase == 0:
            lines.append("REGISTER id=" + vid + " name=Churn" + vid + " tier="
                         + str(1 + (cycle % 4)) + " category=" + CATS[cycle % 6]
                         + " spend=" + str((cycle % 50) * 5000))
        elif phase == 1:
            lines.append("RATE " + vid + " score=" + str(rng.randrange(0, 101)))
        elif phase == 2:
            lines.append("UPDATE " + vid + " tier=" + str(1 + (cycle % 4))
                         + " spend=" + str((cycle % 40) * 1000))
        elif phase == 3:
            lines.append("REMOVE " + vid)
        else:
            lines.append("ROLLBACK n=" + str(1 + (cycle % 2)))
        if cycle % 37 == 0:
            lines.append("FILTER status = ACTIVE sort=risk dir=desc limit=3")
        if cycle % 53 == 0:
            lines.append("REPORT group=status")
    lines.append("EXIT")
    return block("\n".join(lines))


def write_outputs(cases):
    """Write every .in file and the manifest."""
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for case_id, tag, description, body in cases:
        in_name = case_id + ".in"
        with open(os.path.join(CASES, in_name), "w", encoding="utf-8") as handle:
            handle.write(body)
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p205_vendor_management_system",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(entries)


def main():
    """Generate all cases and print a one line summary."""
    total = write_outputs(build_cases())
    print("generated_cases=" + str(total))


if __name__ == "__main__":
    main()
