"""Deterministic generator for the SocialSkill semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
SKILLS = ["COMM", "EMPATHY", "LISTEN", "CONFLICT"]


def fmt(lines):
    if len(lines) == 0:
        return ""
    return "\n".join(lines) + "\n"


def stress_scale(rng):
    lines = []
    for i in range(20):
        lines.append("USER u%d %d" % (i, rng.randint(1, 10)))
    for i in range(30):
        lines.append("EXERCISE x%d %s %d" % (i, SKILLS[i % 4], rng.randint(1, 5)))
    for i in range(0, 20, 4):
        lines.append("GOAL u%d %d" % (i, rng.choice([0, 60, 120, 240, 100000])))
    query_count = 0
    for step in range(560):
        uid = "u%d" % rng.randrange(20)
        eid = "x%d" % rng.randrange(30)
        lines.append("LOG %s %s %d" % (uid, eid, rng.randint(0, 100)))
        if step % 37 == 36:
            lines.append("QUERY STATS")
            query_count += 1
        if step % 43 == 42:
            lines.append("QUERY SKILL %s" % SKILLS[step % 4])
        if step % 51 == 50:
            lines.append("QUERY USER %s" % uid)
        if step % 61 == 60:
            lines.append("RANK %s %d" % (SKILLS[step % 4], rng.randint(1, 10)))
        if step % 71 == 70:
            lines.append("UNDO")
    lines.append("QUIT")
    return lines, query_count


def adversarial_churn(rng):
    lines = []
    users = []
    for i in range(8):
        uid = "c%d" % i
        users.append(uid)
        lines.append("USER %s %d" % (uid, rng.randint(1, 10)))
    for i in range(8):
        lines.append("EXERCISE k%d %s %d" % (i, SKILLS[i % 4], rng.randint(1, 5)))
    for step in range(220):
        uid = users[rng.randrange(len(users))]
        action = rng.randrange(100)
        if action < 46:
            eid = "k%d" % rng.randrange(8)
            lines.append("LOG %s %s %d" % (uid, eid, rng.randint(0, 100)))
        elif action < 60:
            lines.append("UNDO")
        elif action < 70:
            lines.append("QUERY USER %s" % uid)
        elif action < 78:
            lines.append("QUERY SKILL %s" % SKILLS[step % 4])
        elif action < 86:
            lines.append("RANK %s %d" % (SKILLS[step % 4], rng.randint(1, 6)))
        elif action < 92:
            lines.append("GOAL %s %d" % (uid, rng.choice([0, 25, 90, 180])))
        elif action < 96:
            lines.append("QUERY STATS")
        else:
            lines.append("LOG %s k%d %d" % (uid, rng.randrange(8), rng.randint(-5, 105)))
    lines.append("QUIT")
    return lines


def static_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke",
                  "create a learner, log one attempt and inspect progress",
                  ["USER alice 3", "EXERCISE e1 COMM 2", "LOG alice e1 80",
                   "QUERY USER alice", "QUERY STATS", "QUIT"]))
    cases.append(("02_smoke_workflow", "smoke",
                  "two learners, goal, attempts, skill report and ranking",
                  ["USER alice 3", "USER bob 4", "EXERCISE listen1 LISTEN 4",
                   "EXERCISE emp1 EMPATHY 2", "GOAL alice 40",
                   "LOG alice listen1 88", "LOG alice emp1 55",
                   "LOG bob listen1 70", "QUERY USER alice",
                   "QUERY SKILL LISTEN", "RANK LISTEN 2", "QUIT"]))
    cases.append(("03_func_user_exercise_crud", "functional",
                  "create, duplicate and re-query users and exercises",
                  ["USER zoe 1", "USER zoe 1", "USER yan 10", "EXERCISE ex1 COMM 1",
                   "EXERCISE ex1 COMM 1", "EXERCISE ex2 LISTEN 5",
                   "QUERY USER zoe", "QUERY USER yan", "QUERY SKILL COMM",
                   "QUERY SKILL LISTEN", "QUIT"]))
    cases.append(("04_func_log_award_tiers", "functional",
                  "award formula across every score tier and difficulty",
                  ["USER a 2", "EXERCISE d1 COMM 1", "EXERCISE d5 LISTEN 5",
                   "LOG a d1 0", "LOG a d1 49", "LOG a d1 50", "LOG a d1 89",
                   "LOG a d1 90", "LOG a d1 100", "LOG a d5 49",
                   "LOG a d5 90", "QUERY USER a", "QUERY SKILL COMM",
                   "QUERY SKILL LISTEN", "QUIT"]))
    cases.append(("05_func_goal_and_progress", "functional",
                  "goal clearing, goal met transition and undo of goal state",
                  ["USER mia 6", "EXERCISE e1 EMPATHY 3", "GOAL mia 100",
                   "LOG mia e1 95", "QUERY USER mia", "GOAL mia 0",
                   "QUERY USER mia", "GOAL mia 20", "LOG mia e1 40",
                   "QUERY USER mia", "UNDO", "UNDO", "QUERY USER mia", "QUIT"]))
    cases.append(("06_func_skill_and_stats", "functional",
                  "per-skill aggregates and global stats after mixed activity",
                  ["USER p1 3", "USER p2 4", "EXERCISE a1 COMM 2",
                   "EXERCISE a2 COMM 4", "EXERCISE a3 CONFLICT 1",
                   "LOG p1 a1 70", "LOG p1 a2 90", "LOG p2 a2 55",
                   "LOG p2 a3 100", "QUERY SKILL COMM", "QUERY SKILL CONFLICT",
                   "QUERY SKILL EMPATHY", "QUERY STATS", "QUIT"]))
    cases.append(("07_func_rank_tiebreak", "functional",
                  "points then attempts then uid ordering with equal points",
                  ["USER ub 1", "USER uc 2", "USER ua 3",
                   "EXERCISE ea COMM 2", "EXERCISE eb COMM 1",
                   "LOG ua eb 100", "LOG ua ea 50", "LOG ub ea 100",
                   "LOG uc ea 100", "RANK COMM 3", "QUIT"]))
    cases.append(("08_func_undo_chain", "functional",
                  "long undo chain across all four mutation kinds",
                  ["USER r1 2", "EXERCISE q1 LISTEN 2", "GOAL r1 55",
                   "LOG r1 q1 91", "LOG r1 q1 33", "UNDO", "UNDO", "UNDO",
                   "UNDO", "QUERY USER r1", "QUERY STATS", "UNDO", "QUERY STATS",
                   "UNDO", "QUERY STATS", "QUIT"]))
    cases.append(("09_func_cross_command_state", "functional",
                  "goal, attempts, skill totals and rank stay consistent",
                  ["USER s1 5", "USER s2 5", "EXERCISE t1 EMPATHY 4",
                   "EXERCISE t2 EMPATHY 5", "GOAL s1 150", "LOG s2 t2 100",
                   "LOG s1 t1 100", "LOG s1 t2 88", "QUERY USER s1",
                   "QUERY SKILL EMPATHY", "RANK EMPATHY 2", "QUERY STATS",
                   "UNDO", "QUERY SKILL EMPATHY", "RANK EMPATHY 2", "QUIT"]))
    cases.append(("10_func_rank_limit", "functional",
                  "top-k truncation and ordering for five learners",
                  ["USER v1 1", "USER v2 2", "USER v3 3", "USER v4 4",
                   "USER v5 5", "EXERCISE w1 COMM 3",
                   "LOG v5 w1 100", "LOG v1 w1 100", "LOG v3 w1 90",
                   "LOG v2 w1 60", "LOG v4 w1 20", "RANK COMM 2",
                   "RANK COMM 100", "RANK COMM 1", "QUIT"]))
    cases.append(("11_edge_empty", "boundary",
                  "empty and whitespace-only input produces no output",
                  ["", "   ", "\t", ""]))
    cases.append(("12_edge_thresholds", "boundary",
                  "exact inclusive/exclusive boundaries for every range",
                  ["USER t 1", "USER t2 10", "USER t3 11", "EXERCISE e1 COMM 1",
                   "EXERCISE e2 COMM 5", "EXERCISE e3 COMM 6",
                   "LOG t e1 49", "LOG t e1 50", "LOG t e2 89",
                   "LOG t e2 90", "GOAL t 100000", "GOAL t 100001",
                   "RANK COMM 1", "RANK COMM 0", "RANK COMM 101",
                   "QUERY USER t", "QUIT"]))
    cases.append(("13_edge_zero_neg_extremes", "boundary",
                  "zero, negative and oversized numeric arguments",
                  ["USER a 0", "USER b -1", "USER c 999999999999",
                   "EXERCISE e1 COMM 0", "EXERCISE e2 COMM -3",
                   "USER ok 2", "EXERCISE ok1 COMM 1", "LOG ok ok1 0",
                   "LOG ok ok1 -7", "LOG ok ok1 101", "GOAL ok -1",
                   "GOAL ok 100000", "LOG ok ok1 0", "QUERY USER ok",
                   "QUERY STATS", "QUIT"]))
    cases.append(("14_edge_single_and_ties", "boundary",
                  "single learner single attempt plus identical-score ties",
                  ["USER solo 7", "EXERCISE one LISTEN 1", "LOG solo one 100",
                   "QUERY USER solo", "RANK LISTEN 1",
                   "USER b1 2", "USER b2 2", "LOG b1 one 100",
                   "LOG b2 one 100", "RANK LISTEN 3", "QUIT"]))
    cases.append(("15_cf_early_exits", "control_flow",
                  "early-return guards short-circuit before later validation",
                  ["USER", "LOG", "EXERCISE", "GOAL", "RANK", "QUERY",
                   "USER g1 2", "LOG g1 nope 100", "LOG ghost missing 100",
                   "EXERCISE x1 COMM 2", "LOG g1 x1 notanumber",
                   "LOG g1 x1 100", "QUIT", "USER after 1", "LOG after x1 50"]))
    cases.append(("16_cf_loop_continue_break", "control_flow",
                  "blank-line skipping, alternating guards and repeated undos",
                  ["", "USER h1 2", "  ", "EXERCISE hx LISTEN 2",
                   "LOG h1 hx 10", "", "LOG h1 hx 100", "LOG h1 hx bad",
                   "LOG h1 hx 40", "QUERY USER h1", "UNDO", "UNDO",
                   "RANK LISTEN 5", "UNDO", "QUERY USER h1", "QUERY STATS",
                   "UNDO", "UNDO", "QUERY STATS", "QUIT"]))
    cases.append(("17_err_syntax_args", "error_handling",
                  "arity, type and unknown-command syntax failures",
                  ["USER a", "USER a 1 extra", "EXERCISE e1 COMM",
                   "EXERCISE e1 COMM 2 extra", "LOG a e1", "LOG a e1 50 extra",
                   "GOAL a", "QUERY NOPE", "QUERY STATS extra", "RANK COMM",
                   "RANK COMM 1 extra", "BOGUS x y", "help", "QUIT"]))
    cases.append(("18_err_domain_recovery", "error_handling",
                  "domain failures followed by successful recovery commands",
                  ["USER bad!id 2", "USER good 2", "USER good 2",
                   "EXERCISE e1 comm 2", "EXERCISE e1 COMM 2",
                   "EXERCISE e2 EMPATHY 2", "LOG nope e2 50",
                   "LOG good nope 50", "LOG good e2 200", "LOG good e2 70",
                   "GOAL ghost 50", "GOAL good 50", "QUERY USER good",
                   "QUERY SKILL COMM", "RANK EMPATHY 2", "UNDO", "QUERY USER good",
                   "QUIT"]))
    cases.append(("21_func_query_user_matrix", "functional",
                  "progress matrix over three learners with uneven activity",
                  ["USER m1 1", "USER m2 4", "USER m3 9",
                   "EXERCISE q1 COMM 2", "EXERCISE q2 LISTEN 3",
                   "EXERCISE q3 CONFLICT 4", "LOG m1 q1 100", "LOG m1 q2 60",
                   "LOG m2 q2 85", "LOG m2 q3 95", "LOG m3 q1 20",
                   "GOAL m1 40", "GOAL m2 200", "GOAL m3 5",
                   "QUERY USER m1", "QUERY USER m2", "QUERY USER m3",
                   "QUERY SKILL COMM", "QUERY SKILL CONFLICT",
                   "QUERY STATS", "QUIT"]))
    cases.append(("22_edge_id_bounds", "boundary",
                  "identifier length, character set and case sensitivity",
                  ["USER abcdefghijklmnop 3", "USER abcdefghijklmnopq 3",
                   "USER ok_id-1 3", "USER bad/id 3", "USER 3 3",
                   "EXERCISE ABCDEFGHIJKLMNOP COMM 2",
                   "EXERCISE ex! COMM 2", "EXERCISE ex1 comm 2",
                   "EXERCISE ex2 Comm 2", "EXERCISE ex3 EMPATHY 2",
                   "LOG abcdefghijklmnop ABCDEFGHIJKLMNOP 50",
                   "LOG ok_id-1 ex3 50", "QUERY USER abcdefghijklmnop",
                   "QUERY USER ok_id-1", "QUIT"]))
    return cases


def main():
    rng = random.Random(2026)
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for cid, tag, desc, lines in static_cases():
        path = os.path.join(CASES_DIR, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(fmt(lines))
        entries.append({"id": cid, "tag": tag, "description": desc})
    scale, _ = stress_scale(rng)
    churn = adversarial_churn(rng)
    for cid, tag, desc, lines in [
            ("19_stress_scale", "stress",
             "645 mixed commands over 20 learners and 30 exercises", scale),
            ("20_stress_adversarial_churn", "stress",
             "240 interleaved mutations, undos and queries", churn)]:
        with open(os.path.join(CASES_DIR, cid + ".in"), "w", encoding="utf-8") as handle:
            handle.write(fmt(lines))
        entries.append({"id": cid, "tag": tag, "description": desc})
    cases = []
    for entry in entries:
        cases.append({
            "id": entry["id"],
            "tag": entry["tag"],
            "in_file": "cases/" + entry["id"] + ".in",
            "out_file": "cases/" + entry["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": entry["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p496_socialskill",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
