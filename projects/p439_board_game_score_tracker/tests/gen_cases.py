"""Generate deterministic semantic-preservation inputs and manifest."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
os.makedirs(CASES, exist_ok=True)

CASES_LIST = []


def add_case(case_id, tag, description, text):
    """Persist one input file and register its manifest metadata."""
    name = case_id + ".in"
    with open(os.path.join(CASES, name), "w", encoding="utf-8") as handle:
        handle.write(text)
        if not text.endswith("\n"):
            handle.write("\n")
    CASES_LIST.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


add_case(
    "01_smoke_basic",
    "smoke",
    "Initialize two players, score them, query, rank, and summarize.",
    """INIT Sky_Island Alice Bob
SCORE Alice 10
SCORE Bob 4
QUERY Alice
STATS
RANK
QUIT
""",
)

add_case(
    "02_smoke_workflow",
    "smoke",
    "Configure a bonus rule, score three players, rank, and undo a batch.",
    """INIT Castle_Quest Ana Ben Cara
RULE 8 3
SCORE Ana 9
SCORE Ben 7
SCORE Cara 8
RANK 2
UNDO 2
STATS
QUIT
""",
)

add_case(
    "03_func_init_score",
    "functional",
    "Start a second game session and verify that state and history reset.",
    """INIT FirstGame A B
SCORE A 5
INIT SecondGame C D E
RANK
QUERY C
STATS
QUIT
""",
)

add_case(
    "04_func_rule_bonus",
    "functional",
    "Exercise threshold bonus, non-qualifying scores, and rule disable.",
    """INIT Rule_Table A B C
RULE 5 2
SCORE A 5
SCORE B 4
SCORE C 6
QUERY A
QUERY B
RULE OFF
SCORE A 5
STATS
QUIT
""",
)

add_case(
    "05_func_rank_ties",
    "functional",
    "All players tie on total and must be ordered by ascending name.",
    """INIT Tie_Table Zed Amy Mia Bo
SCORE Zed 5
SCORE Amy 5
SCORE Mia 5
SCORE Bo 5
RANK 3
QUERY Amy
STATS
QUIT
""",
)

add_case(
    "06_func_undo_replay",
    "functional",
    "Undo a score batch across a rule transition, then replay and inspect.",
    """INIT Replay A B C
SCORE A 10
RULE 4 3
SCORE B 5
SCORE C 2
QUERY B
UNDO 2
QUERY B
STATS
QUIT
""",
)

add_case(
    "07_func_query_median",
    "functional",
    "Query one middle-ranked player and compute an odd-count median.",
    """INIT Median_Table Ann Bob Cid Dee Eve
SCORE Ann 3
SCORE Bob 1
SCORE Cid 4
SCORE Dee 1
SCORE Eve 5
QUERY Cid
STATS
QUIT
""",
)

add_case(
    "08_func_negative_scores",
    "functional",
    "Negative scores, a negative threshold, best-score floors, and rank.",
    """INIT Negative_Table A B
SCORE A -5
SCORE B -2
RANK
QUERY A
STATS
RULE -2 2
SCORE B -2
SCORE A -1
RANK
STATS
QUIT
""",
)

add_case(
    "09_func_multi_game",
    "functional",
    "Reinitialize into a different game and confirm fresh history and scores.",
    """INIT Game_One A B
SCORE A 7
INIT Game_Two C D
UNDO
SCORE C 2
SCORE D 2
RANK
STATS
QUIT
""",
)

add_case(
    "10_func_even_median",
    "functional",
    "Even player count uses the lower median and truncating integer mean.",
    """INIT Even_Table A B C D
SCORE A 7
SCORE B 9
SCORE C 2
SCORE D -4
STATS
RANK
QUERY D
QUIT
""",
)

add_case(
    "11_edge_empty",
    "boundary",
    "Whitespace-only lines are ignored and QUIT still exits cleanly.",
    """   
	
  
QUIT
""",
)

add_case(
    "12_edge_thresholds",
    "boundary",
    "Exact threshold equality, just-below values, and a negative rule.",
    """INIT Thresholds A B
RULE 5 3
SCORE A 4
SCORE B 5
QUERY A
QUERY B
RULE OFF
SCORE A 5
RULE -3 -2
SCORE B -4
SCORE B -3
SCORE A -2
RANK
STATS
QUIT
""",
)

add_case(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Zero, negative extreme, positive extreme, and signed aggregate mean.",
    """INIT Extremes Neg Pos
RULE -500 500
SCORE Neg -1000
SCORE Pos 0
SCORE Neg 1000
QUERY Neg
QUERY Pos
STATS
RULE OFF
SCORE Pos -1000
RANK
STATS
QUIT
""",
)

add_case(
    "14_edge_single_and_ties",
    "boundary",
    "Minimum player count, zero scores, top-one ranking, and lower median.",
    """INIT Pair A B
RANK
STATS
SCORE A 0
SCORE B 0
RANK 1
QUERY A
STATS
QUIT
""",
)

add_case(
    "15_cf_early_exits",
    "control_flow",
    "Guard clauses reject pre-init queries and a missing player before recovery.",
    """STATS
RANK
QUERY Ghost
INIT Early A B C
SCORE A 2
SCORE Missing 9
SCORE B 3
RANK 1
QUIT
""",
)

add_case(
    "16_cf_loop_continue_break",
    "control_flow",
    "Blank and unknown lines are skipped while later commands continue.",
    """INIT Loop A B C
SCORE A 1

SCORE B 2
BOGUS
SCORE C 3
RULE 3 1
SCORE A 3
SCORE B 2
SCORE C 1
UNDO 1
UNDO 1
RANK
STATS
QUIT
""",
)

add_case(
    "17_err_syntax_args",
    "error_handling",
    "Bad arity, duplicate names, overflow, and invalid numbers are recoverable.",
    """STATS
RANK
SCORE A 5
RULE 5 1
INIT
INIT G A
INIT G A A
INIT G A B C D E F G H I
SCORE
SCORE A
SCORE A x
SCORE A 1001
RULE
RULE X 2
RULE 5
RULE OFF 1
UNDO 1
INIT Recovery Alice Bob
UNDO 2
SCORE Alice 9
RANK 0
RANK 9
RANK x
QUERY
STATS extra
UNDO 0
UNDO -2
QUIT extra
QUIT
""",
)

add_case(
    "18_err_domain_recovery",
    "error_handling",
    "Domain errors are followed by valid events and a second clean session.",
    """INIT Domain A B
SCORE Ghost 5
SCORE A 1001
SCORE A -1001
RULE 501 1
RULE 1 501
SCORE B 7
SCORE A nope
QUERY Ghost
UNDO 3
RANK
STATS
INIT New C D E
SCORE C -5
SCORE D 10
UNDO 1
QUERY D
RANK 2
STATS
QUIT
""",
)

rng = random.Random(2026)
stress_names = ["Ada", "Bolt", "Cy", "Dune", "Echo", "Flux", "Gale", "Hawk"]
scale_lines = ["INIT Stress_Scale " + " ".join(stress_names[:6])]
for index in range(680):
    roll = rng.randint(1, 100)
    player = stress_names[rng.randint(0, 5)]
    if roll <= 55:
        scale_lines.append("SCORE %s %d" % (player, rng.randint(-50, 100)))
    elif roll <= 65:
        scale_lines.append(
            "RULE %d %d" % (rng.randint(-30, 30), rng.randint(-20, 20))
        )
    elif roll <= 76:
        scale_lines.append("UNDO %d" % rng.randint(1, 5))
    elif roll <= 88:
        scale_lines.append("RANK %d" % rng.randint(1, 5))
    elif roll <= 96:
        scale_lines.append("QUERY %s" % player)
    else:
        scale_lines.append("STATS")
scale_lines.append("QUIT")
add_case(
    "19_stress_scale",
    "stress",
    "A 680-command deterministic mixed workload over six players.",
    "\n".join(scale_lines) + "\n",
)

churn_lines = ["INIT Stress_Churn " + " ".join(stress_names)]
for index in range(720):
    player = stress_names[rng.randint(0, 7)]
    slot = index % 7
    if slot <= 2:
        churn_lines.append("SCORE %s %d" % (player, rng.randint(-80, 120)))
    elif slot == 3:
        churn_lines.append("UNDO %d" % rng.randint(1, 3))
    elif slot == 4:
        churn_lines.append(
            "RULE %d %d" % (rng.randint(-40, 40), rng.randint(-25, 25))
        )
    elif slot == 5:
        churn_lines.append("RANK %d" % rng.randint(1, 6))
    elif index % 2 == 0:
        churn_lines.append("QUERY %s" % player)
    else:
        churn_lines.append("STATS")
churn_lines.append("QUIT")
add_case(
    "20_stress_adversarial_churn",
    "stress",
    "Interleaved score, undo, rule, rank, query, and stats churn over eight players.",
    "\n".join(churn_lines) + "\n",
)

manifest = {
    "schema_version": "2.0",
    "task_id": "p439_board_game_score_tracker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES_LIST,
}
with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated %d cases" % len(CASES_LIST))
