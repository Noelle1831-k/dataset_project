import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASE_DIR = os.path.join(ROOT, "tests", "cases")
STATUSES = ("TODO", "DOING", "REVIEW", "DONE")
CASES = []
RND = random.Random(2026)


def add(cid, tag, body, description):
    if not body.endswith("\n"):
        body = body + "\n"
    path = os.path.join(CASE_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


add(
    "01_smoke_basic",
    "smoke",
    """MEMBER m1 Alice 480
MEMBER m2 Bob 240
TASK t1 m1 4 12 120 Draft roadmap
TASK t2 m2 2 20 60 Review metrics
LIST
STATS""",
    "Two members, two tasks, full listing and stats",
)

add(
    "02_smoke_workflow",
    "smoke",
    """MEMBER m1 Alice 480
MEMBER m2 Bob 240
TASK t1 m1 4 12 120 Draft roadmap
TASK t2 m1 3 15 90 Collect feedback
LOG t1 60
LOG t2 30
STATUS t1 DOING
ASSIGN t2 m2
RANK 5
LIST m2
UNDO
LIST m2
STATS""",
    "End-to-end workflow with assignment, logging, rank and undo",
)

add(
    "03_func_member_task",
    "functional",
    """MEMBER m1 Alice 480
MEMBER m1 Alice 480
MEMBER m2 Bob 240
MEMBER m3 Carol 0
task t1 m1 5 3 100 Write proposal
TASK t1 m2 1 4 20 Duplicate task
TASK t2 m9 3 5 40 Ghost owner
TASK t3 m2 3 5 40 Second task
list all
LIST ALL TODO
STATS""",
    "Member and task creation, duplicates and unknown assignee",
)

add(
    "04_func_assign",
    "functional",
    """MEMBER m1 Alice 480
MEMBER m2 Bob 240
MEMBER m3 Carol 120
TASK t1 m1 3 6 60 Alpha
TASK t2 m2 4 7 80 Beta
ASSIGN t1 m2
ASSIGN t1 m2
ASSIGN t2 m3
ASSIGN t1 m3
LIST m2
LIST m3
UNDO
LIST m3
ASSIGN t9 m1
STATS""",
    "Reassignment chains, no-op rejection and undo replay",
)

add(
    "05_func_log_progress",
    "functional",
    """MEMBER m1 Alice 480
TASK t1 m1 4 10 100 Half
TASK t2 m1 4 10 3 Tiny
LOG t1 50
LIST ALL TODO
LOG t1 25
LOG t2 1
LIST
LOG t2 1
STATUS t1 DONE
LOG t1 10
STATS""",
    "Progress clamping above 100 percent and logging on done tasks",
)

add(
    "06_func_status_transitions",
    "functional",
    """MEMBER m1 Alice 480
MEMBER m2 Bob 300
TASK t1 m1 5 4 90 Plan
TASK t2 m2 2 9 40 Audit
STATUS t1 DOING
STATUS t1 REVIEW
STATUS t1 DONE
STATUS t1 DONE
STATUS t2 BLOCKED
STATUS t2 REVIEW
STATUS t3 TODO
LIST
LIST ALL REVIEW
STATS""",
    "All status transitions plus invalid status tokens",
)

add(
    "07_func_delete_undo",
    "functional",
    """MEMBER m1 Alice 480
TASK t1 m1 4 5 50 Keep
TASK t2 m1 3 6 60 Remove
LOG t2 30
DEL t2
LIST
STATS
UNDO
STATS
LIST
UNDO
LIST
UNDO
LIST""",
    "Delete followed by multi-step undo restore",
)

add(
    "08_func_list_filters",
    "functional",
    """MEMBER m1 Alice 480
MEMBER m2 Bob 240
MEMBER m3 Carol 100
TASK t1 m1 5 2 40 One
TASK t2 m1 2 8 80 Two
TASK t3 m2 4 5 20 Three
TASK t4 m3 1 11 10 Four
STATUS t2 DOING
STATUS t3 DONE
STATUS t4 REVIEW
LIST
LIST m1
LIST m2
LIST ALL DOING
LIST ALL DONE
LIST ALL REVIEW
LIST m3 TODO
LIST m9
LIST ALL NOPE
LIST m1 TODO extra""",
    "Listing filters by member, status and malformed combinations",
)

add(
    "09_func_rank_ties",
    "functional",
    """MEMBER m1 Alice 480
MEMBER m2 Bob 240
TASK t3 m1 5 9 40 Third
TASK t1 m1 5 9 40 First
TASK t2 m2 5 4 40 Earlier deadline
TASK t4 m2 4 4 40 Lower priority
TASK t5 m1 1 2 40 Last
RANK 10
RANK 3
RANK 0
RANK 1""",
    "Ranking with priority, deadline and id tie-break",
)

add(
    "10_func_stats_overdue",
    "functional",
    """MEMBER m1 Alice 480
MEMBER m2 Bob 240
TASK t1 m1 5 10 100 Exact deadline
TASK t2 m2 4 9 100 Just late
TASK t3 m1 3 4 50 Very late
TASK t4 m2 2 30 30 Far future
LOG t1 100
LOG t2 50
LOG t3 25
STATUS t3 DONE
NOW 10
STATS
NOW 0
STATS
STATUS t1 DONE
STATS""",
    "Overdue boundary uses strict less-than against current day",
)

add(
    "11_edge_empty",
    "boundary",
    """

	
   
""",
    "Empty and whitespace-only stdin produces no output",
)

add(
    "12_edge_thresholds",
    "boundary",
    """MEMBER m1 Alice 0
MEMBER m2 Bob 100000
TASK t1 m1 1 0 1 Minimum fields
TASK t2 m2 5 100000 100000 Maximum fields
TASK t3 m1 5 0 100000 Boundary mix
LIST
RANK 0
RANK 1
RANK 3
STATS""",
    "Exact minimum and maximum accepted field values",
)

add(
    "13_edge_zero_neg_extremes",
    "boundary",
    """MEMBER m0 Zero 0
MEMBER m1 Alice -0
TASK t0 m0 1 0 1 Zero task
TASK t1 m1 0 5 10 Bad priority
TASK t2 m1 6 5 10 Bad priority high
TASK t3 m1 2 -1 10 Negative deadline
TASK t4 m1 2 5 0 Zero estimate
LOG t0 -1
LOG t0 0
LOG t0 100001
RANK -1
NOW -5
NOW 0
STATS""",
    "Zero and negative extremes rejected with range codes",
)

add(
    "14_edge_single_and_ties",
    "boundary",
    """MEMBER solo Solo 60
TASK b solo 3 5 20 Bee
TASK a solo 3 5 20 Aye
TASK c solo 3 5 20 Cee
RANK 2
RANK 1
LIST solo
UNDO
RANK 3
STATS""",
    "Single member with identical sort keys resolved by id",
)

add(
    "15_cf_early_exits",
    "control_flow",
    """TASK t1 m1 3 5 10 Early owner missing
MEMBER m1 Alice 480
TASK t1 m1 0 4 10 Bad priority
TASK t1 m1 3 4 10 Late create
LOG t1 5
STATUS t1 DONE
QUIT
MEMBER m2 Bob 100
LIST
STATS""",
    "Guard clauses short-circuit before QUIT discards trailing input",
)

add(
    "16_cf_loop_continue_break",
    "control_flow",
    """MEMBER m1 Alice 480
MEMBER m2 Bob 240
TASK t1 m1 1 3 30 A
TASK t2 m2 2 4 30 B
TASK t3 m1 3 5 30 C
TASK t4 m2 4 6 30 D
TASK t5 m1 5 7 30 E
LOG t1 30
LOG t3 15
STATUS t2 DOING
STATUS t4 DOING
STATUS t5 DONE
list all
list all doing
list all done
RANK 9
UNDO
UNDO
UNDO
RANK 9
STATS""",
    "Loop-driven listing and ranking across mixed statuses",
)

add(
    "17_err_syntax_args",
    "error_handling",
    """MEMBER
MEMBER m1 Bob
MEMBER m1 Bob 12 extra
TASK t1 m1 3 5
TASK t2 m1 3 5 10
LOG t1
STATUS t1
STATUS t1 DOING extra
DEL
DEL t1 t2
LIST m1 TODO extra
RANK
RANK 2 3
NOW
NOW 4 5
STATS extra
BOGUS COMMAND""",
    "Malformed arity and unknown command error surface",
)

add(
    "18_err_domain_recovery",
    "error_handling",
    """MEMBER m1 Alice 480
TASK t1 m1 3 5 10 Alpha
TASK t1 m1 3 5 10 Duplicate
TASK t2 m2 3 5 10 Missing member
ASSIGN t9 m1
ASSIGN t1 m9
LOG t9 10
LOG t1 0
LOG t1 abc
STATUS t9 DONE
STATUS t1 SLEEPING
DEL t8
MEMBER m1 Again 10
LOG t1 40
STATUS t1 DOING
ASSIGN t1 m1
MEMBER m2 Bob 240
ASSIGN t1 m2
LIST
STATS""",
    "Domain failures followed by valid recovering commands",
)

scale = []
for i in range(20):
    scale.append("MEMBER m%d User%d %d" % (i, i, 200 + i * 5))
for i in range(80):
    scale.append(
        "TASK t%03d m%d %d %d %d Batch task %d"
        % (i, RND.randrange(20), RND.randint(1, 5), RND.randint(1, 60), RND.randint(20, 300), i)
    )
for i in range(520):
    kind = RND.randrange(8)
    tid = "t%03d" % RND.randrange(80)
    if kind == 0:
        scale.append("LOG %s %d" % (tid, RND.randint(1, 120)))
    elif kind == 1:
        scale.append("STATUS %s %s" % (tid, RND.choice(STATUSES)))
    elif kind == 2:
        scale.append("ASSIGN %s m%d" % (tid, RND.randrange(20)))
    elif kind == 3:
        scale.append("LIST m%d" % RND.randrange(20))
    elif kind == 4:
        scale.append("RANK %d" % RND.randint(0, 12))
    elif kind == 5:
        scale.append("STATS")
    elif kind == 6:
        scale.append("NOW %d" % RND.randint(0, 70))
    else:
        scale.append("LIST ALL %s" % RND.choice(STATUSES))
add("19_stress_scale", "stress", "\n".join(scale), "620 deterministic mixed commands at scale")

churn = []
for i in range(10):
    churn.append("MEMBER m%d User%d %d" % (i, i, 120 + i * 20))
for i in range(20):
    churn.append(
        "TASK t%03d m%d %d %d %d Seed task %d"
        % (i, RND.randrange(10), RND.randint(1, 5), RND.randint(1, 30), RND.randint(20, 120), i)
    )
next_id = 20
for i in range(500):
    kind = RND.randrange(9)
    tid = "t%03d" % RND.randrange(next_id if next_id > 0 else 1)
    if kind == 0:
        churn.append(
            "TASK t%03d m%d %d %d %d Churn task %d"
            % (next_id, RND.randrange(10), RND.randint(1, 5), RND.randint(1, 40), RND.randint(10, 90), next_id)
        )
        next_id += 1
    elif kind == 1:
        churn.append("DEL %s" % tid)
    elif kind == 2:
        churn.append("UNDO")
    elif kind == 3:
        churn.append("LOG %s %d" % (tid, RND.randint(1, 60)))
    elif kind == 4:
        churn.append("STATUS %s %s" % (tid, RND.choice(STATUSES)))
    elif kind == 5:
        churn.append("ASSIGN %s m%d" % (tid, RND.randrange(10)))
    elif kind == 6:
        churn.append("LIST m%d" % RND.randrange(10))
    elif kind == 7:
        churn.append("RANK %d" % RND.randint(0, 8))
    else:
        churn.append("STATS")
add("20_stress_adversarial_churn", "stress", "\n".join(churn), "Interleaved create, delete, undo, log and query churn")

manifest = {
    "schema_version": "2.0",
    "task_id": "p459_teamtask",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated %d cases" % len(CASES))
