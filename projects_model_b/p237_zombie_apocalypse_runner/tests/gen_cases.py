"""Deterministic case generator for the zombie apocalypse runner CLI (seed 7777)."""
import json
import os
import random

SEED = 7777
BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
CLASSES = ("TRACEUR", "GUNNER", "MEDIC", "SCAV")


def join(lines):
    """Join protocol lines into a single trailing-newline document."""
    return "\n".join(lines) + "\n"


def stress_scale():
    """~575 commands: sustained deploys, ticks, fights, restocks and queries."""
    rng = random.Random(SEED)
    ids = ["z{:02d}".format(i) for i in range(1, 13)]
    lines = []
    for index, rid in enumerate(ids):
        lines.append("DEPLOY runner={} class={} pace={} health={}".format(
            rid, CLASSES[index % len(CLASSES)], 2 + (index % 8), 30 + rng.randint(0, 60)))
    for _ in range(560):
        pick = rng.randint(0, 99)
        rid = ids[rng.randint(0, len(ids) - 1)]
        if pick < 45:
            lines.append("TICK n={}".format(1 + rng.randint(0, 4)))
        elif pick < 75:
            lines.append("ENGAGE runner={} zombies={}".format(rid, 1 + rng.randint(0, 20)))
        elif pick < 88:
            lines.append("RESTOCK runner={} units={}".format(rid, 1 + rng.randint(0, 40)))
        elif pick < 95:
            lines.append("FILTER class={} top={}".format(
                CLASSES[rng.randint(0, 3)], 1 + rng.randint(0, 4)))
        else:
            lines.append("REPORT top={}".format(1 + rng.randint(0, 5)))
    lines.append("REPORT top=5")
    lines.append("EXIT")
    return lines


def stress_churn():
    """Interleaved create / mutate / rollback / redeploy cycles with failures."""
    rng = random.Random(SEED)
    ids = ["ch{:02d}".format(i) for i in range(1, 7)]
    lines = []
    for index, rid in enumerate(ids):
        lines.append("DEPLOY runner={} class={} pace={} health={}".format(
            rid, CLASSES[rng.randint(0, 3)], 1 + rng.randint(0, 8), 25 + rng.randint(0, 70)))
    serial = 0
    for _ in range(260):
        rid = ids[rng.randint(0, len(ids) - 1)]
        pick = rng.randint(0, 99)
        if pick < 30:
            lines.append("ROLLBACK steps={}".format(1 + rng.randint(0, 3)))
        elif pick < 45:
            lines.append("DEPLOY runner=zz{:03d} class={} pace={} health={}".format(
                serial, CLASSES[rng.randint(0, 3)], 1 + rng.randint(0, 9), 10 + rng.randint(0, 90)))
            serial += 1
        elif pick < 70:
            lines.append("ENGAGE runner={} zombies={}".format(rid, 1 + rng.randint(0, 20)))
        elif pick < 85:
            lines.append("TICK n={}".format(1 + rng.randint(1, 3)))
        elif pick < 95:
            lines.append("RESTOCK runner={} units={}".format(rid, 1 + rng.randint(0, 30)))
        else:
            lines.append("INSPECT runner={}".format(rid))
    lines.append("FILTER min_dist=0 top=3")
    lines.append("REPORT top=4")
    lines.append("QUIT")
    return lines


def build_cases():
    """Return the 20-case suite as (id, tag, description, lines) tuples."""
    return [
        ("01_smoke_basic", "smoke", "deploy, tick, inspect and report on one survivor", [
            "DEPLOY runner=r1 class=SCAV pace=5 health=70",
            "TICK n=2",
            "INSPECT runner=r1",
            "REPORT",
            "EXIT"]),
        ("02_smoke_workflow", "smoke", "two runner workflow with combat, filter and rollback", [
            "DEPLOY runner=scout class=TRACEUR pace=8 health=90",
            "DEPLOY runner=gunny class=GUNNER pace=4 health=60",
            "TICK n=6",
            "ENGAGE runner=gunny zombies=6",
            "FILTER status=ACTIVE",
            "ROLLBACK steps=1",
            "REPORT top=3",
            "EXIT"]),
        ("03_func_deploy_classes", "functional", "all four archetypes, inspect and class filter", [
            "DEPLOY runner=ada class=TRACEUR pace=9 health=100",
            "DEPLOY runner=bex class=GUNNER pace=3 health=100",
            "DEPLOY runner=cyn class=MEDIC pace=5 health=100",
            "DEPLOY runner=dot class=SCAV pace=7 health=100",
            "INSPECT runner=ada",
            "INSPECT runner=bex",
            "INSPECT runner=cyn",
            "INSPECT runner=dot",
            "FILTER class=MEDIC",
            "REPORT top=4",
            "EXIT"]),
        ("04_func_tick_pressure", "functional", "multi-batch ticks expose rising hazard pressure", [
            "DEPLOY runner=ada class=TRACEUR pace=8 health=95",
            "DEPLOY runner=bex class=SCAV pace=4 health=95",
            "TICK n=7",
            "INSPECT runner=ada",
            "INSPECT runner=bex",
            "TICK n=9",
            "FILTER status=ACTIVE",
            "REPORT top=2",
            "EXIT"]),
        ("05_func_engage_branches", "functional", "full-kill, partial-kill and heavy-damage fights", [
            "DEPLOY runner=gun class=GUNNER pace=5 health=100",
            "DEPLOY runner=sca class=SCAV pace=2 health=40",
            "ENGAGE runner=gun zombies=2",
            "ENGAGE runner=gun zombies=12",
            "ENGAGE runner=gun zombies=40",
            "INSPECT runner=gun",
            "ENGAGE runner=sca zombies=9",
            "INSPECT runner=sca",
            "REPORT top=3",
            "EXIT"]),
        ("06_func_restock_cap", "functional", "restock saturation at the 999 supply cap", [
            "DEPLOY runner=sca class=SCAV pace=3 health=60",
            "RESTOCK runner=sca units=100",
            "RESTOCK runner=sca units=100",
            "RESTOCK runner=sca units=100",
            "RESTOCK runner=sca units=100",
            "RESTOCK runner=sca units=100",
            "RESTOCK runner=sca units=100",
            "RESTOCK runner=sca units=100",
            "RESTOCK runner=sca units=100",
            "RESTOCK runner=sca units=100",
            "RESTOCK runner=sca units=100",
            "INSPECT runner=sca",
            "ENGAGE runner=sca zombies=11",
            "INSPECT runner=sca",
            "REPORT",
            "EXIT"]),
        ("07_func_rollback_chain", "functional", "chained rollbacks over deploy, tick and restock", [
            "DEPLOY runner=ada class=TRACEUR pace=6 health=90",
            "DEPLOY runner=bex class=MEDIC pace=4 health=90",
            "TICK n=5",
            "ENGAGE runner=ada zombies=7",
            "RESTOCK runner=bex units=25",
            "ROLLBACK steps=1",
            "INSPECT runner=bex",
            "ROLLBACK steps=2",
            "INSPECT runner=ada",
            "REPORT top=2",
            "ROLLBACK steps=1",
            "TICK n=3",
            "REPORT top=2",
            "EXIT"]),
        ("08_func_filter_ranges", "functional", "predicate combinations, range scans and top-K", [
            "DEPLOY runner=ada class=TRACEUR pace=9 health=80",
            "DEPLOY runner=bex class=GUNNER pace=2 health=80",
            "DEPLOY runner=cyn class=SCAV pace=5 health=80",
            "DEPLOY runner=dot class=MEDIC pace=4 health=80",
            "TICK n=8",
            "FILTER min_dist=20",
            "FILTER class=SCAV",
            "FILTER min_score=200",
            "FILTER min_dist=10 min_score=100 top=2",
            "FILTER status=DOWNED",
            "FILTER top=3",
            "REPORT top=5",
            "EXIT"]),
        ("09_func_tie_break", "functional", "identical scores then kill-driven tie reordering", [
            "DEPLOY runner=alpha class=SCAV pace=4 health=50",
            "DEPLOY runner=beta class=SCAV pace=4 health=50",
            "DEPLOY runner=gamma class=SCAV pace=4 health=50",
            "REPORT top=3",
            "FILTER class=SCAV",
            "ENGAGE runner=beta zombies=4",
            "ENGAGE runner=gamma zombies=2",
            "REPORT top=3",
            "INSPECT runner=alpha",
            "EXIT"]),
        ("10_func_cross_state", "functional", "state carried across tick, restock, engage and inspect", [
            "DEPLOY runner=ada class=MEDIC pace=6 health=70",
            "TICK n=4",
            "INSPECT runner=ada",
            "RESTOCK runner=ada units=13",
            "ENGAGE runner=ada zombies=6",
            "TICK n=5",
            "INSPECT runner=ada",
            "FILTER min_dist=30",
            "REPORT top=1",
            "EXIT"]),
        ("11_edge_empty", "boundary", "empty registry report, filter, inspect and rollback", [
            "",
            "REPORT",
            "FILTER min_dist=0",
            "INSPECT runner=ghost",
            "ROLLBACK steps=1",
            "ROLLBACK steps=32",
            "EXIT",
            ""]),
        ("12_edge_thresholds", "boundary", "alert 25/26, pace cost 6/7 and supply-zero boundary", [
            "DEPLOY runner=low class=TRACEUR pace=6 health=25",
            "DEPLOY runner=ok class=TRACEUR pace=6 health=26",
            "DEPLOY runner=fast class=GUNNER pace=7 health=40",
            "DEPLOY runner=slow class=MEDIC pace=6 health=40",
            "INSPECT runner=low",
            "INSPECT runner=ok",
            "TICK n=3",
            "INSPECT runner=fast",
            "INSPECT runner=slow",
            "ENGAGE runner=fast zombies=1",
            "ENGAGE runner=fast zombies=1",
            "ENGAGE runner=fast zombies=1",
            "ENGAGE runner=fast zombies=1",
            "ENGAGE runner=fast zombies=1",
            "INSPECT runner=fast",
            "TICK n=1",
            "INSPECT runner=ok",
            "REPORT top=2",
            "EXIT"]),
        ("13_edge_zero_neg_extremes", "boundary", "zero filters, lowest stats and rejected extremes", [
            "FILTER top=1",
            "ROLLBACK steps=32",
            "DEPLOY runner=zz class=SCAV pace=1 health=1",
            "TICK n=1",
            "INSPECT runner=zz",
            "DEPLOY runner=bad1 class=SCAV pace=0 health=50",
            "DEPLOY runner=bad2 class=SCAV pace=50 health=50",
            "DEPLOY runner=bad3 class=SCAV pace=5 health=0",
            "DEPLOY runner=bad4 class=SCAV pace=5 health=101",
            "RESTOCK runner=zz units=0",
            "ENGAGE runner=zz zombies=0",
            "TICK n=0",
            "FILTER min_dist=0 min_score=0",
            "REPORT",
            "EXIT"]),
        ("14_edge_single_and_ties", "boundary", "single runner, duplicate deploy, no downed matches", [
            "DEPLOY runner=solo class=MEDIC pace=5 health=44",
            "REPORT",
            "FILTER status=DOWNED",
            "FILTER top=1",
            "DEPLOY runner=solo class=MEDIC pace=5 health=44",
            "INSPECT runner=solo",
            "INSPECT runner=nobody",
            "REPORT top=10",
            "EXIT"]),
        ("15_cf_early_exits", "control_flow", "EXIT termination ignores the trailing command stream", [
            "DEPLOY runner=ada class=GUNNER pace=4 health=30",
            "TICK n=2",
            "EXIT",
            "DEPLOY runner=ghost class=SCAV pace=4 health=30",
            "REPORT"]),
        ("16_cf_loop_continue_break", "control_flow", "tick skips downed runners then stops for EXTRACTED", [
            "DEPLOY runner=ada class=TRACEUR pace=10 health=100",
            "DEPLOY runner=bex class=GUNNER pace=1 health=4",
            "DEPLOY runner=cyn class=SCAV pace=5 health=60",
            "ENGAGE runner=bex zombies=40",
            "TICK n=6",
            "TICK n=14",
            "INSPECT runner=ada",
            "TICK n=1",
            "INSPECT runner=ada",
            "FILTER status=EXTRACTED",
            "FILTER status=ACTIVE",
            "TICK n=3",
            "REPORT top=3",
            "EXIT"]),
        ("17_err_syntax_args", "error_handling", "syntax, missing, unknown, duplicate and bound errors", [
            "ENGAGE runner=ada",
            "TICK",
            "TICK n=3 extra=1",
            "TICK n=3 n=4",
            "TICK n=3x",
            "TICK n=-2",
            "TICK n=201",
            "TICK n=0",
            "DEPLOY runner=BadID class=SCAV pace=3 health=30",
            "DEPLOY runner=ada class=ALIEN pace=3 health=30",
            "DEPLOY runner=ada class=SCAV pace=3 health=30",
            "DEPLOY runner=ok class=SCAV pace=3",
            "DEPLOY runner=ok class=SCAV pace=3 health=30 mode=x",
            "FILTER color=red",
            "FILTER top=11",
            "DEPLOY runner=ok class=SCAV pace=3 health=30",
            "RESTOCK runner=ok units=1",
            "EXIT now",
            "QUIT",
            "EXIT"]),
        ("18_err_domain_recovery", "error_handling", "not-found, duplicate and over-range errors recover", [
            "INSPECT runner=ghost",
            "ENGAGE runner=ghost zombies=3",
            "RESTOCK runner=ghost units=5",
            "DEPLOY runner=ada class=GUNNER pace=5 health=100",
            "DEPLOY runner=ada class=TRACEUR pace=5 health=100",
            "ENGAGE runner=ada zombies=40",
            "INSPECT runner=ada",
            "ENGAGE runner=ada zombies=5",
            "RESTOCK runner=ada units=10",
            "ROLLBACK steps=4",
            "INSPECT runner=ada",
            "DEPLOY runner=ada class=SCAV pace=3 health=40",
            "ROLLBACK steps=1",
            "INSPECT runner=ada",
            "ROLLBACK steps=20",
            "REPORT",
            "EXIT"]),
        ("19_stress_scale", "stress", "575 deterministic commands across twelve survivors",
            stress_scale()),
        ("20_stress_adversarial_churn", "stress", "interleaved create, mutate, rollback and redeploy churn",
            stress_churn()),
    ]


def write_suite():
    """Write every `.in` file and the manifest; return the manifest dict."""
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = build_cases()
    entries = []
    for case_id, tag, description, lines in cases:
        name = case_id + ".in"
        with open(os.path.join(CASES_DIR, name), "w", encoding="utf-8") as handle:
            handle.write(join(lines))
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 3000 if tag == "stress" else 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p237_zombie_apocalypse_runner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return manifest


def main():
    manifest = write_suite()
    tags = {}
    for entry in manifest["cases"]:
        tags[entry["tag"]] = tags.get(entry["tag"], 0) + 1
    print("generated {} cases: {}".format(len(manifest["cases"]), tags))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
