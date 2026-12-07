"""Deterministic generator for the loot-tracker conformance suite (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
SEED = 7777

CATEGORIES = ["WEAPON", "ARMOR", "POTION", "MATERIAL", "QUEST", "MISC"]
NAMES = ["blade", "helm", "elixir", "ore", "sigil", "trinket", "shield", "rune",
         "potion", "gem", "cloak", "totem", "scroll", "crown", "shard", "banner"]

manifest_cases = []


def add(case_id, tag, description, lines):
    """Register one case and return its line list."""
    manifest_cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    return (case_id, tag, description, lines)


def register(item_id, cat, qty, value, expires=None):
    """One canonical REGISTER line."""
    tail = "" if expires is None else " expires=%d" % expires
    return "REGISTER id=%s cat=%s qty=%d value=%d%s" % (item_id, cat, qty, value, tail)


def smoke_basic():
    """Two-item happy path with inspect and report."""
    lines = [
        register("blade", "WEAPON", 1, 750, 0),
        register("elixir", "POTION", 4, 40, 12),
        "INSPECT id=blade",
        "REPORT",
        "EXIT",
    ]
    return add("01_smoke_basic", "smoke", "Register, inspect and report on two stacks.", lines)


def smoke_workflow():
    """A short end-to-end session touching most commands."""
    lines = [
        register("blade", "WEAPON", 1, 750, 0),
        register("helm", "ARMOR", 2, 300, 0),
        register("elixir", "POTION", 6, 25, 8),
        "TICK n=3",
        "FILTER cat=POTION",
        "LEADERBOARD k=2 by=total",
        "UPDATE id=helm qty=3",
        "REMOVE id=elixir",
        "ROLLBACK n=1",
        "REPORT",
        "QUIT",
    ]
    return add("02_smoke_workflow", "smoke", "Mixed workflow across seven commands.", lines)


def func_register_update():
    """Every category plus field patches checked through INSPECT."""
    lines = []
    for index, cat in enumerate(CATEGORIES):
        item_id = NAMES[index]
        lines.append(register(item_id, cat, index + 1, (index + 1) * 110, index * 7))
    lines.extend([
        "UPDATE id=blade qty=9",
        "UPDATE id=helm value=1200 expires=4",
        "UPDATE id=elixir qty=2 value=31 expires=0",
        "UPDATE id=ore expires=99",
        "INSPECT id=ore",
        "INSPECT id=elixir",
        "LEADERBOARD k=3 by=total",
        "EXIT",
    ])
    return add("03_func_register_update", "functional",
               "Register all six categories then patch qty, value and expiry.", lines)


def func_remove_inspect():
    """Removal interleaved with misses and re-registration."""
    lines = [register(NAMES[i], CATEGORIES[i % 6], i + 1, 50 * (i + 1)) for i in range(8)]
    lines.extend([
        "REMOVE id=blade",
        "REMOVE id=blade",
        "INSPECT id=blade",
        "INSPECT id=gem",
        register("blade", "QUEST", 3, 999, 5),
        "INSPECT id=blade",
        "REMOVE id=gem",
        "REMOVE id=cloak",
        "REPORT",
        "ROLLBACK n=2",
        "FILTER cat=MISC",
        "EXIT",
    ])
    return add("04_func_remove_inspect", "functional",
               "Delete, miss, re-add and rollback removals.", lines)


def func_filter_predicates():
    """Conjunctive predicate matrix over twelve stacks."""
    lines = []
    for index in range(12):
        cat = CATEGORIES[index % 6]
        qty = 1 + (index * 3) % 9
        value = 20 + index * 37
        expires = 0 if index % 3 == 0 else 4 + index
        lines.append(register(NAMES[index], cat, qty, value, expires))
    lines.extend([
        "TICK n=6",
        "FILTER cat=WEAPON",
        "FILTER cat=POTION min_qty=3",
        "FILTER max_value=100",
        "FILTER status=EXPIRED",
        "FILTER status=ACTIVE min_qty=4 max_value=300",
        "FILTER cat=MISC min_qty=1 max_value=500 status=ACTIVE",
        "FILTER cat=QUEST min_qty=9",
        "EXIT",
    ])
    return add("05_func_filter_predicates", "functional",
               "Filter by category, quantity floor, value ceiling and status.", lines)


def func_leaderboard_ties():
    """Deterministic tie-breaks across the three leaderboard metrics."""
    lines = [
        register("alpha", "WEAPON", 5, 100),
        register("bravo", "ARMOR", 5, 100),
        register("charlie", "POTION", 2, 250),
        register("delta", "MATERIAL", 10, 50),
        register("echo", "QUEST", 1, 500),
        register("foxtrot", "MISC", 10, 50),
        "LEADERBOARD k=6",
        "LEADERBOARD k=3 by=qty",
        "LEADERBOARD k=4 by=total",
        "LEADERBOARD k=1",
        "LEADERBOARD k=64 by=qty",
        "EXIT",
    ]
    return add("06_func_leaderboard_ties", "functional",
               "Ranking with duplicated scores and ascending id tie-breaks.", lines)


def func_report_rollup():
    """Even and odd counts plus percentile index shifts."""
    first = [register("v%d" % i, "MISC", i + 1, 10 + i * 11) for i in range(6)]
    lines = first + ["REPORT", "REMOVE id=v0", "REPORT", "REMOVE id=v5", "REPORT"]
    odd = [register("u%d" % i, "QUEST", 1, 7 + i * 13) for i in range(5)]
    lines.extend(odd)
    lines.extend(["REPORT", "TICK n=1", "REPORT", "EXIT"])
    return add("07_func_report_rollup", "functional",
               "Mean/median/p90 across changing populations.", lines)


def func_rollback_chain():
    """Nested rollback depths against a mixed mutation log."""
    lines = [register(NAMES[i], CATEGORIES[i % 6], i + 1, 100 + i) for i in range(6)]
    lines.extend([
        "UPDATE id=blade qty=7",
        "UPDATE id=helm value=4444",
        "REMOVE id=elixir",
        "REMOVE id=ore",
        "ROLLBACK n=1",
        "REPORT",
        "ROLLBACK n=2",
        "REPORT",
        "ROLLBACK n=3",
        "REPORT",
        "ROLLBACK n=64",
        "REGISTER id=late cat=MISC qty=1 value=1",
        "ROLLBACK n=1",
        "INSPECT id=late",
        "EXIT",
    ])
    return add("08_func_rollback_chain", "functional",
               "Rollback one, two, three then an over-deep request.", lines)


def func_tick_expiry():
    """Equality, just-past and never-expiring sweep."""
    lines = [
        register("zero", "MISC", 1, 10, 0),
        register("now", "MISC", 1, 20, 5),
        register("after", "MISC", 1, 30, 6),
        register("far", "MISC", 1, 40, 30),
        "TICK n=0",
        "FILTER status=ACTIVE",
        "TICK n=5",
        "FILTER status=EXPIRED",
        "FILTER status=ACTIVE",
        "REPORT",
        "TICK n=1",
        "FILTER status=EXPIRED max_value=100",
        "INSPECT id=now",
        "ROLLBACK n=2",
        "FILTER status=EXPIRED",
        "EXIT",
    ]
    return add("09_func_tick_expiry", "functional",
               "Expiry flips exactly at the tick boundary.", lines)


def func_cross_state():
    """Long interaction proving state survives across command classes."""
    lines = [
        register("blade", "WEAPON", 2, 640),
        "TICK n=9",
        register("elixir", "POTION", 5, 30, 12),
        register("helm", "ARMOR", 1, 320, 9),
        "FILTER status=EXPIRED",
        "UPDATE id=helm expires=20",
        "FILTER status=EXPIRED",
        "UPDATE id=blade qty=6",
        "ROLLBACK n=1",
        "INSPECT id=blade",
        "LEADERBOARD k=3 by=total",
        "REMOVE id=elixir",
        "TICK n=11",
        "FILTER status=EXPIRED",
        "REPORT",
        "ROLLBACK n=1",
        "REPORT",
        "EXIT",
    ]
    return add("10_func_cross_state", "functional",
               "Tick, patch, rollback and query share one live state.", lines)


def edge_empty():
    """Empty registry behaviour plus blank and unknown lines."""
    lines = [
        "",
        "   ",
        "REPORT",
        "LEADERBOARD k=3",
        "FILTER cat=WEAPON",
        "FILTER",
        "INSPECT id=ghost",
        "REMOVE id=ghost",
        "ROLLBACK n=1",
        "MYSTERY",
        "TICK n=1",
        "EXIT",
    ]
    return add("11_edge_empty", "boundary", "Queries against an empty inventory.", lines)


def edge_thresholds():
    """Inclusive numeric bounds and their first out-of-range neighbours."""
    lines = [
        register("min", "MISC", 1, 1, 0),
        register("max", "MISC", 999, 100000, 1000000),
        register("q0", "MISC", 0, 5),
        register("q1000", "MISC", 1000, 5),
        register("v0", "MISC", 1, 0),
        register("v100001", "MISC", 1, 100001),
        register("e1000001", "MISC", 1, 5, 1000001),
        "TICK n=1000000",
        "TICK n=1",
        "FILTER min_qty=999",
        "FILTER max_value=1",
        "FILTER min_qty=0 max_value=100000",
        "REPORT",
        "EXIT",
    ]
    return add("12_edge_thresholds", "boundary", "Exact min/max acceptance sweeps.", lines)


def edge_zero_neg_extremes():
    """Signed inputs, zero quantities and hostile numeric forms."""
    lines = [
        "TICK n=-1",
        "TICK n=-1000000",
        "ROLLBACK n=0",
        "ROLLBACK n=-3",
        register("neg", "MISC", -1, 5),
        register("negv", "MISC", 1, -5),
        register("negx", "MISC", 1, 5, -1),
        register("plus", "MISC", 1, 5),
        "UPDATE id=plus qty=-2",
        "UPDATE id=plus value=-9",
        "UPDATE id=plus expires=-4",
        "INSPECT id=plus",
        "REPORT",
        "TICK n=0",
        "EXIT",
    ]
    return add("13_edge_zero_neg_extremes", "boundary",
               "Negative, zero and signed-token rejection.", lines)


def edge_single_and_ties():
    """Single-element population, then a two-way tie."""
    lines = [
        register("only", "QUEST", 1, 42, 3),
        "REPORT",
        "LEADERBOARD k=1",
        "FILTER status=ACTIVE",
        "TICK n=3",
        "FILTER status=EXPIRED",
        register("twin", "QUEST", 1, 42, 3),
        "LEADERBOARD k=2 by=value",
        "LEADERBOARD k=2 by=total",
        "REPORT",
        "EXIT",
    ]
    return add("14_edge_single_and_ties", "boundary",
               "One-item rollups and identical-score ranking.", lines)


def cf_early_exits():
    """A QUIT terminates the stream, so trailing commands must never run."""
    lines = [register("a", "MISC", 1, 5), "TICK n=2", register("b", "QUEST", 2, 9)]
    lines.extend([
        "FILTER status=ACTIVE",
        "REPORT",
        "QUIT",
        register("never", "MISC", 1, 1),
        "ROLLBACK n=1",
        "INSPECT id=never",
        "REPORT",
    ])
    return add("15_cf_early_exits", "control_flow",
               "QUIT short-circuits and every trailing command is ignored.", lines)


def cf_loop_continue_break():
    """Alternating invalid and valid lines keep the loop alive."""
    lines = []
    for index in range(14):
        if index % 3 == 0:
            lines.append("REGISTER id=x%d cat=NOPE qty=1 value=1" % index)
        elif index % 3 == 1:
            lines.append(register("ok%d" % index, CATEGORIES[index % 6], index + 1, 20 + index))
        else:
            lines.append("FILTER cat=WEAPON min_qty=%d" % index)
    lines.extend([
        "UPDATE id=ok1 qty=4",
        "REMOVE id=ok4",
        "ROLLBACK n=1",
        "ROLLBACK n=1",
        "REPORT",
        "INSPECT id=ok7",
        "EXIT",
    ])
    return add("16_cf_loop_continue_break", "control_flow",
               "Guard clauses, continues and break-style exits.", lines)


def err_syntax_args():
    """Every malformed token shape the lexer must reject."""
    lines = [
        "REGISTER",
        "REGISTER nokeyvalue",
        "REGISTER id=blade cat=WEAPON qty=1 value=5 extra",
        "REGISTER =blade cat=WEAPON qty=1 value=5",
        "REGISTER id= cat=WEAPON qty=1 value=5",
        "REGISTER ID=blade cat=WEAPON qty=1 value=5",
        "REGISTER id=blade id=twin cat=WEAPON qty=1 value=5",
        "REGISTER id=blade cat=weapon qty=1 value=5",
        "REGISTER id=blade cat=WEAPON qty=1 value=5 color=red",
        "REGISTER id=blade cat=WEAPON qty=1x value=5",
        "REGISTER id=blade cat=WEAPON qty=1 value=5.5",
        "UPDATE id=blade",
        "UPDATE qty=4",
        "UPDATE id=blade qty=4 junk=1",
        "INSPECT",
        "INSPECT id=",
        "LEADERBOARD by=qty",
        "FILTER color=red",
        "REGISTER id=blade cat=WEAPON qty=1 value=5",
        "INSPECT id=blade",
        "EXIT",
    ]
    return add("17_err_syntax_args", "error_handling",
               "Syntax, key and enum failures each followed by recovery.", lines)


def err_domain_recovery():
    """Domain errors: duplicates, capacity, misses and empty rollbacks."""
    lines = [register("dup", "MISC", 1, 10)]
    lines.extend([
        register("dup", "MISC", 2, 20),
        "ROLLBACK n=1",
        "ROLLBACK n=1",
        "UPDATE id=absent qty=1",
        "REMOVE id=absent",
        "INSPECT id=absent",
    ])
    for index in range(63):
        lines.append(register("fill%02d" % index, CATEGORIES[index % 6], 1 + index % 5, 30 + index))
    lines.extend([
        register("overflow", "MISC", 1, 1),
        "FILTER cat=ARMOR min_qty=3",
        "LEADERBOARD k=5 by=total",
        "REPORT",
        "REMOVE id=fill00",
        register("overflow", "MISC", 1, 1),
        "INSPECT id=overflow",
        "EXIT",
    ])
    return add("18_err_domain_recovery", "error_handling",
               "Duplicate, full-capacity and missing-id paths recover cleanly.", lines)


def stress_scale():
    """Five hundred deterministic commands over a rotating inventory."""
    rng = random.Random(SEED)
    lines = []
    depth = 0
    for round_index in range(45):
        for slot in range(3):
            item_id = "s%02d_%d" % (round_index, slot)
            lines.append(register(item_id, CATEGORIES[(round_index + slot) % 6],
                                  rng.randint(1, 40), rng.randint(10, 4000),
                                  rng.choice([0, 0, 5 + round_index, 100])))
            depth += 1
        lines.append("TICK n=%d" % rng.randint(0, 6))
        lines.append("UPDATE id=s%02d_%d qty=%d" % (round_index, rng.randint(0, 2), rng.randint(1, 60)))
        depth += 1
        lines.append("FILTER cat=%s min_qty=%d" % (CATEGORIES[round_index % 6], rng.randint(0, 8)))
        lines.append("LEADERBOARD k=%d by=%s" % (rng.randint(1, 8), rng.choice(["value", "qty", "total"])))
        for _ in range(2):
            lines.append("REMOVE id=s%02d_%d" % (round_index, rng.randint(0, 2)))
            depth += 1
        lines.append("REPORT")
        if round_index % 5 == 0 and depth >= 3:
            lines.append("ROLLBACK n=3")
            depth -= 3
        if round_index % 7 == 0:
            lines.append("FILTER status=EXPIRED")
        lines.append("INSPECT id=s%02d_0" % round_index)
        if round_index % 9 == 0:
            lines.append("FILTER max_value=%d min_qty=%d" % (100 + round_index, round_index % 5))
    lines.append("REPORT")
    lines.append("EXIT")
    return add("19_stress_scale", "stress", "Five-hundred-command tour over a rotating inventory.", lines)


def stress_adversarial_churn():
    """Create/update/remove/rollback cycles with query pressure."""
    rng = random.Random(SEED)
    lines = []
    for index in range(240):
        item_id = "c%d" % (index % 24)
        action = index % 8
        if action == 0:
            lines.append(register(item_id, CATEGORIES[index % 6], rng.randint(1, 30),
                                  rng.randint(5, 2500), rng.choice([0, 3, 9, 27])))
        elif action == 1:
            lines.append("UPDATE id=%s qty=%d" % (item_id, rng.randint(1, 50)))
        elif action == 2:
            lines.append("REMOVE id=%s" % item_id)
        elif action == 3:
            lines.append("ROLLBACK n=%d" % rng.randint(1, 2))
        elif action == 4:
            lines.append("FILTER max_value=%d" % rng.randint(0, 3000))
        elif action == 5:
            lines.append("LEADERBOARD k=%d by=%s" % (rng.randint(1, 6), rng.choice(["qty", "total"])))
        elif action == 6:
            lines.append("TICK n=%d" % rng.randint(0, 5))
        else:
            lines.append("REPORT")
    lines.extend(["REPORT", "LEADERBOARD k=64 by=total", "EXIT"])
    return add("20_stress_adversarial_churn", "stress",
               "Interleaved churn with rollback pressure and queries.", lines)


def build_all():
    """Assemble every case in manifest order."""
    return [
        smoke_basic(),
        smoke_workflow(),
        func_register_update(),
        func_remove_inspect(),
        func_filter_predicates(),
        func_leaderboard_ties(),
        func_report_rollup(),
        func_rollback_chain(),
        func_tick_expiry(),
        func_cross_state(),
        edge_empty(),
        edge_thresholds(),
        edge_zero_neg_extremes(),
        edge_single_and_ties(),
        cf_early_exits(),
        cf_loop_continue_break(),
        err_syntax_args(),
        err_domain_recovery(),
        stress_scale(),
        stress_adversarial_churn(),
    ]


def main():
    """Write every .in file and the manifest, then print a one-line summary."""
    os.makedirs(CASES_DIR, exist_ok=True)
    for case_id, tag, description, lines in build_all():
        path = os.path.join(CASES_DIR, case_id + ".in")
        with open(path, "w", encoding="utf-8", newline="\n") as handle:
            handle.write("\n".join(lines) + "\n")
        print("wrote %s (%s, %d lines)" % (case_id, tag, len(lines)))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p208_loot_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d" % len(manifest_cases))


if __name__ == "__main__":
    main()
