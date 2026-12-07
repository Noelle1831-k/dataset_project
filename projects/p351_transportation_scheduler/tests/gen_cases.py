import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
MODES = ["WALK", "BUS", "METRO", "CAR", "BIKE"]
records = []


def emit(case_id, tag, description, text):
    CASES.mkdir(parents=True, exist_ok=True)
    body = text.strip("\n") + "\n"
    (CASES / (case_id + ".in")).write_text(body, encoding="utf-8")
    records.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


emit("01_smoke_basic", "smoke", "Add, query, undo, and global stats.",
"""ADD A1 NYC BOS METRO 200 90 350 10
ADD B1 NYC BOS BUS 210 150 200 30
QUERY NYC BOS 999
UNDO
QUERY NYC BOS 999
STATS ALL
QUIT""")

emit("02_smoke_workflow", "smoke", "Full commute workflow with update, delete, and schedule.",
"""ADD W1 home office WALK 3 45 0 0
ADD M1 home office METRO 12 20 275 20
SCHEDULE home office 500 3
UPDATE M1 25 300 40
SCHEDULE home office 1000 2
DEL W1
SCHEDULE home office 1000 2
STATS METRO
QUIT""")

emit("03_func_add_query", "functional", "Query ordering, budget filters, and exact rendering.",
"""ADD r9 SFO LAX CAR 380 360 9500 35
ADD r1 SFO LAX BUS 400 500 4200 15
ADD r5 SFO LAX METRO 390 300 6100 25
ADD z2 SFO SEA BIKE 900 2400 1200 0
QUERY SFO LAX 9500
QUERY SFO LAX 4200
QUERY SFO LAX 4199
QUERY SFO SEA 2000
QUIT""")

emit("04_func_update_del", "functional", "Updates change effective time; deletes remove routes.",
"""ADD A1 A B BUS 50 80 900 20
ADD A2 A B METRO 45 60 1400 10
UPDATE A1 120 1100 50
QUERY A B 2000
DEL A2
QUERY A B 2000
DEL A2
STATS ALL
QUIT""")

emit("05_func_schedule_ranking", "functional", "Top-k ranking by effective time then cost.",
"""ADD c1 X Y CAR 20 30 2000 40
ADD b1 X Y BUS 18 45 700 20
ADD m1 X Y METRO 19 35 900 5
ADD m2 X Y METRO 21 38 600 10
ADD w1 X Y WALK 4 240 0 0
SCHEDULE X Y 2000 5
SCHEDULE X Y 700 2
SCHEDULE X Y 0 3
QUIT""")

emit("06_func_mode_ties", "functional", "Equal scores resolve by mode priority then id.",
"""ADD k3 P Q WALK 5 100 0 0
ADD k2 P Q CAR 50 100 100 0
ADD k1 P Q BIKE 30 100 100 0
ADD k4 P Q BUS 40 100 100 0
ADD k5 P Q METRO 25 100 100 0
ADD k0 P Q METRO 25 100 100 0
SCHEDULE P Q 1000 6
QUIT""")

emit("07_func_undo_replay", "functional", "Undo add, update, and delete in LIFO order.",
"""ADD U1 ORD DEN BUS 1000 900 5000 25
UPDATE U1 950 5200 35
UNDO
QUERY ORD DEN 9000
DEL U1
UNDO
QUERY ORD DEN 9000
UNDO
QUERY ORD DEN 9000
UNDO
UNDO
QUIT""")

emit("08_func_stats", "functional", "Aggregate statistics across modes and scopes.",
"""ADD s1 A B WALK 4 60 0 0
ADD s2 A B BUS 20 55 300 20
ADD s3 A B METRO 18 40 450 30
ADD s4 C D CAR 100 90 1100 50
STATS ALL
STATS METRO
STATS WALK
STATS CAR
QUIT""")

emit("09_func_cross_command", "functional", "State changes feed later schedule and stats queries.",
"""ADD C1 home mall BUS 8 30 150 10
ADD C2 home mall BIKE 5 20 0 0
ADD C3 home mall CAR 7 15 350 60
UPDATE C2 25 0 0
SCHEDULE home mall 400 3
DEL C1
STATS ALL
UPDATE C3 14 300 20
SCHEDULE home mall 400 1
UNDO
QUERY home mall 400
QUIT""")

emit("10_func_budget_filter", "functional", "Budget boundaries include exact costs and exclude above.",
"""ADD q1 L M WALK 2 30 0 0
ADD q2 L M BUS 12 25 125 10
ADD q3 L M METRO 11 22 200 15
ADD q4 L M CAR 13 18 500 40
QUERY L M 0
QUERY L M 125
QUERY L M 200
QUERY L M 499
QUERY L M 500
SCHEDULE L M 200 4
QUIT""")

emit("11_edge_empty", "boundary", "Whitespace and empty stdin are accepted safely.",
"""  


\t
QUIT""")

emit("12_edge_thresholds", "boundary", "Min/max field thresholds and traffic extremes.",
"""ADD t0 T U METRO 1 1 0 0
ADD t1 T U BUS 10000 10000 1000000 100
ADD t2 T U CAR 9999 9999 999999 99
QUERY T U 1000000
QUERY T U 1000001
STATS ALL
UPDATE t0 1 0 100
QUERY T U 0
QUIT""")

emit("13_edge_zero_neg_extremes", "boundary", "Negative and zero values are rejected before recovery.",
"""ADD n1 N O METRO 0 10 100 0
ADD n2 N O METRO 10 0 100 0
ADD n3 N O METRO 10 10 -1 0
ADD n4 N O METRO 10 10 100 -1
ADD n5 N O METRO 10 10 100 101
ADD n6 N O METRO 1 1 0 100
QUERY N O 0
STATS ALL
QUIT""")

emit("14_edge_single_and_ties", "boundary", "Single route and exact duplicate score tie by id.",
"""ADD aa S T METRO 10 10 100 0
QUERY S T 100
ADD ab S T METRO 10 10 100 0
ADD ac S T METRO 10 10 100 0
SCHEDULE S T 100 3
STATS ALL
DEL aa
STATS ALL
QUIT""")

emit("15_cf_early_exits", "control_flow", "Guard clauses and early QUIT stop remaining input.",
"""ADD bad! X Y BUS 1 1 1 1
ADD ok1 X Y BUS 1 1 1 1
ADD ok2 X Y METRO 2 2 2 2
QUIT
ADD never X Y CAR 3 3 3 3
QUERY X Y 100
""")

emit("16_cf_loop_continue_break", "control_flow", "Repeated loop scans with skips, caps, and top-k cutoffs.",
"""ADD a1 J K BUS 10 30 100 10
ADD a2 J K METRO 9 25 150 20
ADD a3 J K CAR 8 20 400 50
ADD a4 J K WALK 2 80 0 0
ADD a5 J K BIKE 5 40 20 0
QUERY J K 150
QUERY J K 400
SCHEDULE J K 1000 1
SCHEDULE J K 1000 2
SCHEDULE J K 1000 4
QUERY Q R 0
STATS BIKE
UNDO
QUERY J K 1000
QUIT""")

emit("17_err_syntax_args", "error_handling", "Malformed arity, unknown commands, and missing tokens.",
"""ADD
ADD only_id
UPDATE x 1 2
DEL
QUERY A B
SCHEDULE A B 10
UNDO extra
STATS
BOGUS A B
quit
QUIT""")

emit("18_err_domain_recovery", "error_handling", "Domain validation failures followed by valid recovery.",
"""ADD a1 A B BUS 10 20 100 10
ADD a1 A B METRO 10 20 100 10
UPDATE ghost 1 2 3
DEL ghost
ADD a2 A B FLY 10 20 100 10
ADD a3 A B METRO 10 20 abc 10
ADD a4 A B METRO 10 20 100 10
ADD a5 A B METRO 10 20 100 1000
QUERY A B 100
SCHEDULE A B 100 2
STATS ALL
QUIT""")

rng = random.Random(2026)
lines = []
live = {}
for i in range(1, 301):
    mode = MODES[i % len(MODES)]
    origin = "O" + str((i % 8) + 1)
    dest = "D" + str((i % 7) + 1)
    route_id = "s" + str(i)
    distance = rng.randint(1, 500)
    duration = rng.randint(5, 300)
    cost = rng.randint(0, 3000)
    traffic = rng.randint(0, 100)
    lines.append("ADD %s %s %s %s %d %d %d %d" % (route_id, origin, dest, mode, distance, duration, cost, traffic))
    live[route_id] = (origin, dest)
for step in range(400):
    choice = step % 10
    if choice < 4:
        route_id = "s" + str(rng.randint(1, 300))
        lines.append("UPDATE %s %d %d %d" % (route_id, rng.randint(1, 300), rng.randint(0, 3000), rng.randint(0, 100)))
    elif choice == 4:
        lines.append("QUERY O%d D%d %d" % (rng.randint(1, 8), rng.randint(1, 7), rng.randint(0, 4000)))
    elif choice == 5:
        lines.append("SCHEDULE O%d D%d %d %d" % (rng.randint(1, 8), rng.randint(1, 7), rng.randint(0, 5000), rng.randint(1, 6)))
    elif choice == 6:
        lines.append("STATS " + (MODES[step % 5] if step % 2 == 0 else "ALL"))
    elif choice == 7:
        route_id = "x" + str(step)
        mode = MODES[step % 5]
        origin = "O" + str(rng.randint(1, 8))
        dest = "D" + str(rng.randint(1, 7))
        lines.append("ADD %s %s %s %s %d %d %d %d" % (route_id, origin, dest, mode, rng.randint(1, 500), rng.randint(5, 300), rng.randint(0, 3000), rng.randint(0, 100)))
    elif choice == 8:
        route_id = "s" + str(rng.randint(1, 300))
        lines.append("DEL " + route_id)
    else:
        lines.append("UNDO")
lines.append("STATS ALL")
lines.append("QUIT")
emit("19_stress_scale", "stress", "Seven hundred mixed operations over a growing route store.", "\n".join(lines))

rng2 = random.Random(777)
churn = []
for i in range(1, 121):
    mode = MODES[i % 5]
    churn.append("ADD c%d A%d B%d %s %d %d %d %d" % (i, i % 6, i % 4, mode, rng2.randint(1, 99), rng2.randint(1, 200), rng2.randint(0, 999), rng2.randint(0, 100)))
live_ids = ["c" + str(i) for i in range(1, 121)]
for step in range(380):
    action = step % 8
    if action == 0:
        rid = "c" + str(121 + step)
        churn.append("ADD %s A%d B%d %s %d %d %d %d" % (rid, step % 6, step % 4, MODES[step % 5], rng2.randint(1, 99), rng2.randint(1, 200), rng2.randint(0, 999), rng2.randint(0, 100)))
        live_ids.append(rid)
    elif action == 1:
        churn.append("UPDATE " + rng2.choice(live_ids) + " %d %d %d" % (rng2.randint(1, 200), rng2.randint(0, 999), rng2.randint(0, 100)))
    elif action == 2:
        churn.append("DEL " + rng2.choice(live_ids))
    elif action == 3:
        churn.append("UNDO")
    elif action == 4:
        churn.append("QUERY A%d B%d %d" % (rng2.randint(0, 5), rng2.randint(0, 3), rng2.randint(0, 1200)))
    elif action == 5:
        churn.append("SCHEDULE A%d B%d %d %d" % (rng2.randint(0, 5), rng2.randint(0, 3), rng2.randint(0, 1200), rng2.randint(1, 8)))
    elif action == 6:
        churn.append("STATS " + MODES[step % 5])
    else:
        churn.append("UNDO")
churn.append("STATS ALL")
churn.append("QUIT")
emit("20_stress_adversarial_churn", "stress", "Interleaved additions, deletions, updates, undo, queries, and schedules.", "\n".join(churn))

manifest = {
    "schema_version": "2.0",
    "task_id": "p351_transportation_scheduler",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": records,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(records), "cases")
