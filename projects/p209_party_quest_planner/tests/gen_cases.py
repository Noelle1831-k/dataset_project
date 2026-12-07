"""Deterministic semantic-preservation case generator (seed 2026)."""

import json
import os
import random

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE_DIR, "cases")
ROLES = ["TANK", "HEAL", "DPS", "SCOUT"]
TAGS = ["fire", "ice", "air", "water", "shadow"]


def stress_scale():
    rng = random.Random(2026)
    lines = ["INIT"]
    for i in range(1, 41):
        lines.append(
            "MEMBER %d Hero%d %s %d"
            % (i, i, rng.choice(ROLES), rng.randint(1, 1000))
        )
    qids = []
    for i in range(30):
        qid = 100 + i
        qids.append(qid)
        lines.append(
            "QUEST %d Quest%d %d %d %s"
            % (qid, qid, rng.randint(1, 100), rng.randint(10, 300), rng.choice(TAGS))
        )
    free = list(range(1, 41))
    for qid in qids:
        for _ in range(rng.randint(1, 4)):
            if not free:
                break
            mid = free.pop(rng.randrange(len(free)))
            lines.append("ASSIGN %d %d" % (qid, mid))
    for _ in range(520):
        kind = rng.randrange(10)
        if kind < 3:
            lines.append("TICK %d" % rng.randint(1, 3))
        elif kind < 5:
            lines.append("EVAL %d" % rng.choice(qids))
        elif kind < 6:
            lines.append("ASSIGN %d %d" % (rng.choice(qids), rng.randint(1, 40)))
        elif kind < 7:
            lines.append("LIST QUESTS %s" % rng.choice(TAGS))
        elif kind < 8:
            lines.append("LIST MEMBERS %s" % rng.choice(ROLES))
        elif kind < 9:
            lines.append("RANK %d" % rng.randint(1, 10))
        else:
            lines.append(rng.choice(["STATS", "UNDO"]))
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def stress_churn():
    rng = random.Random(2026)
    lines = ["INIT"]
    mids = list(range(1, 25))
    for mid in mids:
        lines.append(
            "MEMBER %d P%d %s %d"
            % (mid, mid, rng.choice(ROLES), rng.randint(1, 600))
        )
    qids = list(range(200, 216))
    for qid in qids:
        lines.append(
            "QUEST %d Run%d %d %d %s"
            % (qid, qid, rng.randint(1, 80), rng.randint(5, 120), rng.choice(TAGS))
        )
    for step in range(460):
        kind = rng.randrange(12)
        if kind < 2:
            lines.append("ASSIGN %d %d" % (rng.choice(qids), rng.choice(mids)))
        elif kind < 4:
            lines.append("TICK %d" % rng.randint(1, 2))
        elif kind < 6:
            lines.append("UNDO")
        elif kind < 8:
            lines.append("EVAL %d" % rng.choice(qids))
        elif kind < 9:
            lines.append("RANK %d" % rng.randint(1, 8))
        elif kind < 10:
            lines.append("LIST QUESTS")
        elif kind < 11:
            lines.append("STATS")
        else:
            lines.append(
                "MEMBER %d X%d %s %d"
                % (300 + step, step, rng.choice(ROLES), rng.randint(1, 1000))
            )
    lines.append("LIST MEMBERS")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_cases():
    cases = []

    def add(cid, tag, description, body):
        if isinstance(body, str):
            text = body
        else:
            text = "\n".join(body) + "\n"
        cases.append(
            {
                "id": cid,
                "tag": tag,
                "description": description,
                "text": text,
            }
        )

    add(
        "01_smoke_basic",
        "smoke",
        "Minimal init, member, quest, listing and stats walkthrough.",
        [
            "INIT",
            "MEMBER 1 Ana TANK 500",
            "MEMBER 2 Bo HEAL 400",
            "QUEST 10 EmberGate 20 40 fire",
            "LIST QUESTS",
            "LIST MEMBERS",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "02_smoke_workflow",
        "smoke",
        "Full workflow: assign, evaluate, tick, rank, stats and undo.",
        [
            "INIT",
            "MEMBER 1 Ana TANK 600",
            "MEMBER 2 Bo HEAL 500",
            "MEMBER 3 Cy DPS 700",
            "QUEST 10 EmberGate 25 40 fire",
            "ASSIGN 10 1",
            "ASSIGN 10 2",
            "ASSIGN 10 3",
            "EVAL 10",
            "TICK 5",
            "STATS",
            "LIST QUESTS",
            "RANK 3",
            "UNDO",
            "EVAL 10",
            "QUIT",
        ],
    )
    add(
        "03_func_member_create",
        "functional",
        "Member creation across accepted and rejected fields.",
        [
            "INIT",
            "MEMBER 1 Ana TANK 500",
            "MEMBER 1 Dup HEAL 100",
            "MEMBER 2 Bo heal 400",
            "MEMBER 3 Cy SCOUT 250",
            "MEMBER 4 Di DPS 1000",
            "MEMBER 5 Ed BARD 300",
            "MEMBER -1 Neg TANK 100",
            "MEMBER 6 Zero TANK 0",
            "MEMBER 7 Big TANK 1001",
            "LIST MEMBERS",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "04_func_quest_create",
        "functional",
        "Quest creation plus tag filters and duplicate handling.",
        [
            "INIT",
            "QUEST 10 EmberGate 20 40 fire",
            "QUEST 10 Dup 10 20 ice",
            "QUEST 11 ice_cave 5 30 ice",
            "QUEST 12 Bad Tag 10 20 fire",
            "QUEST 13 Negative 0 20 fire",
            "QUEST -2 LowDiff 1 100 air",
            "QUEST 14 FarRun 100 1000000 water",
            "LIST QUESTS fire",
            "LIST QUESTS ice",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "05_func_assign_rules",
        "functional",
        "Assignment conflicts, capacity limits and missing identifiers.",
        [
            "INIT",
            "MEMBER 1 Ana TANK 600",
            "MEMBER 2 Bo HEAL 500",
            "MEMBER 3 Cy DPS 400",
            "MEMBER 4 Di SCOUT 300",
            "MEMBER 5 Ed DPS 200",
            "MEMBER 6 Fi TANK 100",
            "MEMBER 7 Gu HEAL 900",
            "QUEST 10 Gate 10 50 fire",
            "QUEST 11 Forge 40 60 ice",
            "ASSIGN 10 1",
            "ASSIGN 10 1",
            "ASSIGN 10 2",
            "ASSIGN 10 3",
            "ASSIGN 10 4",
            "ASSIGN 10 5",
            "ASSIGN 10 6",
            "ASSIGN 10 7",
            "ASSIGN 11 1",
            "ASSIGN 11 7",
            "ASSIGN 99 1",
            "ASSIGN 10 99",
            "ASSIGN 11 2",
            "LIST QUESTS",
            "LIST MEMBERS",
            "QUIT",
        ],
    )
    add(
        "06_func_tick_progress",
        "functional",
        "Work accumulation and completion release the party.",
        [
            "INIT",
            "MEMBER 1 Ana TANK 500",
            "MEMBER 2 Bo HEAL 500",
            "QUEST 10 Gate 5 100 fire",
            "ASSIGN 10 1",
            "ASSIGN 10 2",
            "TICK 1",
            "EVAL 10",
            "LIST QUESTS",
            "TICK 2",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "07_func_deadline_overdue",
        "functional",
        "Warning window and overdue transition at the exact deadline.",
        [
            "INIT",
            "MEMBER 1 Ana TANK 100",
            "MEMBER 2 Bo HEAL 100",
            "QUEST 10 Rush 100 3 fire",
            "ASSIGN 10 1",
            "ASSIGN 10 2",
            "TICK 2",
            "LIST QUESTS",
            "STATS",
            "TICK 2",
            "LIST QUESTS",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "08_func_eval_scoring",
        "functional",
        "Score branches: weak ratio, partial coverage and full readiness.",
        [
            "INIT",
            "MEMBER 1 A TANK 1000",
            "MEMBER 2 B HEAL 1000",
            "MEMBER 3 C DPS 1000",
            "MEMBER 4 D SCOUT 1000",
            "MEMBER 5 E DPS 50",
            "MEMBER 6 F TANK 50",
            "QUEST 10 Weak 100 100 fire",
            "QUEST 11 Mid 50 100 ice",
            "QUEST 12 Strong 10 100 air",
            "ASSIGN 10 5",
            "ASSIGN 11 1",
            "ASSIGN 11 6",
            "ASSIGN 12 1",
            "ASSIGN 12 2",
            "ASSIGN 12 3",
            "ASSIGN 12 4",
            "EVAL 10",
            "EVAL 11",
            "EVAL 12",
            "EVAL 99",
            "QUIT",
        ],
    )
    add(
        "09_func_rank_ties",
        "functional",
        "Ranking resolves ties by deadline then ascending quest id.",
        [
            "INIT",
            "MEMBER 1 A TANK 500",
            "MEMBER 2 B HEAL 500",
            "QUEST 10 Alpha 10 50 fire",
            "QUEST 11 Beta 10 50 ice",
            "QUEST 12 Gamma 10 20 air",
            "ASSIGN 10 1",
            "ASSIGN 11 2",
            "ASSIGN 12 1",
            "RANK 5",
            "RANK 1",
            "LIST QUESTS",
            "QUIT",
        ],
    )
    add(
        "10_func_undo_chain",
        "functional",
        "Chained rollback crosses assign, tick and creation boundaries.",
        [
            "INIT",
            "MEMBER 1 A TANK 500",
            "MEMBER 2 B HEAL 400",
            "QUEST 10 Gate 10 30 fire",
            "ASSIGN 10 1",
            "UNDO",
            "ASSIGN 10 2",
            "TICK 3",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "LIST MEMBERS",
            "LIST QUESTS",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "11_edge_empty",
        "boundary",
        "Whitespace-only stdin terminates cleanly with no output.",
        "\n   \n\t\n  \n",
    )
    add(
        "12_edge_thresholds",
        "boundary",
        "Exact deadline, difficulty and score boundary values.",
        [
            "INIT",
            "MEMBER 1 A TANK 1000",
            "MEMBER 2 B HEAL 1",
            "MEMBER 3 C DPS 999",
            "QUEST 10 Edge 1 1 fire",
            "QUEST 11 Edge2 100 1000000 ice",
            "ASSIGN 11 1",
            "ASSIGN 11 2",
            "ASSIGN 11 3",
            "TICK 1",
            "LIST QUESTS",
            "EVAL 11",
            "MEMBER 4 D SCOUT 1000",
            "ASSIGN 10 4",
            "TICK 1",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "13_edge_zero_neg_extremes",
        "boundary",
        "Zero, negative and oversized numeric arguments stay recoverable.",
        [
            "INIT",
            "MEMBER 0 Zero TANK 100",
            "MEMBER -5 Neg HEAL 500",
            "MEMBER 1 Max TANK 1000",
            "QUEST 1 Q 1 1 tag",
            "QUEST -1 NegQ 5 5 fire",
            "TICK 0",
            "TICK -1",
            "TICK 1001",
            "UNDO",
            "LIST MEMBERS",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "14_edge_single_and_ties",
        "boundary",
        "Single member and single quest exercise empty-team ties.",
        [
            "INIT",
            "MEMBER 1 Solo DPS 500",
            "QUEST 7 Lone 10 9 solo",
            "ASSIGN 7 1",
            "EVAL 7",
            "TICK 4",
            "LIST QUESTS solo",
            "STATS",
            "RANK 3",
            "QUIT",
        ],
    )
    add(
        "15_cf_early_exits",
        "control_flow",
        "QUIT short-circuits the remaining input stream.",
        [
            "INIT",
            "BOGUS 1 2",
            "MEMBER 1 A TANK 100",
            "QUIT",
            "MEMBER 2 B HEAL 100",
            "TICK 5",
            "STATS",
        ],
    )
    add(
        "16_cf_loop_continue_break",
        "control_flow",
        "Tick loop continues past completed quests and releases teams.",
        [
            "INIT",
            "MEMBER 1 A TANK 100",
            "MEMBER 2 B HEAL 200",
            "MEMBER 3 C DPS 300",
            "MEMBER 4 D SCOUT 400",
            "QUEST 10 Q1 2 100 fire",
            "QUEST 11 Q2 3 100 ice",
            "QUEST 12 Q3 50 100 air",
            "ASSIGN 10 1",
            "ASSIGN 11 2",
            "ASSIGN 12 3",
            "ASSIGN 12 4",
            "TICK 10",
            "TICK 10",
            "TICK 10",
            "STATS",
            "LIST QUESTS",
            "QUIT",
        ],
    )
    add(
        "17_err_syntax_args",
        "error_handling",
        "Malformed arity and non-numeric arguments across every command.",
        [
            "INIT extra",
            "MEMBER 1",
            "MEMBER 1 A TANK",
            "MEMBER x A TANK 100",
            "MEMBER 1 A TANK 1 2",
            "QUEST 1 Q 10 20",
            "QUEST 1 Q 10 20 fire extra",
            "ASSIGN 1",
            "ASSIGN 1 2 3",
            "TICK",
            "TICK abc",
            "EVAL",
            "EVAL 1 2",
            "LIST",
            "LIST QUESTS fire extra",
            "LIST THINGS",
            "RANK",
            "RANK x",
            "STATS extra",
            "UNDO extra",
            "QUIT",
        ],
    )
    add(
        "18_err_domain_recovery",
        "error_handling",
        "Domain errors followed by valid recovery commands and undo.",
        [
            "INIT",
            "MEMBER 1 A TANK 100",
            "MEMBER 1 A TANK 100",
            "MEMBER 2 B WIZ 100",
            "MEMBER 3 C HEAL 0",
            "MEMBER 4 D HEAL 1001",
            "MEMBER -1 E DPS 100",
            "QUEST 1 Q 101 20 fire",
            "QUEST 2 Q 10 0 fire",
            "QUEST 3 Bad Tag 10 20 fire",
            "QUEST 1 Q 10 20 fire",
            "QUEST 4 Real 10 20 fire",
            "ASSIGN 4 1",
            "ASSIGN 4 99",
            "ASSIGN 9 1",
            "ASSIGN 4 1",
            "TICK 0",
            "UNDO",
            "UNDO",
            "LIST QUESTS",
            "LIST MEMBERS",
            "EVAL 4",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "19_stress_scale",
        "stress",
        "Six hundred deterministic mixed commands over forty heroes.",
        stress_scale(),
    )
    add(
        "20_stress_adversarial_churn",
        "stress",
        "Interleaved create, assign, tick, undo and query churn.",
        stress_churn(),
    )
    return cases


def main():
    cases = build_cases()
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for case in cases:
        in_name = "cases/%s.in" % case["id"]
        out_name = "cases/%s.out" % case["id"]
        in_path = os.path.join(BASE_DIR, in_name)
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest_cases.append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": in_name,
                "out_file": out_name,
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p209_party_quest_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(BASE_DIR, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
