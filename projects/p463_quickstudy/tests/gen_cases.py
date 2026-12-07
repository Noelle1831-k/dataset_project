#!/usr/bin/env python3
"""Generate deterministic QuickStudy semantic-preservation cases."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = []


def add_case(case_id, tag, description, lines):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "text": "\n".join(lines) + "\n",
    })


def fit(prefix, category, minutes, rating):
    return "ADD %s|%s %s|%s|%d|%d" % (
        prefix, prefix.title(), category, category, minutes, rating)


add_case("01_smoke_basic", "smoke", "Create summaries, search, rank and summarize.", [
    "ADD b1|Atomic Habits|habits|35|5",
    "ADD b2|Deep Work|productivity|50|4",
    "SEARCH habits",
    "TOP 2",
    "STATS",
    "QUIT",
])

add_case("02_smoke_workflow", "smoke", "Update, plan, undo and recompute statistics.", [
    "ADD s1|Thinking Fast and Slow|psychology|80|5",
    "ADD s2|The Lean Startup|business|45|4",
    "UPDATE s2|40|5",
    "PLAN business|60",
    "UNDO",
    "STATS",
])

add_case("03_func_add_update", "functional", "ADD and UPDATE across multiple records.", [
    "ADD f3a|The Hobbit|fiction|120|4",
    "ADD f3b|Clean Code|engineering|90|5",
    "UPDATE f3a|100|5",
    "UPDATE f3b|80|4",
    "SEARCH the",
    "TOP 3",
    "STATS",
])

add_case("04_func_delete_undo", "functional", "DELETE followed by exact snapshot restoration.", [
    "ADD d1|Effective Java|engineering|70|5",
    "ADD d2|The Art of War|history|40|3",
    "DELETE d1",
    "SEARCH java",
    "UNDO",
    "SEARCH java",
    "DELETE d2",
    "UNDO",
    "TOP 5",
])

add_case("05_func_search_filter", "functional", "Case-insensitive title and category search.", [
    "ADD s5a|Mindset|psychology|45|4",
    "ADD s5b|Minds and Machines|science|65|5",
    "ADD s5c|Business Mindset|business|30|3",
    "ADD s5d|Quiet Power|psychology|55|4",
    "SEARCH MIND",
    "SEARCH science",
    "SEARCH psychology",
    "SEARCH absent",
])

add_case("06_func_top_ranking", "functional", "Score ranking with a deliberate score tie.", [
    "ADD t1|First|focus|100|5",
    "ADD t2|Second|focus|100|5",
    "ADD t3|Third|focus|1|4",
    "ADD t4|Fourth|focus|600|1",
    "TOP 10",
    "TOP 2",
])

add_case("07_func_plan_greedy", "functional", "Ratio ordering, budget fit and skipped items.", [
    "ADD p1|Long Read|focus|60|5",
    "ADD p2|Medium Read|focus|20|4",
    "ADD p3|Short Read|focus|10|3",
    "ADD p4|Huge Read|focus|100|5",
    "ADD p5|Other Read|other|5|5",
    "PLAN focus|35",
    "PLAN focus|5",
    "PLAN other|100",
])

add_case("08_func_stats_aggregate", "functional", "Even-count median and category aggregation.", [
    "ADD a1|Alpha|science|10|2",
    "ADD a2|Beta|science|20|3",
    "ADD a3|Gamma|business|30|5",
    "ADD a4|Delta|business|45|4",
    "STATS",
    "DELETE a2",
    "STATS",
])

add_case("09_func_cross_command", "functional", "State changes shared across all commands.", [
    "ADD c1|Cross One|craft|25|3",
    "ADD c2|Cross Two|craft|35|4",
    "UPDATE c1|20|5",
    "PLAN craft|40",
    "DELETE c1",
    "STATS",
    "UNDO",
    "STATS",
    "SEARCH cross",
])

add_case("10_func_undo_chain", "functional", "A LIFO chain of three distinct undo snapshots.", [
    "ADD u1|Undo One|lab|15|2",
    "ADD u2|Undo Two|lab|25|3",
    "UPDATE u1|30|5",
    "DELETE u2",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
])

add_case("11_func_ties_and_order", "functional", "Equal scores break ties by ascending ID.", [
    "ADD z9|Zeta|ties|300|3",
    "ADD b2|Beta|ties|300|3",
    "ADD a1|Alpha|ties|300|3",
    "ADD m5|Mu|ties|300|3",
    "TOP 4",
    "SEARCH ties",
])

add_case("12_edge_empty", "boundary", "Empty and whitespace-only stdin.", ["", "   ", "\t", "  \t  "])

add_case("13_edge_thresholds", "boundary", "Exact minimum and maximum numeric thresholds.", [
    "ADD e1|Minimum|bounds|1|1",
    "ADD e2|Maximum|bounds|600|5",
    "UPDATE e1|600|5",
    "TOP 1",
    "PLAN bounds|1",
    "PLAN bounds|10000",
    "STATS",
])

add_case("14_edge_zero_neg_extremes", "boundary", "Zero and negative values are rejected safely.", [
    "ADD n1|Zero Minutes|limits|0|5",
    "ADD n2|Negative Minutes|limits|-5|5",
    "ADD n3|Zero Rating|limits|10|0",
    "ADD n4|Negative Rating|limits|10|-2",
    "ADD n5|Valid Survivor|limits|10|3",
    "TOP 0",
    "TOP -1",
    "PLAN limits|-5",
    "STATS",
])

add_case("15_edge_single_and_ties", "boundary", "A one-item store at several limits.", [
    "ADD only|Only Summary|single|30|4",
    "TOP 1",
    "TOP 100",
    "SEARCH only",
    "PLAN single|30",
    "PLAN single|29",
    "STATS",
])

add_case("16_edge_limit_caps", "boundary", "TOP and PLAN maximum boundaries with empty categories.", [
    "ADD cap1|Cap One|caps|5|1",
    "ADD cap2|Cap Two|caps|10|5",
    "TOP 100",
    "TOP 101",
    "PLAN caps|10000",
    "PLAN caps|10001",
    "PLAN empty|10000",
])

add_case("17_cf_early_exits", "control_flow", "Guard failures, early success and QUIT termination.", [
    "ADD cf1|Guard One|flow|15|2",
    "UPDATE cf2|20|3",
    "TOP 1",
    "SEARCH flow",
    "TOP 2",
    "PLAN flow|5",
    "QUIT",
    "ADD late|Never Seen|flow|1|1",
])

add_case("18_cf_loop_continue_break", "control_flow", "Empty scans, hidden records and later recovery.", [
    "ADD l1|Loop One|loops|11|1",
    "ADD l2|Loop Two|loops|22|2",
    "ADD l3|Loop Three|loops|33|3",
    "ADD l4|Loop Four|other|44|4",
    "ADD l5|Loop Five|loops|55|5",
    "SEARCH missing",
    "PLAN missing|50",
    "TOP 100",
    "UPDATE ghost|10|2",
    "DELETE ghost",
    "ADD l6|Loop Six|loops|66|4",
    "SEARCH loop",
    "PLAN loops|60",
    "STATS",
])

add_case("19_err_syntax_args", "error_handling", "Malformed arity, types and surplus arguments.", [
    "ADD",
    "ADD x1|Title|cat|10",
    "ADD x1|Title|cat|10|2|extra",
    "UPDATE x1|10",
    "UPDATE x1|10|2|extra",
    "DELETE x1|extra",
    "SEARCH   ",
    "TOP abc",
    "PLAN onlycat",
    "PLAN cat|abc",
    "STATS trailing",
    "UNDO trailing",
    "BOGUS anything",
])

add_case("20_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery.", [
    "ADD bad id|Title|cat|10|2",
    "ADD id20||cat|10|2",
    "ADD id20|Title|bad cat|10|2",
    "ADD id20|Title|cat|601|2",
    "ADD id20|Title|cat|10|6",
    "ADD good20|Good Title|recovery|20|4",
    "ADD good20|Duplicate|recovery|20|4",
    "UPDATE absent|10|3",
    "DELETE absent",
    "UNDO",
    "UNDO",
    "ADD good21|Second Chance|recovery|30|5",
    "SEARCH recovery",
    "STATS",
    "UNDO",
    "STATS",
])

rng = random.Random(2026)
categories = ["science", "business", "history", "mind", "craft"]
keywords = ["mind", "the", "art", "code", "science", "zero", "absent"]

lines = []
for index in range(80):
    prefix = "u%03d" % index
    category = categories[index % len(categories)]
    lines.append(fit(prefix, category, 5 + (index * 7) % 596, 1 + index % 5))
for index in range(520):
    choice = rng.randrange(100)
    if choice < 34:
        target = "u%03d" % rng.randrange(90)
        minutes = 1 + rng.randrange(600)
        rating = 1 + rng.randrange(5)
        lines.append("UPDATE %s|%d|%d" % (target, minutes, rating))
    elif choice < 48:
        target = "u%03d" % rng.randrange(90)
        lines.append("DELETE " + target)
    elif choice < 62:
        category = categories[rng.randrange(len(categories))]
        lines.append("PLAN " + category + "|" + str(1 + rng.randrange(500)))
    elif choice < 74:
        lines.append("SEARCH " + keywords[rng.randrange(len(keywords))])
    elif choice < 84:
        lines.append("TOP " + str(1 + rng.randrange(30)))
    elif choice < 92:
        lines.append("STATS")
    elif choice < 96:
        lines.append("UNDO")
    else:
        category = categories[rng.randrange(len(categories))]
        minutes = 1 + rng.randrange(600)
        rating = 1 + rng.randrange(5)
        lines.append("ADD x%03d|Stress %03d|%s|%d|%d" % (index, index, category, minutes, rating))
add_case("21_stress_scale", "stress", "Large deterministic mixed workload.", lines)

lines = []
for index in range(20):
    prefix = "a%02d" % index
    category = categories[index % len(categories)]
    lines.append(fit(prefix, category, 10 + index * 3, 1 + index % 5))
for index in range(500):
    choice = rng.randrange(100)
    if choice < 24:
        category = categories[rng.randrange(len(categories))]
        minutes = 1 + rng.randrange(600)
        rating = 1 + rng.randrange(5)
        lines.append("ADD a%03d|Churn %03d|%s|%d|%d" % (100 + index, index, category, minutes, rating))
    elif choice < 48:
        lines.append("UPDATE a%02d|%d|%d" % (rng.randrange(30), 1 + rng.randrange(600), 1 + rng.randrange(5)))
    elif choice < 64:
        lines.append("DELETE a%02d" % rng.randrange(30))
    elif choice < 80:
        lines.append("UNDO")
    elif choice < 90:
        lines.append("SEARCH " + keywords[rng.randrange(len(keywords))])
    else:
        lines.append("PLAN " + categories[rng.randrange(len(categories))] + "|" + str(1 + rng.randrange(300)))
add_case("22_stress_adversarial_churn", "stress", "Interleaved mutations, undo and queries.", lines)


def main():
    case_dir = os.path.join(HERE, "cases")
    os.makedirs(case_dir, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        name = case["id"] + ".in"
        path = os.path.join(case_dir, name)
        with open(path, "w", encoding="utf-8", newline="\n") as handle:
            handle.write(case["text"])
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p463_quickstudy",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8", newline="\n") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    main()
