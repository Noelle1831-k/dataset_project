"""Generate deterministic protocol cases and the Model-B manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
MANIFEST = []


def add_case(case_id, tag, description, lines):
    """Write one input file and register its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def scene_line(ident, start, end, score, label):
    """Build a valid REGISTER line."""
    return "REGISTER id={} start={} end={} score={} label={}".format(ident, start, end, score, label)


# smoke
add_case("01_smoke_basic", "smoke", "Register two scenes and summarize the empty-safe viewer.", [
    "REGISTER id=scene_a start=0 end=1200 score=8200 label=opening",
    "REGISTER id=scene_b start=1200 end=3000 score=6400 label=dialogue",
    "FILTER sort=start order=asc",
    "REPORT",
    "EXIT",
])
add_case("02_smoke_workflow", "smoke", "Run a compact CRUD, rollback, query workflow.", [
    scene_line("open", 0, 2000, 9100, "title"),
    scene_line("walk", 2000, 4600, 7300, "street"),
    scene_line("talk", 4600, 6200, 5100, "dialogue"),
    "UPDATE id=talk score=6200 label=conversation",
    "REMOVE id=walk",
    "ROLLBACK n=1",
    "FILTER min_score=5000 sort=score order=desc",
    "LEADERBOARD k=2",
    "REPORT",
    "QUIT",
])

# functional
add_case("03_func_register_update", "functional", "Exercise full and partial update replacements.", [
    scene_line("a", 10, 900, 1200, "wide"),
    scene_line("b", 900, 1800, 4500, "close"),
    "UPDATE id=a start=20 end=950 score=3400 label=pan",
    "UPDATE id=b end=2100",
    "UPDATE id=a label=zoom",
    "UPDATE id=a score=10000",
    "FILTER sort=start",
    "REPORT",
])
add_case("04_func_remove_rollback", "functional", "Remove entries and replay pre-mutation frames.", [
    scene_line("r1", 0, 1000, 2000, "one"),
    scene_line("r2", 1000, 2200, 7000, "two"),
    scene_line("r3", 2200, 3900, 9000, "three"),
    "REMOVE id=r2",
    "ROLLBACK n=1",
    "FILTER sort=id",
    "UPDATE id=r1 score=3300",
    "REMOVE id=r1",
    "REMOVE id=r3",
    "ROLLBACK n=1",
    "REPORT",
])
add_case("05_func_filter_ranges", "functional", "Sweep score windows and label predicates.", [
    scene_line("s0", 0, 100, 0, "black"),
    scene_line("s1", 100, 300, 500, "fade"),
    scene_line("s2", 300, 900, 5000, "fade"),
    scene_line("s3", 900, 1500, 9999, "action"),
    scene_line("s4", 1500, 2500, 10000, "action"),
    "FILTER min_score=500 max_score=5000",
    "FILTER label=fade sort=score order=asc",
    "FILTER min_score=9999 sort=start order=desc",
    "FILTER min_score=5001 max_score=9998",
])
add_case("06_func_sort_tiebreaks", "functional", "Check score, start, and identifier tie ordering.", [
    scene_line("z9", 100, 200, 6000, "same"),
    scene_line("a1", 100, 300, 6000, "same"),
    scene_line("m4", 50, 150, 6000, "other"),
    scene_line("b2", 100, 260, 6000, "same"),
    "FILTER sort=score order=asc",
    "FILTER sort=score order=desc",
    "FILTER sort=id order=desc",
    "FILTER sort=start order=asc label=same",
])
add_case("07_func_leaderboard_topk", "functional", "Select one, several, and more than available ranks.", [
    scene_line("hot", 100, 900, 9500, "action"),
    scene_line("warm", 0, 800, 7000, "talk"),
    scene_line("cold", 900, 1800, 3000, "fade"),
    scene_line("tie_a", 500, 1200, 7000, "talk"),
    "LEADERBOARD k=1",
    "LEADERBOARD k=3",
    "LEADERBOARD k=10",
    "LEADERBOARD k=1000",
])
add_case("08_func_report_stats", "functional", "Compute mean, median, percentile, and outlier statistics.", [
    "REPORT",
    scene_line("one", 0, 100, 1000, "solo"),
    "REPORT",
    scene_line("two", 100, 600, 3000, "pair"),
    "REPORT",
    scene_line("three", 600, 1400, 9000, "tri"),
    scene_line("four", 1400, 2500, 10000, "quad"),
    scene_line("five", 2500, 3600, 4000, "five"),
    "REPORT",
])
add_case("09_func_rollback_chain", "functional", "Walk a multi-frame undo chain and rebuild state.", [
    scene_line("base", 0, 1000, 2200, "base"),
    "UPDATE id=base score=4400",
    "UPDATE id=base end=1300",
    "REGISTER id=extra start=1300 end=2300 score=8800 label=extra",
    "ROLLBACK n=2",
    "FILTER sort=id",
    "REPORT",
    "ROLLBACK n=5",
    "FILTER",
])
add_case("10_func_cross_state", "functional", "Cross command state after undo and sorting.", [
    scene_line("x1", 0, 400, 4100, "alpha"),
    scene_line("x2", 400, 1200, 7400, "beta"),
    scene_line("x3", 1200, 2000, 9800, "alpha"),
    "UPDATE id=x2 score=9900",
    "ROLLBACK n=1",
    "FILTER label=alpha sort=score order=desc",
    "LEADERBOARD k=2",
    "UPDATE id=x1 label=beta",
    "FILTER label=beta",
    "REPORT",
])

# boundary
add_case("11_edge_empty", "boundary", "Queries and rollback against a completely empty registry.", [
    "",
    "REPORT",
    "FILTER",
    "LEADERBOARD k=1",
    "ROLLBACK n=5",
    "FILTER min_score=10000 max_score=0",
    "EXIT",
])
add_case("12_edge_thresholds", "boundary", "Exact score and score-window endpoints.", [
    scene_line("z", 0, 100, 0, "zero"),
    scene_line("lo", 100, 200, 1999, "low"),
    scene_line("mid", 200, 300, 5000, "mid"),
    scene_line("hi", 300, 400, 9999, "high"),
    scene_line("top", 400, 500, 10000, "top"),
    "FILTER min_score=0 max_score=0",
    "FILTER min_score=10000 max_score=10000",
    "FILTER min_score=5001 max_score=4999",
    "FILTER min_score=1999 max_score=5000",
    "LEADERBOARD k=1",
    "LEADERBOARD k=1000",
    "REPORT",
])
add_case("13_edge_zero_neg_extremes", "boundary", "Reject negative and equal bounds, then recover.", [
    "REGISTER id=n1 start=-1 end=100 score=100 label=bad",
    "REGISTER id=n2 start=0 end=0 score=100 label=zero",
    "REGISTER id=n3 start=0 end=999999999 score=-1 label=neg",
    scene_line("ok1", 0, 1, 0, "tiny"),
    scene_line("ok2", 999999999, 1000000000, 10000, "wide"),
    "UPDATE id=ok1 end=0",
    "ROLLBACK n=-1",
    "ROLLBACK n=1000000",
    "FILTER sort=id",
])
add_case("14_edge_single_and_ties", "boundary", "Single element and all-score tie behavior.", [
    scene_line("only", 700, 900, 5000, "solo"),
    "FILTER min_score=5000 max_score=5000 sort=score",
    "LEADERBOARD k=1",
    "REPORT",
    scene_line("tie_b", 0, 500, 5000, "solo"),
    scene_line("tie_a", 0, 500, 5000, "solo"),
    scene_line("tie_c", 0, 500, 5000, "solo"),
    "FILTER sort=score order=asc",
    "LEADERBOARD k=2",
    "REPORT",
])

# control_flow
add_case("15_cf_early_exits", "control_flow", "EXIT must short-circuit all following input.", [
    scene_line("keep", 0, 1000, 6000, "keep"),
    "REPORT",
    "EXIT",
    "REMOVE id=keep",
    "REPORT",
])
add_case("16_cf_loop_continue_break", "control_flow", "Blank and invalid lines continue before a valid run.", [
    "",
    "FILTER no_equals",
    "NOPE x=1",
    scene_line("loop", 0, 1000, 5000, "loop"),
    "",
    "UPDATE id=loop score=notint",
    "LEADERBOARD k=0",
    "LEADERBOARD k=1",
    "REMOVE id=loop",
    "REPORT",
    "QUIT",
    "REPORT",
])
add_case("17_cf_guards_mixed", "control_flow", "Guard clauses across malformed and valid query branches.", [
    "FILTER min_score=-1",
    "FILTER sort=bad",
    "FILTER order=sideways",
    "FILTER label=bad!",
    "LEADERBOARD",
    "REGISTER id=g1 start=0 end=500 score=5000 label=fade",
    "FILTER sort=id order=asc",
    "UPDATE id=g1 score=6000",
    "LEADERBOARD k=1",
    "REPORT",
])

# error_handling
add_case("18_err_syntax_args", "error_handling", "Syntax, argument, and unknown-command recovery.", [
    "REGISTER id=a start=0 end=100 score=10",
    "REGISTER id=a start=0 end=100 score=10 label=x label=y",
    "REGISTER =a start=0 end=100 score=10 label=x",
    "REGISTER id=a start=0 end=100 score=ten label=x",
    "UPDATE id=missing",
    "REMOVE id=missing",
    "REPORT extra=1",
    "BOGUS id=a",
    "FILTER min_score=4000 max_score=2000",
    scene_line("recover", 0, 800, 6000, "good"),
    "FILTER sort=id",
    "REPORT",
])
add_case("19_err_domain_recovery", "error_handling", "Domain collisions and boundary failures followed by repair.", [
    scene_line("dup", 0, 100, 100, "first"),
    scene_line("dup", 100, 200, 200, "second"),
    "UPDATE id=dup",
    "UPDATE id=dup start=500 end=400",
    "UPDATE id=dup label=bad!",
    "REMOVE id=absent",
    "ROLLBACK n=text",
    "UPDATE id=dup score=7777 label=fixed",
    "ROLLBACK n=1",
    "FILTER sort=id",
    "REPORT",
])

# stress
scale_lines = []
for index in range(200):
    ident = "sc{:03d}".format(index)
    start = index * 1000
    end = start + RNG.randint(300, 2800)
    score = RNG.randint(0, 10000)
    label = "batch" + str(index % 7)
    scale_lines.append(scene_line(ident, start, end, score, label))
for index in range(160):
    ident = "sc{:03d}".format(index)
    score = RNG.randint(0, 10000)
    scale_lines.append("UPDATE id={} score={} label=upd{}".format(ident, score, index % 5))
for index in range(50):
    ident = "sc{:03d}".format(150 + index)
    scale_lines.append("REMOVE id=" + ident)
for index in range(80):
    if index % 2 == 0:
        low = RNG.randint(0, 6000)
        high = low + RNG.randint(0, 4000)
        scale_lines.append("FILTER min_score={} max_score={} sort=score order=desc".format(low, high))
    else:
        scale_lines.append("LEADERBOARD k={}".format(RNG.randint(1, 25)))
for index in range(80):
    scale_lines.append("REPORT")
for index in range(20):
    scale_lines.append("ROLLBACK n=" + str(RNG.randint(0, 12)))
scale_lines.append("FILTER sort=id")
scale_lines.append("EXIT")
add_case("20_stress_scale", "stress", "Large deterministic registry churn with reports and rankings.", scale_lines)

churn_lines = []
for index in range(40):
    start = index * 700
    churn_lines.append(scene_line("churn_{}".format(index), start, start + 650, RNG.randint(0, 10000), "base"))
for index in range(80):
    start = 50000 + index * 1100
    churn_lines.append(scene_line("c{}".format(index), start, start + RNG.randint(200, 1000), RNG.randint(0, 10000), "new"))
    churn_lines.append("UPDATE id=churn_{} score={}".format(index % 40, RNG.randint(0, 10000)))
    churn_lines.append("REMOVE id=churn_{}".format((index * 7) % 40))
    churn_lines.append("FILTER min_score={} sort=start order=desc".format(RNG.randint(0, 5000)))
    churn_lines.append("LEADERBOARD k=" + str(RNG.randint(1, 6)))
    if index % 3 == 0:
        churn_lines.append("ROLLBACK n=" + str(RNG.randint(1, 3)))
    else:
        churn_lines.append("REPORT")
churn_lines.extend(["FILTER sort=id", "REPORT", "EXIT"])
add_case("21_stress_adversarial_churn", "stress", "Interleaved create, update, remove, rollback, and query cycles.", churn_lines)

manifest = {
    "schema_version": "2.0",
    "task_id": "p172_video_scene_recognition_viewer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated {} cases".format(len(MANIFEST)))
