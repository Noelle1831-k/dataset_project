"""Deterministically generate the Model-B test corpus and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
CASES = []


def add(case_id, tag, description, lines):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "lines": lines,
    })


def smoke_basic():
    return [
        "INIT id=1 call=VIPER role=assault zone=alpha threat=40 ammo=120 medkits=2",
        "INIT id=2 call=ECHO role=recon zone=bravo threat=12 ammo=80 medkits=1",
        "",
        "FILTER sort=id_asc",
        "REPORT",
        "EXIT",
    ] * 1


def smoke_workflow():
    return [
        "INIT id=3 call=HAVOC role=heavy zone=delta threat=80 ammo=200 medkits=4",
        "ENGAGE id=3 target=grunt shots=1 power=5",
        "RESUPPLY id=3 ammo=30 medkits=1",
        "LEADERBOARD limit=2",
        "REPORT id=3",
        "QUIT",
    ]


def func_init():
    return [
        "INIT id=1 call=ALPHA role=assault zone=north threat=10 ammo=50 medkits=0",
        "INIT id=2 call=BRAVO role=recon zone=south threat=50 ammo=60 medkits=1",
        "INIT id=3 call=CHARLIE role=support zone=east threat=60 ammo=70 medkits=2",
        "INIT id=4 call=DELTA role=heavy zone=west threat=95 ammo=80 medkits=3",
        "INIT id=1 call=ALPHA role=assault zone=north threat=10 ammo=50 medkits=0",
        "FILTER limit=4 sort=id_asc",
        "REPORT",
    ]


def func_engage_roles():
    return [
        "INIT id=11 call=RAZOR role=assault zone=z1 threat=70 ammo=100 medkits=1",
        "INIT id=12 call=GHOST role=recon zone=z2 threat=70 ammo=100 medkits=1",
        "INIT id=13 call=DOC role=support zone=z3 threat=70 ammo=100 medkits=1",
        "INIT id=14 call=TITAN role=heavy zone=z4 threat=70 ammo=100 medkits=1",
        "ENGAGE id=11 target=grunt shots=1 power=4",
        "ENGAGE id=12 target=grunt shots=8 power=1",
        "ENGAGE id=13 target=elite shots=18 power=1",
        "ENGAGE id=14 target=boss shots=4 power=4",
        "REPORT id=11",
        "REPORT id=12",
        "REPORT id=13",
        "REPORT id=14",
        "LEADERBOARD limit=4",
    ]


def func_resupply():
    return [
        "INIT id=20 call=FULL role=support zone=base threat=0 ammo=9990 medkits=998",
        "RESUPPLY id=20 ammo=500 medkits=50",
        "RESUPPLY id=20 ammo=0 medkits=1",
        "RESUPPLY id=20 ammo=1 medkits=0",
        "RESUPPLY id=20 ammo=0 medkits=0",
        "RESUPPLY id=99 ammo=10 medkits=1",
        "REPORT id=20",
    ]


def func_filter_sort():
    return [
        "INIT id=31 call=ACE role=assault zone=north threat=20 ammo=60 medkits=1",
        "INIT id=32 call=BOLT role=recon zone=south threat=30 ammo=60 medkits=1",
        "INIT id=33 call=CRUX role=assault zone=north threat=70 ammo=60 medkits=1",
        "INIT id=34 call=DUST role=heavy zone=east threat=70 ammo=60 medkits=1",
        "INIT id=35 call=EDGE role=support zone=south threat=90 ammo=60 medkits=1",
        "ENGAGE id=31 target=grunt shots=2 power=2",
        "ENGAGE id=33 target=elite shots=2 power=5",
        "ENGAGE id=34 target=boss shots=2 power=5",
        "FILTER role=assault sort=score_desc limit=5",
        "FILTER zone=north sort=call_asc",
        "FILTER min_score=10 max_score=100 sort=score_asc",
        "FILTER status=critical sort=threat_desc limit=2",
        "FILTER sort=id_asc limit=0",
        "FILTER id=999",
    ]


def func_leaderboard_ties():
    return [
        "INIT id=41 call=ONE role=recon zone=a threat=10 ammo=20 medkits=1",
        "INIT id=42 call=TWO role=recon zone=b threat=10 ammo=20 medkits=1",
        "INIT id=43 call=THREE role=assault zone=c threat=10 ammo=20 medkits=1",
        "INIT id=44 call=FOUR role=heavy zone=d threat=10 ammo=20 medkits=1",
        "ENGAGE id=41 target=grunt shots=4 power=2",
        "ENGAGE id=42 target=grunt shots=4 power=2",
        "ENGAGE id=43 target=grunt shots=2 power=2",
        "ENGAGE id=44 target=grunt shots=2 power=2",
        "LEADERBOARD limit=0",
        "LEADERBOARD limit=2",
        "LEADERBOARD limit=4",
        "LEADERBOARD limit=100",
    ]


def func_rollback_chain():
    return [
        "INIT id=51 call=ROOT role=assault zone=a threat=30 ammo=30 medkits=1",
        "INIT id=52 call=SECOND role=support zone=b threat=40 ammo=40 medkits=2",
        "ENGAGE id=51 target=elite shots=2 power=4",
        "RESUPPLY id=51 ammo=7 medkits=1",
        "ROLLBACK steps=1",
        "REPORT id=51",
        "ROLLBACK steps=2",
        "REPORT",
        "LEADERBOARD limit=2",
        "ROLLBACK steps=1",
        "REPORT id=51",
        "ROLLBACK steps=9",
    ]


def func_report_metrics():
    return [
        "INIT id=61 call=A role=recon zone=a threat=5 ammo=10 medkits=1",
        "INIT id=62 call=B role=recon zone=b threat=5 ammo=10 medkits=1",
        "INIT id=63 call=C role=assault zone=c threat=5 ammo=10 medkits=1",
        "INIT id=64 call=D role=heavy zone=d threat=5 ammo=10 medkits=1",
        "INIT id=65 call=E role=support zone=e threat=5 ammo=10 medkits=1",
        "ENGAGE id=61 target=grunt shots=2 power=2",
        "ENGAGE id=62 target=grunt shots=6 power=2",
        "ENGAGE id=63 target=elite shots=3 power=3",
        "ENGAGE id=64 target=boss shots=5 power=3",
        "ENGAGE id=65 target=grunt shots=8 power=1",
        "REPORT",
        "LEADERBOARD limit=5",
    ]


def func_cross_state():
    return [
        "INIT id=71 call=XRAY role=assault zone=urban threat=59 ammo=90 medkits=2",
        "ENGAGE id=71 target=boss shots=7 power=3",
        "FILTER id=71 sort=id_asc",
        "RESUPPLY id=71 ammo=8 medkits=2",
        "ROLLBACK steps=1",
        "REPORT id=71",
        "ENGAGE id=71 target=elite shots=3 power=2",
        "LEADERBOARD",
        "REPORT",
    ]


def edge_empty():
    return ["", "   ", "FILTER", "LEADERBOARD", "REPORT", ""]


def edge_thresholds():
    return [
        "INIT id=101 call=T24 role=recon zone=a threat=24 ammo=30 medkits=1",
        "INIT id=102 call=T25 role=recon zone=b threat=25 ammo=30 medkits=1",
        "INIT id=103 call=T59 role=recon zone=c threat=59 ammo=30 medkits=1",
        "INIT id=104 call=T60 role=recon zone=d threat=60 ammo=30 medkits=1",
        "INIT id=105 call=T100 role=recon zone=e threat=100 ammo=30 medkits=1",
        "FILTER sort=id_asc",
        "ENGAGE id=101 target=grunt shots=7 power=1",
        "ENGAGE id=101 target=grunt shots=8 power=1",
        "ENGAGE id=103 target=boss shots=20 power=1",
        "ENGAGE id=104 target=boss shots=20 power=1",
        "REPORT",
        "LEADERBOARD limit=3",
    ]


def edge_zero_neg_extremes():
    return [
        "INIT id=110 call=ZERO role=heavy zone=a threat=0 ammo=0 medkits=0",
        "ENGAGE id=110 target=grunt shots=1 power=1",
        "RESUPPLY id=110 ammo=0 medkits=0",
        "INIT id=0 call=BAD role=assault zone=a threat=0 ammo=0 medkits=0",
        "INIT id=111 call=NEG role=assault zone=a threat=-1 ammo=10 medkits=0",
        "INIT id=112 call=BIG role=assault zone=a threat=101 ammo=10 medkits=0",
        "INIT id=113 call=HUGE role=assault zone=a threat=1 ammo=10000 medkits=0",
        "FILTER limit=1001",
        "FILTER min_score=20 max_score=10",
        "INIT id=114 call=RECOVER role=recon zone=a threat=1 ammo=9 medkits=0",
        "ENGAGE id=114 target=grunt shots=9 power=1",
        "REPORT id=114",
    ]


def edge_single_and_ties():
    return [
        "INIT id=120 call=SOLO role=support zone=solo threat=24 ammo=10 medkits=0",
        "FILTER",
        "LEADERBOARD",
        "LEADERBOARD limit=0",
        "REPORT id=120",
        "ENGAGE id=120 target=elite shots=6 power=3",
        "REPORT",
        "FILTER status=active",
        "FILTER status=alert",
    ]


def cf_early_exits():
    return [
        "",
        "INIT id=130 call=STOP role=recon zone=a threat=10 ammo=10 medkits=1",
        "EXIT",
        "THIS MUST NOT RUN",
        "INIT id=131 call=LATE role=recon zone=b threat=10 ammo=10 medkits=1",
    ]


def cf_loop_continue_break():
    lines = ["INIT id=140 call=LOOP role=recon zone=a threat=30 ammo=20 medkits=1"]
    for step in range(18):
        if step % 4 == 0:
            lines.append("")
        elif step % 4 == 1:
            lines.append("FILTER status=active sort=id_asc")
        elif step % 4 == 2:
            lines.append("ENGAGE id=999 target=grunt shots=1 power=1")
        else:
            lines.append("RESUPPLY id=140 ammo=1 medkits=0")
    lines.extend(["REPORT id=140", "QUIT", "INIT id=141 call=AFTER role=recon zone=b threat=1 ammo=1 medkits=0"])
    return lines


def err_syntax_args():
    return [
        "BOGUS id=1",
        "INIT id=1 call=NOEQ role=assault zone=a threat=1 ammo=1",
        "INIT id=1 call=A role=assault zone=a threat=1 ammo=1 medkits=0 extra=9",
        "INIT id=1 id=2 call=A role=assault zone=a threat=1 ammo=1 medkits=0",
        "INIT id=1 call=A role=assault zone=a threat=1 ammo=1 medkits=0",
        "INIT id=2 call=B role=assault zone=a threat=1 ammo=1 medkits=0",
        "ENGAGE id=2 target=grunt shots=1",
        "RESUPPLY id=2 ammo=1 medkits=0 junk=1",
        "FILTER sort=unknown",
        "FILTER role=assault min_score=5 max_score=2",
        "REPORT id=2 extra=1",
        "ROLLBACK",
        "ENGAGE id=2 target=grunt shots=1 power=1",
        "REPORT id=2",
    ]


def err_domain_recovery():
    return [
        "INIT id=1 call=A role=assault zone=a threat=50 ammo=5 medkits=1",
        "INIT id=1 call=B role=recon zone=b threat=1 ammo=5 medkits=1",
        "ENGAGE id=1 target=boss shots=6 power=2",
        "RESUPPLY id=1 ammo=0 medkits=0",
        "ROLLBACK steps=2",
        "REPORT id=999",
        "INIT id=2 call=C role=wizard zone=a threat=1 ammo=5 medkits=1",
        "FILTER status=ghost",
        "FILTER id=1",
        "RESUPPLY id=1 ammo=5 medkits=1",
        "ENGAGE id=1 target=grunt shots=2 power=2",
        "REPORT id=1",
        "ROLLBACK steps=1",
        "REPORT id=1",
    ]


def stress_scale():
    rng = random.Random(7777)
    lines = []
    for agent_id in range(1, 31):
        role = ("assault", "recon", "support", "heavy")[agent_id % 4]
        lines.append(
            f"INIT id={agent_id} call=UNIT{agent_id} role={role} zone=Z{agent_id % 7} "
            f"threat={rng.randint(0, 100)} ammo={rng.randint(20, 200)} medkits={rng.randint(0, 9)}"
        )
    next_id = 31
    for step in range(590):
        roll = rng.random()
        agent_id = rng.randint(1, 30)
        if roll < 0.30:
            target = ("grunt", "elite", "boss")[rng.randrange(3)]
            lines.append(f"ENGAGE id={agent_id} target={target} shots={rng.randint(1, 12)} power={rng.randint(1, 5)}")
        elif roll < 0.48:
            lines.append(f"RESUPPLY id={agent_id} ammo={rng.randint(1, 80)} medkits={rng.randint(0, 4)}")
        elif roll < 0.62:
            order = ("score_desc", "score_asc", "id_asc", "call_asc", "threat_desc")[rng.randrange(5)]
            lines.append(f"FILTER sort={order} limit={rng.randint(0, 8)}")
        elif roll < 0.72:
            lines.append(f"REPORT id={agent_id}")
        elif roll < 0.82:
            lines.append(f"LEADERBOARD limit={rng.randint(0, 10)}")
        elif roll < 0.94:
            lines.append(f"ROLLBACK steps={rng.randint(1, 3)}")
        else:
            lines.append(
                f"INIT id={next_id} call=NEW{next_id} role=support zone=Z{next_id % 7} "
                f"threat={rng.randint(0, 100)} ammo=60 medkits=2"
            )
            next_id += 1
        if step % 31 == 0:
            lines.append("ENGAGE id=999 target=grunt shots=1 power=1")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def stress_churn():
    rng = random.Random(7777)
    lines = []
    for agent_id in range(1, 21):
        lines.append(
            f"INIT id={agent_id} call=CH{agent_id} role=assault zone=Q{agent_id % 5} "
            f"threat={rng.choice((20, 25, 59, 60, 100))} ammo={rng.randint(5, 80)} medkits=2"
        )
    next_id = 21
    for step in range(550):
        choice = rng.random()
        agent_id = rng.randint(1, next_id - 1)
        if choice < 0.28:
            lines.append(f"ENGAGE id={agent_id} target=boss shots={rng.randint(1, 6)} power={rng.randint(1, 5)}")
        elif choice < 0.46:
            lines.append(f"RESUPPLY id={agent_id} ammo={rng.randint(5, 50)} medkits={rng.randint(0, 3)}")
        elif choice < 0.63:
            lines.append(f"ROLLBACK steps={rng.randint(1, 4)}")
        elif choice < 0.72:
            lines.append(f"INIT id={next_id} call=CH{next_id} role=recon zone=Q{next_id % 5} threat={rng.randint(0, 100)} ammo=40 medkits=1")
            next_id += 1
        elif choice < 0.84:
            lines.append(f"FILTER status={rng.choice(('active', 'alert', 'critical'))} sort=score_desc limit=5")
        elif choice < 0.94:
            lines.append(f"REPORT id={agent_id}")
        else:
            lines.append("LEADERBOARD limit=5")
    lines.extend(["REPORT", "FILTER limit=10", "QUIT"])
    return lines


def populate():
    add("01_smoke_basic", "smoke", "Register two agents, inspect registry and mission report.", smoke_basic())
    add("02_smoke_workflow", "smoke", "Single-agent engage, resupply, rank and detail workflow.", smoke_workflow())
    add("03_func_init", "functional", "All roles plus duplicate rejection and full registry listing.", func_init())
    add("04_func_engage_roles", "functional", "Role multipliers, hit-point branches and kill scoring.", func_engage_roles())
    add("05_func_resupply", "functional", "Supply addition, ceilings and missing-agent recovery.", func_resupply())
    add("06_func_filter_sort", "functional", "Equality, range, sort, limit and empty result filters.", func_filter_sort())
    add("07_func_leaderboard_ties", "functional", "Leaderboard score/kill/ID tie-breaking and limits.", func_leaderboard_ties())
    add("08_func_rollback_chain", "functional", "Nested rollback chains and journal exhaustion.", func_rollback_chain())
    add("09_func_report_metrics", "functional", "Mean, even median, percentile and status rollups.", func_report_metrics())
    add("10_func_cross_state", "functional", "State remains coherent across query and rollback boundaries.", func_cross_state())
    add("11_edge_empty", "boundary", "No agents; empty filters and reports remain well formed.", edge_empty())
    add("12_edge_thresholds", "boundary", "Exact 24/25/59/60 status and hit-point boundaries.", edge_thresholds())
    add("13_edge_zero_neg_extremes", "boundary", "Zero ammo, negative and oversized values, then recovery.", edge_zero_neg_extremes())
    add("14_edge_single_and_ties", "boundary", "Single-agent cohort, zero limits and status partitions.", edge_single_and_ties())
    add("15_cf_early_exits", "control_flow", "Blank lines and EXIT short-circuit trailing input.", cf_early_exits())
    add("16_cf_loop_continue_break", "control_flow", "Alternating valid, invalid and blank loop iterations.", cf_loop_continue_break())
    add("17_err_syntax_args", "error_handling", "Malformed tokens, duplicate keys, missing keys and unknown verbs.", err_syntax_args())
    add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.", err_domain_recovery())
    add("19_stress_scale", "stress", "Six hundred twenty randomized but seeded command stream.", stress_scale())
    add("20_stress_adversarial_churn", "stress", "Interleaved create/update/rollback/query churn.", stress_churn())


def write_corpus():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    populate()
    manifest_cases = []
    for case in CASES:
        in_path = ROOT / case["in_file"]
        in_path.write_text("\n".join(case["lines"]) + "\n", encoding="utf-8")
        manifest_cases.append({key: value for key, value in case.items() if key != "lines"})
    manifest = {
        "schema_version": "2.0",
        "task_id": "p298_time_crisis",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    tags = {}
    for case in CASES:
        tags[case["tag"]] = tags.get(case["tag"], 0) + 1
    print(f"generated_cases={len(CASES)} tags={tags}")


if __name__ == "__main__":
    write_corpus()
