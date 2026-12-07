import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
CASES.mkdir(parents=True, exist_ok=True)

CASES_DATA = []


def add_case(case_id, tag, text, description, timeout=2000):
    if not text.endswith("\n"):
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    CASES_DATA.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })


add_case("01_smoke_basic", "smoke",
         """INIT
ADD blade 2 250 180 120
QUERY blade
TOP 2
STATS
QUIT""",
         "Default initialization, one quest, lookup, ranking and statistics.")

add_case("02_smoke_workflow", "smoke",
         """INIT 5
ADD oak 1 80 100 300
ADD ember 4 500 350 90
ADD frost 3 220 260 180
UPDATE ember time 150
LIST ALL
TOP 3
DELETE frost
UNDO
STATS
QUIT""",
         "Basic multi-command workflow with update, delete, undo and report.")

add_case("03_func_init_add", "functional",
         """INIT
ADD a1 1 1 1 300
ADD a2 2 50 60 250
ADD a3 3 200 200 300
INIT 2
STATS
ADD b1 5 1000 1000 1
ADD b2 4 700 600 30
TOP 4
STATS
QUIT""",
         "INIT clears state and capacity changes, then boundary-heavy inserts.")

add_case("04_func_update_delete", "functional",
         """INIT 6
ADD u1 1 100 100 300
ADD u2 2 250 150 200
UPDATE u1 tier 5
UPDATE u1 enemy 900
UPDATE u2 skill 800
UPDATE u2 time 30
QUERY u1
DELETE u2
QUERY u2
TOP 2
STATS
QUIT""",
         "Updates every mutable field, deletion, missing lookup and recomputation.")

add_case("05_func_undo", "functional",
         """INIT 6
ADD h1 2 100 100 300
ADD h2 4 500 400 100
UPDATE h1 enemy 800
DELETE h2
UNDO
UNDO
UNDO
UNDO
UNDO
STATS
QUIT""",
         "LIFO undo of delete, update and two adds, followed by NO_UNDO.")

add_case("06_func_query_list", "functional",
         """INIT 10
ADD Zed 5 600 400 150
ADD alpha 2 120 170 260
ADD beta 2 300 80 300
ADD Gamma 1 40 50 100
QUERY alpha
QUERY missing
LIST 2
LIST ALL
LIST 8
QUIT""",
         "Case-sensitive id ordering, tier filters, empty filter and missing query.")

add_case("07_func_top_ranking", "functional",
         """INIT 8
ADD qA 1 100 100 300
ADD qB 1 100 100 300
ADD qC 1 100 100 300
ADD qD 5 900 700 60
ADD qE 3 200 200 300
TOP 10
TOP 3
QUERY qC
STATS
QUIT""",
         "Ranking by descending score with ascending id tie breaks and clipping.")

add_case("08_func_stats_grades", "functional",
         """INIT 8
ADD e1 1 1 1 300
ADD n1 3 200 200 300
ADD h1 5 400 400 300
ADD x1 5 900 900 10
STATS
LIST 5
TOP 2
QUIT""",
         "All four grade buckets plus fractional average and even median flooring.")

add_case("09_func_score_thresholds", "functional",
         """INIT 8
ADD q999 1 1 478 300
ADD q1000 1 1 478 299
ADD q1799 1 1 878 300
ADD q1800 1 1 878 299
ADD q2599 5 100 1000 201
ADD q2600 5 100 1000 200
TOP 8
STATS
QUIT""",
         "Exact grade boundary scores 999, 1000, 1799, 1800, 2599 and 2600.")

add_case("10_func_duplicate_capacity", "functional",
         """INIT 2
ADD c1 1 100 100 300
ADD c2 3 200 200 300
ADD c3 2 150 150 200
ADD c1 1 100 100 300
DELETE c1
ADD c3 2 150 150 200
DELETE c2
ADD c1 1 100 100 300
UNDO
STATS
QUIT""",
         "Duplicate detection ahead of capacity, deletion recovery and undo.")

add_case("11_edge_empty", "boundary",
         """

   	
STATS
INIT
STATS
QUIT""",
         "Blank and whitespace-only lines ignored; empty roster report.")

add_case("12_edge_thresholds", "boundary",
         """INIT 200
ADD e1 1 1 1 300
ADD e5 5 1000 1000 1
ADD bad1 6 1 1 1
ADD bad2 0 1 1 1
ADD bad3 1 1001 1 1
ADD bad4 1 1 0 1
ADD bad5 1 1 1 0
INIT 201
INIT 0
INIT 2
ADD z1 5 1000 1000 300
TOP 200
QUIT""",
         "Exact inclusive field and capacity thresholds plus one-step violations.")

add_case("13_edge_zero_neg_extremes", "boundary",
         """INIT 0
INIT -2
ADD n1 -1 100 100 200
ADD n2 1 -5 100 200
ADD n3 1 100 -5 200
ADD n4 1 100 100 -5
TOP 0
TOP -1
LIST 0
LIST -1
STATS
INIT 2
ADD ok 1 1 1 300
STATS
QUIT""",
         "Zero and negative values for every numeric argument with clean recovery.")

add_case("14_edge_single_and_ties", "boundary",
         """INIT 4
ADD t1 1 100 100 300
ADD t2 1 100 100 300
ADD t3 1 100 100 300
ADD t4 1 100 100 300
TOP 2
TOP 9
QUERY t2
DELETE t3
DELETE t1
STATS
UNDO
STATS
LIST 1
QUIT""",
         "Single-valued ties, oversized top request, even median and undo.")

add_case("15_cf_early_exits", "control_flow",
         """BOGUS command
INIT 2 3
ADD q1 1 100 100 300
QUIT extra
QUERY q1
ADD q2 2 200 200 200
UPDATE q1 tier 2
QUERY q1
QUIT""",
         "Unknown command, arity guards and rejected early QUIT before continuation.")

add_case("16_cf_loop_continue_break", "control_flow",
         """INIT 3

ADD c1 1 10 20 300
UPDATE c1 tier 5

UPDATE c1 tier 4
UPDATE c1 tier 3
UPDATE c1 tier 2
UPDATE c1 tier 1
ADD c2 1 10 20 300
ADD c2 1 10 20 300
UPDATE c1 enemy 999
UNDO
QUERY c1
TOP 2
STATS""",
         "Blank-line skipping, repeated state transitions and EOF termination.")

add_case("17_err_syntax_args", "error_handling",
         """ADD 1bad 1 2 3 4
ADD
ADD a1 1 2 3
ADD a1 1 2 3 4 5
ADD a1 1 x 2 3
UPDATE a1 gear 4
UPDATE a1
LIST SIX
TOP x
INIT abc
QUERY ghost
INIT 3
ADD good 2 100 100 200
QUERY good
STATS
QUIT""",
         "Syntax, identifier and integer parsing failures followed by recovery.")

add_case("18_err_domain_recovery", "error_handling",
         """ADD r1 0 100 100 200
ADD r1 6 100 100 200
ADD r1 1 0 100 200
ADD r1 1 1001 100 200
ADD r1 1 100 0 200
ADD r1 1 100 100 301
ADD r1 1 100 100 200
UPDATE r1 tier 0
UPDATE r1 enemy 0
UPDATE r1 skill 1001
UPDATE r1 time 301
UPDATE r1 bogus 5
UPDATE ghost enemy 100
DELETE ghost
UNDO
QUERY r1
UPDATE r1 enemy 999
UNDO
QUERY r1
STATS
QUIT""",
         "Range and missing-entity errors, then successful mutations and rollback.")

def build_scale():
    rng = random.Random(2026)
    lines = ["INIT 180"]
    for i in range(120):
        qid = "s%03d" % i
        lines.append("ADD %s %d %d %d %d" % (
            qid, rng.randint(1, 5), rng.randint(1, 1000),
            rng.randint(1, 1000), rng.randint(1, 300)))
    for i in range(500):
        qid = "s%03d" % rng.randint(0, 119)
        choice = rng.randint(0, 8)
        if choice <= 3:
            field = ("tier", "enemy", "skill", "time")[choice]
            bounds = {"tier": 5, "enemy": 1000, "skill": 1000, "time": 300}[field]
            value = rng.randint(1, bounds)
            lines.append("UPDATE %s %s %d" % (qid, field, value))
        elif choice == 4:
            lines.append("QUERY " + qid)
        elif choice == 5:
            lines.append("TOP %d" % rng.randint(1, 20))
        elif choice == 6:
            lines.append("LIST %d" % rng.randint(1, 5))
        elif choice == 7:
            lines.append("STATS")
        else:
            lines.append("UNDO")
    lines.extend(["TOP 10", "LIST ALL", "STATS", "QUIT"])
    return "\n".join(lines)


def build_churn():
    rng = random.Random(2026)
    lines = ["INIT 200"]
    active = []
    next_id = 0
    for _ in range(60):
        qid = "x%03d" % next_id
        next_id += 1
        active.append(qid)
        lines.append("ADD %s %d %d %d %d" % (
            qid, rng.randint(1, 5), rng.randint(1, 1000),
            rng.randint(1, 1000), rng.randint(1, 300)))
    for _ in range(550):
        choice = rng.randint(0, 9)
        if choice <= 2 and active:
            qid = rng.choice(active)
            field = rng.choice(("tier", "enemy", "skill", "time"))
            if field == "tier":
                value = rng.randint(1, 5)
            elif field == "time":
                value = rng.randint(1, 300)
            else:
                value = rng.randint(1, 1000)
            lines.append("UPDATE %s %s %d" % (qid, field, value))
        elif choice == 3 and len(active) < 180:
            qid = "x%03d" % next_id
            next_id += 1
            active.append(qid)
            lines.append("ADD %s %d %d %d %d" % (
                qid, rng.randint(1, 5), rng.randint(1, 1000),
                rng.randint(1, 1000), rng.randint(1, 300)))
        elif choice == 4 and active:
            qid = rng.choice(active)
            active.remove(qid)
            lines.append("DELETE " + qid)
        elif choice == 5:
            lines.append("UNDO")
        elif choice == 6 and active:
            lines.append("QUERY " + rng.choice(active))
        elif choice == 7:
            lines.append("LIST %d" % rng.randint(1, 5))
        elif choice == 8:
            lines.append("TOP %d" % rng.randint(1, 30))
        else:
            lines.append("STATS")
    lines.extend(["LIST ALL", "TOP 5", "STATS", "QUIT"])
    return "\n".join(lines)


add_case("19_stress_scale", "stress", build_scale(),
         "600+ deterministic inserts, mutations and reporting.", 3000)
add_case("20_stress_adversarial_churn", "stress", build_churn(),
         "550+ interleaved add/update/delete/undo/query transitions.", 3000)

manifest = {
    "schema_version": "2.0",
    "task_id": "p421_quest_difficulty_generator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES_DATA,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("wrote %d cases" % len(CASES_DATA))
