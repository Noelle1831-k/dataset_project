"""Deterministic case generator for the Urban Rampage protocol (seed 7777)."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES_DIR = HERE / "cases"


def finish(lines):
    """Append the terminating EXIT and normalize newlines."""
    return "\n".join(lines + ["EXIT"]) + "\n"


def smoke_basic():
    return finish([
        "INIT districts=6 budget=120",
        "RECRUIT id=raven skill=7 stealth=5",
        "DEPLOY id=raven district=2 threat=4",
        "REPORT id=raven",
        "REPORT",
        "LEADERBOARD k=3",
    ])


def smoke_workflow():
    return finish([
        "INIT districts=8 budget=150",
        "RECRUIT id=nyx skill=9 stealth=4",
        "RECRUIT id=cole skill=5 stealth=8",
        "DEPLOY id=nyx district=3 threat=5",
        "DEPLOY id=cole district=4 threat=6",
        "UPGRADE id=cole track=stealth points=2",
        "ROLLBACK steps=1",
        "REPORT",
        "LEADERBOARD k=2",
    ])


def func_init_recruit():
    return finish([
        "INIT districts=5 budget=80",
        "RECRUIT id=a skill=10 stealth=10",
        "RECRUIT id=a skill=3 stealth=3",
        "RECRUIT id=b skill=1 stealth=1",
        "RECRUIT id=c skill=4 stealth=6",
        "REPORT",
        "INIT districts=9 budget=200",
        "LEADERBOARD k=5",
    ])


def func_deploy_win():
    return finish([
        "INIT districts=10 budget=50",
        "RECRUIT id=heavy skill=10 stealth=8",
        "RECRUIT id=ghost skill=2 stealth=10",
        "DEPLOY id=heavy district=5 threat=6",
        "DEPLOY id=heavy district=6 threat=7",
        "DEPLOY id=ghost district=3 threat=5",
        "DEPLOY id=ghost district=9 threat=10",
        "REPORT id=heavy",
        "REPORT",
    ])


def func_deploy_hold_loss():
    return finish([
        "INIT districts=6 budget=100",
        "RECRUIT id=hold skill=4 stealth=4",
        "DEPLOY id=hold district=1 threat=5",
        "RECRUIT id=rook skill=1 stealth=1",
        "DEPLOY id=rook district=2 threat=9",
        "DEPLOY id=rook district=1 threat=3",
        "REPORT id=rook",
    ])


def func_upgrade_tracks():
    return finish([
        "INIT districts=4 budget=200",
        "RECRUIT id=up skill=2 stealth=2",
        "UPGRADE id=up track=skill points=2",
        "UPGRADE id=up track=stealth points=3",
        "UPGRADE id=up track=weapon points=2",
        "UPGRADE id=up track=weapon points=5",
        "UPGRADE id=up track=magic points=1",
        "UPGRADE id=ghost track=skill points=1",
        "UPGRADE id=up track=skill points=8",
        "UPGRADE id=up track=skill points=5",
        "REPORT id=up",
    ])


def func_rollback_chain():
    return finish([
        "INIT districts=5 budget=100",
        "RECRUIT id=r1 skill=6 stealth=6",
        "RECRUIT id=r2 skill=5 stealth=5",
        "DEPLOY id=r1 district=2 threat=3",
        "DEPLOY id=r2 district=2 threat=3",
        "UPGRADE id=r1 track=skill points=1",
        "REPORT",
        "ROLLBACK steps=2",
        "REPORT id=r2",
        "ROLLBACK steps=10",
        "ROLLBACK steps=3",
        "REPORT",
        "LEADERBOARD k=2",
        "ROLLBACK steps=1",
    ])


def func_leaderboard_ties():
    return finish([
        "INIT districts=3 budget=0",
        "RECRUIT id=zulu skill=5 stealth=5",
        "RECRUIT id=alpha skill=5 stealth=5",
        "RECRUIT id=mike skill=6 stealth=4",
        "DEPLOY id=zulu district=1 threat=5",
        "DEPLOY id=alpha district=1 threat=5",
        "DEPLOY id=mike district=1 threat=5",
        "LEADERBOARD k=3",
        "LEADERBOARD k=1 min_score=16",
        "LEADERBOARD k=5 max_heat=0",
        "LEADERBOARD k=2 min_score=999",
    ])


def func_report_metrics():
    return finish([
        "INIT districts=4 budget=100",
        "RECRUIT id=a skill=2 stealth=2",
        "RECRUIT id=b skill=3 stealth=3",
        "RECRUIT id=c skill=4 stealth=4",
        "RECRUIT id=d skill=1 stealth=6",
        "RECRUIT id=e skill=5 stealth=5",
        "DEPLOY id=a district=1 threat=2",
        "DEPLOY id=b district=2 threat=2",
        "DEPLOY id=c district=3 threat=2",
        "DEPLOY id=d district=4 threat=2",
        "DEPLOY id=e district=1 threat=2",
        "REPORT",
        "REPORT id=c",
    ])


def func_cross_state():
    return finish([
        "INIT districts=6 budget=60",
        "RECRUIT id=x skill=8 stealth=6",
        "RECRUIT id=y skill=4 stealth=9",
        "DEPLOY id=x district=2 threat=8",
        "UPGRADE id=y track=stealth points=1",
        "DEPLOY id=y district=3 threat=7",
        "ROLLBACK steps=1",
        "REPORT id=y",
        "UPGRADE id=y track=weapon points=2",
        "DEPLOY id=y district=3 threat=7",
        "LEADERBOARD k=2",
        "REPORT",
    ])


def edge_empty():
    return "\n\n\n" + finish([
        "REPORT",
        "LEADERBOARD k=2",
        "INIT",
    ])


def edge_thresholds():
    return finish([
        "INIT districts=10 budget=100",
        "RECRUIT id=t6 skill=8 stealth=6",
        "DEPLOY id=t6 district=1 threat=9",
        "DEPLOY id=t6 district=2 threat=8",
        "REPORT id=t6",
        "DEPLOY id=t6 district=3 threat=8",
        "DEPLOY id=t6 district=4 threat=6",
        "DEPLOY id=t6 district=5 threat=6",
        "ROLLBACK steps=1",
        "REPORT id=t6",
        "DEPLOY id=t6 district=6 threat=6",
        "DEPLOY id=t6 district=7 threat=6",
    ])


def edge_extremes():
    return finish([
        "INIT districts=2 budget=0",
        "RECRUIT id=min skill=1 stealth=1",
        "DEPLOY id=min district=2 threat=10",
        "RECRUIT id=big skill=10 stealth=10",
        "UPGRADE id=big track=weapon points=5",
        "DEPLOY id=big district=1 threat=1",
        "UPGRADE id=big track=weapon points=1",
        "DEPLOY id=big district=1 threat=1",
        "REPORT id=big",
        "DEPLOY id=min district=0 threat=1",
        "DEPLOY id=min district=1 threat=999999",
        "RECRUIT id=bad! skill=1 stealth=1",
        "RECRUIT id=z skill=0 stealth=11",
        "ROLLBACK steps=0",
    ])


def edge_single_ties():
    return finish([
        "INIT districts=3 budget=50",
        "RECRUIT id=solo skill=5 stealth=5",
        "DEPLOY id=solo district=1 threat=4",
        "LEADERBOARD k=32",
        "LEADERBOARD k=1 max_heat=8",
        "LEADERBOARD k=1 max_heat=7",
        "REPORT id=solo",
        "ROLLBACK steps=1",
        "ROLLBACK steps=1",
        "LEADERBOARD k=3",
        "REPORT",
    ])


def cf_early_exits():
    return "\n".join([
        "INIT districts=3 budget=40",
        "RECRUIT id=a skill=2 stealth=2",
        "DEPLOY id=a district=1 threat=9",
        "REPORT id=a",
        "QUIT",
        "REPORT",
        "LEADERBOARD k=1",
        "INIT districts=9 budget=9",
        "EXIT",
    ]) + "\n"


def cf_loop_filters():
    return finish([
        "INIT districts=4 budget=100",
        "RECRUIT id=h1 skill=9 stealth=9",
        "RECRUIT id=h2 skill=9 stealth=9",
        "RECRUIT id=h3 skill=2 stealth=2",
        "RECRUIT id=h4 skill=6 stealth=6",
        "DEPLOY id=h1 district=2 threat=4",
        "DEPLOY id=h2 district=3 threat=4",
        "DEPLOY id=h3 district=4 threat=10",
        "DEPLOY id=h4 district=1 threat=1",
        "DEPLOY id=h1 district=2 threat=4",
        "LEADERBOARD k=4 min_score=1",
        "LEADERBOARD k=4 max_heat=10",
        "LEADERBOARD k=2 max_heat=10 min_score=40",
        "ROLLBACK steps=1",
        "LEADERBOARD k=3 min_score=20",
        "REPORT",
    ])


def err_syntax_args():
    return finish([
        "INIT districts=5 budget=50",
        "RECRUIT",
        "RECRUIT id=v1 skill=abc stealth=5",
        "deposit id=v1",
        "DEPLOY id=v1 district=1 threat=4 extra=1",
        "DEPLOY id=v1 id=v2 district=1 threat=4",
        "RECRUIT id",
        "!",
        "DEPLOY id=v1 district=abc threat=4",
        "RECRUIT id=v_1 skill=5 stealth=5",
        "REPORT id=v_1 extra=1",
    ])


def err_domain_recovery():
    return finish([
        "INIT districts=4 budget=30",
        "RECRUIT id=a skill=1 stealth=1",
        "RECRUIT id=a skill=5 stealth=5",
        "DEPLOY id=ghost district=1 threat=3",
        "UPGRADE id=a track=skill points=5",
        "DEPLOY id=a district=1 threat=2",
        "DEPLOY id=a district=1 threat=2",
        "UPGRADE id=a track=stealth points=1",
        "RECRUIT id=b skill=9 stealth=9",
        "DEPLOY id=b district=2 threat=3",
        "ROLLBACK steps=2",
        "REPORT",
        "LEADERBOARD k=1",
    ])


def stress_scale(rng):
    lines = ["INIT districts=8 budget=500"]
    for i in range(50):
        lines.append("RECRUIT id=v%02d skill=%d stealth=%d"
                     % (i, rng.randint(1, 10), rng.randint(1, 10)))
    for _ in range(480):
        pick = rng.randint(0, 99)
        vid = "v%02d" % rng.randint(0, 49)
        if pick < 70:
            lines.append("DEPLOY id=%s district=%d threat=%d"
                         % (vid, rng.randint(1, 8), rng.randint(1, 10)))
        elif pick < 85:
            track = rng.choice(["skill", "stealth", "weapon"])
            lines.append("UPGRADE id=%s track=%s points=%d"
                         % (vid, track, rng.randint(1, 3)))
        elif pick < 93:
            k = rng.randint(1, 10)
            if rng.randint(0, 1) == 0:
                lines.append("LEADERBOARD k=%d" % k)
            else:
                lines.append("LEADERBOARD k=%d min_score=%d max_heat=%d"
                             % (k, rng.randint(0, 40), rng.randint(20, 99)))
        else:
            if rng.randint(0, 1) == 0:
                lines.append("REPORT")
            else:
                lines.append("REPORT id=%s" % vid)
    lines.append("REPORT")
    lines.append("LEADERBOARD k=10")
    return finish(lines)


def stress_churn(rng):
    lines = ["INIT districts=6 budget=400"]
    for i in range(12):
        lines.append("RECRUIT id=c%02d skill=%d stealth=%d"
                     % (i, rng.randint(2, 9), rng.randint(2, 9)))
    for step in range(220):
        vid = "c%02d" % rng.randint(0, 11)
        if step % 7 == 0 and step > 0:
            lines.append("ROLLBACK steps=%d" % rng.randint(1, 2))
            continue
        if step % 13 == 0:
            lines.append("LEADERBOARD k=%d min_score=%d" % (rng.randint(1, 8), rng.randint(0, 30)))
            continue
        if step % 11 == 0:
            lines.append("REPORT id=%s" % vid)
            continue
        lines.append("DEPLOY id=%s district=%d threat=%d"
                     % (vid, rng.randint(1, 6), rng.randint(1, 10)))
        if rng.randint(0, 99) < 22:
            track = rng.choice(["skill", "stealth", "weapon"])
            lines.append("UPGRADE id=%s track=%s points=%d"
                         % (vid, track, rng.randint(1, 2)))
    lines.append("REPORT")
    lines.append("ROLLBACK steps=1")
    lines.append("REPORT")
    return finish(lines)


CASES = [
    ("01_smoke_basic", "smoke", smoke_basic, "Initialization, recruitment, one win and reports."),
    ("02_smoke_workflow", "smoke", smoke_workflow, "Two-vigilante workflow with upgrade and rollback."),
    ("03_func_init_recruit", "functional", func_init_recruit, "INIT guards, duplicate recruits and roster report."),
    ("04_func_deploy_win", "functional", func_deploy_win, "Win resolution, threat bonus and a loss branch."),
    ("05_func_deploy_hold_loss", "functional", func_deploy_hold_loss, "Exact-zero margin, score floor and budget floor."),
    ("06_func_upgrade_tracks", "functional", func_upgrade_tracks, "All upgrade tracks, caps, budget and bad tracks."),
    ("07_func_rollback_chain", "functional", func_rollback_chain, "Nested rollbacks back to an empty roster."),
    ("08_func_leaderboard_ties", "functional", func_leaderboard_ties, "Tie-break ordering and filter combinations."),
    ("09_func_report_metrics", "functional", func_report_metrics, "Mean, lower median, p90 and outlier rollups."),
    ("10_func_cross_state", "functional", func_cross_state, "Cross-command state restored by journal replay."),
    ("11_edge_empty", "boundary", edge_empty, "Blank lines, pre-init queries and INIT without fields."),
    ("12_edge_thresholds", "boundary", edge_thresholds, "Exact hold boundary, alert boundary and lockdown gate."),
    ("13_edge_zero_neg_extremes", "boundary", edge_extremes, "Zero budget, max stats, bad ranges and cap limits."),
    ("14_edge_single_and_ties", "boundary", edge_single_ties, "Single entity, top-K truncation and empty rollbacks."),
    ("15_cf_early_exits", "control_flow", cf_early_exits, "QUIT short-circuits later commands."),
    ("16_cf_loop_continue_break", "control_flow", cf_loop_filters, "Repeated filter sweeps with excluded entries."),
    ("17_err_syntax_args", "error_handling", err_syntax_args, "Malformed tokens, types, duplicates and unknowns."),
    ("18_err_domain_recovery", "error_handling", err_domain_recovery, "Domain errors followed by valid recovery."),
    ("19_stress_scale", "stress", stress_scale, "Roughly 534 deterministic commands over 50 vigilantes."),
    ("20_stress_adversarial_churn", "stress", stress_churn, "Interleaved deploy/upgrade/rollback/query churn."),
]


def main():
    """Emit every .in file and the manifest with fixed seed 7777."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    rng = random.Random(7777)
    manifest_cases = []
    for case_id, tag, builder, description in CASES:
        text = builder(rng) if tag == "stress" else builder()
        in_path = CASES_DIR / (case_id + ".in")
        in_path.write_text(text, encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p313_urban_rampage",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
