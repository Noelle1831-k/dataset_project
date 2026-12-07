#!/usr/bin/env python3
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
TASK_ID = "p263_sportgame_match_analysis"
RNG = random.Random(2026)
MANIFEST = []
SPORTS = ["football", "basketball", "hockey", "tennis", "volleyball"]


def write_raw(case_id, tag, data, description):
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / (case_id + ".in")).write_text(data, encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def write_case(case_id, tag, lines, description):
    data = "\n".join(lines)
    if data:
        data += "\n"
    write_raw(case_id, tag, data, description)


def add_commands(count, prefix):
    lines = []
    for index in range(count):
        key = "{}{:03d}".format(prefix, index)
        sport = SPORTS[index % len(SPORTS)]
        player = "p{:03d}".format((index * 17) % 997)
        goals = (index * 7) % 100
        assists = (index * 11) % 100
        minutes = (index * 13) % 241
        rating = (index * 19) % 101
        lines.append("ADD {} {} {} {} {} {} {}".format(
            key, sport, player, goals, assists, minutes, rating))
    return lines


write_case("01_smoke_basic", "smoke", [
    "ADD m1 football alice 2 1 90 88",
    "ADD m2 football bob 0 2 75 91",
    "STATS",
    "QUIT",
], "Two basic adds followed by an aggregate report.")

write_case("02_smoke_workflow", "smoke", [
    "ADD w1 hockey cara 1 0 60 70",
    "ADD w2 hockey dave 2 2 90 80",
    "UPDATE w1 3 1 90 85",
    "LIST hockey",
    "TOP 2",
    "DELETE w2",
    "UNDO",
    "STATS",
    "QUIT",
], "A complete create-update-query-delete-undo workflow.")

write_case("03_func_add_list_filter", "functional", [
    "ADD f1 football anna 1 2 90 80",
    "ADD b1 basketball ben 4 3 48 76",
    "ADD t1 tennis cara 0 0 120 95",
    "ADD f2 football dave 3 0 90 70",
    "LIST",
    "LIST football",
    "LIST football 75",
    "LIST football 80",
    "STATS",
    "QUIT",
], "List all, by sport, and with inclusive rating thresholds.")

write_case("04_func_update_score", "functional", [
    "ADD m10 hockey erin 0 0 0 50",
    "STATS",
    "UPDATE m10 2 1 90 88",
    "LIST",
    "STATS",
    "TOP 2",
    "QUIT",
], "An update replaces all metrics and recomputes the score.")

write_case("05_func_delete_undo", "functional", [
    "ADD d1 volleyball finn 3 1 90 77",
    "ADD d2 volleyball gina 2 2 90 77",
    "DELETE d1",
    "LIST",
    "UNDO",
    "LIST",
    "TOP 3",
    "QUIT",
], "Delete removes a record and undo restores it.")

write_case("06_func_undo_stack", "functional", [
    "ADD u1 football hank 1 0 30 60",
    "UPDATE u1 2 0 60 70",
    "ADD u2 football iris 0 1 90 65",
    "DELETE u2",
    "TOP 5",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
    "LIST",
    "QUIT",
], "Undo replays the stack across add, update, and delete.")

write_case("07_func_ranking_ties", "functional", [
    "ADD t3 football zed 1 0 90 80",
    "ADD t1 football amy 1 0 90 80",
    "ADD t2 football bob 1 0 90 80",
    "ADD x4 rugby ned 2 2 90 90",
    "TOP 3",
    "TOP 10",
    "TOP 2 football",
    "STATS football",
    "QUIT",
], "Equal scores break ties by ascending id; sport filters ranks.")

write_case("08_func_stats_aggregate", "functional", [
    "ADD s1 basketball kim 3 2 30 71",
    "ADD s2 basketball lee 5 4 40 83",
    "ADD s3 basketball mo 1 0 20 64",
    "ADD s4 tennis nia 0 1 120 91",
    "ADD s5 tennis omar 2 0 90 89",
    "STATS",
    "STATS basketball",
    "STATS tennis",
    "STATS rugby",
    "QUIT",
], "Aggregate totals and floor integer rating means per sport.")

write_case("09_func_cross_command", "functional", [
    "ADD c1 football paul 1 1 45 65",
    "ADD c2 football quinn 2 0 90 75",
    "UPDATE c1 4 3 90 92",
    "TOP 3",
    "LIST football 90",
    "DELETE c2",
    "UNDO",
    "STATS football",
    "TOP 1",
    "QUIT",
], "State flows across mutation, query, ranking, and statistics.")

write_case("10_func_sport_filter_top", "functional", [
    "ADD a1 football ray 2 1 90 81",
    "ADD a2 basketball sam 8 4 48 87",
    "ADD a3 hockey tia 1 2 90 73",
    "ADD a4 tennis uma 0 0 150 94",
    "ADD a5 football vic 3 0 90 78",
    "TOP 2 basketball",
    "TOP 2 football",
    "TOP 2 hockey",
    "TOP 2 tennis",
    "TOP 2 volleyball",
    "QUIT",
], "Top-k over each sport exercises empty and non-empty groups.")

write_raw("11_edge_empty", "boundary", "\n   \n\t\n", "Whitespace-only input exits cleanly with no output.")

write_case("12_edge_thresholds", "boundary", [
    "ADD r59 hockey i 0 0 89 59",
    "ADD r60 hockey j 0 0 90 60",
    "ADD r61 hockey k 0 0 0 61",
    "LIST hockey 60",
    "LIST hockey 61",
    "LIST hockey 100",
    "TOP 3",
    "STATS hockey",
    "QUIT",
], "Rating, minute, and filter thresholds exercise inclusive boundaries.")

write_case("13_edge_zero_neg_extremes", "boundary", [
    "ADD z0 golf lou 0 0 0 0",
    "ADD zmax golf max 99 99 240 100",
    "LIST golf",
    "TOP 2",
    "STATS golf",
    "ADD zneg golf nia -1 0 0 0",
    "ADD zbig golf omar 0 0 0 101",
    "LIST golf",
    "QUIT",
], "Minimum, maximum, and out-of-domain extremes remain deterministic.")

write_case("14_edge_single_and_ties", "boundary", [
    "ADD s1 tennis mia 0 0 0 100",
    "TOP 5",
    "TOP 1",
    "LIST tennis 100",
    "STATS",
    "ADD s2 tennis nia 0 0 0 100",
    "TOP 2",
    "STATS tennis",
    "QUIT",
], "Top-k larger than the store and exact rating-score ties.")

write_case("15_cf_early_exits", "control_flow", [
    "ADD e1 football olga 1 0 10 50",
    "UPDATE nope 1 0 10 50",
    "DELETE missing",
    "TOP 0",
    "LIST football 101",
    "STATS football",
    "ADD e1 football olga 2 0 90 80",
    "LIST football",
    "QUIT",
], "Guard clauses reject bad commands and a later valid command recovers.")

loop_lines = []
for index in range(10):
    loop_lines.append("ADD l{} {} pl{} {} {} {} {}".format(
        index + 1, SPORTS[index % 3], index,
        index % 4, (index + 2) % 5, (index * 29) % 180, 55 + index * 4))
loop_lines.extend([
    "LIST",
    "LIST football 70",
    "LIST basketball 0",
    "TOP 3",
    "TOP 3 football",
    "UPDATE l2 3 1 95 88",
    "DELETE l9",
    "UNDO",
    "STATS",
    "STATS football",
    "QUIT",
])
write_case("16_cf_loop_continue_break", "control_flow", loop_lines,
           "Filter loops skip non-matching records before ranking and stats.")

write_case("17_err_syntax_args", "error_handling", [
    "ADD",
    "ADD x1 football bob abc 1 90 80",
    "ADD x1 badSport1 bob 1 1 90 80",
    "BOGUS",
    "UPDATE x1 1 2",
    "DELETE a b",
    "ADD ok football pete 1 1 90 75",
    "UPDATE ok 2 1 90 80",
    "TOP 3",
    "STATS",
    "QUIT",
], "Malformed counts, tokens, and unknown commands recover immediately.")

write_case("18_err_domain_recovery", "error_handling", [
    "UNDO",
    "ADD d1 football quinn 100 0 90 80",
    "UPDATE ghost 1 0 90 80",
    "DELETE ghost",
    "ADD d2 football quinn 2 1 241 80",
    "ADD d2 football quinn 2 1 90 101",
    "ADD d3 football quinn 0 -1 90 80",
    "ADD d2 football ray 1 0 90 70",
    "DELETE d2",
    "UNDO",
    "LIST",
    "STATS",
    "QUIT",
], "Range, missing-id, duplicate-id, and empty-history errors recover.")

stress = add_commands(240, "q")
for index in range(120):
    key = "q{:03d}".format((index * 23) % 240)
    stress.append("UPDATE {} {} {} {} {}".format(
        key, (index * 3) % 100, (index * 5) % 100,
        (index * 7) % 241, (index * 11) % 101))
for index in range(80):
    sport = SPORTS[index % len(SPORTS)]
    if index % 3 == 0:
        stress.append("LIST {} {}".format(sport, (index * 9) % 101))
    elif index % 3 == 1:
        stress.append("TOP {} {}".format(1 + (index % 8) * 2, sport))
    else:
        stress.append("STATS {}".format(sport))
for index in range(40):
    key = "q{:03d}".format((index * 13) % 240)
    stress.append("DELETE " + key)
    stress.append("UNDO")
for index in range(80):
    sport = SPORTS[(index + 2) % len(SPORTS)]
    if index % 2 == 0:
        stress.append("LIST {} {}".format(sport, 40 + (index % 6) * 10))
    else:
        stress.append("STATS " + sport)
stress.append("QUIT")
write_case("19_stress_scale", "stress", stress,
           "Six hundred deterministic commands over a 240-record pool.")

churn = add_commands(260, "c")
known = ["c{:03d}".format(index) for index in range(260)]
for index in range(290):
    mode = (index * 7 + 3) % 10
    key = known[(index * 31) % len(known)]
    if mode < 3:
        churn.append("UPDATE {} {} {} {} {}".format(
            key, RNG.randrange(0, 100), RNG.randrange(0, 100),
            RNG.randrange(0, 241), RNG.randrange(0, 101)))
    elif mode < 5:
        churn.append("DELETE " + key)
    elif mode < 7:
        churn.append("UNDO")
    elif mode == 7:
        churn.append("LIST {} {}".format(SPORTS[index % len(SPORTS)], RNG.randrange(0, 101)))
    elif mode == 8:
        churn.append("TOP {} {}".format(RNG.randrange(1, 12), SPORTS[index % len(SPORTS)]))
    else:
        churn.append("STATS " + SPORTS[index % len(SPORTS)])
churn.append("QUIT")
write_case("20_stress_adversarial_churn", "stress", churn,
           "Interleaved add/update/delete/undo/query churn with repeats.")

manifest = {
    "schema_version": "2.0",
    "task_id": TASK_ID,
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(BASE / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated {} cases".format(len(MANIFEST)))
