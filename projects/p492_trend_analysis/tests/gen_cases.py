import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
CATS = [
    "politics",
    "sports",
    "entertainment",
    "technology",
    "business",
    "health",
    "science",
    "world",
]

ENTRIES = []


def emit(cid, tag, desc, body):
    if isinstance(body, list):
        text = "\n".join(body) + "\n"
    else:
        text = body
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    ENTRIES.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        }
    )


def smoke_basic():
    body = [
        "ADD a1 rally_turnout politics 4200 15",
        "ADD a2 derby_final sports 8100 40",
        "VIEW a1 40",
        "TOPN 2",
        "STATS",
        "CAT sports",
        "QUIT",
    ]
    emit("01_smoke_basic", "smoke", "Add two articles, view, rank and aggregate", body)


def smoke_workflow():
    body = [
        "ADD b1 chip_launch technology 9900 55",
        "ADD b2 budget_bill politics 3300 -20",
        "UPD b2 5600 5",
        "DEL b1",
        "UNDO",
        "TOPN 3",
        "RANGE 3000 6000",
        "STATS",
    ]
    emit("02_smoke_workflow", "smoke", "Full mutation workflow with rollback", body)


def func_crud_cycle():
    body = [
        "ADD c1 market_open business 1500 10",
        "ADD c2 goal_replay sports 2500 -5",
        "ADD c3 studio_album entertainment 1800 60",
        "VIEW c2 12",
        "UPD c1 3100 -15",
        "DEL c3",
        "TOPN 3",
        "CAT business",
        "STATS",
        "UNDO",
        "TOPN 3",
        "UPD c1 3100 -15",
    ]
    emit("03_func_crud_cycle", "functional", "Create, update, view delete and rollback", body)


def func_ranking_ties():
    body = [
        "ADD a1 topic_one politics 1050 0",
        "ADD c9 topic_two politics 1050 0",
        "ADD b4 topic_three sports 1000 8",
        "ADD z2 topic_four world 900 48",
        "TOPN 5",
        "ADD m1 topic_five health 800 0",
        "VIEW m1 100",
        "TOPN 10",
    ]
    emit("04_func_ranking_ties", "functional", "Equal trend scores resolved by score then id", body)


def func_categories():
    body = [
        "ADD p1 vote_law politics 5000 30",
        "ADD p2 poll_surge politics 7000 -100",
        "ADD s1 cup_final sports 9000 100",
        "ADD s2 trade_deal sports 1000 -3",
        "ADD s3 injury_news sports 4000 1",
        "ADD t1 ai_model technology 8800 25",
        "CAT politics",
        "CAT sports",
        "CAT technology",
        "CAT health",
        "STATS",
    ]
    emit("05_func_categories", "functional", "Per category totals and truncated averages", body)


def func_range_filters():
    body = [
        "ADD r1 low_edge politics 0 0",
        "ADD r2 mid_a sports 2500 5",
        "ADD r3 mid_b technology 2500 -5",
        "ADD r4 high_edge world 99999 0",
        "ADD r5 cap_edge business 100000 0",
        "RANGE 0 100000",
        "RANGE 2500 2500",
        "RANGE 2501 2500",
        "RANGE 0 0",
        "RANGE 99999 100000",
    ]
    emit("06_func_range_filters", "functional", "Inclusive range scans with empty windows", body)


def func_undo_chain():
    body = [
        "ADD u1 first_topic politics 1200 10",
        "VIEW u1 7",
        "UPD u1 3400 -40",
        "ADD u2 second_topic sports 5000 20",
        "DEL u1",
        "TOPN 3",
        "UNDO",
        "TOPN 3",
        "UNDO",
        "UNDO",
        "TOPN 3",
        "STATS",
        "UNDO",
        "UNDO",
        "STATS",
        "UNDO",
        "UNDO",
    ]
    emit("07_func_undo_chain", "functional", "Five deep rollback replay with state checks", body)


def func_view_caps():
    body = [
        "ADD v1 viral_story entertainment 6000 5",
        "VIEW v1 1000000",
        "VIEW v1 1000000",
        "VIEW v1 1000000",
        "VIEW v1 99999999",
        "VIEW v1 1",
        "STATS",
        "TOPN 1",
    ]
    emit("08_func_view_caps", "functional", "View counter saturation and cap rejection", body)


def func_stats_median():
    body = [
        "ADD m1 alpha politics 1000 10",
        "ADD m2 beta politics 2000 20",
        "STATS",
        "ADD m3 gamma politics 9000 30",
        "STATS",
        "ADD m4 delta politics 4000 -10",
        "STATS",
        "UPD m2 8000 20",
        "STATS",
    ]
    emit("09_func_stats_median", "functional", "Median and mean across even and odd sizes", body)


def func_cross_state():
    body = [
        "ADD x1 first_run science 7000 0",
        "ADD x2 second_run science 3000 0",
        "VIEW x1 25",
        "DEL x1",
        "TOPN 2",
        "ADD x1 rebooted science 1000 -50",
        "TOPN 2",
        "STATS",
        "UNDO",
        "TOPN 2",
        "UNDO",
        "TOPN 2",
    ]
    emit("10_func_cross_state", "functional", "Delete, re-add and undo across command types", body)


def edge_empty():
    emit("11_edge_empty", "boundary", "Whitespace only stdin exits zero with no output", ["", "   ", "\t\t", "  "])


def edge_thresholds():
    body = [
        "ADD t1 zero_score politics 0 0",
        "ADD t2 max_score politics 100000 100",
        "ADD t3 over_score politics 100001 0",
        "ADD t4 neg_score politics -1 0",
        "ADD t5 over_sent politics 1000 101",
        "ADD t6 low_sent politics 1000 -101",
        "RANGE 100000 100000",
        "TOPN 100",
        "TOPN 0",
        "TOPN 101",
        "TOPN abc",
    ]
    for _ in range(100):
        body.append("VIEW t1 1000000")
    body.append("VIEW t1 1")
    body.append("STATS")
    emit("12_edge_thresholds", "boundary", "Exact score, sentiment, k and view boundaries", body)


def edge_extremes():
    body = [
        "ADD n1 nothing_happened politics 0 -100",
        "ADD n2 quiet_day world 0 0",
        "ADD n3 bad_news business 1 -100",
        "CAT politics",
        "CAT world",
        "STATS",
        "TOPN 3",
        "RANGE 0 0",
    ]
    emit("13_edge_zero_neg_extremes", "boundary", "Zero scores, negative trends and negative averages", body)


def edge_single():
    body = [
        "ADD q1 only_article health 5000 0",
        "TOPN 5",
        "STATS",
        "CAT health",
        "RANGE 5000 5000",
        "ADD q2 twin_a health 5000 0",
        "TOPN 5",
        "STATS",
        "UNDO",
        "TOPN 5",
    ]
    emit("14_edge_single_and_ties", "boundary", "Single article and duplicate trend ties", body)


def cf_early_exits():
    body = [
        "ADD",
        "ADD e1",
        "ADD e1 topic 100 0",
        "ADD e1 topic politics 100 0",
        "ADD e1 topic politics 100 0",
        "UPD missing_id 10 10",
        "QUIT extra",
        "VIEW e1 5",
        "DEL missing_id",
        "QUIT",
        "ADD never_runs politics 1 1",
    ]
    emit("15_cf_early_exits", "control_flow", "Guard clauses, argument errors and QUIT short circuit", body)


def cf_loop_control():
    body = []
    for i in range(1, 41):
        cat = CATS[i % 8]
        score = (i * 137) % 20000
        sent = (i % 200) - 100
        body.append("ADD g%02d topic_%d %s %d %d" % (i, i, cat, score, sent))
        if i % 7 == 0:
            body.append("BADLINE")
        if i % 11 == 0:
            body.append("UPD g%02d abc 5" % i)
        if i % 13 == 0:
            body.append("VIEW g%02d 5000" % i)
    body.append("RANGE 0 100000")
    body.append("TOPN 12")
    body.append("STATS")
    emit("16_cf_loop_continue_break", "control_flow", "Long add scan with interleaved invalid lines", body)


def err_syntax():
    body = [
        "BOGUS",
        "ADD",
        "ADD i1",
        "ADD i1 topic",
        "ADD i1 topic politics",
        "ADD i1 topic politics ten 0",
        "ADD i1 topic politics 100 zero",
        "UPD",
        "UPD i1 5",
        "UPD i1 abc 1",
        "VIEW",
        "VIEW i1",
        "VIEW i1 -5",
        "VIEW i1 1.5",
        "DEL",
        "DEL i1 extra",
        "UNDO 1",
        "TOPN",
        "TOPN abc",
        "TOPN 0",
        "TOPN -3",
        "RANGE",
        "RANGE 0",
        "RANGE 0 abc",
        "RANGE abc 10",
        "RANGE 10 5",
        "CAT",
        "CAT bogus_cat",
        "STATS extra",
        "ADD @x topic politics 1 1",
        "DEL @x",
    ]
    emit("17_err_syntax_args", "error_handling", "Unknown commands and malformed argument lists", body)


def err_domain():
    body = [
        "ADD bad$id topic politics 100 0",
        "DEL bad$id",
        "ADD h1 slash/topic politics 100 0",
        "ADD this_id_is_way_too_long politics 100 0",
        "ADD h2 topic_ok fakecat 100 0",
        "ADD h3 topic_ok politics 100 0",
        "ADD h3 other_topic politics 200 0",
        "UPD ghost 100 0",
        "VIEW ghost 5",
        "DEL ghost",
        "TOPN 1",
        "ADD h4 topic_fine sports 2500 -10",
        "UPD h3 3000 50",
        "TOPN 2",
        "CAT politics",
        "STATS",
    ]
    emit("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery", body)


def stress_scale():
    rng = random.Random(2026)
    body = []
    for i in range(1, 81):
        cat = CATS[rng.randrange(len(CATS))]
        score = rng.randrange(0, 100001)
        sent = rng.randrange(-100, 101)
        body.append("ADD s%03d story_%d %s %d %d" % (i, i, cat, score, sent))
    for i in range(1, 81):
        if i % 3 == 0:
            body.append("VIEW s%03d %d" % (i, rng.randrange(0, 20000)))
        if i % 5 == 0:
            body.append("UPD s%03d %d %d" % (i, rng.randrange(0, 100001), rng.randrange(-100, 101)))
        if i % 11 == 0:
            body.append("DEL s%03d" % i)
    for _ in range(260):
        kind = rng.randrange(6)
        idx = rng.randrange(1, 81)
        if kind == 0:
            body.append("VIEW s%03d %d" % (idx, rng.randrange(0, 5000)))
        elif kind == 1:
            body.append("UPD s%03d %d %d" % (idx, rng.randrange(0, 100001), rng.randrange(-100, 101)))
        elif kind == 2:
            body.append("TOPN %d" % rng.randrange(1, 16))
        elif kind == 3:
            lo = rng.randrange(0, 90000)
            body.append("RANGE %d %d" % (lo, lo + rng.randrange(0, 10000)))
        elif kind == 4:
            body.append("CAT %s" % CATS[rng.randrange(len(CATS))])
        else:
            body.append("STATS")
    body.append("TOPN 20")
    body.append("STATS")
    emit("19_stress_scale", "stress", "Large deterministic dataset with 700+ commands", body)


def stress_churn():
    rng = random.Random(777)
    body = []
    for i in range(1, 51):
        cat = CATS[i % 8]
        body.append("ADD k%03d churn_%d %s %d %d" % (i, i, cat, i * 97 % 100001, i % 200 - 100))
    for step in range(460):
        kind = rng.randrange(9)
        idx = rng.randrange(1, 61)
        if kind == 0:
            body.append("ADD k%03d churn_%d %s %d %d" % (idx, step, CATS[step % 8], rng.randrange(0, 100001), rng.randrange(-100, 101)))
        elif kind == 1:
            body.append("UPD k%03d %d %d" % (idx, rng.randrange(0, 100001), rng.randrange(-100, 101)))
        elif kind == 2:
            body.append("VIEW k%03d %d" % (idx, rng.randrange(0, 1000000)))
        elif kind == 3:
            body.append("DEL k%03d" % idx)
        elif kind == 4:
            body.append("UNDO")
        elif kind == 5:
            body.append("TOPN %d" % rng.randrange(1, 31))
        elif kind == 6:
            body.append("CAT %s" % CATS[rng.randrange(len(CATS))])
        elif kind == 7:
            lo = rng.randrange(0, 95000)
            body.append("RANGE %d %d" % (lo, lo + rng.randrange(0, 5000)))
        else:
            body.append("STATS")
    body.append("TOPN 15")
    emit("20_stress_adversarial_churn", "stress", "Interleaved add/update/delete/undo churn", body)


def err_undo_depth():
    body = [
        "UNDO",
        "UNDO",
        "ADD w1 topic_a politics 100 0",
        "UNDO",
        "UNDO",
        "ADD w2 topic_b sports 200 0",
        "VIEW w2 3",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO 2",
    ]
    emit("21_err_undo_depth", "error_handling", "Undo on empty history and argument rejection", body)


def edge_full_span():
    body = []
    for i in range(1, 31):
        score = [0, 100000, 50000, 25000, 75000][i % 5]
        if i % 4 == 0:
            score = 50000
        body.append("ADD f%02d span_%d %s %d %d" % (i, i, CATS[i % 8], score, i % 41 - 20))
    body.append("RANGE 0 100000")
    body.append("RANGE 50000 50000")
    body.append("RANGE 0 0")
    body.append("RANGE 100000 100000")
    body.append("TOPN 100")
    body.append("STATS")
    emit("22_edge_full_span", "boundary", "Full span range scan with score clusters", body)


def main():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    smoke_basic()
    smoke_workflow()
    func_crud_cycle()
    func_ranking_ties()
    func_categories()
    func_range_filters()
    func_undo_chain()
    func_view_caps()
    func_stats_median()
    func_cross_state()
    edge_empty()
    edge_thresholds()
    edge_extremes()
    edge_single()
    cf_early_exits()
    cf_loop_control()
    err_syntax()
    err_domain()
    err_undo_depth()
    stress_scale()
    stress_churn()
    edge_full_span()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p492_trend_analysis",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(ENTRIES))


if __name__ == "__main__":
    main()
