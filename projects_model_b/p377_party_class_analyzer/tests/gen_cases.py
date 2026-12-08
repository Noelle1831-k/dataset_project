"""Deterministic case generator for the Party Class Analyzer (seed 7777)."""

import json
import os
import random

SEED = 7777
HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")

CLASSES = ["WARRIOR", "PALADIN", "PRIEST", "MAGE", "ROGUE", "RANGER"]
FIELDS = ["atk", "def", "sup", "class"]


def register(ident, klass, atk, guard, sup):
    """One canonical REGISTER line."""
    return "REGISTER id={} class={} atk={} def={} sup={}".format(ident, klass, atk, guard, sup)


def update(ident, field, value):
    """One canonical UPDATE line."""
    return "UPDATE id={} field={} value={}".format(ident, field, value)


def smoke_basic():
    return [
        register("ann", "PRIEST", 40, 30, 90),
        register("bob", "WARRIOR", 80, 95, 10),
        register("cid", "MAGE", 100, 20, 45),
        "FILTER",
        "REPORT",
        "EXIT",
    ]


def smoke_workflow():
    return [
        register("ann", "PRIEST", 40, 30, 90),
        register("bob", "WARRIOR", 80, 95, 10),
        register("cid", "MAGE", 100, 20, 45),
        register("dot", "ROGUE", 70, 40, 25),
        "PARTY size=3",
        update("bob", "sup", 40),
        "ROLLBACK",
        "FILTER class=tank",
        "REPORT",
        "QUIT",
    ]


def func_register_filter():
    return [
        register("zed", "RANGER", 88, 33, 20),
        register("amy", "PRIEST", 12, 44, 99),
        register("boa", "PALADIN", 55, 90, 60),
        register("coy", "MAGE", 100, 10, 30),
        register("dru", "ROGUE", 66, 21, 15),
        "FILTER role=dps",
        "FILTER min_atk=60 max_atk=99",
        "FILTER class=priest",
        "FILTER class=mage role=dps min_atk=100",
        "REPORT",
        "EXIT",
    ]


def func_update_fields():
    lines = [
        register("ann", "PRIEST", 40, 30, 90),
        register("bob", "WARRIOR", 80, 95, 10),
        update("ann", "atk", 60),
        update("ann", "def", 55),
        update("ann", "sup", 100),
        update("bob", "class", "PALADIN"),
        update("bob", "class", "paladin"),
        update("ann", "atk", 60),
        "FILTER",
        "REPORT",
        "EXIT",
    ]
    return lines


def func_remove_counters():
    return [
        register("a1", "MAGE", 90, 12, 30),
        register("b2", "PRIEST", 10, 40, 95),
        register("c3", "WARRIOR", 60, 99, 5),
        "REMOVE id=b2",
        "FILTER",
        "REPORT",
        "REMOVE id=a1",
        register("a1", "ROGUE", 77, 22, 44),
        "FILTER",
        "REMOVE id=c3",
        "REMOVE id=c3",
        "REPORT",
        "EXIT",
    ]


def func_party_best():
    return [
        register("brk", "WARRIOR", 92, 88, 12),
        register("clr", "PRIEST", 20, 35, 96),
        register("dps", "MAGE", 98, 18, 50),
        register("enc", "PALADIN", 60, 85, 55),
        register("flk", "RANGER", 84, 40, 30),
        "PARTY size=1",
        "PARTY size=2",
        "PARTY size=3",
        "PARTY size=4",
        "FILTER class=priest",
        "EXIT",
    ]


def func_party_filters():
    return [
        register("aa", "WARRIOR", 70, 60, 50),
        register("bb", "MAGE", 95, 15, 40),
        register("cc", "PRIEST", 15, 30, 88),
        register("dd", "ROGUE", 88, 25, 22),
        "PARTY size=2 min_atk=80",
        "PARTY size=2 min_sup=70",
        "PARTY size=3 min_atk=50 min_sup=40",
        "PARTY size=2 min_atk=96",
        "PARTY size=0",
        "PARTY size=5",
        "EXIT",
    ]


def func_rollback_chain():
    return [
        register("m1", "MAGE", 50, 20, 30),
        register("m2", "WARRIOR", 40, 60, 10),
        update("m1", "atk", 90),
        "REMOVE id=m2",
        "ROLLBACK",
        "FILTER",
        "ROLLBACK",
        "REPORT",
        "ROLLBACK steps=2",
        "FILTER",
        "ROLLBACK",
        "ROLLBACK",
        "EXIT",
    ]


def func_rollback_steps():
    return [
        register("k1", "RANGER", 33, 44, 55),
        register("k2", "PALADIN", 66, 77, 88),
        update("k1", "sup", 99),
        "REMOVE id=k2",
        "ROLLBACK steps=64",
        "FILTER",
        "ROLLBACK",
        "ROLLBACK steps=0",
        "ROLLBACK steps=abc",
        "REPORT",
        "EXIT",
    ]


def func_report_metrics():
    return [
        register("r1", "MAGE", 10, 90, 20),
        register("r2", "PRIEST", 90, 10, 60),
        register("r3", "WARRIOR", 40, 40, 40),
        register("r4", "ROGUE", 70, 30, 50),
        register("r5", "PALADIN", 20, 80, 30),
        "REPORT",
        update("r2", "def", 55),
        "REPORT",
        "REMOVE id=r3",
        "REPORT",
        "FILTER max_atk=20",
        "EXIT",
    ]


def edge_empty():
    return [
        "FILTER",
        "REPORT",
        "PARTY size=1",
        "ROLLBACK",
        "REMOVE id=ghost",
        "FILTER role=heal",
        "EXIT",
    ]


def edge_thresholds():
    return [
        register("t0", "RANGER", 0, 0, 0),
        register("t1", "MAGE", 100, 0, 0),
        register("t2", "PRIEST", 0, 100, 100),
        "REGISTER id=t3 class=WARRIOR atk=101 def=0 sup=0",
        "REGISTER id=t4 class=WARRIOR atk=0 def=101 sup=0",
        "REGISTER id=t5 class=WARRIOR atk=-1 def=0 sup=0",
        "FILTER min_atk=0",
        "FILTER min_atk=100",
        "FILTER max_atk=0",
        "FILTER min_atk=100 max_atk=0",
        "FILTER min_atk=99 max_atk=100",
        "PARTY size=2",
        "REPORT",
        "EXIT",
    ]


def edge_extremes():
    return [
        register("z1", "WARRIOR", 0, 0, 0),
        register("z2", "WARRIOR", 0, 0, 0),
        register("z3", "PRIEST", 0, 0, 100),
        register("z4", "MAGE", 100, 0, 0),
        "PARTY size=2",
        "PARTY size=4",
        "FILTER min_atk=0 max_atk=0",
        "REPORT",
        "UPDATE id=z1 field=sup value=100",
        "UPDATE id=z1 field=atk value=000",
        "UPDATE id=z1 field=atk value=007",
        "FILTER",
        "EXIT",
    ]


def edge_single_ties():
    return [
        register("one", "PRIEST", 50, 50, 50),
        "PARTY size=1",
        "REPORT",
        register("two", "MAGE", 50, 50, 50),
        register("six", "WARRIOR", 50, 50, 50),
        "REPORT",
        "PARTY size=2",
        "PARTY size=3",
        "FILTER",
        "EXIT",
    ]


def cf_early_exits():
    return [
        register("e1", "MAGE", 40, 10, 20),
        "REPORT",
        "EXIT",
        register("e2", "NOBODY", 1, 1, 1),
        "FILTER",
    ]


def cf_quits_and_blanks():
    return [
        "",
        register("q1", "RANGER", 77, 33, 11),
        "   ",
        "QUIT",
        register("q2", "PRIEST", 5, 5, 100),
        "FILTER",
        "",
    ]


def cf_loop_guards():
    lines = []
    for index in range(6):
        lines.append(register("g{}".format(index), CLASSES[index], 10 + index, 20, 30))
    for index in range(8):
        if index % 2 == 0:
            lines.append("FILTER class={}".format(CLASSES[index % 3]))
        else:
            lines.append("FILTER role={}".format(["dps", "tank", "heal"][index % 3]))
    lines.append("FILTER min_atk=0 max_atk=100")
    lines.append("PARTY size=2 min_atk=0")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def err_syntax_args():
    return [
        "REGISTER",
        "REGISTER id",
        "REGISTER id= class=MAGE atk=1 def=1 sup=1",
        "REGISTER id=x class=MAGE atk=1 def=1",
        "REGISTER id=x class=MAGE atk=1 def=1 sup=1 color=red",
        "REGISTER id=y class=MAGE atk=1 atk=2 def=3 sup=4",
        "register id=ok class=MAGE atk=1 def=2 sup=3",
        "party size=abc",
        "party size=0",
        "PARTY size=1 extra=1",
        "FILTER min_atk=abc",
        "FILTER min_atk=150",
        "FILTER watched=1",
        "REPORT now",
        "ROLLBACK steps=-1",
        "ROLLBACK step=1",
        "bogus id=a",
        "EXIT",
    ]


def err_domain_recovery():
    return [
        register("a", "MAGE", 10, 10, 10),
        register("a", "PRIEST", 20, 20, 20),
        register("b", "SORCERER", 30, 30, 30),
        register("c", "WARRIOR", 101, 0, 0),
        update("zz", "atk", 10),
        update("a", "luck", 5),
        update("a", "atk", 999),
        update("a", "class", "BARD"),
        "REMOVE id=zz",
        "ROLLBACK steps=99",
        register("b", "PRIEST", 20, 40, 80),
        update("a", "atk", 60),
        "FILTER",
        "REPORT",
        "ROLLBACK steps=2",
        "FILTER",
        "EXIT",
    ]


def stress_scale():
    rng = random.Random(SEED)
    lines = []
    for index in range(1, 25):
        ident = "u{:02d}".format(index)
        klass = CLASSES[index % len(CLASSES)]
        lines.append(register(ident, klass, (index * 7) % 101, (index * 11) % 101, (index * 13) % 101))
    for _ in range(520):
        pick = rng.randrange(10)
        ident = "u{:02d}".format(rng.randint(1, 24))
        if pick < 3:
            field = FIELDS[rng.randrange(len(FIELDS))]
            if field == "class":
                lines.append(update(ident, field, CLASSES[rng.randrange(len(CLASSES))]))
            else:
                lines.append(update(ident, field, rng.randrange(0, 101)))
        elif pick == 3:
            lines.append("FILTER class={}".format(CLASSES[rng.randrange(len(CLASSES))]))
        elif pick == 4:
            lines.append("REPORT")
        elif pick == 5:
            lines.append("PARTY size=3")
        elif pick == 6:
            lines.append("ROLLBACK")
        elif pick == 7:
            lines.append(register("s{:03d}".format(rng.randrange(1000)), CLASSES[rng.randrange(6)], rng.randrange(101), rng.randrange(101), rng.randrange(101)))
        elif pick == 8:
            lines.append("REMOVE id={}".format(ident))
        else:
            lines.append("PARTY size=2 min_atk={}".format(rng.randrange(0, 101)))
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def stress_churn():
    rng = random.Random(SEED)
    lines = []
    for index in range(6):
        ident = "c{}".format(index)
        lines.append(register(ident, CLASSES[index], 20 + index * 9, 30 + index * 5, 15 + index * 7))
    for cycle in range(48):
        ident = "c{}".format(rng.randrange(0, 9))
        step = cycle % 6
        if step == 0:
            lines.append(register(ident, CLASSES[rng.randrange(6)], rng.randrange(101), rng.randrange(101), rng.randrange(101)))
        elif step == 1:
            lines.append(update(ident, "atk", rng.randrange(101)))
        elif step == 2:
            lines.append("REMOVE id={}".format(ident))
        elif step == 3:
            lines.append("ROLLBACK steps={}".format(rng.randrange(1, 4)))
        elif step == 4:
            lines.append("FILTER role={}".format(["dps", "tank", "heal"][rng.randrange(3)]))
        else:
            lines.append("PARTY size=2")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def case_table():
    return [
        ("01_smoke_basic", "smoke", "Register three classes, list roster and report.", smoke_basic()),
        ("02_smoke_workflow", "smoke", "Party selection, update, rollback and tank filter.", smoke_workflow()),
        ("03_func_register_filter", "functional", "Class, role and atk-range filter branches.", func_register_filter()),
        ("04_func_update_fields", "functional", "Every UPDATE field including class re-tagging.", func_update_fields()),
        ("05_func_remove_counters", "functional", "Removal, re-registration and missing-id paths.", func_remove_counters()),
        ("06_func_party_best", "functional", "Best-party enumeration for sizes one to four.", func_party_best()),
        ("07_func_party_filters", "functional", "Party eligibility filters and impossible sizes.", func_party_filters()),
        ("08_func_rollback_chain", "functional", "Mixed register/update/remove rollback chain.", func_rollback_chain()),
        ("09_func_rollback_steps", "functional", "Multi-step rollback, oversized and invalid steps.", func_rollback_steps()),
        ("10_func_report_metrics", "functional", "Mean, median, spread and top-member evolution.", func_report_metrics()),
        ("11_edge_empty", "boundary", "Empty roster queries and empty journal.", edge_empty()),
        ("12_edge_thresholds", "boundary", "Stat 0/100/101 and inverted range sweeps.", edge_thresholds()),
        ("13_edge_zero_neg_extremes", "boundary", "All-zero members, full stats and leading zeros.", edge_extremes()),
        ("14_edge_single_and_ties", "boundary", "Single member and equal-total tie-breaking.", edge_single_ties()),
        ("15_cf_early_exits", "control_flow", "EXIT stops the stream before later commands.", cf_early_exits()),
        ("16_cf_loop_continue_break", "control_flow", "Blank-line skipping, alternating guards and QUIT.", cf_quits_and_blanks()),
        ("17_cf_loop_guards", "control_flow", "Repeated alternating filter guards then report.", cf_loop_guards()),
        ("18_err_syntax_args", "error_handling", "Malformed syntax, keys, numbers and stray args.", err_syntax_args()),
        ("19_err_domain_recovery", "error_handling", "Domain violations followed by valid recovery.", err_domain_recovery()),
        ("20_stress_scale", "stress", "Twenty-four members and 520 mixed operations.", stress_scale()),
        ("21_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback cycles.", stress_churn()),
    ]


def main():
    """Write all .in files and the manifest."""
    os.makedirs(CASES, exist_ok=True)
    cases = []
    for cid, tag, desc, lines in case_table():
        content = "\n".join(lines)
        if not content.endswith("\n"):
            content += "\n"
        path = os.path.join(CASES, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(content)
        timeout = 4000 if tag == "stress" else 2000
        cases.append(
            {
                "id": cid,
                "tag": tag,
                "in_file": "cases/{}.in".format(cid),
                "out_file": "cases/{}.out".format(cid),
                "expected_exit_code": 0,
                "timeout_ms": timeout,
                "description": desc,
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p377_party_class_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated {} cases".format(len(cases)))


if __name__ == "__main__":
    main()
