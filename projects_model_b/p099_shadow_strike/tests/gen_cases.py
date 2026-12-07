"""Generate the deterministic Shadow Strike case corpus and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def add_case(case_id, tag, description, lines):
    """Write one input file and return its manifest descriptor."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / f"{case_id}.in"
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def stress_scale():
    """Four fresh mission blocks produce a long but bounded stream."""
    lines = []
    for block in range(4):
        security = RNG.randint(80, 420)
        lines.append(
            f"INIT mission=s{block} security={security} "
            "alert_limit=900 turn_limit=200"
        )
        for i in range(12):
            stealth = RNG.randint(0, 1000)
            skill = RNG.randint(0, 1000)
            lines.append(f"DEPLOY agent=a{block}_{i} stealth={stealth} skill={skill}")
        for i in range(20):
            guard = RNG.randint(0, 900)
            value = RNG.randint(1, 1000)
            lines.append(f"DEPLOY target=t{block}_{i} guard={guard} value={value}")
        for _ in range(100):
            agent = RNG.randrange(12)
            target = RNG.randrange(20)
            lines.append(f"STRIKE agent=a{block}_{agent} target=t{block}_{target}")
        lines.append("REPORT section=metrics")
        lines.append("FILTER kind=agents sort=score limit=5")
        lines.append(f"ROLLBACK steps={RNG.randint(1, 3)}")
    lines.append("EXIT")
    return lines


def stress_churn():
    """Interleave resets, inserts, strikes, reports, and repeated rollback."""
    lines = []
    for cycle in range(40):
        security = RNG.randint(1, 600)
        lines.append(
            f"INIT mission=c{cycle} security={security} "
            f"alert_limit={RNG.randint(100, 1000)} turn_limit={RNG.randint(4, 40)}"
        )
        for i in range(2):
            lines.append(
                f"DEPLOY agent=x{cycle}_{i} stealth={RNG.randint(0, 1000)} "
                f"skill={RNG.randint(0, 1000)}"
            )
        for i in range(3):
            lines.append(
                f"DEPLOY target=y{cycle}_{i} guard={RNG.randint(0, 1000)} "
                f"value={RNG.randint(1, 1000)}"
            )
        for _ in range(5):
            lines.append(
                f"STRIKE agent=x{cycle}_{RNG.randrange(2)} "
                f"target=y{cycle}_{RNG.randrange(3)}"
            )
        lines.append("FILTER kind=agents sort=score")
        lines.append("REPORT section=state")
        lines.append("REPORT section=metrics")
        lines.append(f"ROLLBACK steps={RNG.randint(1, 3)}")
        lines.append("REPORT section=leaderboard limit=2")
    lines.append("QUIT")
    return lines


def main():
    """Build all 20 cases, then persist the exact manifest schema."""
    cases = []
    cases.append(add_case(
        "01_smoke_basic", "smoke", "Initialize, deploy, strike, and inspect.",
        [
            "INIT mission=alpha security=150 alert_limit=260 turn_limit=5",
            "DEPLOY agent=ghost stealth=500 skill=420",
            "DEPLOY target=vault guard=200 value=700",
            "STRIKE agent=ghost target=vault",
            "REPORT section=state",
            "EXIT",
        ],
    ))
    cases.append(add_case(
        "02_smoke_workflow", "smoke", "Two agents and two targets exercise the full loop.",
        [
            "INIT mission=night security=400 alert_limit=450 turn_limit=8",
            "DEPLOY agent=nova stealth=300 skill=250",
            "DEPLOY agent=raven stealth=600 skill=500",
            "DEPLOY target=gate guard=180 value=400",
            "DEPLOY target=server guard=350 value=900",
            "FILTER kind=agents sort=skill",
            "STRIKE agent=raven target=gate",
            "STRIKE agent=nova target=server",
            "REPORT section=state",
            "ROLLBACK steps=2",
            "REPORT section=state",
            "FILTER kind=targets status=active",
            "REPORT section=metrics",
            "QUIT",
        ],
    ))
    cases.append(add_case(
        "03_func_silent_loud", "functional", "Silent and loud successes with different rewards.",
        [
            "INIT mission=shade security=300 alert_limit=800 turn_limit=6",
            "DEPLOY agent=silent stealth=700 skill=600",
            "DEPLOY agent=loud stealth=200 skill=100",
            "DEPLOY target=relay guard=100 value=350",
            "DEPLOY target=office guard=500 value=800",
            "STRIKE agent=silent target=relay",
            "STRIKE agent=loud target=office",
            "REPORT section=leaderboard",
            "REPORT section=metrics",
        ],
    ))
    cases.append(add_case(
        "04_func_filter_agents", "functional", "Agent filters, descending sorts, limits, and ties.",
        [
            "INIT mission=roster security=100 alert_limit=700 turn_limit=9",
            "DEPLOY agent=zulu stealth=600 skill=100",
            "DEPLOY agent=alpha stealth=900 skill=100",
            "DEPLOY agent=mike stealth=900 skill=100",
            "DEPLOY target=box guard=0 value=250",
            "DEPLOY target=crate guard=0 value=250",
            "STRIKE agent=alpha target=box",
            "STRIKE agent=mike target=crate",
            "FILTER kind=agents sort=score limit=3",
            "FILTER kind=agents sort=stealth limit=2",
            "FILTER kind=agents sort=id limit=2",
        ],
    ))
    cases.append(add_case(
        "05_func_filter_targets", "functional", "Target lifecycle filters and value ordering.",
        [
            "INIT mission=scan security=120 alert_limit=900 turn_limit=10",
            "DEPLOY agent=scout stealth=500 skill=350",
            "DEPLOY target=low guard=0 value=10",
            "DEPLOY target=high guard=0 value=900",
            "DEPLOY target=mid guard=0 value=400",
            "STRIKE agent=scout target=high",
            "STRIKE agent=scout target=mid",
            "FILTER kind=targets status=active sort=value",
            "FILTER kind=targets status=eliminated sort=value",
            "FILTER kind=targets status=all sort=id",
        ],
    ))
    cases.append(add_case(
        "06_func_leaderboard_ties", "functional", "Equal score and strike counts break by id.",
        [
            "INIT mission=ties security=100 alert_limit=900 turn_limit=8",
            "DEPLOY agent=bravo stealth=650 skill=400",
            "DEPLOY agent=alpha stealth=650 skill=400",
            "DEPLOY agent=delta stealth=650 skill=400",
            "DEPLOY target=one guard=0 value=500",
            "DEPLOY target=two guard=0 value=500",
            "DEPLOY target=three guard=0 value=100",
            "STRIKE agent=bravo target=one",
            "STRIKE agent=alpha target=two",
            "STRIKE agent=delta target=three",
            "REPORT section=leaderboard limit=2",
        ],
    ))
    cases.append(add_case(
        "07_func_rollback_chain", "functional", "Layered rollback restores deployments and strikes.",
        [
            "INIT mission=chain security=450 alert_limit=700 turn_limit=12",
            "DEPLOY agent=first stealth=800 skill=600",
            "DEPLOY target=left guard=100 value=300",
            "STRIKE agent=first target=left",
            "DEPLOY agent=second stealth=300 skill=200",
            "DEPLOY target=right guard=250 value=600",
            "STRIKE agent=second target=right",
            "ROLLBACK steps=1",
            "FILTER kind=targets status=all sort=id",
            "ROLLBACK steps=2",
            "REPORT section=state",
            "FILTER kind=agents sort=id",
        ],
    ))
    cases.append(add_case(
        "08_func_report_metrics", "functional", "Even-count median and rollup formatting.",
        [
            "INIT mission=stats security=180 alert_limit=900 turn_limit=10",
            "DEPLOY agent=a stealth=400 skill=300",
            "DEPLOY agent=b stealth=500 skill=450",
            "DEPLOY agent=c stealth=600 skill=100",
            "DEPLOY agent=d stealth=100 skill=0",
            "DEPLOY target=t1 guard=0 value=200",
            "DEPLOY target=t2 guard=0 value=800",
            "STRIKE agent=b target=t2",
            "STRIKE agent=a target=t1",
            "REPORT section=metrics",
            "REPORT section=state",
        ],
    ))
    cases.append(add_case(
        "09_func_completion_status", "functional", "Completion blocks a further strike until rollback.",
        [
            "INIT mission=final security=200 alert_limit=900 turn_limit=6",
            "DEPLOY agent=last stealth=550 skill=500",
            "DEPLOY target=only guard=0 value=750",
            "STRIKE agent=last target=only",
            "REPORT section=state",
            "STRIKE agent=last target=only",
            "ROLLBACK steps=1",
            "STRIKE agent=last target=only",
            "REPORT section=metrics",
        ],
    ))
    cases.append(add_case(
        "10_func_cross_command", "functional", "Reinitialize resets maps and invalidates old IDs.",
        [
            "INIT mission=first security=100 alert_limit=500 turn_limit=5",
            "DEPLOY agent=old stealth=900 skill=900",
            "DEPLOY target=old_t guard=0 value=100",
            "STRIKE agent=old target=old_t",
            "INIT mission=second security=900 alert_limit=200 turn_limit=3",
            "DEPLOY agent=new stealth=0 skill=0",
            "DEPLOY target=hard guard=900 value=1",
            "STRIKE agent=new target=hard",
            "REPORT section=state",
            "FILTER kind=agents sort=id",
        ],
    ))
    cases.append(add_case(
        "11_edge_empty", "boundary", "Empty registries still produce canonical aggregates.",
        [
            "INIT mission=empty security=1 alert_limit=1 turn_limit=1",
            "FILTER kind=agents status=all sort=id",
            "FILTER kind=targets status=active sort=value",
            "REPORT section=metrics",
            "REPORT section=leaderboard",
            "ROLLBACK steps=1",
            "EXIT",
        ],
    ))
    cases.append(add_case(
        "12_edge_thresholds", "boundary", "Exact success and silent boundaries: 199/200/449/450.",
        [
            "INIT mission=edge security=200 alert_limit=1000 turn_limit=10",
            "DEPLOY agent=a_low stealth=99 skill=0",
            "DEPLOY agent=a_eq stealth=100 skill=0",
            "DEPLOY agent=a_near stealth=349 skill=0",
            "DEPLOY agent=a_edge stealth=350 skill=0",
            "DEPLOY target=t1 guard=0 value=100",
            "DEPLOY target=t2 guard=0 value=200",
            "DEPLOY target=t3 guard=0 value=300",
            "DEPLOY target=t4 guard=0 value=400",
            "STRIKE agent=a_low target=t1",
            "STRIKE agent=a_eq target=t2",
            "STRIKE agent=a_near target=t3",
            "STRIKE agent=a_edge target=t4",
            "REPORT section=metrics",
        ],
    ))
    cases.append(add_case(
        "13_edge_zero_neg_extremes", "boundary", "Minimum and maximum integer bounds drive misses.",
        [
            "INIT mission=extreme security=1000 alert_limit=1000 turn_limit=1",
            "DEPLOY agent=zero stealth=0 skill=0",
            "DEPLOY agent=max stealth=1000 skill=1000",
            "DEPLOY target=hard guard=1000 value=1",
            "DEPLOY target=soft guard=0 value=1000",
            "STRIKE agent=zero target=hard",
            "STRIKE agent=max target=soft",
            "REPORT section=state",
            "ROLLBACK steps=2",
            "FILTER kind=agents sort=skill",
        ],
    ))
    cases.append(add_case(
        "14_edge_single_and_ties", "boundary", "Single entity and repeated equal sort keys.",
        [
            "INIT mission=single security=250 alert_limit=600 turn_limit=4",
            "DEPLOY agent=solo stealth=250 skill=0",
            "DEPLOY target=one guard=0 value=1",
            "STRIKE agent=solo target=one",
            "FILTER kind=agents sort=skill",
            "REPORT section=leaderboard limit=1",
            "REPORT section=metrics",
        ],
    ))
    cases.append(add_case(
        "15_cf_early_exits", "control_flow", "Commands before INIT short-circuit with state guards.",
        [
            "FILTER kind=agents",
            "REPORT section=state",
            "STRIKE agent=none target=none",
            "ROLLBACK steps=2",
            "INIT mission=guard security=400 alert_limit=100 turn_limit=2",
            "DEPLOY agent=a stealth=0 skill=0",
            "DEPLOY target=t guard=0 value=100",
            "STRIKE agent=a target=t",
            "STRIKE agent=a target=missing",
            "REPORT section=state",
            "ROLLBACK steps=9",
            "REPORT section=metrics",
        ],
    ))
    cases.append(add_case(
        "16_cf_loop_continue_break", "control_flow", "Blank lines, repeated guards, and explicit early exit.",
        [
            "",
            "INIT mission=loop security=300 alert_limit=500 turn_limit=5",
            "",
            "DEPLOY agent=one stealth=300 skill=200",
            "BOGUS key=value",
            "DEPLOY target=t1 guard=0 value=100",
            "STRIKE agent=one target=t1",
            "",
            "FILTER kind=agents sort=score limit=1",
            "REPORT section=leaderboard",
            "EXIT trailing=arg",
            "REPORT section=state",
            "EXIT",
        ],
    ))
    cases.append(add_case(
        "17_err_syntax_args", "error_handling", "Bad tokens and bounds followed by valid recovery.",
        [
            "INIT mission=bad security=0 alert_limit=10 turn_limit=10",
            "INIT mission=ok security=100 alert_limit=200 turn_limit=4 extra=1",
            "DEPLOY",
            "DEPLOY agent=a stealth=abc skill=10",
            "DEPLOY agent=a stealth=10 skill=10 stealth=20",
            "DEPLOY agent=agent-with-too-long-name stealth=10 skill=10",
            "DEPLOY agent=a target=t guard=0 value=1",
            "DEPLOY agent= good stealth=10 skill=20",
            "DEPLOY target=t guard=0 value=1",
            "STRIKE agent=a target=t",
            "EXIT now",
        ],
    ))
    cases.append(add_case(
        "18_err_domain_recovery", "error_handling", "Duplicates, missing IDs, and rollback depth recover cleanly.",
        [
            "INIT mission=recover security=300 alert_limit=600 turn_limit=7",
            "DEPLOY agent=a stealth=400 skill=300",
            "DEPLOY agent=a stealth=1 skill=1",
            "DEPLOY target=t guard=0 value=500",
            "STRIKE agent=a target=nope",
            "STRIKE agent=a target=t",
            "STRIKE agent=a target=t",
            "ROLLBACK steps=10",
            "DEPLOY target=u guard=0 value=200",
            "STRIKE agent=a target=u",
            "ROLLBACK steps=1",
            "ROLLBACK steps=1",
            "REPORT section=state",
            "FILTER kind=targets status=active",
        ],
    ))
    cases.append(add_case(
        "19_stress_scale", "stress", "Four blocks with 544 deterministic commands.",
        stress_scale(),
    ))
    cases.append(add_case(
        "20_stress_adversarial_churn", "stress", "Forty churn cycles with interleaved rollback.",
        stress_churn(),
    ))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p099_shadow_strike",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    counts = {}
    for case in cases:
        counts[case["tag"]] = counts.get(case["tag"], 0) + 1
    print(f"generated={len(cases)} tags={counts}")


if __name__ == "__main__":
    main()
