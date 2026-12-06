"""Deterministic generator for the 22-case semantic-preservation suite."""
import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
RNG = random.Random(2026)


def write_case(case_id, tag, lines, description):
    path = os.path.join(CASES_DIR, case_id + ".in")
    body = "\n".join(lines) + "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def catalog(players, event, games):
    lines = []
    for pid, name, tier in players:
        lines.append("PLAYER %s %s %d" % (pid, name, tier))
    if event:
        lines.append("EVENT %s %s %d %d %d" % event)
    for gid, title, minp, maxp, minutes, cx in games:
        lines.append("GAME %s %s %d %d %d %d" % (gid, title, minp, maxp, minutes, cx))
    return lines


def case_smoke_basic():
    lines = catalog(
        [("p1", "Ada", 4), ("p2", "Bob", 2), ("p3", "Cy", 5)],
        ("e1", "FridayNight", 20260918, 4, 180),
        [("g1", "Catan", 3, 4, 120, 5), ("g2", "Azul", 2, 4, 45, 3)],
    )
    lines += ["JOIN e1 p1", "JOIN e1 p2 2", "JOIN e1 p3",
              "RECOMMEND e1", "QUERY e1", "STATS", "QUIT"]
    return lines


def case_smoke_workflow():
    lines = catalog(
        [("ana", "Ana", 3), ("ben", "Ben", 4), ("cid", "Cid", 2), ("dot", "Dot", 5)],
        ("gamecon", "GameCon", 20261002, 6, 240),
        [("brass", "Brass", 3, 4, 180, 7), ("sushi", "SushiGo", 2, 5, 30, 2)],
    )
    lines += ["JOIN gamecon ana", "JOIN gamecon ben 1", "JOIN gamecon cid",
              "ASSIGN gamecon brass", "QUERY gamecon", "RECOMMEND gamecon 2",
              "UNDO", "ASSIGN gamecon sushi", "STATS", "UNDO", "UNDO", "STATS", "QUIT"]
    return lines


def case_event_lifecycle():
    lines = [
        "EVENT e1 Alpha 20260101 2 60", "EVENT e1 Beta 20260201 3 90",
        "EVENT e2 Gamma 20260230 1 120", "PLAYER p1 One 1", "PLAYER p2 Two 2",
        "JOIN e1 p1", "JOIN e1 p2 1", "JOIN e1 p1", "JOIN e1 p2",
        "LEAVE e1 p1", "LEAVE e1 p1", "JOIN e1 p1", "QUERY e1",
        "EVENT e3 Delta 20261301 5 60", "EVENT e4 Eps 20260132 5 60",
        "EVENT e5 Zeta 20261231 5 60", "QUERY e5", "QUIT",
    ]
    return lines


def case_game_catalog():
    lines = [
        "PLAYER p1 Solo 3", "EVENT e1 Table 20260404 8 300",
        "GAME g1 Tiny 1 1 10 1", "GAME g2 Huge 8 12 600 10",
        "GAME g3 Bad 5 4 60 5", "GAME g4 Bad2 0 4 60 5",
        "GAME g5 Bad3 2 4 609 5", "GAME g6 Bad4 2 4 60 11",
        "GAME g1 Copy 1 2 30 2", "GAME g7 Long 1 2 400 4",
        "JOIN e1 p1", "ASSIGN e1 g7", "ASSIGN e1 g1", "ASSIGN e1 g2",
        "UNDO", "STATS", "QUIT",
    ]
    return lines


def case_roster_ordering():
    lines = ["EVENT e1 Sort 20260707 10 200"]
    tiers = [3, 5, 3, 1, 5, 2, 4, 3, 1, 5]
    for idx in range(10):
        pid = "p%d" % (19 - idx)
        lines.append("PLAYER %s Name%s %d" % (pid, pid, tiers[idx]))
    for idx in range(10):
        pid = "p%d" % (19 - idx)
        lines.append("JOIN e1 %s %d" % (pid, idx % 3))
    lines += ["QUERY e1", "STATS", "QUIT"]
    return lines


def case_assign_fit():
    lines = catalog(
        [("p1", "A", 2), ("p2", "B", 2), ("p3", "C", 3), ("p4", "D", 4), ("p5", "E", 5)],
        ("e1", "Fit", 20260808, 8, 150),
        [("g1", "Two", 2, 2, 60, 3), ("g2", "Wide", 1, 5, 90, 6),
         ("g3", "Slow", 2, 5, 240, 4), ("g4", "Quad", 4, 4, 150, 8)],
    )
    lines += ["JOIN e1 p1", "JOIN e1 p2", "ASSIGN e1 g1", "ASSIGN e1 g2",
              "UNDO", "JOIN e1 p3", "ASSIGN e1 g2", "UNDO", "UNDO",
              "JOIN e1 p4", "JOIN e1 p5", "ASSIGN e1 g3", "ASSIGN e1 g4",
              "ASSIGN e1 g1", "STATS", "QUERY e1", "QUIT"]
    return lines


def case_recommend_ranking():
    lines = catalog(
        [("p1", "A", 2), ("p2", "B", 2), ("p3", "C", 2), ("p4", "D", 2)],
        ("e1", "Rank", 20260909, 6, 200),
        [("g1", "Mid", 2, 5, 100, 4), ("g2", "Fast", 2, 5, 60, 4),
         ("g3", "Deep", 2, 5, 120, 8), ("g4", "TwinA", 2, 5, 60, 4),
         ("g5", "TwinB", 2, 5, 60, 4), ("g6", "Wide", 4, 6, 80, 3),
         ("g7", "Tiny", 1, 3, 20, 2), ("g8", "Home", 2, 5, 200, 6)],
    )
    lines += ["JOIN e1 p1", "JOIN e1 p2", "JOIN e1 p3", "RECOMMEND e1 5",
              "JOIN e1 p4", "RECOMMEND e1 5", "RECOMMEND e1", "QUIT"]
    return lines


def case_undo_chain():
    lines = ["PLAYER p1 A 3", "PLAYER p2 B 4",
             "EVENT e1 Chain 20260303 3 120",
             "GAME g1 G 2 3 60 5", "JOIN e1 p1", "JOIN e1 p2 2",
             "ASSIGN e1 g1", "QUERY e1", "UNDO", "UNDO", "QUERY e1",
             "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "STATS", "QUIT"]
    return lines


def case_stats_aggregate():
    lines = ["PLAYER p1 A 1", "PLAYER p2 B 5", "PLAYER p3 C 3",
             "EVENT e1 One 20260101 4 60", "EVENT e2 Two 20260102 6 90",
             "EVENT e3 Three 20260103 2 120",
             "JOIN e1 p1", "JOIN e1 p2", "JOIN e2 p3", "JOIN e3 p1",
             "JOIN e3 p2", "JOIN e3 p3", "JOIN e3 p1", "STATS",
             "GAME g1 Q 3 4 50 3", "JOIN e1 p3", "ASSIGN e1 g1",
             "STATS", "LEAVE e3 p2", "STATS", "QUERY e3", "QUIT"]
    return lines


def case_cross_command():
    lines = catalog(
        [("p1", "A", 1), ("p2", "B", 2), ("p3", "C", 5)],
        ("e1", "Cross", 20260505, 4, 180),
        [("g1", "Light", 1, 3, 30, 2), ("g2", "Heavy", 3, 3, 150, 9)],
    )
    lines += ["JOIN e1 p1", "RECOMMEND e1 2", "JOIN e1 p2", "RECOMMEND e1 2",
              "JOIN e1 p3", "RECOMMEND e1 2", "ASSIGN e1 g2", "QUERY e1",
              "LEAVE e1 p2", "RECOMMEND e1 2", "UNDO", "RECOMMEND e1 2",
              "UNDO", "UNDO", "STATS", "QUIT"]
    return lines


def case_empty():
    return ["", "   ", "\t", ""]


def case_thresholds():
    lines = [
        "EVENT lo 20000101 1 30", "EVENT hi 21001231 500 1440",
        "EVENT bad1 19991231 5 60", "EVENT bad2 21010101 5 60",
        "EVENT bad3 20260001 5 60", "EVENT bad4 20260100 5 60",
        "EVENT bad5 20260132 5 60",
        "PLAYER p1 Edge 1", "PLAYER p2 Edge 5", "PLAYER p3 Edge 6",
        "PLAYER p4 Edge 0", "EVENT e1 Cap 20260606 2 60",
        "JOIN e1 p1 0", "JOIN e1 p2 2", "JOIN e1 p3 3",
        "JOIN e1 p4 -1", "JOIN e1 p1 1",
        "GAME g1 Min 1 1 10 1", "GAME g2 Max 8 12 600 10",
        "GAME g3 Bad 1 13 60 5", "GAME g4 Bad 1 2 9 5", "GAME g5 Bad 1 2 60 0",
        "GAME g6 Eq 1 2 60 5", "JOIN e1 p4", "JOIN e1 p3", "JOIN e1 p3",
        "ASSIGN e1 g1", "ASSIGN e1 g2", "ASSIGN e1 g6", "QUERY e1", "STATS", "QUIT",
    ]
    return lines


def case_zero_neg_extremes():
    lines = [
        "EVENT e0 Zero 20260101 -5 60", "EVENT e1 Zero 20260101 5 -60",
        "PLAYER p1 Zero 0", "PLAYER p2 Zero -3", "PLAYER p3 Zero +2",
        "GAME g0 Neg 0 4 60 5", "GAME g1 Neg -1 4 60 5", "GAME g2 Neg 1 4 -60 5",
        "GAME g3 Neg 1 4 60 -1", "GAME g4 Plus 1 4 +60 +5",
        "EVENT e2 Plus 20260101 +3 +90", "JOIN e2 p3 +1",
        "JOIN e2 p1 -0", "RECOMMEND e2 0", "RECOMMEND e2 -1", "RECOMMEND e2 +2",
        "QUERY e2", "STATS", "QUIT",
    ]
    return lines


def case_single_and_ties():
    lines = [
        "PLAYER p1 Solo 3", "EVENT e1 Alone 20260202 1 120",
        "GAME a1 Tie 1 1 60 5", "GAME a2 Tie 1 1 60 5", "GAME a3 Tie 1 1 60 5",
        "GAME b1 Longer 1 1 90 5", "GAME c1 Longer 1 1 90 5",
        "RECOMMEND e1 4", "JOIN e1 p1", "RECOMMEND e1 5", "QUERY e1",
        "ASSIGN e1 a2", "RECOMMEND e1 2", "QUERY e1", "STATS", "QUIT",
    ]
    return lines


def case_early_exits():
    lines = [
        "QUERY ghost", "RECOMMEND ghost", "ASSIGN ghost gh",
        "LEAVE ghost p1", "UNDO",
        "PLAYER p1 A 2", "PLAYER p1 B 3", "EVENT e1 Early 20260101 2 60",
        "EVENT e1 Late 20260202 2 60", "GAME g1 G 1 2 30 2",
        "JOIN e1 p1", "JOIN e1 p1 2", "JOIN nope p1", "JOIN e1 nope",
        "JOIN e1 p1 4", "ASSIGN e1 nope", "QUERY e1", "STATS", "QUIT",
    ]
    return lines


def case_loop_continue_break():
    lines = ["EVENT e1 Busy 20260101 12 240", "GAME g1 One 3 6 100 5"]
    for idx in range(1, 13):
        pid = "p%02d" % idx
        lines.append("PLAYER %s N%s %d" % (pid, idx, 1 + idx % 5))
    for idx in range(1, 13):
        pid = "p%02d" % idx
        if idx % 3 == 0:
            lines.append("JOIN e1 %s" % pid)
        else:
            lines.append("JOIN e1 %s %d" % (pid, idx % 3))
    lines += ["JOIN e1 p03", "RECOMMEND e1 10", "QUERY e1", "ASSIGN e1 g1",
              "JOIN e1 p12", "STATS", "UNDO", "UNDO", "QUERY e1", "QUIT"]
    return lines


def case_err_syntax_args():
    lines = [
        "EVENT", "EVENT e1", "EVENT e1 T 20260101 2", "EVENT e1 T 20260101 2 60 extra",
        "PLAYER p1", "PLAYER p1 Name", "PLAYER p1 Name x", "GAME g1 G 1 2 60",
        "GAME g1 G 1 2 60 5 extra", "JOIN", "JOIN e1", "JOIN e1 p1 0 extra",
        "LEAVE", "ASSIGN e1", "RECOMMEND", "QUERY", "UNDO now", "STATS all",
        "EVENT e1 T 20260101 2 60", "EVENT e1 U 20260101 2 60",
        "PLAYER p1 Name 3", "PLAYER p1 Name 3",
        "GAME g1 G 1 2 60 5", "GAME g1 G 1 2 60 5",
        "JOIN e1 p1", "QUERY e1", "QUIT now", "QUIT",
    ]
    return lines


def case_domain_recovery():
    lines = [
        "JOIN ghost p1", "ASSIGN ghost g1", "RECOMMEND ghost",
        "PLAYER p1 Rec 3", "PLAYER p2 Rec 4",
        "EVENT e1 Recover 20260101 3 120",
        "GAME g1 Fit 2 3 90 4", "GAME g2 NoFit 1 1 30 1",
        "JOIN e1 p1", "ASSIGN e1 g2", "JOIN e1 p2",
        "ASSIGN e1 g1", "ASSIGN e1 g1", "QUERY e1", "STATS",
        "UNDO", "QUERY e1", "ASSIGN e1 g1", "RECOMMEND e1 2",
        "LEAVE e1 p2", "RECOMMEND e1 2", "QUERY e1", "STATS", "QUIT",
    ]
    return lines


def case_stress_scale():
    lines = []
    for idx in range(40):
        lines.append("PLAYER pl%02d P%02d %d" % (idx, idx, 1 + idx % 5))
    for idx in range(24):
        lines.append("EVENT ev%02d Ev%02d %d %d %d" % (
            idx, idx, 20260101 + idx % 28, 6 + idx % 11, 60 + (idx % 7) * 30))
    for idx in range(30):
        minp = 1 + idx % 4
        maxp = minp + idx % 5
        lines.append("GAME gm%02d Gm%02d %d %d %d %d" % (
            idx, idx, minp, maxp, 30 + (idx % 6) * 30, 1 + idx % 10))
    for tick in range(560):
        kind = RNG.randrange(10)
        ev = "ev%02d" % RNG.randrange(24)
        pl = "pl%02d" % RNG.randrange(40)
        gm = "gm%02d" % RNG.randrange(30)
        if kind < 4:
            lines.append("JOIN %s %s %d" % (ev, pl, RNG.randrange(3)))
        elif kind == 4:
            lines.append("LEAVE %s %s" % (ev, pl))
        elif kind == 5:
            lines.append("QUERY %s" % ev)
        elif kind == 6:
            lines.append("RECOMMEND %s %d" % (ev, 1 + RNG.randrange(5)))
        elif kind == 7:
            lines.append("ASSIGN %s %s" % (ev, gm))
        elif kind == 8:
            lines.append("UNDO")
        elif kind == 9:
            lines.append("STATS")
        else:
            lines.append("EVENT ev%02d Dup %d 3 60" % (RNG.randrange(24), 20260202))
    lines.append("QUIT")
    return lines


def case_stress_churn():
    lines = []
    for idx in range(14):
        lines.append("PLAYER ch%02d C%02d %d" % (idx, idx, 1 + idx % 5))
        lines.append("EVENT ce%02d Ce%02d 202603%02d %d %d" % (
            idx, idx, 1 + idx, 3 + idx % 6, 60 + idx * 15))
        lines.append("GAME cg%02d Cg%02d %d %d %d %d" % (
            idx, idx, 1 + idx % 3, 4 + idx % 5, 30 + idx * 10, 1 + idx % 10))
    for tick in range(470):
        kind = RNG.randrange(12)
        ev = "ce%02d" % RNG.randrange(14)
        pl = "ch%02d" % RNG.randrange(14)
        if kind < 5:
            lines.append("JOIN %s %s %d" % (ev, pl, RNG.randrange(3)))
        elif kind == 5:
            lines.append("LEAVE %s %s" % (ev, pl))
        elif kind == 6:
            lines.append("UNDO")
        elif kind == 7:
            lines.append("UNDO")
        elif kind == 8:
            lines.append("QUERY %s" % ev)
        elif kind == 9:
            lines.append("RECOMMEND %s %d" % (ev, 1 + RNG.randrange(4)))
        elif kind == 10:
            lines.append("ASSIGN %s cg%02d" % (ev, RNG.randrange(14)))
        else:
            lines.append("STATS")
    lines += ["QUERY ce00", "RECOMMEND ce03 5", "STATS", "UNDO", "STATS", "QUIT"]
    return lines


def case_capacity_full():
    lines = ["EVENT e1 Tight 20260404 2 60", "GAME g1 Fit 2 2 60 3"]
    for idx in range(4):
        lines.append("PLAYER f%d F%d %d" % (idx, idx, 1 + idx))
    lines += ["JOIN e1 f0", "JOIN e1 f1", "JOIN e1 f2", "QUERY e1",
              "LEAVE e1 f0", "JOIN e1 f2", "JOIN e1 f2", "QUERY e1",
              "ASSIGN e1 g1", "UNDO", "UNDO", "QUERY e1", "QUIT"]
    return lines


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = [
        ("01_smoke_basic", "smoke", case_smoke_basic, "basic catalog, roster and recommendation"),
        ("02_smoke_workflow", "smoke", case_smoke_workflow, "end-to-end event workflow with undo"),
        ("03_func_event_lifecycle", "functional", case_event_lifecycle, "event create/join/leave/capacity path"),
        ("04_func_game_catalog", "functional", case_game_catalog, "game library validation and fit"),
        ("05_func_roster_ordering", "functional", case_roster_ordering, "tier desc then pid asc ordering"),
        ("06_func_assign_fit", "functional", case_assign_fit, "assignment fit and duration guards"),
        ("07_func_recommend_ranking", "functional", case_recommend_ranking, "score ordering and tie-breaks"),
        ("08_func_undo_chain", "functional", case_undo_chain, "deep undo chain restoring state"),
        ("09_func_stats_aggregate", "functional", case_stats_aggregate, "aggregate counters and mean"),
        ("10_func_cross_command", "functional", case_cross_command, "roster changes feed back into ranking"),
        ("11_edge_empty", "boundary", case_empty, "empty and whitespace-only input"),
        ("12_edge_thresholds", "boundary", case_thresholds, "exact inclusive boundaries"),
        ("13_edge_zero_neg_extremes", "boundary", case_zero_neg_extremes, "zero and negative arguments"),
        ("14_edge_single_and_ties", "boundary", case_single_and_ties, "single player and identical games"),
        ("15_cf_early_exits", "control_flow", case_early_exits, "guard clauses and duplicate exits"),
        ("16_cf_loop_continue_break", "control_flow", case_loop_continue_break, "repeated joins and skip paths"),
        ("17_err_syntax_args", "error_handling", case_err_syntax_args, "malformed arity and tokens"),
        ("18_err_domain_recovery", "error_handling", case_domain_recovery, "domain errors then recovery"),
        ("19_stress_scale", "stress", case_stress_scale, "deterministic 650+ command scale run"),
        ("20_stress_adversarial_churn", "stress", case_stress_churn, "interleaved churn and undo"),
        ("21_func_capacity_full", "functional", case_capacity_full, "capacity full and reopen slots"),
        ("22_boundary_rank_duration", "boundary", case_recommend_duration, "duration-weighted ranking edges"),
    ]
    manifest = {
        "schema_version": "2.0",
        "task_id": "p092_board_game_event_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, builder, description in cases:
        manifest["cases"].append(write_case(case_id, tag, builder(), description))
    target = os.path.join(BASE, "manifest.json")
    with open(target, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(manifest["cases"]))


def case_recommend_duration():
    lines = catalog(
        [("p1", "A", 5), ("p2", "B", 5), ("p3", "C", 1)],
        ("e1", "Dur", 20261111, 5, 300),
        [("g1", "Quick", 2, 4, 30, 2), ("g2", "Quarter", 2, 4, 75, 2),
         ("g3", "Half", 2, 4, 150, 2), ("g4", "Full", 2, 4, 300, 2),
         ("g5", "Over", 2, 4, 301, 2), ("g6", "Edge", 2, 4, 300, 2)],
    )
    lines += ["JOIN e1 p1", "JOIN e1 p2", "RECOMMEND e1 5",
              "JOIN e1 p3", "RECOMMEND e1 5", "QUERY e1", "STATS", "QUIT"]
    return lines


if __name__ == "__main__":
    main()
