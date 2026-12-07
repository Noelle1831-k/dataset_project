"""Deterministic generator for the 22 semantic-preservation cases."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(ROOT, "tests", "cases")
RNG = random.Random(2026)


def join(lines):
    return "\n".join(lines) + "\n"


def acts(pairs):
    return ["ACT %s %s" % (team, action) for team, action in pairs]


def case_01():
    lines = ["STATE",
             "INIT SOCCER Rovers City HOME CLEAR 6",
             "STATE",
             "SIGN Rovers Ada 70 55 90",
             "ACT Rovers ATTACK",
             "STATS",
             "QUERY SCORE",
             "QUIT"]
    return join(lines)


def case_02():
    lines = ["INIT BASKET Hawks Bears NEUTRAL RAIN 8",
             "SIGN Hawks Joy 80 60 100",
             "SIGN Bears Max 75 70 95",
             "ACT Hawks ATTACK",
             "ACT Bears PRESS",
             "QUERY EVENTS 2",
             "RANK 2",
             "STATE"]
    return join(lines)


def case_03():
    lines = ["INIT HOCKEY Ice Fire AWAY WIND 4",
             "STATE",
             "QUERY TICKS",
             "INIT SOCCER Red Blue NEUTRAL CLEAR 2",
             "STATE",
             "QUERY TICKS",
             "QUERY ROSTER Red"]
    return join(lines)


def case_04():
    lines = ["INIT SOCCER Alpha Beta HOME CLEAR 5",
             "SIGN Alpha Ann 90 70 100",
             "SIGN Alpha Ben 60 80 55",
             "SIGN Beta Cat 70 60 80",
             "QUERY ROSTER Alpha",
             "QUERY PLAYER Cat",
             "QUERY PLAYER Zed"]
    return join(lines)


def case_05():
    lines = ["INIT SOCCER Alpha Beta HOME CLEAR 10",
             "SIGN Alpha Ann 95 60 100",
             "SIGN Beta Bob 90 55 100"]
    lines += acts([("Alpha", "ATTACK"), ("Beta", "ATTACK"), ("Alpha", "ATTACK"),
                   ("Beta", "ATTACK"), ("Alpha", "PRESS"), ("Beta", "DEFEND"),
                   ("Alpha", "ATTACK"), ("Beta", "ATTACK")])
    lines += ["STATE", "QUERY EVENTS 3", "STATS"]
    return join(lines)


def case_06():
    lines = ["INIT BASKET Alpha Beta AWAY RAIN 6",
             "SIGN Alpha Ann 88 70 100",
             "SIGN Beta Bob 84 66 90"]
    lines += acts([("Alpha", "ATTACK"), ("Beta", "PRESS")])
    lines += ["STATE", "UNDO", "STATE", "UNDO", "UNDO", "QUERY TICKS", "STATS"]
    return join(lines)


def case_07():
    lines = ["INIT HOCKEY A B HOME CLEAR 5"]
    lines += acts([("A", "ATTACK"), ("B", "ATTACK"), ("A", "PRESS")])
    lines += ["QUERY EVENTS 10", "QUERY EVENTS 2", "QUERY EVENTS 0", "QUERY EVENTS x"]
    return join(lines)


def case_08():
    lines = ["INIT SOCCER Alpha Beta HOME CLEAR 6",
             "SIGN Alpha Zed 80 60 100",
             "SIGN Alpha Abe 80 60 100",
             "SIGN Beta Mia 70 70 100",
             "SIGN Beta Bob 70 70 100",
             "RANK 4",
             "RANK 9",
             "RANK 0",
             "QUERY ROSTER Beta"]
    return join(lines)


def case_09():
    lines = ["INIT BASKET Alpha Beta NEUTRAL CLEAR 20",
             "SIGN Alpha Ann 90 60 100",
             "SIGN Alpha Amy 70 80 80",
             "SIGN Beta Bob 85 65 90",
             "SIGN Beta Bea 75 75 70"]
    plan = ["ATTACK", "DEFEND", "PRESS", "ATTACK", "REST", "ATTACK"]
    for index in range(14):
        team = "Alpha" if index % 2 == 0 else "Beta"
        lines.append("ACT %s %s" % (team, plan[index % len(plan)]))
    lines += ["STATS", "QUERY PLAYER Ann", "RANK 3"]
    return join(lines)


def case_10():
    lines = ["INIT SOCCER Alpha Beta HOME CLEAR 3",
             "SIGN Alpha Ann 90 60 100",
             "ACT Alpha ATTACK",
             "ACT Alpha ATTACK",
             "ACT Alpha ATTACK",
             "STATS",
             "INIT SOCCER Gamma Delta AWAY RAIN 4",
             "STATE",
             "STATS",
             "QUERY TICKS",
             "UNDO"]
    return join(lines)


def case_11():
    return "\n   \n\t\n\n"


def case_12():
    lines = ["INIT SOCCER A B HOME CLEAR 1",
             "SIGN A P1 1 99 0",
             "SIGN A P2 99 1 100",
             "ACT A ATTACK",
             "ACT A ATTACK",
             "ACT A REST",
             "STATE",
             "QUERY TICKS",
             "INIT SOCCER A B HOME CLEAR 60",
             "QUERY TICKS",
             "INIT SOCCER A B HOME CLEAR 0",
             "INIT SOCCER A B HOME CLEAR 61"]
    return join(lines)


def case_13():
    lines = ["INIT SOCCER A B NEUTRAL CLEAR 5",
             "SIGN A Na 0 50 50",
             "SIGN A Nb -1 50 50",
             "SIGN A Nc 50 50 -1",
             "SIGN A Nd +70 60 100",
             "SIGN A Ne 70 60 101",
             "RANK 3",
             "QUERY PLAYER Nd",
             "STATS"]
    return join(lines)


def case_14():
    lines = ["INIT HOCKEY Solo Duo HOME WIND 4",
             "SIGN Solo Only 50 50 100",
             "ACT Solo ATTACK",
             "ACT Duo ATTACK",
             "ACT Solo DEFEND",
             "STATS",
             "RANK 1",
             "QUERY ROSTER Solo"]
    return join(lines)


def case_15():
    lines = ["ACT A ATTACK",
             "SIGN A P 50 50 50",
             "UNDO",
             "QUERY SCORE",
             "STATE",
             "QUERY TICKS",
             "INIT SOCCER A B HOME CLEAR 2",
             "ACT A ATTACK",
             "ACT A ATTACK",
             "ACT A ATTACK",
             "QUIT",
             "ACT A ATTACK",
             "RANK 1"]
    return join(lines)


def case_16():
    lines = ["INIT BASKET A B AWAY RAIN 10",
             "SIGN A P1 95 60 100",
             "SIGN A P2 65 90 100",
             "SIGN B Q1 85 70 100",
             "SIGN B Q2 60 85 100"]
    lines += acts([("A", "ATTACK"), ("B", "DEFEND"), ("A", "PRESS"),
                   ("B", "BOGUS"), ("A", "REST"), ("B", "ATTACK"),
                   ("A", "ATTACK"), ("B", "PRESS"), ("A", "DEFEND"),
                   ("B", "REST"), ("A", "ATTACK"), ("B", "ATTACK")])
    lines += ["QUERY PLAYER P1", "QUERY PLAYER Q1", "STATE", "STATS"]
    return join(lines)


def case_17():
    lines = ["INIT", "INIT SOCCER A", "INIT CRICKET A B HOME CLEAR 3",
             "INIT SOCCER A B GARDEN CLEAR 3", "INIT SOCCER A B HOME SNOW 3",
             "INIT SOCCER A B HOME CLEAR 3.5", "INIT SOCCER A B HOME CLEAR 3 extra",
             "INIT SOCCER A-A B HOME CLEAR 3", "FOO BAR", "RANK", "STATS 1",
             "STATE extra", "QUERY", "QUERY SCORE extra",
             "INIT SOCCER A B HOME CLEAR 4", "STATE"]
    return join(lines)


def case_18():
    lines = ["INIT SOCCER Alpha Beta HOME CLEAR 6",
             "SIGN Gamma X 50 50 50",
             "SIGN Alpha A1 0 50 50",
             "SIGN Alpha A2 50 50 50",
             "SIGN Alpha A2 60 60 60",
             "SIGN Alpha A3 50 50 50",
             "SIGN Alpha A4 50 50 50",
             "SIGN Alpha A5 50 50 50",
             "SIGN Alpha A6 50 50 50",
             "SIGN Alpha A7 50 50 50",
             "ACT Alpha JUMP",
             "ACT Gamma ATTACK",
             "ACT Alpha ATTACK",
             "QUERY PLAYER Nope",
             "QUERY ROSTER Gamma",
             "QUERY EVENTS -2",
             "UNDO",
             "STATE",
             "RANK 2"]
    return join(lines)


def case_19():
    lines = []
    sports = ["SOCCER", "BASKET", "HOCKEY"]
    venues = ["HOME", "AWAY", "NEUTRAL"]
    weathers = ["CLEAR", "RAIN", "WIND"]
    actions = ["ATTACK", "DEFEND", "PRESS", "REST"]
    for match in range(8):
        lines.append("INIT %s Alpha Beta %s %s 60" % (
            sports[match % 3], venues[match % 3], weathers[match % 3]))
        for slot in range(1, 6):
            lines.append("SIGN Alpha A%d %d %d %d" % (
                slot, 50 + RNG.randint(0, 45), 50 + RNG.randint(0, 45),
                60 + RNG.randint(0, 40)))
            lines.append("SIGN Beta B%d %d %d %d" % (
                slot, 50 + RNG.randint(0, 45), 50 + RNG.randint(0, 45),
                60 + RNG.randint(0, 40)))
        for tick in range(60):
            side = "Alpha" if tick % 2 == 0 else "Beta"
            lines.append("ACT %s %s" % (side, actions[(tick + match) % 4]))
            if tick % 17 == 0:
                lines.append("QUERY EVENTS 4")
            if tick % 23 == 0:
                lines.append("STATE")
            if tick % 29 == 0:
                lines.append("STATS")
        lines += ["QUERY TICKS", "QUERY EVENTS 60", "RANK 5", "STATS"]
    return join(lines)


def case_20():
    lines = []
    actions = ["ATTACK", "DEFEND", "PRESS", "REST"]
    sports = ["SOCCER", "HOCKEY", "BASKET"]
    for match in range(4):
        lines.append("INIT %s Alpha Beta HOME CLEAR 40" % sports[match % 3])
        for slot in range(1, 4):
            lines.append("SIGN Alpha A%d %d %d %d" % (
                slot, 60 + RNG.randint(0, 30), 55 + RNG.randint(0, 35),
                70 + RNG.randint(0, 30)))
            lines.append("SIGN Beta B%d %d %d %d" % (
                slot, 60 + RNG.randint(0, 30), 55 + RNG.randint(0, 35),
                70 + RNG.randint(0, 30)))
        for tick in range(40):
            side = "Alpha" if tick % 2 == 0 else "Beta"
            lines.append("ACT %s %s" % (side, actions[(tick + match) % 4]))
            if tick % 3 == 0:
                lines.append("UNDO")
            if tick % 5 == 0:
                lines.append("STATE")
            if tick % 7 == 0:
                lines.append("RANK 3")
            if tick % 11 == 0:
                lines.append("QUERY SCORE")
        lines += ["QUERY EVENTS 20", "STATS", "UNDO", "STATE"]
    return join(lines)


def case_21():
    lines = ["INIT SOCCER Alpha Beta HOME RAIN 10",
             "SIGN Alpha Ann 99 50 100",
             "SIGN Beta Bob 70 90 100"]
    lines += acts([("Alpha", "ATTACK"), ("Alpha", "ATTACK"), ("Alpha", "PRESS"),
                   ("Alpha", "REST")])
    lines += ["QUERY PLAYER Ann", "STATE", "STATS", "RANK 2", "UNDO",
              "QUERY PLAYER Ann"]
    return join(lines)


def case_22():
    lines = ["INIT HOCKEY Alpha Beta NEUTRAL CLEAR 8",
             "SIGN Alpha Ann 60 60 0",
             "SIGN Beta Bob 60 60 0"]
    lines += acts([("Alpha", "ATTACK"), ("Beta", "ATTACK"), ("Alpha", "REST"),
                   ("Beta", "REST")])
    lines += ["QUERY ROSTER Alpha", "QUERY ROSTER Beta", "STATE", "UNDO",
              "QUERY ROSTER Alpha"]
    return join(lines)


CASES = [
    ("01_smoke_basic", "smoke", case_01, "Init, state, one action and stats happy path."),
    ("02_smoke_workflow", "smoke", case_02, "Two squads, actions, events, ranking."),
    ("03_func_init_state", "functional", case_03, "Sport changes and tick counter exposure."),
    ("04_func_sign_roster", "functional", case_04, "Roster signing, lookup and unknown player."),
    ("05_func_action_scoring", "functional", case_05, "Repeated actions, events and stats."),
    ("06_func_undo_rollback", "functional", case_06, "Double undo, empty stack and state replay."),
    ("07_func_query_events", "functional", case_07, "Event window sizes and range guards."),
    ("08_func_ranking_ties", "functional", case_08, "Tie break by attack then name, limits."),
    ("09_func_stats_aggregate", "functional", case_09, "Mean, median and top three ranking."),
    ("10_func_cross_state", "functional", case_10, "Second INIT resets score, roster and undo."),
    ("11_edge_empty", "boundary", case_11, "Whitespace only stdin yields no output."),
    ("12_edge_thresholds", "boundary", case_12, "One tick match, 60 ticks, 0 and 61 rejected."),
    ("13_edge_zero_neg_extremes", "boundary", case_13, "Signed tokens and attribute extremes."),
    ("14_edge_single_and_ties", "boundary", case_14, "Single player squads and score tie."),
    ("15_cf_early_exits", "control_flow", case_15, "Guards before init, finished guard, QUIT."),
    ("16_cf_loop_continue_break", "control_flow", case_16, "Alternating actions with one bad action."),
    ("17_err_syntax_args", "error_handling", case_17, "Arity, syntax, domain and subcommand errors."),
    ("18_err_domain_recovery", "error_handling", case_18, "Duplicate, full roster, bad team, recovery."),
    ("19_stress_scale", "stress", case_19, "Eight full matches, about 600 commands."),
    ("20_stress_adversarial_churn", "stress", case_20, "Interleaved acts, undos and queries."),
    ("21_func_momentum_weather", "functional", case_21, "Rain modifiers, momentum and undo of stamina."),
    ("22_func_rest_recovery", "functional", case_22, "Zero stamina squads and rest recovery."),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p211_sportgame_match_simulation",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, builder, description in CASES:
        text = builder()
        path = os.path.join(CASES_DIR, case_id + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(ROOT, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
