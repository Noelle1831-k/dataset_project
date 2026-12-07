"""Generate deterministic ScheduleSync semantic-preservation cases."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = []


def add_case(case_id, tag, description, body):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "body": body.strip("\n") + "\n",
    })


add_case(
    "01_smoke_basic", "smoke", "Add three tasks and inspect query, rank and report",
    """
TASK ADD 1 standup 3 540 30 team
TASK ADD 2 design 5 600 90 core
TASK ADD 3 review 2 570 40 ops
QUERY 500 700
RANK 2
REPORT 540 660
""")

add_case(
    "02_smoke_workflow", "smoke", "CRUD workflow with update, delete and undo",
    """
TASK ADD 10 plan 4 100 50 home
TASK UPDATE 10 5 120 40
TASK ADD 11 focus 3 130 60 work
TASK DEL 10
UNDO
QUERY 100 200
REPORT 100 200
""")

add_case(
    "03_func_add_and_tags", "functional", "Default tag and explicit tags across add variants",
    """
TASK ADD 40 alpha 1 0 15
TASK ADD 41 beta 2 10 25 x_y
TASK ADD 42 gamma 3 20 35 build.7
TASK ADD 43 delta 4 30 45 z-9
QUERY 0 70
RANK 4
""")

add_case(
    "04_func_update_transition", "functional", "Update priority, start and duration while preserving identity",
    """
TASK ADD 50 old 2 200 30 general
TASK UPDATE 50 4 180 45
TASK UPDATE 50 4 180 45
QUERY 150 260
TASK UPDATE 50 1 400 10
QUERY 390 420 2
UNDO
REPORT 150 260
""")

add_case(
    "05_func_delete_reuse", "functional", "Delete, reuse a freed identifier, then reject stale undo assumptions",
    """
TASK ADD 60 ephemeral 3 100 20 gen
TASK DEL 60
QUERY 80 140
TASK ADD 60 steady 5 110 30 core
RANK 1
UNDO
UNDO
QUERY 80 140
""")

add_case(
    "06_func_undo_chain", "functional", "Undo ADD, UPDATE, DELETE and ADD in strict stack order",
    """
TASK ADD 70 first 2 10 20 a
TASK UPDATE 70 3 30 40
TASK DEL 70
UNDO
UNDO
UNDO
UNDO
RANK 5
""")

add_case(
    "07_func_query_priority", "functional", "Half-open overlap filtering with optional minimum priority",
    """
TASK ADD 80 left 1 100 20 a
TASK ADD 81 touchleft 5 80 20 b
TASK ADD 82 inside 3 110 5 c
TASK ADD 83 touchright 4 140 20 d
TASK ADD 84 span 2 90 80 e
QUERY 100 140
QUERY 100 140 3
QUERY 140 141
QUERY 100 100
""")

add_case(
    "08_func_rank_tiebreak", "functional", "Priority, start, duration and id tie-break ordering",
    """
TASK ADD 90 p5early 5 10 20 a
TASK ADD 91 p5late 5 50 20 b
TASK ADD 92 p5long 5 10 40 c
TASK ADD 93 p4 4 0 10 d
TASK ADD 94 p5short 5 10 10 e
RANK 5
RANK 2
RANK 0
""")

add_case(
    "09_func_report_union", "functional", "Union coverage, conflict pairs and integer median/mean",
    """
TASK ADD 100 a 3 100 30 x
TASK ADD 101 b 4 120 40 y
TASK ADD 102 c 1 200 20 z
TASK ADD 103 d 2 210 10 q
REPORT 90 240
REPORT 100 150
REPORT 300 400
""")

add_case(
    "10_func_cross_state", "functional", "Interleaved mutation and queries with rollback restoring earlier state",
    """
TASK ADD 110 anchor 5 0 60 base
TASK ADD 111 helper 2 50 30 tmp
QUERY 0 100
TASK UPDATE 110 1 500 60
TASK DEL 111
UNDO
UNDO
QUERY 0 100
REPORT 0 100
RANK 3
""")

add_case(
    "11_edge_empty", "boundary", "Empty and whitespace-only input produces no output",
    "\n   \n\t\n  \t  \n")

add_case(
    "12_edge_thresholds", "boundary", "Exact numeric bounds and touching intervals",
    """
TASK ADD 1 tiny 1 0 1 a
TASK ADD 2 huge 5 10000 1440 b
TASK ADD 3 p5 5 9999 1 c
TASK ADD 4 p1 1 0 0 bad
TASK ADD 5 p6 6 0 1 bad
QUERY 0 1
QUERY 1 2
QUERY 10000 10001
QUERY 10000 10000
REPORT 0 1
REPORT 10000 10001
""")

add_case(
    "13_edge_zero_neg_extremes", "boundary", "Zero, negative and malformed numeric arguments with recovery",
    """
TASK ADD 0 zero 3 0 10 a
TASK ADD -1 neg 3 0 10 a
TASK ADD 6 zeroDur 3 0 0 a
TASK ADD 7 negStart 3 -5 10 a
TASK ADD 8 negPrio 3 -1 10 a
TASK UPDATE 8 0 0 10
TASK UPDATE 8 1 0 0
RANK -1
QUERY -1 10
QUERY 10 -1
REPORT 5 5
TASK ADD 9 recover 4 5 5 ok
REPORT 5 10
""")

add_case(
    "14_edge_single_and_ties", "boundary", "Single entity and full-key equal-value ties",
    """
TASK ADD 20 solo 3 50 20 single
QUERY 0 100
QUERY 0 100 4
RANK 1
REPORT 0 100
TASK ADD 21 sameA 3 50 20 tie
TASK ADD 22 sameB 3 50 20 tie
TASK ADD 23 sameC 3 50 20 tie
RANK 4
REPORT 50 70
""")

add_case(
    "15_cf_early_exits", "control_flow", "QUIT stops the stream; malformed prefixes exit branches early",
    """
TASK
TASK UNKNOWN 1
QUERY
QUIT
TASK ADD 30 never 3 0 10 x
QUERY 0 100
""")

add_case(
    "16_cf_loop_continue_break", "control_flow", "Blank-line continuation, early guards and alternating recovery",
    """
   
TASK ADD 31 first 2 0 10 a
BADCMD 1 2
TASK ADD 31 duplicate 5 0 1 b
TASK ADD 32 second 5 20 10 c
QUERY 0 40
QUERY 0 40 2
REPORT 0 40
TASK DEL 31
UNDO
RANK 10
""")

add_case(
    "17_err_syntax_args", "error_handling", "Wrong arity, unknown verbs and missing task subcommands",
    """
TASK ADD 40 only
TASK ADD 40 title 2 0
TASK UPDATE 40 2 0
TASK UPDATE 40 2 0 10 extra
TASK DEL
TASK DEL x
QUERY 0
QUERY 0 10 3 extra
RANK
RANK 2 3
REPORT 0
REPORT 0 10 2
UNKNOWN
QUIT extra
""")

add_case(
    "18_err_domain_recovery", "error_handling", "Valid syntax with bad domain values followed by valid recovery",
    """
TASK ADD 50 ok 3 0 10 good
TASK ADD 50 dup 3 0 10 bad
TASK UPDATE 51 2 0 10
TASK DEL 51
TASK ADD 52 badtitle! 3 0 10 t
TASK ADD 53 valid 6 0 10 t
TASK ADD 54 valid 2 0 0 t
TASK UPDATE 50 2 20 10
UNDO
TASK ADD 55 recovered 5 30 15 fine
QUERY 0 60
UNDO
""")

# Stress scale: fixed command budget, deterministic ids and values.
lines = []
for ident in range(1, 321):
    priority = 1 + (ident * 7 + 3) % 5
    start = (ident * 37 + 11) % 9000
    duration = 1 + (ident * 13 + 5) % 180
    tag = ["core", "ops", "team", "home", "lab"][ident % 5]
    lines.append("TASK ADD %d job%d %d %d %d %s" %
                 (ident, ident, priority, start, duration, tag))
for offset in range(80):
    ident = 1 + (offset * 19) % 320
    lines.append("TASK UPDATE %d %d %d %d" %
                 (ident, 1 + (offset + 2) % 5,
                  (offset * 29) % 9000, 5 + (offset * 3) % 100))
for offset in range(40):
    ident = 1 + (offset * 23) % 320
    lines.append("TASK DEL %d" % ident)
while len(lines) < 700:
    step = len(lines)
    if step % 3 == 0:
        lines.append("QUERY %d %d %d" %
                     ((step * 17) % 8000, (step * 17) % 8000 + 600,
                      1 + step % 5))
    elif step % 3 == 1:
        lines.append("RANK %d" % (1 + step % 25))
    else:
        lines.append("REPORT %d %d" %
                     ((step * 11) % 8000, (step * 11) % 8000 + 500))
add_case("19_stress_scale", "stress",
         "Seven hundred commands over a large task population", "\n".join(lines))

# Adversarial churn keeps a coherent live set while mixing every operation.
rng = random.Random(2026)
lines = []
alive = set()
next_id = 1
for ident in range(1, 121):
    priority = 1 + (ident * 5) % 5
    start = (ident * 41 + 7) % 6000
    duration = 1 + (ident * 9 + 2) % 120
    lines.append("TASK ADD %d churn%d %d %d %d %s" %
                 (ident, ident, priority, start, duration,
                  ["a", "b", "c"][ident % 3]))
    alive.add(ident)
    next_id = max(next_id, ident + 1)
while len(lines) < 500:
    op = rng.randrange(10)
    if op <= 3:
        if alive and rng.randrange(4) != 0:
            ident = rng.choice(sorted(alive))
            lines.append("TASK UPDATE %d %d %d %d" %
                         (ident, rng.randint(1, 5), rng.randint(0, 7000),
                          rng.randint(1, 150)))
        else:
            ident = next_id
            next_id += 1
            lines.append("TASK ADD %d item%d %d %d %d %s" %
                         (ident, ident, rng.randint(1, 5),
                          rng.randint(0, 7000), rng.randint(1, 150),
                          ["x", "y", "z"][ident % 3]))
            alive.add(ident)
    elif op == 4:
        if alive:
            ident = rng.choice(sorted(alive))
            lines.append("TASK DEL %d" % ident)
            alive.discard(ident)
    elif op == 5:
        lines.append("UNDO")
    elif op == 6:
        begin = rng.randint(0, 6000)
        lines.append("QUERY %d %d %d" %
                     (begin, begin + rng.randint(0, 800), rng.randint(1, 5)))
    elif op == 7:
        lines.append("RANK %d" % rng.randint(0, 30))
    elif op == 8:
        begin = rng.randint(0, 6000)
        lines.append("REPORT %d %d" %
                     (begin, begin + rng.randint(0, 800)))
    else:
        begin = rng.randint(0, 6000)
        lines.append("QUERY %d %d" % (begin, begin + rng.randint(0, 800)))
add_case("20_stress_adversarial_churn", "stress",
         "Mixed add/update/delete/undo/query churn over a live working set",
         "\n".join(lines))

manifest = {
    "schema_version": "2.0",
    "task_id": "p151_schedulesync",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [],
}


def main():
    cases_dir = HERE / "cases"
    cases_dir.mkdir(parents=True, exist_ok=True)
    for case in CASES:
        name = case["id"] + ".in"
        (cases_dir / name).write_text(case["body"], encoding="utf-8")
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
