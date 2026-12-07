"""Deterministic generator for the 20-case semantic preservation suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
CASES_META = []
RNG = random.Random(2026)


def add_case(case_id, tag, description, body):
    path = CASES / (case_id + ".in")
    text = body.strip("\n")
    if text:
        text += "\n"
    else:
        text = "\n   \n\t\n"
    path.write_text(text, encoding="utf-8")
    CASES_META.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", "Basic quest, objective, completion, detail and stats flow.", """
INIT
QUEST 1 Sword COMBAT 1 100
OBJ 1 40 find_key
DO 1 1
QUERY ID 1
STATS
QUIT
""")

add_case("02_smoke_workflow", "smoke", "Two quests with complete workflows, ranking and undo.", """
INIT
QUEST 4 Rescue COMBAT 3 2500
OBJ 4 50 reach_camp
OBJ 4 50 free_guard
DO 4 1
QUEST 5 Craft CRAFT 1 700
OBJ 5 30 gather_ore
OBJ 5 70 forge_blade
RANK 4
UNDO
STATS
QUERY ALL
""")

add_case("03_func_quest_lifecycle", "functional", "Quest creation, duplicate detection, listing and categories.", """
INIT
QUEST 10 Alpha EXPLORE 2 900
QUEST 11 Beta COMBAT 5 5000
QUEST 10 Again EXPLORE 1 1
QUEST 12 Gamma EXPLORE 4 120
QUERY ALL
QUERY CAT EXPLORE
QUERY DONE
""")

add_case("04_func_objectives", "functional", "Objective insertion order, weights and per-quest capacity.", """
INIT
QUEST 20 Contract CRAFT 2 800
OBJ 20 10 survey
OBJ 20 20 gather
OBJ 20 30 refine
OBJ 20 40 deliver
QUERY ID 20
OBJ 20 5 extra1
OBJ 20 5 extra2
OBJ 20 5 extra3
OBJ 20 5 extra4
OBJ 20 5 extra5
OBJ 20 5 extra6
OBJ 20 5 extra7
OBJ 20 5 extra8
OBJ 20 5 overflow
QUERY ID 20
""")

add_case("05_func_do_progress", "functional", "Weighted progress floor arithmetic and completion transitions.", """
INIT
QUEST 30 Ordeal COMBAT 3 3000
OBJ 30 3 a
OBJ 30 7 b
OBJ 30 10 c
DO 30 1
DO 30 2
QUERY ID 30
DO 30 3
DO 30 3
QUERY ID 30
STATS
""")

add_case("06_func_undo_replay", "functional", "LIFO undo across quest, objective and completion mutations.", """
INIT
QUEST 40 Trial MAGIC 4 4444
OBJ 40 25 ward
OBJ 40 25 channel
DO 40 1
UNDO
DO 40 1
UNDO
UNDO
UNDO
QUERY ALL
UNDO
STATS
""")

add_case("07_func_query_modes", "functional", "ALL, OPEN, DONE, CAT and ID query branches.", """
INIT
QUEST 50 Scout EXPLORE 1 50
OBJ 50 100 trail
DO 50 1
QUEST 51 Duel COMBAT 5 500
OBJ 51 50 parry
OBJ 51 50 strike
DO 51 1
QUEST 52 Brew CRAFT 2 75
OBJ 52 1 sip
QUERY ALL
QUERY OPEN
QUERY DONE
QUERY CAT COMBAT
QUERY CAT MAGIC
QUERY ID 51
QUERY ID 99
""")

add_case("08_func_ranking_ties", "functional", "Ranking by progress, reward and ascending id tie-break.", """
INIT
QUEST 63 Equal COMBAT 1 100
OBJ 63 5 one
OBJ 63 5 two
DO 63 1
QUEST 62 Equal COMBAT 1 100
OBJ 62 5 one
OBJ 62 5 two
DO 62 1
QUEST 61 Rich CRAFT 1 900
OBJ 61 1 only
QUEST 64 Half MAGIC 1 100
OBJ 64 1 yes
OBJ 64 1 no
DO 64 1
RANK 10
RANK 2
""")

add_case("09_func_stats_aggregate", "functional", "Aggregate counts, rewards and integer average progress.", """
STATS
INIT
QUEST 70 A COMBAT 2 0
QUEST 71 B CRAFT 4 10000
OBJ 70 1 p
OBJ 70 3 q
OBJ 71 2 r
DO 70 1
DO 71 1
STATS
QUERY ALL
""")

add_case("10_func_cross_command", "functional", "INIT clears state and history between command families.", """
INIT
QUEST 80 One MAGIC 3 300
OBJ 80 50 spell
DO 80 1
STATS
INIT
STATS
UNDO
QUEST 81 Two MAGIC 1 2
OBJ 81 100 blink
DO 81 1
QUERY DONE
""")

add_case("11_edge_empty", "boundary", "Whitespace-only input reaches EOF without output.", """
   
	
""")

add_case("12_edge_thresholds", "boundary", "Exact numeric boundaries for difficulty, reward, weight and rank.", """
INIT
QUEST 90 low COMBAT 1 0
QUEST 91 high COMBAT 5 10000
QUEST 92 bad0 COMBAT 0 1
QUEST 93 bad6 COMBAT 6 1
QUEST 94 badReward COMBAT 1 10001
OBJ 90 1 w1
OBJ 90 100 w100
OBJ 90 101 w101
DO 90 1
DO 90 2
RANK 1
RANK 500
RANK 501
""")

add_case("13_edge_zero_neg_extremes", "boundary", "Zero, signed and malformed integers near domain edges.", """
INIT
QUEST 0 Zero COMBAT 1 1
QUEST -1 Neg COMBAT 1 1
QUEST +100 Plus COMBAT 1 1
QUEST 001 Leading COMBAT 1 1
OBJ 100 -1 negative_weight
OBJ 100 +1 positive_weight
OBJ 100 0 zero_weight
DO 100 -1 bad_index
DO 100 999 bad_index
DO 100 1 good
QUERY ID 100
""")

add_case("14_edge_single_and_ties", "boundary", "Single entity, empty objective set and equal ranking keys.", """
INIT
QUEST 110 Solo EXPLORE 1 1
RANK 1
QUERY OPEN
OBJ 110 1 step
DO 110 1
QUEST 111 TieB EXPLORE 1 500
OBJ 111 2 step
DO 111 1
QUEST 112 TieA EXPLORE 1 500
OBJ 112 2 step
DO 112 1
RANK 3
QUERY ID 110
""")

add_case("15_cf_early_exits", "control_flow", "Guard clauses, unknown commands and malformed QUIT recovery.", """
INIT
BOGUS
QUEST 120 Missing COMBAT 2
QUEST
STATS extra
QUERY
QUERY WHAT
QUIT now
STATS
QUEST 121 Valid CRAFT 3 321
OBJ 121 60 make
QUERY ID 121
DO 121 2
QUERY ID 999
""")

line16 = ["INIT"]
for i in range(1, 25):
    cat = "ALPHA" if i % 2 == 0 else "BETA"
    line16.append("QUEST %d Quest%d %s %d %d" % (i, i, cat, (i % 5) + 1, i * 10))
    line16.append("OBJ %d %d first" % (i, i % 7 + 1))
    line16.append("OBJ %d %d second" % (i, 10 - (i % 5)))
    if i % 3 == 0:
        line16.append("DO %d 1" % i)
line16.extend(["RANK 5", "QUERY CAT ALPHA", "QUERY OPEN", "QUERY DONE", "STATS", "RANK 24"])
add_case("16_cf_loop_continue_break", "control_flow", "Filtering continuations, bounded ranking and many loop exits.",
          "\n".join(line16))

add_case("17_err_syntax_args", "error_handling", "Wrong arity, unknown modes, text limits and malformed numbers.", """
INIT
QUEST
QUEST 130 T C 2 1 extra
OBJ 130
OBJ 130 5
DO 130
DO 130 1 2
UNDO 1
QUERY 130
QUERY CAT
QUERY ID
QUERY ID nope
RANK
RANK x
STATS now
QUEST 131 ThisTitleIsWayTooLongForTheMaximumAllowedFieldLength COMBAT 2 1
QUEST 132 T COMBAT 2 -5
""")

add_case("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery operations.", """
INIT
UNDO
QUEST 140 A COMBAT 1 10
QUEST 140 B COMBAT 1 10
OBJ 141 5 missing
DO 140 1
DO 140 2
QUERY ID 140
UNDO
UNDO
OBJ 140 50 fix
DO 140 1
QUERY ID 140
STATS
""")

line19 = ["INIT"]
for i in range(1, 81):
    cat = ["COMBAT", "MAGIC", "CRAFT", "EXPLORE"][i % 4]
    line19.append("QUEST %d Stress%d %s %d %d" % (i, i, cat, i % 5 + 1, i * 37))
    line19.append("OBJ %d %d plan" % (i, i % 50 + 1))
    line19.append("OBJ %d %d execute" % (i, 51 + i % 50))
    line19.append("DO %d 1" % i)
    if i % 5 == 0:
        line19.append("DO %d 2" % i)
for i in range(80, 0, -2):
    line19.append("QUERY ID %d" % i)
for _ in range(120):
    action = RNG.randrange(4)
    qid = RNG.randrange(1, 81)
    if action == 0:
        line19.append("STATS")
    elif action == 1:
        line19.append("RANK %d" % RNG.randrange(1, 21))
    elif action == 2:
        line19.append("QUERY CAT %s" % ["COMBAT", "MAGIC", "CRAFT", "EXPLORE"][RNG.randrange(4)])
    else:
        line19.append("QUERY ID %d" % qid)
line19.extend(["UNDO", "UNDO", "STATS", "QUIT"])
add_case("19_stress_scale", "stress", "Eighty quests and 600 deterministic commands for scale.", "\n".join(line19))

line20 = ["INIT"]
counter = 1
for _ in range(90):
    qid = counter
    counter += 1
    line20.append("QUEST %d Churn%d %s %d %d" % (qid, qid, ["A", "B", "C"][qid % 3], qid % 5 + 1, qid * 3))
    for obj in range(1, 4):
        line20.append("OBJ %d %d o%d" % (qid, obj * 5, obj))
    line20.append("DO %d 1" % qid)
    choice = RNG.randrange(6)
    if choice == 0:
        line20.append("UNDO")
    elif choice == 1:
        line20.append("DO %d 2" % qid)
    elif choice == 2:
        line20.append("QUERY ID %d" % qid)
    elif choice == 3:
        line20.append("RANK %d" % (qid % 8 + 1))
    elif choice == 4:
        line20.append("STATS")
    else:
        line20.append("QUERY OPEN")
for _ in range(110):
    action = RNG.randrange(5)
    if action == 0:
        line20.append("UNDO")
    elif action == 1:
        line20.append("DO %d %d" % (RNG.randrange(1, 50), RNG.randrange(1, 5)))
    elif action == 2:
        line20.append("QUERY ALL")
    elif action == 3:
        line20.append("QUERY DONE")
    else:
        line20.append("STATS")
line20.extend(["UNDO", "UNDO", "UNDO", "QUERY DONE", "STATS", "QUIT"])
add_case("20_stress_adversarial_churn", "stress", "Interleaved creation, progress, undo and broad queries under churn.", "\n".join(line20))

manifest = {
    "schema_version": "2.0",
    "task_id": "p249_quest_companion",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES_META,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(CASES_META))
