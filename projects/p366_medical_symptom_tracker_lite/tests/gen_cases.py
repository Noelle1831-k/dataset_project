"""Deterministic generator for the 22-case semantic preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
TASK_ID = "p366_medical_symptom_tracker_lite"
SYMPTOMS = ["headache", "nausea", "fever", "cough", "rash", "fatigue", "dizzy"]


def symptom(rng):
    return SYMPTOMS[rng.randrange(len(SYMPTOMS))]


def basic_case():
    lines = []
    lines.append("ADD 1 3 headache 6 120")
    lines.append("ADD 2 5 nausea 9 45")
    lines.append("ADD 3 8 cough 4 240")
    lines.append("ADD 4 11 headache 7 90")
    lines.append("LIST *")
    lines.append("STATS")
    return lines


def workflow_case():
    lines = [
        "ADD 10 2 fever 5 100",
        "ADD 11 4 fever 8 200",
        "UPDATE 10 7 140",
        "LIST fever",
        "RANK 2",
        "STATS",
        "TREND fever 2",
        "DEL 11",
        "UNDO",
        "LIST *",
        "QUIT",
        "ADD 12 1 rash 3 30",
    ]
    return lines


def add_update_del_case():
    lines = [
        "ADD 21 1 rash 3 30",
        "ADD 22 2 rash 6 60",
        "ADD 23 3 rash 9 90",
        "UPDATE 22 4 45",
        "UPDATE 23 1 15",
        "DEL 21",
        "DEL 21",
        "UPDATE 21 5 55",
        "LIST rash",
        "STATS",
    ]
    return lines


def list_prefix_case():
    lines = [
        "ADD 31 1 head_pain 6 60",
        "ADD 32 2 headache 4 40",
        "ADD 33 3 head 9 10",
        "ADD 34 4 hea 2 20",
        "ADD 35 5 heel 7 30",
        "LIST head",
        "LIST hea",
        "LIST he",
        "LIST *",
        "LIST zzz",
    ]
    return lines


def rank_tie_case():
    lines = [
        "ADD 41 1 ache 8 720",
        "ADD 42 2 ache 8 720",
        "ADD 43 3 ache 8 360",
        "ADD 44 4 ache 9 10",
        "ADD 45 5 ache 8 1440",
        "RANK 5",
        "RANK 1",
        "RANK 100",
        "DEL 44",
        "RANK 3",
    ]
    return lines


def stats_case():
    lines = [
        "ADD 51 1 ache 4 10",
        "ADD 52 2 ache 5 20",
        "ADD 53 3 boil 6 30",
        "ADD 54 4 boil 7 40",
        "STATS",
        "ADD 55 5 boil 10 1440",
        "STATS",
        "DEL 51",
        "STATS",
        "DEL 52",
        "DEL 53",
        "DEL 54",
        "DEL 55",
        "STATS",
    ]
    return lines


def trend_case():
    lines = [
        "ADD 61 5 nausea 3 10",
        "ADD 62 1 nausea 9 20",
        "ADD 63 3 nausea 7 30",
        "ADD 64 2 nausea 1 40",
        "ADD 65 4 nausea 5 50",
        "TREND nausea 1",
        "TREND nausea 2",
        "TREND nausea 3",
        "TREND nausea 5",
        "TREND nausea 20",
        "TREND fever 2",
        "TREND * 2",
    ]
    return lines


def undo_case():
    lines = [
        "UNDO",
        "ADD 71 1 cough 2 25",
        "ADD 72 2 cough 6 75",
        "UPDATE 71 9 125",
        "UNDO",
        "LIST cough",
        "UNDO",
        "LIST cough",
        "UNDO",
        "UNDO",
        "LIST *",
        "UNDO",
    ]
    return lines


def cross_state_case():
    lines = [
        "ADD 81 4 dizzy 5 60",
        "ADD 82 6 dizzy 8 120",
        "TREND dizzy 2",
        "UPDATE 81 10 1440",
        "RANK 2",
        "DEL 82",
        "STATS",
        "UNDO",
        "RANK 2",
        "TREND dizzy 1",
    ]
    return lines


def full_cycle_case():
    rng = random.Random(2026)
    lines = []
    ident = 100
    for step in range(40):
        action = step % 8
        if action == 0:
            lines.append("ADD %d %d %s %d %d" % (
                ident, rng.randrange(0, 30), symptom(rng),
                rng.randrange(1, 11), rng.randrange(1, 1441)))
            ident += 1
        elif action == 1:
            lines.append("UPDATE %d %d %d" % (
                rng.randrange(100, ident + 1) if ident > 100 else 100,
                rng.randrange(1, 11), rng.randrange(1, 1441)))
        elif action == 2:
            lines.append("LIST " + symptom(rng))
        elif action == 3:
            lines.append("RANK " + str(rng.randrange(1, 6)))
        elif action == 4:
            lines.append("STATS")
        elif action == 5:
            lines.append("TREND %s %d" % (symptom(rng), rng.randrange(1, 6)))
        elif action == 6:
            lines.append("DEL " + str(rng.randrange(100, ident + 1)))
        else:
            lines.append("UNDO")
    lines.append("LIST *")
    lines.append("STATS")
    return lines


def empty_case():
    return ["", "   ", "\t", "  \t  "]


def threshold_case():
    lines = [
        "ADD 1 0 abc 1 1",
        "ADD 2 999 zzz 10 1440",
        "ADD 3 500 mid 5 720",
        "ADD 1000000 998 maxid 7 100",
        "ADD 0 1 bad 5 10",
        "ADD 1000001 1 bad 5 10",
        "ADD 4 1000 bad 5 10",
        "ADD 5 -1 bad 5 10",
        "ADD 6 1 bad 0 10",
        "ADD 7 1 bad 11 10",
        "ADD 8 1 bad 5 0",
        "ADD 9 1 bad 5 1441",
        "RANK 1",
        "RANK 100",
        "RANK 0",
        "RANK 101",
        "TREND abc 1",
        "TREND abc 20",
        "TREND abc 0",
        "TREND abc 21",
        "LIST *",
        "STATS",
    ]
    return lines


def extremes_case():
    lines = [
        "ADD -1 1 ache 5 10",
        "ADD 1 -5 ache 5 10",
        "ADD 2 5 Ache 5 10",
        "ADD 3 5 ache! 5 10",
        "ADD 4 5 ache 5.5 10",
        "ADD 5 5 ache +5 10",
        "ADD 6 05 ache 5 10",
        "UPDATE 6 05 10",
        "UPDATE 6 5 010",
        "LIST ache",
        "RANK 1",
        "STATS",
    ]
    return lines


def single_ties_case():
    lines = [
        "ADD 1 7 solo 5 720",
        "LIST solo",
        "LIST s",
        "RANK 1",
        "RANK 2",
        "STATS",
        "TREND solo 1",
        "ADD 2 7 solo 5 720",
        "ADD 3 7 solo 5 10",
        "LIST solo",
        "STATS",
        "TREND solo 2",
        "DEL 2",
        "DEL 3",
        "STATS",
    ]
    return lines


def early_exit_case():
    lines = [
        "STATS",
        "QUIT",
        "ADD 1 1 ache 1 1",
        "UNDO",
    ]
    return lines


def loop_control_case():
    rng = random.Random(77)
    lines = []
    for ident in range(1, 41):
        sev = (ident % 10) + 1
        lines.append("ADD %d %d %s %d %d" % (
            ident, (ident * 3) % 20, SYMPTOMS[ident % len(SYMPTOMS)],
            sev, (ident * 37) % 1440 + 1))
        if ident % 7 == 0:
            lines.append("LIST %s" % SYMPTOMS[(ident + 2) % len(SYMPTOMS)])
        if ident % 11 == 0:
            lines.append("RANK %d" % (ident % 5 + 1))
        if ident % 13 == 0:
            lines.append("TREND * %d" % (ident % 4 + 1))
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("LIST *")
    return lines


def syntax_case():
    lines = [
        "ADD",
        "ADD 1",
        "ADD 1 2",
        "ADD 1 2 ache",
        "ADD 1 2 ache 3",
        "ADD 1 2 ache 3 4 5",
        "UPDATE 1",
        "UPDATE 1 2",
        "UPDATE 1 2 3 4",
        "DEL",
        "DEL 1 2",
        "UNDO 3",
        "LIST",
        "LIST a b",
        "RANK",
        "RANK 1 2",
        "STATS 1",
        "TREND",
        "TREND ache",
        "TREND ache 2 3",
        "NOPE 1",
        "",
        "STATS",
    ]
    return lines


def domain_recovery_case():
    lines = [
        "DEL 900",
        "UPDATE 900 4 40",
        "ADD 1 1 ache 99 10",
        "ADD 1 1 ache 5 9999",
        "ADD 1 1 ache 5 10",
        "ADD 1 2 ache 6 20",
        "ADD 2 2 ache 0 20",
        "ADD 3 2 ache 5 20",
        "UPDATE 3 11 20",
        "UPDATE 3 4 0",
        "UPDATE 3 4 20",
        "DEL 4",
        "RANK 2",
        "LIST ache",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST ache",
        "QUIT",
    ]
    return lines


def stress_scale():
    rng = random.Random(2026)
    lines = []
    ident = 1
    while ident <= 300:
        lines.append("ADD %d %d %s %d %d" % (
            ident, rng.randrange(0, 60), symptom(rng),
            rng.randrange(1, 11), rng.randrange(1, 1441)))
        ident += 1
        if ident % 10 == 0:
            lines.append("STATS")
        if ident % 15 == 0:
            lines.append("RANK 5")
        if ident % 25 == 0:
            lines.append("TREND %s 4" % symptom(rng))
    step = 0
    while step < 250:
        kind = step % 5
        if kind == 0:
            target = rng.randrange(1, 301)
            lines.append("UPDATE %d %d %d" % (
                target, rng.randrange(1, 11), rng.randrange(1, 1441)))
        elif kind == 1:
            lines.append("LIST " + symptom(rng))
        elif kind == 2:
            lines.append("DEL " + str(rng.randrange(1, 301)))
        elif kind == 3:
            lines.append("UNDO")
        else:
            lines.append("TREND %s %d" % (symptom(rng), rng.randrange(1, 9)))
        step += 1
    lines.append("LIST *")
    lines.append("STATS")
    lines.append("RANK 20")
    return lines


def churn_case():
    rng = random.Random(2026)
    lines = []
    live = []
    ident = 500
    step = 0
    while step < 420:
        kind = step % 6
        if kind == 0:
            lines.append("ADD %d %d %s %d %d" % (
                ident, rng.randrange(0, 40), symptom(rng),
                rng.randrange(1, 11), rng.randrange(1, 1441)))
            live.append(ident)
            ident += 1
        elif kind == 1 and live:
            target = live[rng.randrange(len(live))]
            lines.append("UPDATE %d %d %d" % (
                target, rng.randrange(1, 11), rng.randrange(1, 1441)))
        elif kind == 2 and live:
            target = live[rng.randrange(len(live))]
            lines.append("DEL " + str(target))
        elif kind == 3:
            lines.append("UNDO")
        elif kind == 4:
            lines.append("LIST " + symptom(rng))
        else:
            lines.append("RANK " + str(rng.randrange(1, 8)))
        if step % 17 == 0:
            lines.append("STATS")
        step += 1
    lines.append("TREND * 3")
    lines.append("LIST *")
    lines.append("STATS")
    return lines


def selector_edges_case():
    lines = [
        "ADD 1 1 a 5 10",
        "ADD 2 2 ab 6 20",
        "ADD 3 3 abc 7 30",
        "ADD 4 4 b 8 40",
        "ADD 5 5 a_1 9 50",
        "LIST a",
        "LIST ab",
        "LIST abc",
        "LIST a_1",
        "LIST a_",
        "LIST *",
        "TREND a 3",
        "TREND ab 2",
        "TREND b 1",
    ]
    return lines


def error_mix_case():
    lines = [
        "ADD 1 1 ache 5 10",
        "ADD 2 520 ache 5 10",
        "UPDATE 1 5",
        "UPDATE x 5 10",
        "DEL 1.0",
        "LIST Ache",
        "LIST ache_",
        "RANK -3",
        "RANK 2x",
        "TREND ache -2",
        "TREND Ache 2",
        "STATS",
        "ADD 3 3 ache 5 10",
        "RANK 3",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
    ]
    return lines


CASES = [
    ("01_smoke_basic", "smoke", basic_case,
     "Basic adds, listing and aggregate stats."),
    ("02_smoke_workflow", "smoke", workflow_case,
     "Full add/update/list/rank/stats/trend/del/undo walkthrough with QUIT."),
    ("03_func_add_update_del", "functional", add_update_del_case,
     "CRUD transitions including duplicate delete and missing update."),
    ("04_func_list_prefix_order", "functional", list_prefix_case,
     "Prefix selector matching plus severity/duration ordering."),
    ("05_func_rank_tiebreak", "functional", rank_tie_case,
     "Risk ranking with equal-score tie breaks and truncation."),
    ("06_func_stats_aggregates", "functional", stats_case,
     "Mean basis points, median parity and peak symptom eviction."),
    ("07_func_trend_window", "functional", trend_case,
     "Sliding window trend over day order with window clamping."),
    ("08_func_undo_stack", "functional", undo_case,
     "Undo replay of add/update snapshots and empty stack recovery."),
    ("09_func_cross_state", "functional", cross_state_case,
     "Ranking and trend after update/delete/undo interleaving."),
    ("10_func_full_cycle", "functional", full_cycle_case,
     "40-step deterministic mixed command cycle."),
    ("11_edge_empty", "boundary", empty_case,
     "Empty and whitespace-only stdin produces no output."),
    ("12_edge_thresholds", "boundary", threshold_case,
     "Every inclusive domain bound swept at and beyond its limit."),
    ("13_edge_zero_neg_extremes", "boundary", extremes_case,
     "Negative, zero and malformed numeric tokens rejected."),
    ("14_edge_single_and_ties", "boundary", single_ties_case,
     "One-record ledger plus fully tied severities and durations."),
    ("15_cf_early_exits", "control_flow", early_exit_case,
     "QUIT short-circuits the remaining input stream."),
    ("16_cf_loop_continue_break", "control_flow", loop_control_case,
     "Interleaved conditional queries across 40 generated records."),
    ("17_err_syntax_args", "error_handling", syntax_case,
     "Wrong arity and unknown verbs rejected then state still usable."),
    ("18_err_domain_recovery", "error_handling", domain_recovery_case,
     "Domain errors followed by valid recovery commands."),
    ("19_stress_scale", "stress", stress_scale,
     "300 adds plus 250 churn commands over the full ledger."),
    ("20_stress_adversarial_churn", "stress", churn_case,
     "420 interleaved add/update/del/undo/query commands."),
    ("21_func_selector_edges", "functional", selector_edges_case,
     "Prefix boundaries, underscore selectors and trend selectors."),
    ("22_func_error_mix", "error_handling", error_mix_case,
     "Mixed validation failures isolated from accepted mutations."),
]


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for name, tag, builder, description in CASES:
        body = builder()
        text = "\n".join(body)
        if text:
            text += "\n"
        path = os.path.join(CASE_DIR, name + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": name,
            "tag": tag,
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest_path = os.path.join(HERE, "manifest.json")
    with open(manifest_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
