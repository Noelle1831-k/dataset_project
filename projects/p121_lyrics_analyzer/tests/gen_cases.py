#!/usr/bin/env python3
"""Generate deterministic semantic-preservation cases for the lyrics engine."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)

POS = ["love", "light", "shine", "golden", "dream", "bright", "heart", "home"]
NEG = ["cold", "rain", "shadow", "pain", "lost", "grey", "ghost", "torn"]
NEU = ["window", "river", "station", "paper", "echo", "seven", "silver", "morning"]
ALL = POS + NEG + NEU
TITLES = ["Paper_Moon", "Iron_Wind", "Golden_Hour", "Night_Train", "Quiet_Storm"]
CASES = []


def lyric(lines=2, low=3, high=6):
    parts = []
    for _ in range(lines):
        count = RNG.randint(low, high)
        words = [RNG.choice(ALL) for _ in range(count)]
        parts.append("_".join(words))
    return "/".join(parts)


def repeated(word, per_line, line_count):
    return "/".join(["_".join([word] * per_line) for _ in range(line_count)])


def add(cid, tag, description, body):
    if isinstance(body, list):
        text = "\n".join(body) + "\n"
    else:
        text = body
    CASES.append({
        "id": cid,
        "tag": tag,
        "description": description,
        "text": text,
    })


add("01_smoke_basic", "smoke", "Load two songs and inspect stats, top words and listing.",
    [
        "LOAD s1 Golden_Hour love_light_shine/heart_of_gold",
        "LOAD s2 Night_Train cold_rain_shadow/ghost_of_grey",
        "STATS s1",
        "TOP s1 2",
        "LIST 1 20",
        "QUIT",
    ])

add("02_smoke_workflow", "smoke", "Load, rank, append, undo and delete in one short session.",
    [
        "LOAD s1 Paper_Moon window_paper/echo_seven",
        "LOAD s2 Iron_Wind cold_rain_shadow/pain_lost_grey",
        "RANK 5",
        "APPEND s2 love_light",
        "STATS s2",
        "UNDO",
        "STATS s2",
        "DELETE s1",
        "LIST 0 100",
        "QUIT",
    ])

add("03_func_append_update", "functional", "Append and update rewrite the corpus deterministically.",
    [
        "LOAD s1 Paper_Moon window_paper/echo_seven",
        "LOAD s2 Iron_Wind cold_rain_shadow/pain_lost_grey",
        "APPEND s1 river_station/light_window",
        "STATS s1",
        "TOP s1 3",
        "UPDATE s2 Iron_Wind_Rising love_bright/light_home",
        "STATS s2",
        "RANK 4",
        "LIST 1 8",
    ])

add("04_func_frequency_ties", "functional", "Equal frequencies fall back to lexicographic order.",
    [
        "LOAD t1 Tie_Song echo_echo_river_river/paper_paper_window",
        "STATS t1",
        "TOP t1 4",
        "TOP t1 9",
        "TOP t1 1",
        "LOAD t2 Second_Tie river_river_echo_window/window_paper_paper",
        "TOP t2 3",
    ])

add("05_func_rank_order", "functional", "Leaderboard orders by sentiment then unique ratio then id.",
    [
        "LOAD a1 Bright love_light_shine/heart_home",
        "LOAD a2 Balanced love_cold/river_paper",
        "LOAD a3 Dark cold_shadow_pain/torn_lost",
        "RANK 2",
        "RANK 9",
        "LOAD a4 Tied love_light/river_paper",
        "RANK 12",
    ])

add("06_func_list_range", "functional", "Inclusive word-count ranges and deterministic listing order.",
    [
        "LOAD l1 One river",
        "LOAD l2 Three river_window/echo_paper",
        "LOAD l3 Five love_light_shine/heart_home",
        "LOAD l4 Five_B cold_rain_shadow/pain_lost",
        "LIST 2 5",
        "LIST 5 5",
        "LIST 6 9",
        "LIST 0 100",
        "LIST 0 0",
    ])

add("07_func_undo_replay", "functional", "Multi-step undo replays earlier corpus states.",
    [
        "LOAD u1 First love_light",
        "APPEND u1 river_window",
        "UPDATE u1 Second cold_rain",
        "DELETE u1",
        "UNDO 1",
        "STATS u1",
        "UNDO 2",
        "LIST 0 100",
        "STATS u1",
        "UNDO 3",
        "LIST 0 100",
    ])

add("08_func_delete_restore", "functional", "Delete removes the song and undo restores it intact.",
    [
        "LOAD d1 Keeper love_light/river_window",
        "LOAD d2 Doomed cold_rain/pain_shadow",
        "DELETE d1",
        "STATS d1",
        "RANK 3",
        "UNDO 1",
        "STATS d1",
        "RANK 3",
        "DELETE d2",
        "UNDO 1",
        "LIST 0 50",
        "TOP d2 2",
    ])

add("09_func_rhyme_theme", "functional", "Rhyme labels and theme buckets across contrasting lyrics.",
    [
        "LOAD y1 Hope love_light/heart_home/shine_bright",
        "LOAD y2 Sorrow cold_rain/shadow_pain/torn_grey",
        "LOAD y3 Neutral window_paper/echo_seven/river_morning",
        "LOAD y4 Balance love_cold/river/light_shadow",
        "STATS y1",
        "STATS y2",
        "STATS y3",
        "STATS y4",
        "RANK 4",
    ])

add("10_func_cross_state", "functional", "Appending words flips theme and reorders the leaderboard.",
    [
        "LOAD c1 Night cold_rain/shadow_grey",
        "LOAD c2 Dawn light_shine/heart_home",
        "STATS c1",
        "APPEND c1 love_light",
        "STATS c1",
        "RANK 5",
        "APPEND c2 river_window_paper",
        "STATS c2",
        "RANK 5",
        "TOP c1 4",
    ])

add("11_edge_empty", "boundary", "Empty and whitespace-only input exits silently.", "")

add("12_edge_thresholds", "boundary", "Exact title, word-count and history limits.",
    [
        "LOAD th1 " + "T" * 40 + " light",
        "LOAD th2 " + "T" * 41 + " light",
        "STATS th1",
        "LIST 1 1",
        "LIST 1 0",
        "LOAD big Big_Song " + repeated("light", 50, 4),
        "STATS big",
        "APPEND big love",
        "TOP big 1",
        "LIST 200 200",
        "RANK 0",
        "UNDO 17",
        "UNDO 16",
        "STATS th1",
    ])

add("13_edge_zero_neg_extremes", "boundary", "Zero, signed and out-of-domain numeric arguments.",
    [
        "LOAD z1 Zero light_river",
        "LIST 0 0",
        "LIST -1 3",
        "LIST +2 +2",
        "LIST 0 3",
        "RANK 0",
        "RANK -2",
        "RANK +1",
        "TOP z1 -1",
        "TOP z1 007",
        "UNDO -1",
        "UNDO 0",
        "UNDO 99",
        "STATS z1",
    ])

add("14_edge_single_and_ties", "boundary", "One song, one repeated word and undo down to empty.",
    [
        "LOAD k1 Solo echo_echo_echo/echo_echo",
        "STATS k1",
        "TOP k1 3",
        "RANK 5",
        "UNDO 1",
        "STATS k1",
        "LIST 0 9",
        "RANK 5",
    ])

add("15_cf_early_exits", "control_flow", "Guard clauses, unknown verbs and QUIT short-circuit.",
    [
        "FROB one",
        "LOAD s1 Early love_light",
        "STATS s1",
        "STATS nope",
        "QUIT",
        "LOAD s2 Late love_light",
        "STATS s2",
    ])

add("16_cf_loop_continue_break", "control_flow", "Interleaved failures followed by recovery and EOF exit.",
    [
        "LOAD q1 Alpha love_light/river_window",
        "LOAD q2 Beta cold_rain/shadow_pain",
        "STATS q1",
        "BROKEN",
        "STATS q2",
        "TOP q2 2",
        "LIST 0 4",
        "DELETE q1",
        "UNDO",
        "STATS q1",
        "UPDATE q2 Gamma love_light_shine",
        "EOF",
        "STATS q2",
    ])

add("17_err_syntax_args", "error_handling", "Syntax, arity, identifier and numeric failures.",
    [
        "STATS",
        "LOAD",
        "LOAD a",
        "LOAD a b",
        "LOAD 9bad title lyric",
        "LOAD bad!id title lyric",
        "LOAD good1 title love extra",
        "FROB",
        "LIST",
        "LIST a b",
        "TOP s1",
        "TOP s1 x",
        "RANK",
        "RANK abc",
        "UNDO 1 2",
        "STATS ok1",
    ])

add("18_err_domain_recovery", "error_handling", "Duplicate, missing and empty domain errors then valid work.",
    [
        "LOAD s1 T _/_",
        "LOAD s1 T love",
        "LOAD s1 T2 love",
        "STATS nope",
        "APPEND nope love",
        "DELETE nope",
        "UPDATE nope title love",
        "LIST 5 1",
        "LOAD s2 T love",
        "UNDO",
        "LIST 0 10",
        "TOP s1 2",
        "APPEND s1 _",
        "STATS s1",
    ])

add("19_stress_scale", "stress", "640 deterministic query-heavy commands over ten songs.",
    None)

add("20_stress_adversarial_churn", "stress", "540 interleaved add/update/delete/undo/query operations.",
    None)

add("21_edge_capacity", "boundary", "Twelve song capacity, rejection and reuse after delete.",
    ["LOAD s%d Song_%d %s" % (i, i, lyric(1, 1, 2)) for i in range(1, 13)] + [
        "LOAD s13 Overflow love",
        "STATS s12",
        "DELETE s3",
        "LOAD s13 Recovered love",
        "RANK 20",
        "STATS s13",
    ])

add("22_func_sentiment_mix", "functional", "Sentiment sums, clamp of TOP and repeated stats stability.",
    [
        "LOAD m1 Mix love_cold/river_paper/shine",
        "LOAD m2 Warm love_light_shine/heart_home/golden_dream",
        "LOAD m3 Frost cold_rain_shadow/pain_torn/grey_ghost",
        "STATS m1",
        "STATS m2",
        "STATS m3",
        "TOP m2 100",
        "RANK 2",
        "RANK 7",
        "STATS m1",
    ])


def build_stress_scale():
    lines = []
    ids = []
    for index in range(1, 11):
        sid = "s%d" % index
        ids.append(sid)
        lines.append("LOAD %s Track_%d %s" % (sid, index, lyric(3, 3, 5)))
    while len(lines) < 640:
        roll = RNG.randint(0, 9)
        sid = RNG.choice(ids)
        if roll < 4:
            lines.append("STATS %s" % sid)
        elif roll < 6:
            lines.append("TOP %s %d" % (sid, RNG.randint(1, 6)))
        elif roll < 8:
            lines.append("RANK %d" % RNG.randint(1, 12))
        elif roll < 9:
            lines.append("LIST 0 %d" % RNG.randint(6, 30))
        else:
            lines.append("APPEND %s %s" % (sid, lyric(1, 1, 3)))
    lines.append("QUIT")
    return lines


def build_churn():
    lines = []
    used = []
    live = []
    names = ["c%d" % i for i in range(1, 15)]
    for _ in range(540):
        roll = RNG.randint(0, 9)
        if roll == 0 and len(live) < 10 and len(used) < len(names):
            sid = names[len(used)]
            used.append(sid)
            lines.append("LOAD %s %s %s" % (sid, RNG.choice(TITLES), lyric(2, 2, 4)))
            live.append(sid)
            continue
        if not live:
            lines.append("RANK 3")
            continue
        sid = RNG.choice(live)
        if roll <= 2:
            lines.append("APPEND %s %s" % (sid, lyric(1, 2, 4)))
        elif roll <= 4:
            lines.append("UPDATE %s %s %s" % (sid, RNG.choice(TITLES), lyric(2, 2, 4)))
        elif roll <= 6:
            lines.append("DELETE %s" % sid)
            live.remove(sid)
        elif roll == 7:
            lines.append("UNDO %d" % RNG.randint(1, 3))
        elif roll == 8:
            lines.append("TOP %s %d" % (sid, RNG.randint(1, 5)))
        else:
            lines.append("LIST %d %d" % (RNG.randint(0, 3), RNG.randint(4, 24)))
    lines.append("RANK 12")
    lines.append("TOP c1 3")
    return lines


def main():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    for entry in CASES:
        if entry["id"] == "19_stress_scale":
            entry["text"] = "\n".join(build_stress_scale()) + "\n"
        elif entry["id"] == "20_stress_adversarial_churn":
            entry["text"] = "\n".join(build_churn()) + "\n"
    cases = []
    for entry in CASES:
        name = entry["id"] + ".in"
        path = os.path.join(CASE_DIR, name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(entry["text"])
        cases.append({
            "id": entry["id"],
            "tag": entry["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + entry["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": entry["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p121_lyrics_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
