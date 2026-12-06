import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
rng = random.Random(2026)


def add_case(records, case_id, tag, description, text):
    lines = [line.rstrip() for line in text.strip("\n").split("\n")]
    body = "\n".join(lines) + "\n"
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


def make_stress_scale():
    lines = ["INIT"]
    dates = []
    for i in range(60):
        event_id = 1000 + i
        date = 20260101 + i
        dates.append(date)
        sport = ("tennis", "soccer", "swimming")[i % 3]
        place = ("arena", "park", "pool", "hall")[i % 4]
        lines.append("ADD_EVENT %d %s %d %s 100" % (event_id, sport, date, place))
    for i in range(60):
        event_id = 1000 + i
        lines.append("REGISTER %d %d 10" % (event_id, 5000 + i * 2))
        lines.append("REGISTER %d %d 10" % (event_id, 5001 + i * 2))
        lines.append("ASSIGN %d ref_%d" % (event_id, i % 7))
        lines.append("RESULT %d %d %d" % (event_id, i % 5, (i * 2) % 5))
    for i in range(200):
        if i % 2 == 0:
            lines.append("STATS")
        else:
            lines.append("LIST DATE %d" % dates[i % 60])
    for i in range(30):
        sport = ("tennis", "soccer", "swimming")[i % 3]
        lines.append("LIST SPORT " + sport)
    lines.append("QUIT")
    return "\n".join(lines)


def make_churn():
    lines = ["INIT"]
    for i in range(21):
        event_id = 300 + i
        date = 20270101 + i
        team_a = 10000 + i * 10 + 1
        team_b = 10000 + i * 10 + 2
        lines.append("ADD_EVENT %d handball %d court 40" % (event_id, date))
        lines.append("REGISTER %d %d 4" % (event_id, team_a))
        lines.append("UNDO")
        lines.append("REGISTER %d %d 4" % (event_id, team_a))
        lines.append("REGISTER %d %d 5" % (event_id, team_b))
        lines.append("UNDO")
        lines.append("REGISTER %d %d 5" % (event_id, team_b))
        lines.append("ASSIGN %d official" % event_id)
        lines.append("UNDO")
        lines.append("ASSIGN %d official" % event_id)
        lines.append("RESULT %d %d %d" % (event_id, i % 4, (i + 2) % 4))
        lines.append("UNDO")
        lines.append("RESULT %d %d %d" % (event_id, i % 4, (i + 2) % 4))
        lines.append("LIST DATE %d" % date)
        lines.append("STATS")
        lines.append("REMOVE %d" % event_id)
        lines.append("STATS")
        lines.append("UNDO")
    for i in range(30):
        if i % 3 == 0:
            lines.append("LIST ALL")
        elif i % 3 == 1:
            lines.append("LIST SPORT handball")
        else:
            lines.append("STATS")
    lines.append("UNDO")
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines)


def build():
    CASES.mkdir(parents=True, exist_ok=True)
    records = []
    add_case(records, "01_smoke_basic", "smoke", "Basic event lifecycle and report", """
INIT
ADD_EVENT 1 basketball 20260301 arena 30
REGISTER 1 101 10
REGISTER 1 102 12
ASSIGN 1 refA
RESULT 1 88 80
LIST ALL
STATS
QUIT
""")
    add_case(records, "02_smoke_workflow", "smoke", "Multi-event workflow with result undo and removal undo", """
INIT
ADD_EVENT 2 football 20260401 stadium 50
ADD_EVENT 3 tennis 20260315 court 8
REGISTER 2 201 11
REGISTER 2 202 12
REGISTER 3 301 4
REGISTER 3 302 4
ASSIGN 2 center
ASSIGN 3 chair
RESULT 2 2 1
LIST SPORT football
STATS
UNDO
LIST ALL
REMOVE 2
LIST ALL
UNDO
STATS
QUIT
""")
    add_case(records, "03_func_capacity_boundaries", "functional", "Capacity filled exactly then rejected", """
INIT
ADD_EVENT 10 swimming 20260510 pool 100
REGISTER 10 1 60
REGISTER 10 2 40
LIST ALL
REGISTER 10 3 1
STATS
ASSIGN 10 judge
RESULT 10 0 3
LIST ALL
STATS
QUIT
""")
    add_case(records, "04_func_duplicate_and_update", "functional", "Duplicate, conflict, result state and delete not found", """
INIT
ADD_EVENT 20 hockey 20260601 rink 40
REGISTER 20 201 10
REGISTER 20 201 5
ASSIGN 20 headref
ASSIGN 20 second
RESULT 20 2 2
RESULT 20 3 3
REMOVE 20
REMOVE 20
LIST ALL
STATS
QUIT
""")
    add_case(records, "05_func_sort_tiebreak", "functional", "Schedule sorted by date then id across filters", """
INIT
ADD_EVENT 32 soccer 20260710 park 30
ADD_EVENT 31 soccer 20260710 park 30
ADD_EVENT 40 tennis 20260601 club 20
ADD_EVENT 35 soccer 20260801 field 30
LIST ALL
LIST SPORT soccer
LIST DATE 20260710
LIST LOC park
STATS
QUIT
""")
    add_case(records, "06_func_registration_rollback", "functional", "Chained undo unwinds result, official and registrations", """
INIT
ADD_EVENT 45 cycling 20260715 road 35
REGISTER 45 451 8
REGISTER 45 452 9
ASSIGN 45 marshal
RESULT 45 7 5
LIST ALL
UNDO
LIST ALL
UNDO
UNDO
STATS
UNDO
STATS
UNDO
STATS
QUIT
""")
    add_case(records, "07_func_remove_restore", "functional", "Remove snapshots full event and undo restores it", """
INIT
ADD_EVENT 50 baseball 20260901 diamond 25
REGISTER 50 501 9
REGISTER 50 502 8
ASSIGN 50 ump
RESULT 50 5 4
REMOVE 50
STATS
UNDO
LIST ALL
STATS
REMOVE 50
UNDO
LIST ALL
QUIT
""")
    add_case(records, "08_func_top_score_tie", "functional", "Highest total score uses smaller event id as tie break", """
INIT
ADD_EVENT 62 soccer 20261002 east 30
ADD_EVENT 61 soccer 20261001 west 30
ADD_EVENT 64 soccer 20261003 north 30
REGISTER 62 621 5
REGISTER 62 622 5
REGISTER 61 611 5
REGISTER 61 612 5
REGISTER 64 641 5
REGISTER 64 642 5
ASSIGN 62 r2
ASSIGN 61 r1
ASSIGN 64 r4
RESULT 62 4 3
RESULT 61 3 4
RESULT 64 1 1
STATS
REMOVE 61
STATS
UNDO
STATS
QUIT
""")
    add_case(records, "09_func_mixed_filters", "functional", "Empty and non-empty sport, location and date filters", """
INIT
ADD_EVENT 71 swimming 20261101 pool 40
ADD_EVENT 72 swimming 20261102 pool 40
ADD_EVENT 73 tennis 20261103 court 20
REGISTER 71 711 8
ASSIGN 71 coach
LIST SPORT swimming
LIST SPORT fencing
LIST DATE 20261103
LIST DATE 20261104
LIST LOC pool
LIST LOC gym
STATS
REMOVE 71
LIST SPORT swimming
STATS
UNDO
LIST ALL
QUIT
""")
    add_case(records, "10_func_avg_and_status", "functional", "Integer average and open/full/played status transitions", """
INIT
ADD_EVENT 81 track 20261201 oval 10
ADD_EVENT 82 track 20261202 oval 5
REGISTER 81 811 1
REGISTER 81 812 2
REGISTER 81 813 4
REGISTER 82 821 5
LIST ALL
STATS
UNDO
LIST ALL
REGISTER 82 822 1
LIST ALL
STATS
QUIT
""")
    add_case(records, "11_edge_empty", "boundary", "Empty and whitespace-only stdin produces no output", "\n   \n\t\n  ")
    add_case(records, "12_edge_thresholds", "boundary", "Exact inclusive limits and one-past rejections", """
INIT
ADD_EVENT 1 x 1 y 1
REGISTER 1 1 1
REGISTER 1 2 1
LIST ALL
ASSIGN 1 r
RESULT 1 0 1000
ADD_EVENT 999999 x 99991231 y 1000
REGISTER 999999 2 0
REGISTER 999999 2 -5
REGISTER 999999 2 100
ASSIGN 999999 r
RESULT 999999 1000 0
LIST ALL
STATS
QUIT
""")
    add_case(records, "13_edge_zero_neg_extremes", "boundary", "Zero and negative identifiers, dates, capacity and scores", """
INIT
ADD_EVENT 0 x 1 y 1
ADD_EVENT -1 x 1 y 1
ADD_EVENT 1 x 0 y 1
ADD_EVENT 1 x 1 y 0
ADD_EVENT 1 x -5 y 1
REGISTER -1 2 1
REGISTER 1 -2 1
REGISTER 1 2 0
REGISTER 1 2 -1
ASSIGN -1 r
RESULT -1 0 0
RESULT 1 -1 0
ADD_EVENT 2 x 1 y 1
REGISTER 2 3 1
REGISTER 2 4 0
ASSIGN 2 r
RESULT 2 0 0
LIST ALL
STATS
QUIT
""")
    add_case(records, "14_edge_single_and_ties", "boundary", "Single team cannot finish and tied score is allowed", """
INIT
ADD_EVENT 90 tennis 20260102 court 5
REGISTER 90 901 5
ASSIGN 90 ref
RESULT 90 2 2
REGISTER 90 902 1
RESULT 90 2 2
LIST ALL
STATS
UNDO
LIST ALL
QUIT
""")
    add_case(records, "15_cf_early_exits", "control_flow", "Commands before init, extra args, blank lines and QUIT short circuit", """
QUIT extra
ADD_EVENT 1 x 1 y 1
INIT extra
INIT
ADD_EVENT 95 basketball 20260202 gym 20

REGISTER 95 951 5
REGISTER 95 952 5
STATS extra
LIST
LIST ALL
QUIT
ADD_EVENT 96 ignored 20260203 gym 20
""")
    add_case(records, "16_cf_loop_continue_break", "control_flow", "Interleaved valid, malformed and filtered commands", """
INIT
ADD_EVENT 96 soccer 20260210 north 20
REGISTER 96 961 3
REGISTER 96 961 3
ASSIGN 96 ref
RESULT 96 1 1
LIST SPORT soccer
LIST SPORT @@@
LIST DATE nope
LIST DATE 20260210
STATS
UNDO
LIST DATE 20260210
REMOVE 96
LIST ALL
UNDO
LIST ALL
QUIT
""")
    add_case(records, "17_err_syntax_args", "error_handling", "Arity, token type and word validation followed by recovery", """
INIT
ADD_EVENT
ADD_EVENT a b c d e
ADD_EVENT 1 tennis 20260101 @@@ 20
ADD_EVENT 1 tennis 20260101 court -2
REGISTER 1 2 x
REGISTER 1 2
ASSIGN 1
ASSIGN 1 @@@
RESULT 1 2
RESULT 1 2 3 4
REMOVE
REMOVE x
UNDO extra
STATS extra
LIST INVALID
LIST DATE nope
ADD_EVENT 2 tennis 20260102 court 20
REGISTER 2 21 5
LIST ALL
STATS
QUIT
""")
    add_case(records, "18_err_domain_recovery", "error_handling", "Missing ids, invalid states and undo-empty recovery", """
INIT
UNDO
REGISTER 404 1 5
ASSIGN 404 ref
RESULT 404 1 0
ADD_EVENT 3 soccer 20260103 field 10
REGISTER 3 31 4
ASSIGN 3 ref
RESULT 3 1 0
REGISTER 3 32 1
ASSIGN 3 ref2
RESULT 3 2 2
REMOVE 404
UNDO
STATS
LIST ALL
REMOVE 3
STATS
UNDO
STATS
QUIT
""")
    add_case(records, "19_stress_scale", "stress", "501 deterministic commands over sixty events and reports", make_stress_scale())
    add_case(records, "20_stress_adversarial_churn", "stress", "Interleaved add, mutate, undo, remove and query churn", make_churn())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p067_sport_event_organizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    return len(records), sum(len(x["description"].split()) for x in records)


if __name__ == "__main__":
    count, words = build()
    print("generated", count, "cases", "rng", rng.randint(1, 1000), "words", words)
