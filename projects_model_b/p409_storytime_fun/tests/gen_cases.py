"""Deterministic case generator for the 22-case Storytime Fun conformance suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
rng = random.Random(7777)
manifest = {"schema_version": "2.0", "task_id": "p409_storytime_fun",
            "default_timeout_ms": 2000, "float_tol": None, "cases": []}


def emit(case_id, tag, description, rows):
    """Write one input file and register its manifest entry."""
    text = "\n".join(rows) + "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    manifest["cases"].append({
        "id": case_id, "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": description,
    })


def story(index, theme=None, pages=None):
    theme = theme or rng.choice(["castle", "fable", "forest", "ocean", "space"])
    pages = pages or rng.randint(4, 180)
    low = rng.randint(1, 8)
    return (f"REGISTER id=s{index:03d} title=t{index} theme={theme} pages={pages} "
            f"min_age={low} max_age={rng.randint(low, 12)}")


emit("01_smoke_basic", "smoke", "empty report, registration and inspection",
     ["REPORT", story(1, "fable", 24), "INSPECT id=s001",
      "RATE id=s001 stars=5", "REPORT", "EXIT"])
emit("02_smoke_workflow", "smoke", "authoring workflow with a leaderboard",
     [story(1, "space", 40), story(2, "space", 60), "UPDATE id=s001 field=status value=published",
      "RATE id=s001 stars=4", "RATE id=s002 stars=5", "LEADERBOARD limit=2",
      "FILTER theme=space status=published", "REPORT"])
emit("03_func_register_update", "functional", "all mutable numeric fields",
     [story(1), "UPDATE id=s001 field=pages value=200",
      "UPDATE id=s001 field=min_age value=3",
      "UPDATE id=s001 field=max_age value=9",
      "UPDATE id=s001 field=title value=Moonlight",
      "UPDATE id=s001 field=theme value=ocean",
      "INSPECT id=s001"])
emit("04_func_rate_leaderboard", "functional", "cumulative stars and ranking",
     [story(1, "fable", 10), story(2, "space", 20), story(3, "forest", 30),
      "RATE id=s001 stars=5", "RATE id=s001 stars=4", "RATE id=s002 stars=5",
      "RATE id=s003 stars=3", "RATE id=s003 stars=3", "LEADERBOARD limit=3"])
emit("05_func_filter_combinations", "functional", "theme/status/page/age intersection",
     [story(1, "castle", 10), story(2, "castle", 50), story(3, "ocean", 50),
      story(4, "castle", 200), "UPDATE id=s001 field=status value=published",
      "UPDATE id=s002 field=status value=published", "UPDATE id=s004 field=status value=archived",
      "FILTER theme=castle", "FILTER theme=castle status=published",
      "FILTER min_pages=50 max_pages=200 age=6", "FILTER status=archived"])
emit("06_func_rollback_chain", "functional", "nested update/rate/register/remove undos",
     [story(1), story(2, "space", 50), "RATE id=s001 stars=5",
      "UPDATE id=s001 field=pages value=77", "REMOVE id=s002",
      "ROLLBACK n=2", "ROLLBACK n=2", "INSPECT id=s001", "INSPECT id=s002",
      "LEADERBOARD limit=5"])
emit("07_func_status_theme", "functional", "status transitions and themed filters",
     [story(1, "forest"), story(2, "forest"), "UPDATE id=s001 field=status value=published",
      "UPDATE id=s002 field=status value=archived",
      "FILTER status=draft", "FILTER theme=forest", "REPORT"])
emit("08_func_remove_restore", "functional", "remove plus rollback restores snapshots",
     [story(1), story(2), "RATE id=s001 stars=4", "REMOVE id=s001",
      "FILTER theme=fable", "ROLLBACK n=1", "INSPECT id=s001",
      "REMOVE id=s002", "ROLLBACK n=1", "REPORT"])
emit("09_func_inspect_report", "functional", "inspection and aggregate statistics",
     [story(1, "ocean", 12), story(2, "ocean", 14), story(3, "castle", 200),
      "RATE id=s001 stars=1", "RATE id=s002 stars=5", "UPDATE id=s003 field=status value=published",
      "INSPECT id=s002", "REPORT"])
emit("10_func_ties_ordering", "functional", "multi-key rating tie breaks",
     [story(1, "fable", 20), story(2, "fable", 20), story(3, "fable", 10),
      "RATE id=s001 stars=4", "RATE id=s002 stars=4", "RATE id=s003 stars=4",
      "LEADERBOARD limit=3", "FILTER theme=fable"])
emit("11_func_cross_state", "functional", "queries observe all prior mutations",
     [story(1), story(2), story(3), "RATE id=s001 stars=5", "UPDATE id=s002 field=pages value=90",
      "UPDATE id=s003 field=theme value=ocean", "REMOVE id=s002",
      "REPORT", "LEADERBOARD", "FILTER theme=ocean", "ROLLBACK n=3", "REPORT"])
emit("12_edge_empty", "boundary", "empty repository behavior",
     ["FILTER", "FILTER theme=castle", "LEADERBOARD", "LEADERBOARD limit=1",
      "REPORT", "ROLLBACK n=1", "INSPECT id=none"])
emit("13_edge_thresholds", "boundary", "exact page, age and star boundaries",
     ["REGISTER id=lo title=low theme=fable pages=1 min_age=1 max_age=1",
      "REGISTER id=hi title=high theme=space pages=200 min_age=12 max_age=12",
      "FILTER min_pages=1 max_pages=1", "FILTER age=1", "FILTER age=12",
      "FILTER min_pages=200", "RATE id=lo stars=1", "RATE id=hi stars=5",
      "UPDATE id=lo field=min_age value=12", "REPORT"])
emit("14_edge_zero_neg", "boundary", "zero, negative and oversized numeric values",
     ["REGISTER id=bad title=bad theme=fable pages=0 min_age=1 max_age=2",
      "REGISTER id=bad title=bad theme=fable pages=-3 min_age=1 max_age=2",
      "REGISTER id=neg title=neg theme=fable pages=10 min_age=-1 max_age=2",
      "RATE id=neg stars=0", "ROLLBACK n=0", "FILTER min_pages=-1",
      "REGISTER id=ok title=ok theme=fable pages=1 min_age=1 max_age=1",
      "UPDATE id=ok field=pages value=999999", "REPORT"])
emit("15_edge_single_ties", "boundary", "one story and equal ranking keys",
     [story(1, "castle", 33), "RATE id=s001 stars=3", "LEADERBOARD limit=1",
      story(2, "castle", 33), "RATE id=s002 stars=3", "LEADERBOARD limit=2",
      "FILTER theme=castle"])
emit("16_cf_early_exits", "control_flow", "EXIT stops input processing immediately",
     [story(1), "EXIT", "REMOVE id=s001", "REPORT"])
emit("17_cf_loop_continue", "control_flow", "blank lines, invalid probes and continue guards",
     ["", story(1, "fable", 10), "", "BOGUS x=1", "FILTER theme=space",
      "FILTER theme=fable", "RATE id=s001 stars=2", "FILTER min_pages=11",
      "FILTER min_pages=1", "REPORT", ""])
emit("18_err_syntax_args", "error_handling", "malformed tokens followed by valid recovery",
     ["NOPE", "REGISTER id=x title=y", "REGISTER id= title=y theme=fable pages=1 min_age=1 max_age=1",
      "REGISTER id=x id=z title=y theme=fable pages=1 min_age=1 max_age=1",
      "REPORT extra=1", "UPDATE id=x field=pages value=4", "REPORT"])
emit("19_err_domain_recovery", "error_handling", "domain validation failures then recovery",
     ["REGISTER id=x title=y theme=unknown pages=10 min_age=1 max_age=2",
      "REGISTER id=x title=y theme=fable pages=10 min_age=5 max_age=3",
      "REGISTER id=x title=y theme=fable pages=201 min_age=1 max_age=2",
      "REGISTER id=x title=y theme=fable pages=10 min_age=1 max_age=13",
      "UPDATE id=x field=status value=lost", "RATE id=x stars=6",
      "REGISTER id=x title=y theme=fable pages=10 min_age=1 max_age=2",
      "UPDATE id=x field=status value=published", "INSPECT id=x"])
emit("20_err_missing_entities", "error_handling", "missing ids and empty rollback history",
     ["INSPECT id=ghost", "UPDATE id=ghost field=pages value=4", "REMOVE id=ghost",
      "RATE id=ghost stars=2", "ROLLBACK n=3", "REGISTER id=live title=live theme=ocean pages=5 min_age=2 max_age=7",
      "ROLLBACK n=1", "ROLLBACK n=1", "REPORT"])
scale = []
for i in range(160):
    scale.append(story(i))
for i in range(100):
    scale.append(f"UPDATE id=s{i:03d} field=pages value={rng.randint(1, 200)}")
for i in range(160):
    scale.append(f"RATE id=s{i:03d} stars={rng.randint(1, 5)}")
for _ in range(60):
    scale.append(f"FILTER theme={rng.choice(['castle','fable','forest','ocean','space'])}")
for _ in range(30):
    scale.append(f"LEADERBOARD limit={rng.randint(1, 20)}")
for i in range(20):
    scale.append(f"INSPECT id=s{i:03d}")
for i in range(20):
    scale.append(f"REMOVE id=s{i:03d}")
for _ in range(10):
    scale.append(f"ROLLBACK n={rng.randint(1, 4)}")
for _ in range(20):
    scale.append("REPORT")
for _ in range(20):
    scale.append(f"FILTER age={rng.randint(1, 12)}")
emit("21_stress_scale", "stress", "600 deterministic commands at scale", scale)

churn = []
active = []
for i in range(12):
    churn.append(story(500 + i))
    active.append(f"s{500 + i:03d}")
for step in range(538):
    action = rng.random()
    if action < 0.24:
        ident = f"c{step:04d}"
        churn.append(f"REGISTER id={ident} title=x{step} theme="
                     f"{rng.choice(['castle','fable','forest','ocean','space'])} pages="
                     f"{rng.randint(1, 200)} min_age=1 max_age=12")
        active.append(ident)
    elif action < 0.46 and active:
        churn.append(f"UPDATE id={rng.choice(active)} field=pages value={rng.randint(1, 200)}")
    elif action < 0.64 and active:
        churn.append(f"RATE id={rng.choice(active)} stars={rng.randint(1, 5)}")
    elif action < 0.75 and active:
        ident = rng.choice(active)
        churn.append(f"REMOVE id={ident}")
        active.remove(ident)
    elif action < 0.88:
        churn.append(f"ROLLBACK n={rng.randint(1, 5)}")
    elif action < 0.95:
        churn.append(f"FILTER theme={rng.choice(['castle','fable','forest','ocean','space'])}")
    else:
        churn.append(rng.choice(["REPORT", "LEADERBOARD limit=7", "INSPECT id=c0001"]))
emit("22_stress_adversarial_churn", "stress", "interleaved churn and recovery cycles", churn)
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(manifest['cases'])} cases")
