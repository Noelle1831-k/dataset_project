"""Deterministic generator for the phrasebook semantic-preservation suite.

Run:  python3 tests/gen_cases.py
Writes tests/cases/*.in and tests/manifest.json (20-24 cases, all six tags).
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
TASK_ID = "p305_language_phrasebook_generator"

CASES = []


def add(cid, tag, description, body):
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "description": description,
            "body": body,
        }
    )


add(
    "01_smoke_basic",
    "smoke",
    "Two inserts, a wildcard listing and an aggregate snapshot.",
    """ADD a1 greeting 1 hello
ADD a2 dining 2 menu
LIST * 1 5
STATS
QUIT
""",
)

add(
    "02_smoke_workflow",
    "smoke",
    "Add, practice twice, update mastery, rank by exam goal, then stats.",
    """ADD w1 transport 3 ticket
QUIZ w1 20
QUIZ w1 30
UPD w1 mastery 75
RANK 2 exam
STATS
QUIT
""",
)

add(
    "03_func_add_upd",
    "functional",
    "Every mutable field is rewritten and re-listed by category.",
    """ADD u1 greeting 1 hi
ADD u2 dining 2 bread
ADD u3 custom 4 marker
UPD u1 cat custom
UPD u1 level 5
UPD u1 text hello_there
UPD u2 mastery 42
LIST custom 1 5
LIST greeting 1 5
STATS
QUIT
""",
)

add(
    "04_func_del_undo",
    "functional",
    "Delete, undo the delete, replay onto empty journal and beyond the stack.",
    """ADD d1 shopping 2 price
ADD d2 shopping 3 basket
DEL d1
LIST * 1 5
UNDO
LIST * 1 5
UNDO
UNDO
UNDO
UNDO
STATS
QUIT
""",
)

add(
    "05_func_quiz_clamp",
    "functional",
    "Mastery saturates at 100 upward and at 0 downward, attempts accumulate.",
    """ADD q1 dining 1 glass
QUIZ q1 50
QUIZ q1 50
QUIZ q1 30
QUIZ q1 -50
QUIZ q1 -50
QUIZ q1 -50
QUIZ q1 45
STATS
QUIT
""",
)

add(
    "06_func_list_filter",
    "functional",
    "Category filter combined with inclusive level windows across six records.",
    """ADD l1 greeting 1 yo
ADD l2 greeting 3 thanks
ADD l3 dining 1 water
ADD l4 dining 5 feast
ADD l5 emergency 5 help
ADD l6 custom 2 note
LIST * 1 2
LIST dining 1 5
LIST emergency 1 1
LIST greeting 3 3
LIST * 5 5
QUIT
""",
)

add(
    "07_func_rank_tiebreak",
    "functional",
    "Equal scores must break by ascending identifier, not insertion order.",
    """ADD zz custom 2 alpha
ADD aa custom 2 beta
ADD mm custom 2 gamma
ADD b1 custom 5 delta
RANK 4 fluency
RANK 2 fluency
RANK 9 fluency
QUIT
""",
)

add(
    "08_func_plan_budget",
    "functional",
    "Greedy planner respects the budget and skips oversized candidates.",
    """ADD p1 emergency 5 evacuation
ADD p2 transport 1 bus
ADD p3 greeting 2 hello
ADD p4 dining 4 restaurant
PLAN travel 0
PLAN travel 45
PLAN travel 120
PLAN travel 400
PLAN business 400
QUIT
""",
)

add(
    "09_func_stats_median",
    "functional",
    "Median of an even population is the floor of the central pair average.",
    """ADD s1 greeting 1 a
QUIZ s1 10
ADD s2 greeting 1 b
QUIZ s2 25
ADD s3 dining 2 c
QUIZ s3 40
ADD s4 dining 2 d
QUIZ s4 55
STATS
DEL s4
STATS
UNDO
STATS
QUIT
""",
)

add(
    "10_func_cross_state",
    "functional",
    "Ranking and statistics stay coherent across delete and undo boundaries.",
    """ADD c1 greeting 2 welcome
ADD c2 dining 3 order
ADD c3 transport 1 walk
QUIZ c1 35
QUIZ c2 60
QUIZ c3 85
RANK 3 travel
DEL c2
RANK 3 travel
STATS
UNDO
RANK 3 travel
STATS
QUIT
""",
)

add(
    "11_edge_empty",
    "boundary",
    "Whitespace-only stream terminates silently with exit code zero.",
"""
   
\t
QUIT
""",
)

add(
    "12_edge_thresholds",
    "boundary",
    "Level and mastery boundaries swept at 1, 5, 79, 80 and 100.",
    """ADD t1 greeting 1 alpha
ADD t2 greeting 5 beta
ADD t3 dining 5 gamma
UPD t1 mastery 79
UPD t2 mastery 80
UPD t3 mastery 100
STATS
LIST * 5 5
LIST * 1 1
RANK 6 exam
QUIT
""",
)

add(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Zero and negative arguments across every numeric command.",
    """ADD n1 custom 1 tiny
QUIZ n1 0
QUIZ n1 -50
QUIZ n1 50
RANK 0 travel
PLAN travel 0
LIST * -5 0
LIST * 0 0
LIST * -100 100
LIST * 6 9
QUIT
""",
)

add(
    "14_edge_single_and_ties",
    "boundary",
    "A singleton book has identical rank, plan and median shapes.",
    """ADD only custom 3 solo
RANK 1 fluency
RANK 5 fluency
PLAN fluency 10
PLAN fluency 46
STATS
QUIZ only 100
STATS
QUIT
""",
)

add(
    "15_cf_early_exits",
    "control_flow",
    "Guard clauses fire before state changes and invalid args exit early.",
    """ADD e1 greeting 1 ok
ADD e1 greeting 1 dup
ADD bad-id greeting 9 nope
ADD e2 nope 1 text
ADD e3 greeting 6 text
ADD e4 greeting 1 bad-text!
UPD e1 mastery 101
UPD ghost mastery 5
UPD e1 nope 5
QUIZ e1 51
QUIZ ghost 5
DEL ghost
LIST * 3 1
RANK 2 nope
PLAN nope 10
STATS
QUIT
""",
)

add(
    "16_cf_loop_continue_break",
    "control_flow",
    "Planner must continue past unaffordable items then break on exhaustion.",
    """ADD k1 emergency 5 evacuation
ADD k2 transport 4 transfer
ADD k3 greeting 1 hi
ADD k4 shopping 2 price
ADD k5 custom 3 note
ADD k6 dining 5 banquet
PLAN travel 1
PLAN travel 60
PLAN travel 95
PLAN travel 200
PLAN travel 600
QUIZ k1 20
QUIZ k1 20
QUIZ k1 20
QUIZ k1 20
PLAN travel 95
QUIT
""",
)

add(
    "17_err_syntax_args",
    "error_handling",
    "Malformed arity, identifiers, categories, levels, digits and verbs.",
    """ADD
ADD a1
ADD a1 greeting 1
UPD
UPD a1
QUIZ
QUIZ a1
LIST
LIST * 1
RANK
RANK 1
PLAN
STATS extra
UNDO extra
QUIT extra
BOGUS a b c
STATS
""",
)

add(
    "18_err_domain_recovery",
    "error_handling",
    "Domain errors are followed by valid commands that must still apply.",
    """ADD r1 greeting 2 hola!
ADD r2 greeting 2 hola
UPD r2 cat drinks
UPD r2 level 0
UPD r2 mastery -1
DEL r1
DEL r1
QUIZ r2 60
UPD r2 text hola_amigo
LIST * 1 5
STATS
UNDO
UNDO
UNDO
LIST * 1 5
STATS
QUIT
""",
)

add(
    "21_edge_wide_ranges",
    "boundary",
    "Very wide and inverted level windows collapse to full or empty listings.",
    """ADD v1 greeting 1 one
ADD v2 dining 2 two
ADD v3 transport 3 three
ADD v4 shopping 4 four
ADD v5 emergency 5 five
LIST * -2147483648 2147483647
LIST * 2147483647 -2147483648
LIST shopping 4 4
LIST custom 1 5
QUIT
""",
)


def build_stress_scale():
    rng = random.Random(2026)
    cats = ["greeting", "dining", "transport", "shopping", "emergency", "custom"]
    goals = ["travel", "fluency", "business", "exam"]
    words = ["alpha", "bravo", "cafe", "delta", "echo", "foxtrot", "golf", "hotel"]
    lines = []
    live = []
    for step in range(620):
        pick = rng.randint(0, 99)
        pid = "k%03d" % rng.randint(0, 59)
        if pick < 34:
            cat = cats[rng.randint(0, 5)]
            level = rng.randint(1, 5)
            word = words[rng.randint(0, 7)] + str(rng.randint(0, 9))
            lines.append("ADD %s %s %d %s" % (pid, cat, level, word))
        elif pick < 55:
            delta = rng.randint(-50, 50)
            lines.append("QUIZ %s %d" % (pid, delta))
        elif pick < 70:
            field = ["cat", "level", "mastery", "text"][rng.randint(0, 3)]
            if field == "cat":
                value = cats[rng.randint(0, 5)]
            elif field == "level":
                value = str(rng.randint(1, 5))
            elif field == "mastery":
                value = str(rng.randint(0, 100))
            else:
                value = words[rng.randint(0, 7)] + "_x" + str(rng.randint(0, 9))
            lines.append("UPD %s %s %s" % (pid, field, value))
        elif pick < 78:
            lines.append("DEL %s" % pid)
        elif pick < 84:
            lines.append("UNDO")
        elif pick < 92:
            lines.append("LIST %s %d %d" % (cats[rng.randint(0, 5)], rng.randint(0, 5), rng.randint(0, 5)))
        elif pick < 97:
            lines.append("RANK %d %s" % (rng.randint(0, 8), goals[rng.randint(0, 3)]))
        elif pick < 99:
            lines.append("PLAN %s %d" % (goals[rng.randint(0, 3)], rng.randint(0, 900)))
        else:
            lines.append("STATS")
        if step % 97 == 0:
            lines.append("STATS")
        live.append(pid)
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


add(
    "19_stress_scale",
    "stress",
    "620 seeded commands over a recycled id space exercise every verb.",
    build_stress_scale(),
)


def build_churn():
    rng = random.Random(2026)
    cats = ["greeting", "dining", "transport", "shopping", "emergency", "custom"]
    goals = ["travel", "fluency", "business", "exam"]
    lines = []
    for i in range(160):
        lines.append("ADD c%03d %s %d w%d" % (i, cats[i % 6], (i % 5) + 1, i))
    for step in range(320):
        pid = "c%03d" % rng.randint(0, 159)
        kind = step % 8
        if kind == 0:
            lines.append("DEL %s" % pid)
        elif kind == 1:
            lines.append("UNDO")
        elif kind == 2:
            lines.append("QUIZ %s %d" % (pid, rng.randint(-50, 50)))
        elif kind == 3:
            lines.append("UPD %s mastery %d" % (pid, rng.randint(0, 100)))
        elif kind == 4:
            lines.append("RANK 6 %s" % goals[step % 4])
        elif kind == 5:
            lines.append("LIST * %d %d" % (step % 5, (step % 5) + 1))
        elif kind == 6:
            lines.append("PLAN %s %d" % (goals[(step + 1) % 4], rng.randint(0, 700)))
        else:
            lines.append("STATS")
            lines.append("UNDO")
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


add(
    "20_stress_adversarial_churn",
    "stress",
    "Interleaved delete, undo, quiz and aggregate churn over 160 records.",
    build_churn(),
)


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        cid = case["id"]
        in_path = os.path.join(CASE_DIR, cid + ".in")
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(case["body"])
        manifest["cases"].append(
            {
                "id": cid,
                "tag": case["tag"],
                "in_file": "cases/" + cid + ".in",
                "out_file": "cases/" + cid + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(CASES))
    for case in CASES:
        print("  %-28s %s" % (case["id"], case["tag"]))


if __name__ == "__main__":
    main()
