"""Deterministic 20-case protocol suite for the Headlinr Model-B cohort."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)


def churn(count):
    """Generate a deterministic mix of valid commands and expected rejections."""
    topics = ["tech", "world", "science", "sport", "arts", "business"]
    sources = ["wire", "times", "post", "daily", "global"]
    lines = []
    for index in range(count):
        article_id = f"n{RNG.randrange(1, 81)}"
        topic = topics[RNG.randrange(len(topics))]
        source = sources[RNG.randrange(len(sources))]
        action = RNG.randrange(9)
        if action <= 2:
            lines.append(
                f"PUBLISH id={article_id} topic={topic} source={source} "
                f"quality={RNG.randrange(0, 101)} length={RNG.randrange(1, 5001)}"
            )
        elif action == 3:
            lines.append(f"REVISE id={article_id} quality={RNG.randrange(0, 101)}")
        elif action == 4:
            lines.append(f"RETRACT id={article_id}")
        elif action == 5:
            lines.append(f"PREF topic={topic} weight={RNG.randrange(0, 101)}")
        elif action == 6:
            lines.append(
                f"HEADLINES topic={topic} source={source} limit={RNG.randrange(1, 21)}"
            )
        elif action == 7:
            lines.append(f"ROLLBACK steps={RNG.randrange(1, 4)}")
        else:
            lines.append("REPORT")
    return lines


cases = []


def add(case_id, tag, description, lines):
    cases.append({"id": case_id, "tag": tag, "description": description,
                  "lines": [str(line) for line in lines]})


add("01_smoke_basic", "smoke", "Publish, headline, and report baseline.",
    ["PUBLISH id=a1 topic=tech source=wire quality=80 length=500",
     "PUBLISH id=a2 topic=world source=times quality=70 length=300",
     "HEADLINES topic=tech", "REPORT", "EXIT"])
add("02_smoke_workflow", "smoke", "Preference, revision, feed, and rollback workflow.",
    ["PREF topic=tech weight=60",
     "PUBLISH id=b1 topic=tech source=wire quality=55 length=220",
     "REVISE id=b1 quality=88 length=140",
     "HEADLINES topic=tech limit=3", "ROLLBACK steps=2", "REPORT", "QUIT"])
add("03_func_publish", "functional", "Publication, revision, duplicate, and retraction paths.",
    ["PUBLISH id=a1 topic=tech source=wire quality=80 length=400",
     "REVISE id=a1 quality=65 length=900", "REVISE id=a1 topic=world",
     "PUBLISH id=a1 topic=sport source=post quality=42 length=90",
     "HEADLINES topic=world", "RETRACT id=a1", "REVISE id=a1 quality=10",
     "REPORT"])
add("04_func_revise", "functional", "Preference weights reorder personalized headlines.",
    ["PREF topic=tech weight=90", "PREF topic=world weight=20",
     "PUBLISH id=t1 topic=tech source=wire quality=40 length=500",
     "PUBLISH id=w1 topic=world source=wire quality=95 length=100",
     "PUBLISH id=s1 topic=sport source=post quality=90 length=50",
     "HEADLINES limit=5", "PREF topic=tech weight=30", "HEADLINES limit=5", "REPORT"])
add("05_func_retract_pref", "functional", "Retraction and preference replacement.",
    ["PUBLISH id=x1 topic=arts source=daily quality=60 length=100",
     "PUBLISH id=x2 topic=arts source=wire quality=60 length=100",
     "PREF topic=arts weight=100", "PREF topic=arts weight=0",
     "HEADLINES topic=arts", "RETRACT id=x2", "HEADLINES topic=arts", "REPORT"])
add("06_func_feed_rank", "functional", "Exact score and multi-key tie ordering.",
    ["PREF topic=tech weight=50",
     "PUBLISH id=z9 topic=tech source=wire quality=70 length=300",
     "PUBLISH id=a1 topic=tech source=wire quality=70 length=300",
     "PUBLISH id=m5 topic=tech source=wire quality=70 length=300",
     "HEADLINES topic=tech limit=3", "ROLLBACK steps=1",
     "HEADLINES topic=tech limit=2"])
add("07_func_filters", "functional", "Topic, source, wildcard, and limit filters.",
    ["PUBLISH id=f1 topic=tech source=wire quality=90 length=50",
     "PUBLISH id=f2 topic=tech source=times quality=90 length=50",
     "PUBLISH id=f3 topic=world source=wire quality=90 length=50",
     "PUBLISH id=f4 topic=world source=daily quality=60 length=60",
     "HEADLINES topic=tech source=times", "HEADLINES source=wire limit=2",
     "HEADLINES topic=world source=daily limit=1", "HEADLINES topic=none",
     "REPORT"])
add("08_func_rollback", "functional", "Multi-step rollback restores articles and preferences.",
    ["PUBLISH id=r1 topic=tech source=wire quality=10 length=100",
     "PUBLISH id=r2 topic=tech source=wire quality=20 length=200",
     "PREF topic=tech weight=80", "REVISE id=r1 quality=99",
     "RETRACT id=r2", "ROLLBACK steps=3", "HEADLINES topic=tech",
     "ROLLBACK steps=2", "REPORT", "ROLLBACK steps=9"])
add("09_func_report", "functional", "Mean, median, p90, and words rollups.",
    ["PUBLISH id=q1 topic=tech source=wire quality=20 length=10",
     "PUBLISH id=q2 topic=tech source=post quality=50 length=20",
     "PUBLISH id=q3 topic=world source=wire quality=80 length=30",
     "PUBLISH id=q4 topic=world source=daily quality=90 length=40",
     "PUBLISH id=q5 topic=arts source=post quality=100 length=50",
     "REPORT", "RETRACT id=q1", "RETRACT id=q5", "REPORT"])
add("10_func_cross_state", "functional", "Cross-command state after edits and undo.",
    ["PREF topic=science weight=75",
     "PUBLISH id=c1 topic=science source=global quality=30 length=800",
     "PUBLISH id=c2 topic=tech source=global quality=85 length=1200",
     "HEADLINES limit=4", "REVISE id=c1 source=wire length=40 quality=95",
     "HEADLINES topic=science", "ROLLBACK steps=2", "REPORT",
     "HEADLINES topic=science limit=1"])
add("11_edge_empty", "boundary", "Empty and blank input with empty-state blocks.",
    ["", "   ", "HEADLINES", "REPORT", "ROLLBACK", "EXIT"])
add("12_edge_thresholds", "boundary", "Inclusive numeric bounds and one-past rejection.",
    ["PUBLISH id=e1 topic=t source=s quality=0 length=1",
     "PUBLISH id=e2 topic=t source=s quality=100 length=100000",
     "PUBLISH id=e3 topic=t source=s quality=101 length=5",
     "PUBLISH id=e4 topic=t source=s quality=5 length=0",
     "PUBLISH id=e5 topic=t source=s quality=5 length=100001",
     "PREF topic=t weight=0", "PREF topic=t weight=100",
     "PREF topic=t weight=101", "HEADLINES topic=t limit=1",
     "HEADLINES topic=t limit=100", "HEADLINES topic=t limit=101",
     "ROLLBACK steps=1", "REPORT"])
add("13_edge_zero_neg_extremes", "boundary", "Zero values, negatives, and extremes recover cleanly.",
    ["PUBLISH id=z1 topic=zero source=zero quality=0 length=1",
     "PREF topic=zero weight=0", "HEADLINES topic=zero limit=5",
     "PUBLISH id=z2 topic=zero source=zero quality=100 length=100000",
     "PREF topic=zero weight=100", "HEADLINES topic=zero limit=2",
     "HEADLINES topic=zero limit=-1", "PUBLISH id=z3 topic=zero source=zero quality=-2 length=4",
     "REVISE id=z2 quality=-9", "REPORT"])
add("14_edge_single_and_ties", "boundary", "Single-row feeds and exact tie-break chains.",
    ["PUBLISH id=only topic=solo source=wire quality=50 length=1000",
     "HEADLINES", "HEADLINES topic=solo source=wire limit=1",
     "PUBLISH id=t2 topic=news source=wire quality=70 length=900",
     "PUBLISH id=t1 topic=news source=wire quality=70 length=900",
     "HEADLINES topic=news", "HEADLINES topic=news limit=1", "REPORT"])
add("15_cf_early_exits", "control_flow", "Valid early EXIT stops all trailing input.",
    ["PUBLISH id=go topic=tech source=wire quality=10 length=10",
     "REPORT", "EXIT", "PUBLISH id=late topic=tech source=wire quality=99 length=1",
     "HEADLINES"])
add("16_cf_loop_continue_break", "control_flow", "Blank, unknown, and invalid lines do not stop the loop.",
    ["", "BOGUS", "HEADLINES limit=0", "PUBLISH id=l1 topic=news source=wire quality=44 length=8",
     "", "RETRACT id=missing", "HEADLINES topic=news", "QUIT",
     "REPORT", "PUBLISH id=ignored topic=news source=wire quality=1 length=1"])
add("17_err_syntax_args", "error_handling", "Malformed fields and bad argument sets recover.",
    ["PUBLISH id=a1 topic=tech source",
     "PUBLISH id=a1 id=a2 topic=tech source=wire quality=10 length=20",
     "REVISE id=a1 extra=7", "PUBLISH", "HEADLINES limit", "HEADLINES limit=7 extra=1",
     "PUBLISH id=s1 topic=tech source=wire quality=10 length=20",
     "REPORT"])
add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.",
    ["PUBLISH id=d1 topic=tech source=wire quality=30 length=50",
     "PUBLISH id=d1 topic=tech source=wire quality=30 length=50",
     "REVISE id=absent quality=40", "PUBLISH id=Bad topic=tech source=wire quality=4 length=2",
     "PUBLISH id=d2 topic=tech source=wire quality=101 length=2",
     "PUBLISH id=d3 topic=tech source=wire quality=2 length=0",
     "HEADLINES topic=Bad!", "ROLLBACK steps=0", "PREF topic=tech weight=50",
     "HEADLINES topic=tech", "REPORT"])
add("19_stress_scale", "stress", "Deterministic 600-command mixed-scale workload.", churn(600))
add("20_stress_adversarial_churn", "stress", "Deterministic 600-command create/edit/undo churn.", churn(600))

for case in cases:
    path = CASES / f"{case['id']}.in"
    path.write_text("\n".join(case["lines"]) + "\n", encoding="utf-8")

manifest_cases = [{
    "id": case["id"], "tag": case["tag"],
    "in_file": f"cases/{case['id']}.in", "out_file": f"cases/{case['id']}.out",
    "expected_exit_code": 0, "timeout_ms": 2000, "description": case["description"]
} for case in cases]

(ROOT / "manifest.json").write_text(json.dumps({
    "schema_version": "2.0", "task_id": "p494_headlinr", "default_timeout_ms": 2000,
    "float_tol": None, "cases": manifest_cases
}, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(cases)} cases")
