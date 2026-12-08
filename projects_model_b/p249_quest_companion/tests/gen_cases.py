#!/usr/bin/env python3
"""Generate the deterministic Quest Companion conformance corpus."""

import json
import random
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"
ORACLE = ROOT / "py" / "src" / "main.py"
RNG = random.Random(7777)


def case(case_id, tag, description, lines, timeout=2000):
    """Package one input corpus before disk emission."""
    return {
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": lines,
        "timeout_ms": timeout,
    }


def smoke_cases():
    """Two concise end-to-end protocol walkthroughs."""
    return [
        case("01_smoke_basic", "smoke", "Register, update, inspect, and rank one quest.", [
            "REGISTER id=q_sun name=Sunken.Relic category=PUZZLE difficulty=3 objectives=4 tags=story,water",
            "UPDATE id=q_sun done=2",
            "INSPECT id=q_sun",
            "FILTER status=ACTIVE",
            "LEADERBOARD metric=progress top=3",
            "EXIT",
        ]),
        case("02_smoke_workflow", "smoke", "Complete, roll back, and report two quests.", [
            "REGISTER id=q_a name=Ash.Gate category=COMBAT difficulty=4 objectives=3 tags=main",
            "REGISTER id=q_b name=Glass.Map category=EXPLORATION difficulty=2 objectives=5 tags=side",
            "UPDATE id=q_a done=3",
            "UPDATE id=q_b done=2 status=PAUSED",
            "LEADERBOARD metric=score top=5",
            "ROLLBACK id=q_a steps=1",
            "INSPECT id=q_a",
            "FILTER sort=score order=desc",
            "QUIT",
        ]),
    ]


def functional_cases():
    """Eight feature and branch coverage scenarios."""
    return [
        case("03_func_register_catalog", "functional", "Populate all categories, tags, and display records.", [
            "REGISTER id=c1 name=Iron.Vow category=COMBAT difficulty=5 objectives=8 tags=main,boss",
            "REGISTER id=e1 name=Far.Signal category=EXPLORATION difficulty=2 objectives=3 tags=map",
            "REGISTER id=p1 name=Clock.Riddle category=PUZZLE difficulty=4 objectives=6 tags=logic",
            "REGISTER id=s1 name=Old.Friend category=SOCIAL difficulty=1 objectives=2",
            "REGISTER id=k1 name=Shard.Hunt category=COLLECTION difficulty=3 objectives=10 tags=loot,rare",
            "INSPECT id=c1",
            "INSPECT id=s1",
            "FILTER sort=id order=asc",
            "LEADERBOARD metric=difficulty top=5",
            "EXIT",
        ]),
        case("04_func_update_status", "functional", "Exercise active, paused, automatic completion transitions.", [
            "REGISTER id=u1 name=Trial.One category=COMBAT difficulty=2 objectives=5 tags=main",
            "UPDATE id=u1 done=1",
            "UPDATE id=u1 status=PAUSED",
            "UPDATE id=u1 done=3",
            "INSPECT id=u1",
            "UPDATE id=u1 done=5",
            "INSPECT id=u1",
            "UPDATE id=u1 status=COMPLETE",
            "UPDATE id=u1 status=ACTIVE",
            "INSPECT id=u1",
            "EXIT",
        ]),
        case("05_func_rollback_chain", "functional", "Walk multi-step rollback chains across two quests.", [
            "REGISTER id=r1 name=Three.Steps category=PUZZLE difficulty=3 objectives=6 tags=chain",
            "REGISTER id=r2 name=Backup.Run category=SOCIAL difficulty=2 objectives=4",
            "UPDATE id=r1 done=1",
            "UPDATE id=r1 done=2 status=PAUSED",
            "UPDATE id=r1 done=3",
            "UPDATE id=r2 status=PAUSED",
            "ROLLBACK id=r1 steps=1",
            "INSPECT id=r1",
            "ROLLBACK id=r1 steps=2",
            "INSPECT id=r1",
            "UPDATE id=r1 done=4",
            "ROLLBACK id=r1 steps=1",
            "ROLLBACK id=r2 steps=1",
            "INSPECT id=r2",
            "EXIT",
        ]),
        case("06_func_filter_predicates", "functional", "Combine category, status, tag, and progress predicates.", [
            "REGISTER id=f1 name=First.Light category=COMBAT difficulty=2 objectives=4 tags=main,fast",
            "REGISTER id=f2 name=Second.Wind category=COMBAT difficulty=4 objectives=4 tags=main",
            "REGISTER id=f3 name=Third.Ember category=PUZZLE difficulty=1 objectives=8 tags=logic,fast",
            "UPDATE id=f1 done=2",
            "UPDATE id=f2 done=4",
            "UPDATE id=f3 done=6 status=PAUSED",
            "FILTER category=COMBAT",
            "FILTER category=COMBAT status=COMPLETE",
            "FILTER tag=fast",
            "FILTER min_progress=5000 max_progress=7500",
            "FILTER category=COMBAT min_difficulty=3 max_difficulty=5 tag=main",
            "EXIT",
        ]),
        case("07_func_filter_sorting", "functional", "Cover every sort key, order, and tie-break path.", [
            "REGISTER id=a_low name=Low.One category=COMBAT difficulty=1 objectives=4 tags=base",
            "REGISTER id=b_high name=High.One category=PUZZLE difficulty=3 objectives=4 tags=base",
            "REGISTER id=c_tie name=Tie.One category=SOCIAL difficulty=3 objectives=4 tags=base",
            "REGISTER id=d_top name=Top.One category=EXPLORATION difficulty=2 objectives=2 tags=base",
            "UPDATE id=a_low done=2",
            "UPDATE id=b_high done=2",
            "UPDATE id=c_tie done=2",
            "UPDATE id=d_top done=2",
            "FILTER sort=progress order=desc limit=3",
            "FILTER sort=progress order=asc limit=3",
            "FILTER sort=score order=desc limit=2",
            "FILTER sort=difficulty order=asc",
            "FILTER sort=id order=desc limit=2",
            "EXIT",
        ]),
        case("08_func_leaderboard_metrics", "functional", "Rank by each metric and produce aggregate statistics.", [
            "REGISTER id=l1 name=Alpha.Run category=COMBAT difficulty=2 objectives=6 tags=race",
            "REGISTER id=l2 name=Beta.Run category=SOCIAL difficulty=5 objectives=2 tags=race",
            "REGISTER id=l3 name=Gamma.Run category=PUZZLE difficulty=3 objectives=3 tags=race",
            "REGISTER id=l4 name=Delta.Run category=COLLECTION difficulty=1 objectives=8 tags=race",
            "UPDATE id=l1 done=3",
            "UPDATE id=l2 done=1",
            "UPDATE id=l3 done=3",
            "UPDATE id=l4 done=1",
            "LEADERBOARD metric=progress top=2",
            "LEADERBOARD metric=score top=4",
            "LEADERBOARD metric=difficulty top=3",
            "EXIT",
        ]),
        case("09_func_inspect_history", "functional", "Checkpoint counts survive updates and selective replay.", [
            "REGISTER id=h1 name=History.One category=EXPLORATION difficulty=2 objectives=5 tags=record",
            "UPDATE id=h1 done=1",
            "UPDATE id=h1 done=2",
            "UPDATE id=h1 done=3",
            "INSPECT id=h1",
            "ROLLBACK id=h1 steps=1",
            "INSPECT id=h1",
            "UPDATE id=h1 status=PAUSED",
            "INSPECT id=h1",
            "ROLLBACK id=h1 steps=2",
            "INSPECT id=h1",
            "EXIT",
        ]),
        case("10_func_cross_command_state", "functional", "Carry mutations across filters, reports, and inspection.", [
            "REGISTER id=x1 name=Cross.One category=COMBAT difficulty=4 objectives=5 tags=main",
            "REGISTER id=x2 name=Cross.Two category=COMBAT difficulty=4 objectives=5 tags=main",
            "UPDATE id=x1 done=2",
            "UPDATE id=x2 done=4 status=PAUSED",
            "FILTER category=COMBAT status=PAUSED",
            "LEADERBOARD metric=progress top=2",
            "ROLLBACK id=x1 steps=1",
            "FILTER category=COMBAT sort=progress order=desc",
            "UPDATE id=x1 done=5",
            "FILTER status=COMPLETE",
            "LEADERBOARD metric=score top=2",
            "INSPECT id=x2",
            "EXIT",
        ]),
    ]


def boundary_cases():
    """Four exact-threshold and tie-sensitive scenarios."""
    return [
        case("11_edge_empty", "boundary", "Empty repository queries and blank-line handling.", [
            "",
            "   ",
            "FILTER",
            "LEADERBOARD metric=progress",
            "INSPECT id=missing",
            "FILTER category=PUZZLE tag=ghost",
            "EXIT",
            "",
        ]),
        case("12_edge_thresholds", "boundary", "Sweep inclusive and exclusive progress/difficulty bounds.", [
            "REGISTER id=t1 name=Ten.Steps category=COMBAT difficulty=1 objectives=10 tags=edge",
            "REGISTER id=t2 name=Five.Steps category=COMBAT difficulty=5 objectives=5 tags=edge",
            "UPDATE id=t1 done=9",
            "UPDATE id=t2 done=5",
            "FILTER min_progress=9000 max_progress=9000",
            "FILTER min_progress=9001",
            "FILTER max_progress=8999",
            "FILTER min_difficulty=1 max_difficulty=1",
            "FILTER min_difficulty=5 max_difficulty=5",
            "FILTER status=COMPLETE sort=difficulty order=desc",
            "EXIT",
        ]),
        case("13_edge_zero_neg_extremes", "boundary", "Zero progress, full progress, and rejected signed numbers.", [
            "REGISTER id=z1 name=Zero.Start category=COLLECTION difficulty=1 objectives=1 tags=zero",
            "REGISTER id=z2 name=Full.End category=PUZZLE difficulty=5 objectives=20 tags=max",
            "UPDATE id=z2 done=20",
            "FILTER min_progress=0 max_progress=0",
            "FILTER min_progress=10000 max_progress=10000",
            "UPDATE id=z1 done=-1",
            "UPDATE id=z2 done=21",
            "FILTER min_progress=-1",
            "FILTER limit=101",
            "FILTER min_difficulty=0",
            "LEADERBOARD metric=difficulty top=0",
            "INSPECT id=z2",
            "EXIT",
        ]),
        case("14_edge_single_and_ties", "boundary", "Single-quest limits and lexicographic tie resolution.", [
            "REGISTER id=Upper name=Upper.One category=SOCIAL difficulty=3 objectives=4 tags=tie",
            "REGISTER id=lower name=Lower.One category=SOCIAL difficulty=3 objectives=4 tags=tie",
            "REGISTER id=Middle name=Middle.One category=SOCIAL difficulty=3 objectives=4 tags=tie",
            "UPDATE id=Upper done=2",
            "UPDATE id=lower done=2",
            "UPDATE id=Middle done=2",
            "FILTER sort=score order=desc limit=1",
            "FILTER sort=difficulty order=desc limit=1",
            "LEADERBOARD metric=score top=1",
            "LEADERBOARD metric=progress top=3",
            "INSPECT id=Middle",
            "EXIT",
        ]),
    ]


def control_cases():
    """Two guard/exit/loop-control scenarios."""
    return [
        case("15_cf_early_exits", "control_flow", "Guard EXIT arguments, stop on EXIT, ignore trailing input.", [
            "EXIT extra=1",
            "REGISTER id=e1 name=Early.Exit category=COMBAT difficulty=2 objectives=2",
            "UPDATE id=e1 done=1",
            "EXIT",
            "REGISTER id=e2 name=Never.Seen category=PUZZLE difficulty=1 objectives=1",
            "UPDATE id=e1 done=2",
        ]),
        case("16_cf_loop_continue_break", "control_flow", "Blank-line continues, error guards, and QUIT break.", [
            "",
            "REGISTER id=c1 name=Loop.One category=EXPLORATION difficulty=2 objectives=3 tags=loop",
            "BROKEN",
            "",
            "UPDATE id=c1 done=1",
            "UPDATE id=ghost done=1",
            "FLITER category=COMBAT",
            "INSPECT id=c1",
            "QUIT now=1",
            "UPDATE id=c1 done=3",
            "FILTER",
        ]),
    ]


def error_cases():
    """Two recovery suites covering lexical and domain failures."""
    return [
        case("17_err_syntax_args", "error_handling", "Malformed tokens and argument errors followed by recovery.", [
            "REGISTER",
            "REGISTER id=bad! name=Broken category=PUZZLE difficulty=2 objectives=2",
            "REGISTER id=q1 name=Okay category=WRONG difficulty=2 objectives=2",
            "REGISTER id=q2 name=Missing category=COMBAT difficulty=2",
            "REGISTER id=q3 name=Duplicate category=COMBAT difficulty=2 objectives=2 id=q4",
            "REGISTER id=q4 name=Equal category=COMBAT difficulty=2 objectives=2 tags=a=b",
            "UPDATE id=q4 done=abc",
            "UPDATE id=q4 done=0 nope=1",
            "ROLLBACK id=q4",
            "FILTER limit=0",
            "LEADERBOARD",
            "REGISTER id=q5 name=Recovered category=COMBAT difficulty=2 objectives=3 tags=safe",
            "UPDATE id=q5 done=1",
            "INSPECT id=q5",
            "EXIT",
        ]),
        case("18_err_domain_recovery", "error_handling", "Domain uniqueness, state, and history errors with recovery.", [
            "REGISTER id=d1 name=Domain.One category=SOCIAL difficulty=3 objectives=4 tags=main",
            "REGISTER id=d1 name=Domain.Copy category=SOCIAL difficulty=3 objectives=4",
            "UPDATE id=missing done=1",
            "UPDATE id=d1 done=5",
            "UPDATE id=d1 status=COMPLETE",
            "ROLLBACK id=d1 steps=1",
            "UPDATE id=d1 done=2",
            "ROLLBACK id=d1 steps=5",
            "UPDATE id=d1 done=4",
            "ROLLBACK id=d1 steps=2",
            "INSPECT id=d1",
            "UPDATE id=d1 status=PAUSED",
            "INSPECT id=d1",
            "EXIT",
        ]),
    ]


def stress_scale():
    """A 591-command scale corpus with repeatable indexed lookups."""
    lines = []
    ids = ["s%02d" % index for index in range(1, 81)]
    categories = ["COMBAT", "EXPLORATION", "PUZZLE", "SOCIAL", "COLLECTION"]
    for index, quest_id in enumerate(ids):
        objectives = (index % 10) + 1
        category = categories[index % len(categories)]
        tags = "bulk,t%d" % (index % 7) if index % 3 else "bulk"
        lines.append(
            "REGISTER id=%s name=Bulk.%02d category=%s difficulty=%d objectives=%d tags=%s"
            % (quest_id, index + 1, category, (index % 5) + 1, objectives, tags)
        )
    for index in range(320):
        quest_id = ids[index % len(ids)]
        objectives = (index % 10) + 1
        done = (index * 3) % (objectives + 1)
        lines.append("UPDATE id=%s done=%d" % (quest_id, done))
    for index in range(80):
        lines.append("INSPECT id=%s" % ids[index % len(ids)])
    for index in range(60):
        lines.append(
            "FILTER category=%s sort=progress order=%s limit=7"
            % (categories[index % len(categories)], "desc" if index % 2 else "asc")
        )
    for index in range(40):
        metric = ["progress", "score", "difficulty"][index % 3]
        lines.append("LEADERBOARD metric=%s top=%d" % (metric, (index % 5) + 1))
    for index in range(10):
        lines.append("UPDATE id=ghost%02d done=1" % index)
    lines.append("EXIT")
    return case("19_stress_scale", "stress", "Scale test with 80 quests and 591 indexed commands.", lines, 4000)


def stress_churn():
    """A deterministic create/update/rollback/query churn corpus."""
    lines = []
    ids = ["c%02d" % index for index in range(1, 31)]
    categories = ["COMBAT", "PUZZLE", "SOCIAL", "EXPLORATION"]
    for index, quest_id in enumerate(ids):
        objectives = (index % 8) + 1
        lines.append(
            "REGISTER id=%s name=Churn.%02d category=%s difficulty=%d objectives=%d tags=%s"
            % (quest_id, index + 1, categories[index % 4], (index % 5) + 1, objectives, "churn")
        )
    for index in range(580):
        mode = index % 12
        quest_id = RNG.choice(ids)
        if mode in (0, 1, 2, 3, 4, 5):
            objectives = (ids.index(quest_id) % 8) + 1
            done = RNG.randrange(0, objectives + 1)
            lines.append("UPDATE id=%s done=%d" % (quest_id, done))
        elif mode in (6, 7):
            steps = RNG.randrange(1, 5)
            lines.append("ROLLBACK id=%s steps=%d" % (quest_id, steps))
        elif mode == 8:
            lines.append("FILTER tag=churn sort=score order=desc limit=%d" % (RNG.randrange(1, 9)))
        elif mode == 9:
            lines.append("LEADERBOARD metric=progress top=%d" % RNG.randrange(1, 11))
        elif mode == 10:
            lines.append("INSPECT id=%s" % quest_id)
        else:
            issue = RNG.randrange(0, 5)
            if issue == 0:
                lines.append("ROLLBACK id=%s steps=0" % quest_id)
            elif issue == 1:
                lines.append("UPDATE id=%s done=99" % quest_id)
            elif issue == 2:
                lines.append("FILTER limit=0")
            elif issue == 3:
                lines.append("LEADERBOARD metric=speed")
            else:
                lines.append("REGISTER id=bad! name=No category=COMBAT difficulty=1 objectives=1")
    lines.append("LEADERBOARD metric=score top=20")
    lines.append("FILTER sort=id order=asc limit=100")
    lines.append("EXIT")
    return case("20_stress_adversarial_churn", "stress", "611-command churn with updates, rollbacks, and validation noise.", lines, 4000)


def write_cases(all_cases):
    """Write inputs, derive oracle outputs, and emit the manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for item in all_cases:
        case_id = item["id"]
        in_file = CASES / (case_id + ".in")
        out_file = CASES / (case_id + ".out")
        text = "\n".join(item["lines"]) + "\n"
        in_file.write_text(text, encoding="utf-8")
        proc = subprocess.run(
            [sys.executable, str(ORACLE)],
            input=text,
            text=True,
            capture_output=True,
            cwd=str(ORACLE.parent),
            check=False,
        )
        if proc.returncode != 0:
            raise RuntimeError("oracle failed for %s: %s" % (case_id, proc.stderr))
        out_file.write_text(proc.stdout, encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": item["tag"],
            "in_file": "cases/" + in_file.name,
            "out_file": "cases/" + out_file.name,
            "expected_exit_code": 0,
            "timeout_ms": item["timeout_ms"],
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p249_quest_companion",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "tests" / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    return manifest_cases


def main():
    """Build and persist the complete corpus."""
    all_cases = smoke_cases() + functional_cases() + boundary_cases()
    all_cases += control_cases() + error_cases() + [stress_scale(), stress_churn()]
    written = write_cases(all_cases)
    print("generated %d cases" % len(written))
    for tag in ("smoke", "functional", "boundary", "control_flow", "error_handling", "stress"):
        count = sum(1 for item in written if item["tag"] == tag)
        print("%s=%d" % (tag, count))


if __name__ == "__main__":
    main()
