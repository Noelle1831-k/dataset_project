"""Generate the deterministic 20-case Model-B conformance corpus."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)


def reg(skill, attr, complexity, progression):
    return f"REGISTER skill={skill} attr={attr} complexity={complexity} progression={progression}"


def case(case_id, tag, lines, description):
    """Write one input file and return its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    name = f"{case_id}.in"
    (CASES / name).write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{name}",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def build():
    entries = []
    entries.append(case("01_smoke_basic", "smoke", [
        reg("spark", 20, 1, 60),
        reg("ward", 55, 4, 30),
        reg("void", 90, 9, 10),
        "QUERY mode=all sort=score order=desc limit=3",
        "REPORT",
        "EXIT",
    ], "Register three bands, list, and report."))
    entries.append(case("02_smoke_workflow", "smoke", [
        reg("fire", 80, 7, 40), reg("frost", 30, 5, 80),
        reg("stone", 60, 6, 20),
        "UPDATE skill=fire attr=70 progression=55",
        "QUERY sort=id order=asc",
        "LEADERBOARD top=2",
        "REMOVE skill=stone",
        "REPORT", "EXIT",
    ], "Cross-command register/update/query/rank/remove/report workflow."))
    entries.append(case("03_func_all_commands", "functional", [
        reg("alpha", 20, 2, 80), reg("beta", 50, 6, 50),
        "UPDATE skill=beta complexity=8 progression=20",
        "REMOVE skill=alpha",
        "ROLLBACK steps=2",
        "QUERY mode=all sort=score order=desc",
        "REPORT", "QUIT",
    ], "Exercise every domain command and rollback twice."))
    entries.append(case("04_func_thresholds", "functional", [
        reg("seed", 0, 1, 100),
        "UPDATE skill=seed attr=100 complexity=10 progression=0",
        "UPDATE skill=seed attr=0 complexity=1 progression=100",
        "QUERY mode=ready sort=progression order=asc",
        "REPORT", "EXIT",
    ], "Drive rating thresholds through low and high extremes."))
    entries.append(case("05_func_sort_ties", "functional", [
        reg("zeta", 40, 3, 40), reg("alpha", 40, 3, 40),
        reg("mike", 10, 8, 90), reg("bravo", 70, 2, 10),
        "QUERY sort=score order=desc",
        "QUERY sort=attr order=asc limit=2",
        "QUERY sort=complexity order=asc",
        "LEADERBOARD top=4", "EXIT",
    ], "Verify dedicated two-key sorting and stable id ties."))
    entries.append(case("06_func_leaderboard", "functional", [
        reg("one", 40, 3, 40), reg("two", 40, 3, 40),
        reg("three", 40, 3, 40), reg("top", 99, 10, 0),
        "LEADERBOARD top=2", "LEADERBOARD top=4",
        "UPDATE skill=top progression=100",
        "LEADERBOARD top=2", "EXIT",
    ], "Top-K truncation, score ordering, and tie fallback."))
    entries.append(case("07_func_rollback_chain", "functional", [
        reg("a", 5, 1, 95), reg("b", 30, 4, 40), reg("c", 80, 9, 5),
        "UPDATE skill=a attr=90",
        "REMOVE skill=b",
        "ROLLBACK steps=1", "ROLLBACK steps=1", "ROLLBACK steps=2",
        "ROLLBACK steps=9", "QUERY sort=id order=asc", "EXIT",
    ], "Nested snapshot restoration and exhausted history."))
    entries.append(case("08_func_filters", "functional", [
        reg("r1", 10, 2, 90), reg("r2", 45, 4, 70),
        reg("t1", 60, 7, 40), reg("b1", 95, 10, 0),
        "QUERY mode=ready min_attr=5 max_complexity=5",
        "QUERY mode=training min_progression=35",
        "QUERY mode=blocked max_complexity=10",
        "QUERY min_attr=45 max_complexity=7 sort=attr order=asc",
        "EXIT",
    ], "Inclusive predicate combinations and status filters."))
    entries.append(case("09_func_report_stats", "functional", [
        reg("low", 0, 1, 100), reg("mid", 50, 10, 100),
        reg("high", 100, 10, 0), reg("out", 100, 1, 0),
        "REPORT", "UPDATE skill=mid progression=99",
        "REPORT", "EXIT",
    ], "Mean, median, p90, extrema, and outlier rollups."))
    entries.append(case("10_func_cross_state", "functional", [
        reg("slash", 20, 3, 70), reg("guard", 55, 5, 45),
        "QUERY mode=all sort=score order=asc",
        "UPDATE skill=slash attr=75",
        "REMOVE skill=guard",
        "ROLLBACK steps=1", "QUERY mode=all sort=id order=desc",
        "REPORT", "LEADERBOARD top=1", "EXIT",
    ], "State changes observed consistently across command families."))
    entries.append(case("11_edge_empty", "boundary", [
        "", "   ", "REPORT", "QUERY", "LEADERBOARD top=3",
        "ROLLBACK steps=1", "QUERY mode=blocked limit=1", "EXIT",
    ], "Empty registry, blank input, and zero-row aggregation."))
    entries.append(case("12_edge_thresholds", "boundary", [
        reg("ready_exact", 10, 5, 90), reg("ready_over", 17, 5, 100),
        reg("training_exact", 50, 10, 100), reg("blocked_over", 50, 10, 99),
        "QUERY mode=ready sort=score order=asc",
        "QUERY mode=training sort=score order=asc",
        "QUERY mode=blocked sort=score order=asc",
        "REPORT", "EXIT",
    ], "Exact <=350/<=650 boundaries with one-point overruns."))
    entries.append(case("13_edge_zero_neg_extremes", "boundary", [
        reg("zero", 0, 1, 100), reg("maxed", 100, 10, 0),
        "REGISTER skill=bad attr=-1 complexity=3 progression=50",
        "REGISTER skill=bad2 attr=101 complexity=10 progression=0",
        "REGISTER skill=bad3 attr=0 complexity=0 progression=0",
        reg("one", 1, 1, 99),
        "QUERY limit=0", "LEADERBOARD top=101",
        "QUERY sort=score order=asc", "REPORT", "EXIT",
    ], "Zero/minimum/maximum values plus negative and off-by-one rejects."))
    entries.append(case("14_edge_single_and_ties", "boundary", [
        reg("solo", 50, 5, 50), "REPORT",
        "QUERY mode=ready", "QUERY mode=training",
        "QUERY mode=blocked", reg("tie1", 30, 4, 60),
        reg("tie2", 30, 4, 60), reg("tie3", 30, 4, 60),
        "QUERY sort=score order=desc", "LEADERBOARD top=3", "EXIT",
    ], "Single-entry statistics followed by an exact three-way score tie."))
    entries.append(case("15_cf_early_exits", "control_flow", [
        reg("first", 10, 2, 90), "QUERY mode=ready",
        "EXIT", reg("never", 90, 10, 0), "REPORT",
    ], "EXIT short-circuits the stream before trailing commands."))
    entries.append(case("16_cf_loop_recovery", "control_flow", [
        "", "NOPE value=1", "QUERY sort=unknown",
        reg("loop", 20, 2, 80), "EXIT trailing=1",
        "UPDATE skill=loop attr=40", "QUIT",
        "REPORT",
    ], "Blank/unknown/bad guards continue the loop; QUIT later stops it."))
    entries.append(case("17_err_syntax_args", "error_handling", [
        "REGISTER skill=a attr=10 complexity=2 progression=80 stray",
        "UPDATE skill=a attr=1=2",
        "QUERY =bad",
        "REGISTER skill=a attr=10 attr=20 complexity=2 progression=80",
        "!BAD command",
        "REMOVE",
        "LEADERBOARD top=-1",
        reg("good", 12, 2, 80), "QUERY sort=id order=asc", "EXIT",
    ], "Syntax and argument errors followed by a clean recovery."))
    entries.append(case("18_err_domain_recovery", "error_handling", [
        reg("dup", 10, 2, 80), reg("dup", 20, 2, 80),
        "UPDATE skill=ghost attr=1",
        "REMOVE skill=ghost",
        "ROLLBACK steps=1",
        "UPDATE skill=dup complexity=0",
        "UPDATE skill=dup progression=101",
        "UPDATE skill=dup attr=99 progression=10",
        "ROLLBACK steps=1", "ROLLBACK steps=1",
        "QUERY sort=id order=asc", "EXIT",
    ], "Domain conflicts and missing entities never corrupt recovery state."))
    lines19 = []
    ids = [f"unit{i:02d}" for i in range(30)]
    for index, skill in enumerate(ids):
        lines19.append(reg(skill, RNG.randint(0, 100), RNG.randint(1, 10),
                           RNG.randint(0, 100)))
    modes = ["all", "ready", "training", "blocked"]
    sorts = ["id", "score", "attr", "complexity", "progression"]
    for tick in range(620):
        action = RNG.randint(0, 9)
        skill = RNG.choice(ids)
        if action in (0, 1, 2):
            lines19.append(
                f"UPDATE skill={skill} attr={RNG.randint(0, 100)} "
                f"complexity={RNG.randint(1, 10)} progression={RNG.randint(0, 100)}"
            )
        elif action == 3:
            lines19.append(f"REMOVE skill={skill}")
        elif action in (4, 5):
            lines19.append(
                f"QUERY mode={RNG.choice(modes)} sort={RNG.choice(sorts)} "
                f"order={RNG.choice(['asc', 'desc'])} limit={RNG.randint(1, 30)}"
            )
        elif action == 6:
            lines19.append(f"LEADERBOARD top={RNG.randint(1, 20)}")
        elif action == 7:
            lines19.append("REPORT")
        else:
            lines19.append(f"ROLLBACK steps={RNG.randint(1, 4)}")
    lines19.extend(["REPORT", "EXIT"])
    entries.append(case("19_stress_scale", "stress", lines19,
                        "650+ seeded mutations, filters, rankings, and reports."))

    lines20 = []
    for cycle in range(45):
        slot = f"churn{cycle:02d}"
        lines20.append(reg(slot, RNG.randint(0, 100), RNG.randint(1, 10),
                           RNG.randint(0, 100)))
        lines20.append(f"UPDATE skill={slot} attr={RNG.randint(0, 100)}")
        lines20.append(f"UPDATE skill={slot} complexity={RNG.randint(1, 10)}")
        lines20.append(f"QUERY mode=all sort={RNG.choice(sorts)} "
                       f"order={RNG.choice(['asc', 'desc'])} limit=5")
        lines20.append(f"ROLLBACK steps={RNG.randint(1, 3)}")
        lines20.append(f"REMOVE skill={slot}")
        lines20.append(f"ROLLBACK steps={RNG.randint(1, 3)}")
        lines20.append("REPORT")
    lines20.extend(["LEADERBOARD top=1", "EXIT"])
    entries.append(case("20_stress_adversarial_churn", "stress", lines20,
                        "Interleaved create/update/rollback/remove/query churn."))
    return entries


def main():
    cases = build()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p230_skill_level_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print(f"generated {len(cases)} cases")


if __name__ == "__main__":
    main()
