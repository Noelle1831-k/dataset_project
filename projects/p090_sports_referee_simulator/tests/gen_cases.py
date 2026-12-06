"""Generate deterministic semantic-preservation cases and manifest."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")

cases = []


def add(cid, tag, desc, lines):
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


add("01_smoke_basic", "smoke", "init, one score, state and stats",
    ["INIT SOCCER Reds Blues", "SCORE Reds alice 1", "STATE", "STATS", "QUIT"])
add("02_smoke_workflow", "smoke", "basket workflow with foul, team view and stats",
    ["INIT BASKET Hawks Nets", "SCORE Hawks h1 3", "SCORE Nets n1 2",
     "FOUL Nets n1 1", "FOUL Hawks h2 2", "TEAM Hawks", "STATS", "QUIT"])
add("03_func_soccer_scoring", "functional", "soccer accepts only one point per play",
    ["INIT SOCCER City United", "SCORE City c1 2", "SCORE City c1 1",
     "SCORE United u1 1", "STATE", "STATS", "QUIT"])
add("04_func_basket_scoring", "functional", "basket one to three point plays and rank",
    ["INIT BASKET Bulls Heat", "SCORE Bulls b1 1", "SCORE Bulls b2 2",
     "SCORE Bulls b3 3", "SCORE Bulls b1 3", "SCORE Heat m1 4", "RANK 4",
     "STATS", "QUIT"])
add("05_func_hockey_penalties", "functional", "hockey penalty table 2/4/6 and ejection",
    ["INIT HOCKEY Leafs Bruins", "FOUL Bruins br1 1", "FOUL Bruins br2 2",
     "FOUL Bruins br3 3", "STATE", "TEAM Bruins", "QUIT"])
add("06_func_foul_escalation", "functional", "second yellow becomes red and undo restores",
    ["INIT SOCCER Rovers Athletic", "FOUL Rovers r1 2", "STATE",
     "FOUL Rovers r1 2", "FOUL Rovers r2 3", "SCORE Rovers r1 1",
     "UNDO", "UNDO", "STATE", "SCORE Rovers r1 1", "QUIT"])
add("07_func_undo_rollback", "functional", "undo beyond the start then continue",
    ["INIT SOCCER Alpha Beta", "SCORE Alpha a1 1", "FOUL Beta b1 3",
     "STATE", "UNDO", "UNDO", "UNDO", "STATE", "SCORE Alpha a2 1",
     "RANK 2", "QUIT"])
add("08_func_team_query", "functional", "team roster filtering and name ordering",
    ["INIT HOCKEY North South", "SCORE South zed 2", "SCORE North amy 1",
     "SCORE South bob 3", "FOUL North amy 2", "TEAM South", "TEAM North",
     "TEAM West", "QUIT"])
add("09_func_ranking_ties", "functional", "points then fouls then name tie-breaking",
    ["INIT BASKET T1 T2", "SCORE T1 aa 2", "SCORE T1 bb 2", "SCORE T2 cc 2",
     "FOUL T2 cc 1", "SCORE T1 dd 2", "FOUL T1 dd 1", "RANK 2",
     "RANK 32", "RANK 0", "QUIT"])
add("10_func_stats_aggregates", "functional", "integer mean, lower median and foul basis points",
    ["INIT BASKET Squad Rivals", "SCORE Squad s1 3", "SCORE Squad s2 1",
     "SCORE Rivals r1 2", "SCORE Rivals r2 1", "FOUL Rivals r1 2",
     "FOUL Squad s1 1", "STATS", "UNDO", "STATS", "QUIT"])
add("11_edge_empty", "boundary", "empty and whitespace-only input produces no output",
    ["   ", "\t", "", "QUIT"])
add("12_edge_thresholds", "boundary", "exact range boundaries for points, severity and rank",
    ["INIT SOCCER Edge Edge2", "SCORE Edge e1 0", "SCORE Edge e1 1",
     "SCORE Edge e1 2", "FOUL Edge2 x1 1", "FOUL Edge2 x2 2",
     "FOUL Edge2 x3 3", "FOUL Edge2 x4 4", "FOUL Edge2 x5 0",
     "FOUL Edge2 x6 3", "RANK 1", "RANK 32", "RANK 33", "STATE", "QUIT"])
add("13_edge_zero_neg_extremes", "boundary", "signed text, leading zeros and huge integers",
    ["INIT HOCKEY A B", "SCORE A p1 001", "SCORE A p1 +1", "SCORE A p1 -1",
     "SCORE A p1 999999999999999999999", "FOUL B q1 01", "FOUL B q1 003",
     "FOUL B q1 0x1", "STATE", "UNDO", "STATS", "QUIT"])
add("14_edge_single_and_ties", "boundary", "single player team and four-way scoring tie",
    ["INIT SOCCER Solo Pair", "SCORE Solo only 1", "SCORE Pair q1 1",
     "SCORE Pair q2 1", "SCORE Pair q3 1", "RANK 5", "TEAM Pair",
     "STATS", "UNDO", "RANK 5", "QUIT"])
add("15_cf_early_exits", "control_flow", "no-init guards, reinit guard, duplicate and bad names",
    ["SCORE A a 1", "STATE", "INIT SOCCER T1 T2", "INIT BASKET T1 T2",
     "INIT CRICKET T1 T2", "INIT SOCCER T1 T1", "INIT SOCCER bad-name! T2",
     "INIT SOCCER T1 T2", "STATE", "QUIT", "STATE"])
add("16_cf_loop_continue_break", "control_flow", "blank lines, invalid branches, quit break",
    ["", "INIT BASKET Alpha Beta", "SCORE Alpha a1 2", "FOUL Beta b1 1",
     "   ", "SCORE Beta b1 3", "UNDO", "FOUL Beta b1 2", "SCORE Alpha a2 1",
     "STATE", "SCORE Alpha a2 9", "FOUL Alpha a2 3", "SCORE Alpha a2 1",
     "TEAM Alpha", "QUIT", "SCORE Alpha a3 1"])
add("17_err_syntax_args", "error_handling", "unknown command and wrong arities then recovery",
    ["FOO", "INIT", "INIT SOCCER OnlyTeam", "INIT SOCCER A B extra",
     "SCORE A", "SCORE A x", "SCORE A x y z", "FOUL A x", "FOUL A x 2 extra",
     "RANK 1 2", "STATE extra", "STATS extra", "TEAM", "UNDO extra", "QUIT"])
add("18_err_domain_recovery", "error_handling", "bad team, player, points, severity then valid play",
    ["INIT BASKET Home Away", "SCORE Other x 1", "SCORE Home bad*name 1",
     "SCORE Home h1 9", "SCORE Home h1 2", "FOUL Other h1 2",
     "FOUL Away h1 2", "FOUL Home h1 9", "FOUL Away a1 2",
     "SCORE Home h1 3", "STATE", "TEAM Home", "QUIT"])


def stress_scale():
    rng = random.Random(2026)
    lines = ["INIT HOCKEY RedWing BlueJacket"]
    teams = ["RedWing", "BlueJacket"]
    players = ["p%02d" % i for i in range(8)]
    for i in range(597):
        team = teams[i % 2]
        player = players[(i * 3) % 8]
        slot = i % 11
        if slot == 0:
            lines.append("TEAM " + team)
        elif slot == 1:
            lines.append("STATS")
        elif slot == 2:
            lines.append("RANK 6")
        elif slot == 3:
            lines.append("STATE")
        elif slot % 2 == 0:
            lines.append("SCORE %s %s %d" % (team, player, 1 + (i % 3)))
        else:
            lines.append("FOUL %s %s %d" % (team, player, 1 + (i % 2)))
    lines.append("QUIT")
    return lines


def stress_churn():
    rng = random.Random(2026)
    lines = ["INIT BASKET Comets Meteors"]
    teams = ["Comets", "Meteors"]
    players = ["q%d" % i for i in range(10)]
    for _ in range(519):
        team = teams[rng.randrange(2)]
        player = players[rng.randrange(10)]
        op = rng.randrange(9)
        if op == 0:
            lines.append("SCORE %s %s %d" % (team, player, 1 + rng.randrange(3)))
        elif op == 1:
            lines.append("FOUL %s %s %d" % (team, player, 1 + rng.randrange(3)))
        elif op == 2:
            lines.append("UNDO")
        elif op == 3:
            lines.append("STATE")
        elif op == 4:
            lines.append("RANK %d" % (1 + rng.randrange(6)))
        elif op == 5:
            lines.append("TEAM " + team)
        elif op == 6:
            lines.append("STATS")
        elif op == 7:
            lines.append("")
        else:
            lines.append("SCORE %s ghost 1" % team)
    lines.append("QUIT")
    return lines


add("19_stress_scale", "stress", "599-command continuous match with periodic queries",
    stress_scale())
add("20_stress_adversarial_churn", "stress", "521 interleaved score foul undo query churn",
    stress_churn())

manifest = {
    "schema_version": "2.0",
    "task_id": "p090_sports_referee_simulator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}

os.makedirs(CASES, exist_ok=True)
with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated", len(cases), "cases")
