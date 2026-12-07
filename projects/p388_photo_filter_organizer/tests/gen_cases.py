"""Deterministic semantic-preservation case generator for p388."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(2026)
CASE_ROWS = []


def emit(case_id, tag, lines, description):
    path = CASES / (case_id + ".in")
    text = "\n".join(lines)
    if text:
        text += "\n"
    path.write_text(text, encoding="utf-8")
    CASE_ROWS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


emit("01_smoke_basic", "smoke", [
    "ADD 101 golden Golden sun,portrait 65 1",
    "ADD 102 film Film grain,vintage 40 0",
    "GET 101",
    "LIST * portrait 0 100",
    "STATS",
    "QUIT",
], "basic import, lookup, filtered listing, and aggregate report")

emit("02_smoke_workflow", "smoke", [
    "ADD 201 clean Clean neutral 50",
    "UPDATE 201 strength 80",
    "UPDATE 201 tags soft,clean",
    "RANK 2 *",
    "BATCH Clean -10",
    "UNDO",
    "GET 201",
    "HISTORY",
    "QUIT",
], "add-update-rank-batch-undo workflow")

emit("03_func_catalog_crud", "functional", [
    "ADD 301 vivid Vivid color,punch 75 1",
    "UPDATE 301 name vivid2",
    "UPDATE 301 category Color",
    "UPDATE 301 favorite 0",
    "GET 301",
    "UPDATE 301 tags -",
    "UPDATE 301 strength 0",
    "GET 301",
    "DELETE 301",
    "GET 301",
    "UNDO",
    "GET 301",
    "QUIT",
], "every mutable field, delete, and rollback of delete")

emit("04_func_search_matrix", "functional", [
    "ADD 401 red_soft Alpha red,warm 20 1",
    "ADD 402 blue_soft Beta red,cool 55 0",
    "ADD 403 cyan Beta blue,cool 80 0",
    "ADD 404 deep Alpha blue,warm 100 1",
    "ADD 405 mono Gamma mono 0 0",
    "ADD 406 grain Gamma mono 50 1",
    "LIST * * 0 100",
    "LIST Alpha * 0 100",
    "LIST * cool 0 100",
    "LIST * * 40 80",
    "LIST * warm 50 100",
    "STATS",
    "QUIT",
], "category, tag, and inclusive strength-range combinations")

emit("05_func_ranking_tiebreak", "functional", [
    "ADD 501 aa Cat t1 50 0",
    "ADD 502 bb Cat t2 50 0",
    "ADD 503 cc Cat t1,t2 35 1",
    "ADD 504 dd Dog t1 50 0",
    "RANK 10 *",
    "RANK 2 *",
    "RANK 10 Cat",
    "STATS",
    "QUIT",
], "score ordering with duplicate-score id tie-breaks and category scoping")

emit("06_func_stats_aggregates", "functional", [
    "ADD 601 alpha Alpha a,b 30 0",
    "ADD 602 beta Beta a 70 1",
    "ADD 603 gamma Gamma b 90 0",
    "ADD 604 delta Alpha c 10 1",
    "ADD 605 epsilon Beta a,b,c 50 0",
    "STATS *",
    "STATS Alpha",
    "STATS Missing",
    "QUIT",
], "odd median, empty subset, favorites, tags, and tie-broken top category")

emit("07_func_batch_clamp_undo", "functional", [
    "ADD 701 a Warm t 10 0",
    "ADD 702 b Warm t 90 0",
    "ADD 703 c Cool t 50 1",
    "BATCH Warm 30",
    "LIST Warm * 0 100",
    "BATCH * -100",
    "STATS",
    "UNDO",
    "GET 702",
    "UNDO",
    "GET 702",
    "QUIT",
], "clamped positive/negative batch edits and multi-level replay")

emit("08_func_update_rollback_chain", "functional", [
    "ADD 801 base Base x 44 0",
    "UPDATE 801 name n1",
    "UPDATE 801 strength 12",
    "UPDATE 801 tags x,y",
    "UPDATE 801 favorite 1",
    "UNDO",
    "UNDO",
    "GET 801",
    "UPDATE 801 category New",
    "UNDO",
    "LIST * * 0 100",
    "QUIT",
], "chained field updates restored in exact inverse order")

emit("09_func_cross_command_visibility", "functional", [
    "ADD 901 one Alpha t 20 0",
    "ADD 902 two Beta u 70 1",
    "ADD 903 three Alpha v 40 0",
    "DELETE 902",
    "LIST * * 0 100",
    "STATS",
    "ADD 902 two Beta u,w 95 0",
    "GET 902",
    "RANK 3 Alpha",
    "QUIT",
], "delete and re-add visibility across list, stats, and rank")

emit("10_func_rank_topk_limit", "functional", [
    "ADD 1001 alpha Alpha t 90 0",
    "ADD 1002 beta Beta t 90 0",
    "ADD 1003 gamma Gamma t 90 0",
    "RANK 1 *",
    "RANK 99 *",
    "RANK 2 Missing",
    "GET 1002",
    "QUIT",
], "top-k truncation, oversized k, and empty category ranking")

emit("11_func_history_depth", "functional",
    ["ADD %d item%d Cat t 50" % (1100 + n, n) for n in range(70)] + [
    "HISTORY",
] + ["UNDO"] * 66 + [
    "HISTORY",
    "COUNTCHECK",
    "LIST * * 0 100",
    "STATS",
    "QUIT",
], "bounded 64-snapshot undo stack drops the oldest record")

emit("12_edge_empty", "boundary", ["", "   ", "\t", ""],
     "empty and whitespace-only stdin produces no output")

emit("13_edge_thresholds", "boundary", [
    "ADD 1301 zero Zero t 0 0",
    "ADD 1302 full Full t 100 1",
    "LIST * * 0 0",
    "LIST * * 100 100",
    "LIST * * 0 100",
    "UPDATE 1301 strength 100",
    "BATCH * -100",
    "LIST * * 0 0",
    "UPDATE 1302 strength 0",
    "BATCH * 100",
    "STATS",
    "QUIT",
], "exact 0/100 boundaries and both clamp directions")

emit("14_edge_zero_neg_extremes", "boundary", [
    "ADD -1 neg Zero - 50",
    "ADD 1401 zero Zero - 0 0",
    "ADD 1402 high Other t 100 1",
    "UPDATE 1401 strength -5",
    "UPDATE 1401 favorite 2",
    "BATCH * -100",
    "BATCH * 100",
    "GET 1402",
    "STATS",
    "QUIT",
], "zero, negative, and maximum-strength extremes")

emit("15_edge_single_and_ties", "boundary", [
    "ADD 1501 solo Solo t 50 1",
    "GET 1501",
    "RANK 1 *",
    "STATS",
    "ADD 1502 twin Solo t 50 0",
    "RANK 2 Solo",
    "STATS Solo",
    "DELETE 1501",
    "STATS Solo",
    "QUIT",
], "single-record reports and equal-score tie ordering")

emit("16_cf_early_exits", "control_flow", [
    "ADD 1601 first Cat t 25 0",
    "GET 1601",
    "",
    "QUIT",
    "ADD 1602 ignored Cat t 99 1",
    "STATS",
], "blank-line skip followed by immediate quit and ignored trailing input")

emit("17_cf_loop_continue_break", "control_flow", [
    "ADD 1701 p Cat t 30 0",
    "ADD 1702 q Cat u 90 0",
    "ADD 1703 r Other t 60 0",
    "BATCH Missing 50",
    "BATCH Cat -25",
    "LIST * * 0 100",
    "UNDO",
    "BATCH * 100",
    "LIST * * 0 100",
    "UNDO",
    "STATS Other",
    "QUIT",
], "empty-selection continue path, wildcard batch, and repeated undo")

emit("18_err_syntax_args", "error_handling", [
    "ADD 1801 good Cat t 50",
    "ADD",
    "ADD 1802 only",
    "ADD x name Cat - 50",
    "ADD 1803 n Cat t 1 2",
    "UPDATE 1801 score 3",
    "UPDATE 1801 strength abc",
    "LIST * * x 10",
    "RANK 0 *",
    "GET -1",
    "NOPE",
    "QUIT",
], "unknown command, arity, numeric syntax, field, and range diagnostics")

emit("19_err_domain_recovery", "error_handling", [
    "ADD 1901 good Cat t 50",
    "DELETE 999",
    "UPDATE 999 name x",
    "GET 999",
    "ADD 1901 dup Cat t 50",
    "BATCH Missing 10",
    "UNDO",
    "ADD 1902 recovered Cat t 70 1",
    "LIST Cat * 0 100",
    "STATS",
    "QUIT",
], "missing ids, duplicate id, no-op batch, then valid recovery")

emit("20_err_capacity_recovery", "error_handling",
    ["ADD %d bulk%d Bulk t%d %d" % (2000 + n, n, n % 4, n % 101) for n in range(200)] + [
    "ADD 2201 overflow Bulk t0 50",
    "GET 2000",
    "DELETE 2000",
    "ADD 2201 refill Bulk t1 60",
    "GET 2201",
    "STATS Bulk",
    "QUIT",
], "capacity rejection followed by delete and successful refill")

stress_a = []
for n in range(120):
    stress_a.append("ADD %d item%d %s t%d %d %d" % (
        3000 + n, n, RNG.choice(["Warm", "Cool", "Mono", "Vivid"]),
        RNG.randrange(4), RNG.randrange(101), RNG.randrange(2)))
for n in range(120):
    fid = 3000 + RNG.randrange(120)
    field = RNG.choice(["strength", "favorite", "tags", "name"])
    if field == "strength":
        value = str(RNG.randrange(101))
    elif field == "favorite":
        value = str(RNG.randrange(2))
    elif field == "tags":
        value = "t%d,t%d" % (RNG.randrange(5), RNG.randrange(5))
    else:
        value = "n%d" % n
    stress_a.append("UPDATE %d %s %s" % (fid, field, value))
for n in range(80):
    stress_a.append("LIST %s %s %d 100" % (
        RNG.choice(["*", "Warm", "Cool", "Mono"]),
        RNG.choice(["*", "t0", "t1", "t2"]), RNG.randrange(80)))
for n in range(60):
    stress_a.append("RANK %d %s" % (RNG.randrange(1, 30), RNG.choice(["*", "Warm", "Cool"])))
for n in range(50):
    stress_a.append("STATS %s" % RNG.choice(["*", "Warm", "Cool", "Mono"]))
for n in range(100):
    stress_a.append("BATCH %s %d" % (RNG.choice(["*", "Warm", "Cool"]), RNG.randrange(-40, 41)))
for n in range(70):
    stress_a.append("UNDO")
stress_a.append("QUIT")
assert 500 <= len(stress_a) <= 800
emit("21_stress_scale", "stress", stress_a,
     "600 deterministic mixed commands over a 120-filter catalog")

stress_b = []
live = []
for round_no in range(250):
    if round_no % 3 == 0 or not live:
        fid = 4000 + round_no
        live.append(fid)
        stress_b.append("ADD %d churn%d %s t%d %d %d" % (
            fid, round_no, RNG.choice(["Warm", "Cool", "Mono"]),
            RNG.randrange(3), RNG.randrange(101), RNG.randrange(2)))
    elif round_no % 3 == 1:
        fid = RNG.choice(live)
        stress_b.append("UPDATE %d strength %d" % (fid, RNG.randrange(101)))
    else:
        fid = RNG.choice(live)
        stress_b.append("DELETE %d" % fid)
        live.remove(fid)
    action = RNG.randrange(4)
    if action == 0:
        stress_b.append("UNDO")
    elif action == 1:
        stress_b.append("LIST * * %d %d" % (RNG.randrange(50), RNG.randrange(50, 101)))
    elif action == 2:
        stress_b.append("RANK %d *" % RNG.randrange(1, 8))
    else:
        stress_b.append("STATS %s" % RNG.choice(["*", "Warm", "Cool"]))
    if round_no % 11 == 0:
        stress_b.append("HISTORY")
stress_b.append("QUIT")
assert 500 <= len(stress_b) <= 800
emit("22_stress_adversarial_churn", "stress", stress_b,
     "interleaved create/update/delete/undo/query churn")

manifest = {
    "schema_version": "2.0",
    "task_id": "p388_photo_filter_organizer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASE_ROWS,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("wrote %d cases" % len(CASE_ROWS))
