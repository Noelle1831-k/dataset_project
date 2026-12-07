"""Deterministic 20-case generator for the match simulation (seed 7777)."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
RNG = random.Random(7777)
SIDE_ORD = {"home": 0, "away": 1}
TYPE_ORD = {"shot": 0, "pass": 1, "press": 2, "foul": 3}

MANIFEST = {
    "schema_version": "2.0",
    "task_id": "p211_sportgame_match_simulation",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [],
}


def roll(seed, tick, side, kind):
    return (abs(seed) * 1103515245 + tick * 12345
            + SIDE_ORD[side] * 7 + TYPE_ORD[kind] * 13) % 1000


def find_seed(tick, side, kind, target):
    for seed in range(0, 200000):
        if roll(seed, tick, side, kind) == target:
            return seed
    raise RuntimeError("unreachable roll target %d" % target)


def init_line(mid, home, away, venue, weather, seed):
    return ("INIT id=%s home=%s away=%s venue=%s weather=%s seed=%s"
            % (mid, home, away, venue, weather, seed))


def actions(mid, side, kind, count):
    return ["ACT id=%s side=%s type=%s" % (mid, side, kind) for _ in range(count)]


def write_case(cid, tag, lines, description):
    path = os.path.join(CASES_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    MANIFEST["cases"].append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def clean_cases():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    for name in os.listdir(CASES_DIR):
        if name.endswith(".in") or name.endswith(".out"):
            os.remove(os.path.join(CASES_DIR, name))


def case_smoke_basic():
    lines = [
        init_line("smoke1", "Ravens", "Tigers", "HOME", "CLEAR", 7),
        "STATE id=smoke1",
        "SCORE id=smoke1",
        "ACT id=smoke1 side=home type=shot",
        "ACT id=smoke1 side=away type=pass",
        "SCORE id=smoke1",
        "EXIT",
    ]
    write_case("01_smoke_basic", "smoke", lines,
               "Init, empty report, one shot and one pass, clean exit.")


def case_smoke_workflow():
    lines = [
        init_line("wf1", "Comets", "Wolves", "HOME", "RAIN", 19),
        init_line("wf2", "Sharks", "Falcons", "NEUTRAL", "WIND", 23),
        "ACT id=wf1 side=home type=shot",
        "ACT id=wf1 side=home type=pass",
        "ACT id=wf2 side=away type=press",
        "LEADERBOARD sort=pts limit=2",
        "UNDO id=wf1",
        "STATE id=wf1",
        "SCORE id=wf2",
        "QUIT",
    ]
    write_case("02_smoke_workflow", "smoke", lines,
               "Two fixtures, mixed actions, board, undo and state.")


def case_init_validation():
    lines = [
        init_line("v1", "Alpha", "Beta", "HOME", "CLEAR", 5),
        init_line("v1", "Alpha", "Beta", "HOME", "CLEAR", 5),
        init_line("v2", "Alpha", "Beta", "STADIUM", "CLEAR", 5),
        init_line("v3", "Alpha", "Beta", "AWAY", "SNOW", 5),
        init_line("v4", "Alpha", "Beta", "AWAY", "RAIN", "abc"),
        init_line("v5", "Alpha", "Beta", "AWAY", "RAIN", 2000000000),
        "INIT id=v6 home=Alpha away=Beta venue=HOME weather=CLEAR seed=1 foo=2",
        init_line("bad-id", "Alpha", "Beta", "HOME", "CLEAR", 1),
        "INIT id=v7 home=Alpha venue=HOME weather=CLEAR seed=1",
        init_line("v8", "Gamma", "Delta", "AWAY", "WIND", -9),
        "STATE id=v8",
        "LEADERBOARD",
        "EXIT",
    ]
    write_case("03_func_init_validation", "functional", lines,
               "Duplicate, venue/weather/seed/key/id/missing-field rejects then recovery.")


def case_act_types():
    lines = [
        init_line("types1", "North", "South", "HOME", "CLEAR", 11),
        "ACT id=types1 side=home type=shot",
        "ACT id=types1 side=away type=shot",
        "ACT id=types1 side=home type=pass",
        "ACT id=types1 side=away type=pass",
        "ACT id=types1 side=home type=press",
        "ACT id=types1 side=away type=press",
        "ACT id=types1 side=home type=foul",
        "ACT id=types1 side=away type=foul",
        "STATE id=types1",
        "SCORE id=types1",
        "EXIT",
    ]
    write_case("04_func_act_types", "functional", lines,
               "Every action type from both sides updates independent counters.")


def case_weather_venue():
    lines = []
    configs = [
        ("wx1", "HOME", "CLEAR", 3),
        ("wx2", "AWAY", "RAIN", 4),
        ("wx3", "NEUTRAL", "WIND", 5),
    ]
    for mid, venue, weather, seed in configs:
        lines.append(init_line(mid, "Home" + mid, "Away" + mid, venue, weather, seed))
        lines += actions(mid, "home", "shot", 4)
        lines += actions(mid, "away", "shot", 4)
        lines.append("SCORE id=%s" % mid)
    lines += ["LEADERBOARD sort=shots limit=3", "EXIT"]
    write_case("05_func_weather_venue", "functional", lines,
               "Weather and venue modifiers sweep across three fixtures.")


def case_pass_press():
    lines = []
    for mid, weather, seed in [("pp1", "CLEAR", 31), ("pp2", "RAIN", 32), ("pp3", "WIND", 33)]:
        lines.append(init_line(mid, "Passers", "Pressers", "NEUTRAL", weather, seed))
        lines += actions(mid, "home", "pass", 5)
        lines += actions(mid, "away", "pass", 5)
        lines += actions(mid, "home", "press", 3)
        lines += actions(mid, "away", "press", 3)
        lines.append("SCORE id=%s" % mid)
    lines += ["LEADERBOARD sort=acc limit=3", "EXIT"]
    write_case("06_func_pass_press", "functional", lines,
               "Pass completion ratios and press outcomes under each weather.")


def case_foul_cards():
    lines = [init_line("foul1", "Brutes", "Saints", "AWAY", "CLEAR", 44)]
    for index in range(14):
        side = "home" if index % 2 == 0 else "away"
        lines.append("ACT id=foul1 side=%s type=foul" % side)
    lines += ["SCORE id=foul1", "STATE id=foul1", "EXIT"]
    write_case("07_func_foul_cards", "functional", lines,
               "Fourteen fouls force RED, YELLOW and PLAYON branches.")


def case_undo_chain():
    lines = [init_line("undo1", "Rewind", "Forward", "HOME", "CLEAR", 57)]
    for kind in ("shot", "pass", "press", "foul", "shot", "pass", "press", "foul"):
        lines.append("ACT id=undo1 side=home type=%s" % kind)
    lines += [
        "UNDO id=undo1 count=3",
        "STATE id=undo1",
        "UNDO id=undo1 count=20",
        "STATE id=undo1",
        "UNDO id=undo1",
        "SCORE id=undo1",
        "ACT id=undo1 side=away type=shot",
        "SCORE id=undo1",
        "EXIT",
    ]
    write_case("08_func_undo_chain", "functional", lines,
               "Long rollback chain clamps to available checkpoints then EMPTY.")


def case_leaderboard_sorts():
    lines = []
    specs = [
        ("lb_a", "HOME", "CLEAR", 61, "shot", 6),
        ("lb_b", "AWAY", "RAIN", 62, "shot", 5),
        ("lb_c", "NEUTRAL", "WIND", 63, "pass", 6),
        ("lb_d", "HOME", "CLEAR", 64, "foul", 5),
    ]
    for mid, venue, weather, seed, kind, count in specs:
        lines.append(init_line(mid, "Team" + mid, "Rival" + mid, venue, weather, seed))
        lines += actions(mid, "home", kind, count)
        lines += actions(mid, "away", kind, count // 2)
    lines += [
        "LEADERBOARD sort=pts limit=2",
        "LEADERBOARD sort=goals limit=4",
        "LEADERBOARD sort=shots limit=1",
        "LEADERBOARD sort=acc limit=10",
        "EXIT",
    ]
    write_case("09_func_leaderboard_sorts", "functional", lines,
               "All four leaderboard metrics with varying top-K limits.")


def case_cross_state():
    lines = [
        init_line("cross1", "Irons", "Oaks", "HOME", "WIND", 71),
        init_line("cross2", "Oaks", "Irons", "AWAY", "RAIN", 72),
        "ACT id=cross1 side=home type=shot",
        "ACT id=cross2 side=away type=shot",
        "ACT id=cross1 side=away type=press",
        "ACT id=cross2 side=home type=press",
        "ACT id=cross1 side=home type=pass",
        "ACT id=cross2 side=away type=pass",
        "UNDO id=cross1 count=2",
        "STATE id=cross1",
        "STATE id=cross2",
        "SCORE id=cross2",
        "LEADERBOARD sort=acc limit=2",
        "EXIT",
    ]
    write_case("10_func_cross_state", "functional", lines,
               "Interleaved fixtures keep independent ticks; undo is isolated.")


def case_edge_empty():
    lines = [
        "",
        "   ",
        "\t",
        "LEADERBOARD",
        "LEADERBOARD sort=goals limit=10",
        "STATE id=ghost",
        "SCORE id=ghost",
        "UNDO id=ghost",
        "EXIT",
    ]
    write_case("11_edge_empty", "boundary", lines,
               "Blank lines and queries against an empty registry stay graceful.")


def case_edge_thresholds():
    specs = [
        ("b01", "home", "shot", 260),
        ("b02", "home", "shot", 270),
        ("b03", "home", "shot", 510),
        ("b04", "home", "shot", 520),
        ("b05", "away", "pass", 730),
        ("b06", "away", "pass", 740),
        ("b07", "home", "press", 416),
        ("b08", "home", "press", 421),
        ("b09", "away", "foul", 76),
        ("b10", "away", "foul", 81),
        ("b11", "away", "foul", 296),
        ("b12", "away", "foul", 301),
    ]
    lines = []
    for mid, side, kind, target in specs:
        seed = find_seed(1, side, kind, target)
        lines.append(init_line(mid, "H" + mid, "A" + mid, "HOME", "CLEAR", seed))
        lines.append("ACT id=%s side=%s type=%s" % (mid, side, kind))
    lines += ["SCORE id=b02", "SCORE id=b06", "STATE id=b10", "EXIT"]
    write_case("12_edge_thresholds", "boundary", lines,
               "Rolls land exactly on GOAL/SAVE/OFF, pass, press and card cutoffs.")


def case_edge_extremes():
    long_id = "abcdefghijklmnop"
    long_name = "ABCDEFGHIJKLMNOPQRSTUVWX"
    lines = [
        init_line("x0", "Zero", "One", "HOME", "CLEAR", 0),
        init_line("xneg", "Minus", "Plus", "AWAY", "RAIN", -1),
        init_line("xmax", "High", "Low", "NEUTRAL", "WIND", 1000000000),
        init_line("xmin", "Low", "High", "HOME", "CLEAR", -1000000000),
        init_line(long_id, long_name, "Short", "AWAY", "CLEAR", 314),
        "ACT id=x0 side=home type=shot",
        "ACT id=xneg side=away type=pass",
        "ACT id=xmax side=home type=press",
        "ACT id=xmin side=away type=foul",
        "STATE id=xmax",
        "UNDO id=xmax count=50",
        "STATE id=xmax",
        "LEADERBOARD sort=goals limit=10",
        init_line("xover", "Over", "Flow", "HOME", "CLEAR", 1000000001),
        init_line("xunder", "Under", "Flow", "HOME", "CLEAR", -1000000001),
        "UNDO id=xneg count=51",
        "UNDO id=xneg count=0",
        "LEADERBOARD limit=11",
        "LEADERBOARD limit=0",
        "EXIT",
    ]
    write_case("13_edge_zero_neg_extremes", "boundary", lines,
               "Zero/negative/max seeds, max lengths and out-of-range counts.")


def case_edge_ties():
    lines = []
    for mid in ("aa", "ab", "ac", "z"):
        lines.append(init_line(mid, "Q", "R", "NEUTRAL", "CLEAR", 88))
        lines += actions(mid, "home", "shot", 2)
        lines += actions(mid, "away", "pass", 2)
    lines += [
        "LEADERBOARD sort=goals limit=1",
        "LEADERBOARD sort=goals limit=3",
        "LEADERBOARD sort=shots limit=4",
        "LEADERBOARD sort=acc limit=1",
        "EXIT",
    ]
    write_case("14_edge_single_and_ties", "boundary", lines,
               "Identical totals resolve ties by ascending match id.")


def case_cf_early_exits():
    lines = [
        "",
        init_line("cut1", "First", "Last", "HOME", "CLEAR", 91),
        "ACT id=cut1 side=home type=shot",
        "STATE id=cut1",
        "exit",
        "ACT id=cut1 side=away type=shot",
        "STATE id=cut1",
        "LEADERBOARD",
    ]
    write_case("15_cf_early_exits", "control_flow", lines,
               "Lowercase exit stops before trailing commands run.")


def case_cf_loop_continue_break():
    lines = [""]
    lines.append(init_line("loop1", "Cycle", "Runner", "HOME", "RAIN", 92))
    for index in range(12):
        lines.append("")
        if index % 3 == 0:
            lines.append("ACT id=loop1 side=home type=pass")
        elif index % 3 == 1:
            lines.append("BOGUS x=%d" % index)
        else:
            lines.append("ACT id=loop1 side=away type=press")
        if index == 8:
            lines.append("STATE id=loop1")
    lines += ["", "SCORE id=loop1", "QUIT", ""]
    write_case("16_cf_loop_continue_break", "control_flow", lines,
               "Blank lines and bad commands are skipped; loop keeps alternating.")


def case_err_syntax_args():
    lines = [
        "INIT",
        init_line("e1", "Alpha", "Beta", "HOME", "CLEAR", 1),
        "INIT id=e1 home=Alpha away=Beta venue=HOME weather=CLEAR seed=1 extra=2",
        "INIT id=e1 home=Alpha away=Beta venue=home weather=CLEAR seed=1",
        "INIT id=e1 home=Alpha away=Beta venue=HOME weather=CLEAR seed=1.5",
        "ACT id=e1 side=home",
        "ACT id=e1 side=middle type=shot",
        "ACT id=e1 side=home type=goal",
        "ACT id=e1 side=home type=shot count=2",
        "STATE id=e1 extra=2",
        "STATE id=e1=x",
        "SCORE",
        "UNDO id=e1 count=0",
        "UNDO id=e1 count=51",
        "UNDO id=e1 count=-2",
        "LEADERBOARD sort=assists",
        "LEADERBOARD limit=0",
        "LEADERBOARD limit=11",
        "FLY id=e1",
        "ACT id=e1 side=home type=shot",
        "SCORE id=e1",
        "EXIT",
    ]
    write_case("17_err_syntax_args", "error_handling", lines,
               "Malformed arity, keys, types and bounds followed by valid recovery.")


def case_err_domain_recovery():
    lines = [
        init_line("d1", "Resilient", "Steady", "HOME", "CLEAR", 101),
        "STATE id=ghost",
        "UNDO id=d1",
        "UNDO id=d1",
        "UNDO id=d1",
        init_line("d1", "Resilient", "Steady", "HOME", "CLEAR", 101),
        "ACT id=ghost side=home type=shot",
        "ACT id=d1 side=away type=shot",
        "SCORE id=d1",
        "UNDO id=ghost",
        "LEADERBOARD",
        "SCORE id=ghost",
        "EXIT",
    ]
    write_case("18_err_domain_recovery", "error_handling", lines,
               "NOTFOUND, EMPTY and DUP errors never poison later valid commands.")


def case_stress_scale():
    lines = []
    mids = ["s%02d" % index for index in range(1, 9)]
    venues = ("HOME", "AWAY", "NEUTRAL")
    weathers = ("CLEAR", "RAIN", "WIND")
    kinds = ("shot", "pass", "press", "foul")
    for index, mid in enumerate(mids):
        lines.append(init_line(
            mid, "Home" + mid, "Away" + mid,
            venues[index % 3], weathers[index % 3], 100 + index * 7,
        ))
    for step in range(560):
        mid = RNG.choice(mids)
        side = RNG.choice(("home", "away"))
        kind = RNG.choice(kinds)
        lines.append("ACT id=%s side=%s type=%s" % (mid, side, kind))
        if step % 55 == 0:
            lines.append("STATE id=%s" % mid)
        if step % 70 == 0:
            lines.append("SCORE id=%s" % mid)
        if step % 90 == 0:
            lines.append("LEADERBOARD sort=%s limit=3" % RNG.choice(
                ("pts", "goals", "shots", "acc")))
        if step % 120 == 0:
            lines.append("UNDO id=%s count=2" % mid)
    lines += ["LEADERBOARD sort=pts limit=8", "EXIT"]
    write_case("19_stress_scale", "stress", lines,
               "560 seeded actions across eight fixtures plus periodic reporting.")


def case_stress_churn():
    lines = []
    mids = ["c1", "c2", "c3", "c4"]
    for index, mid in enumerate(mids):
        lines.append(init_line(
            mid, "Churn" + mid, "Press" + mid,
            ("HOME", "AWAY", "NEUTRAL")[index % 3], "CLEAR", 700 + index,
        ))
    for cycle in range(160):
        mid = RNG.choice(mids)
        other = "away" if cycle % 2 == 0 else "home"
        lines.append("ACT id=%s side=%s type=%s" % (
            mid, "home", RNG.choice(("shot", "pass", "press", "foul"))))
        lines.append("ACT id=%s side=%s type=pass" % (mid, other))
        if cycle % 2 == 0:
            lines.append("UNDO id=%s count=1" % mid)
        if cycle % 3 == 0:
            lines.append("STATE id=%s" % mid)
        if cycle % 5 == 0:
            lines.append(init_line(mid, "Churn" + mid, "Press" + mid,
                                   "HOME", "CLEAR", 700 + mids.index(mid)))
        if cycle % 7 == 0:
            lines.append("LEADERBOARD sort=shots limit=2")
        if cycle % 11 == 0:
            lines.append("SCORE id=%s" % mid)
    lines += ["UNDO id=c1 count=7", "STATE id=c1", "EXIT"]
    write_case("20_stress_adversarial_churn", "stress", lines,
               "Interleaved act/undo/state/duplicate cycles across four fixtures.")


def main():
    clean_cases()
    case_smoke_basic()
    case_smoke_workflow()
    case_init_validation()
    case_act_types()
    case_weather_venue()
    case_pass_press()
    case_foul_cards()
    case_undo_chain()
    case_leaderboard_sorts()
    case_cross_state()
    case_edge_empty()
    case_edge_thresholds()
    case_edge_extremes()
    case_edge_ties()
    case_cf_early_exits()
    case_cf_loop_continue_break()
    case_err_syntax_args()
    case_err_domain_recovery()
    case_stress_scale()
    case_stress_churn()
    if len(MANIFEST["cases"]) != 20:
        raise RuntimeError("expected 20 cases, got %d" % len(MANIFEST["cases"]))
    manifest_path = os.path.join(BASE, "manifest.json")
    with open(manifest_path, "w", encoding="utf-8") as handle:
        json.dump(MANIFEST, handle, indent=2)
        handle.write("\n")
    print("generated %d cases into %s" % (len(MANIFEST["cases"]), CASES_DIR))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
