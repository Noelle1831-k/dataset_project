"""Deterministic Model-B case generator for Solar System Explorer."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def register(ident, name, kind, parent, orbit, radius, period):
    return f"REGISTER id={ident} name={name} kind={kind} parent={parent} orbit_km={orbit} radius_km={radius} period_days={period}"


BASE = [
    register("sun", "Sun", "star", "-", 0, 696340, 0),
    register("mercury", "Mercury", "planet", "sun", 57900000, 2439, 88),
    register("venus", "Venus", "planet", "sun", 108200000, 6051, 225),
    register("earth", "Earth", "planet", "sun", 149600000, 6371, 365),
    register("mars", "Mars", "planet", "sun", 227900000, 3389, 687),
]


def basic_case():
    return [
        register("sun", "Sun", "star", "-", 0, 696340, 0),
        register("earth", "Earth", "planet", "sun", 149600000, 6371, 365),
        register("moon", "Moon", "moon", "earth", 384400, 1737, 27),
        "INSPECT id=earth",
        "FILTER parent=sun",
        "LEADERBOARD metric=radius top=2",
        "EXIT",
    ]


def workflow_case():
    return BASE + [
        "UPDATE id=earth field=radius_km value=6372",
        "INSPECT id=earth",
        "LEADERBOARD metric=orbit top=3",
        "ROLLBACK steps=1",
        "INSPECT id=earth",
        "REMOVE id=mars",
        "ROLLBACK steps=1",
        "FILTER kind=planet sort=name order=asc",
        "EXIT",
    ]


def register_inspect_case():
    return BASE + [
        register("moon", "Moon", "moon", "earth", 384400, 1737, 27),
        register("ceres", "Ceres", "dwarf", "sun", 413700000, 473, 1682),
        register("halley", "Halley", "comet", "sun", 500000000, 5, 27510),
        "INSPECT id=sun",
        "INSPECT id=moon",
        "INSPECT id=halley",
        "FILTER kind=moon",
        "COUNT",
        "EXIT",
    ]


def update_fields_case():
    return BASE + [
        register("moon", "Moon", "moon", "earth", 384400, 1737, 27),
        "UPDATE id=earth field=name value=Terra",
        "UPDATE id=earth field=kind value=dwarf",
        "UPDATE id=earth field=orbit_km value=149600001",
        "UPDATE id=moon field=parent value=mars",
        "UPDATE id=moon field=radius_km value=1738",
        "UPDATE id=moon field=period_days value=28",
        "INSPECT id=earth",
        "INSPECT id=moon",
        "FILTER kind=moon parent=mars",
        "EXIT",
    ]


def filter_case():
    return BASE + [
        register("moon", "Moon", "moon", "earth", 384400, 1737, 27),
        register("phobos", "Phobos", "moon", "mars", 9376, 11, 1),
        register("deimos", "Deimos", "moon", "mars", 23463, 6, 2),
        register("ceres", "Ceres", "dwarf", "sun", 413700000, 473, 1682),
        "FILTER",
        "FILTER kind=moon sort=radius order=asc",
        "FILTER parent=mars sort=name order=desc",
        "FILTER kind=planet parent=sun sort=period order=desc limit=2",
        "FILTER kind=none",
        "EXIT",
    ]


def leaderboard_case():
    return [
        register("sun", "Sun", "star", "-", 0, 696340, 0),
        register("zeta", "Zeta", "planet", "sun", 900, 50, 9),
        register("alpha", "Alpha", "planet", "sun", 700, 50, 7),
        register("beta", "Beta", "planet", "sun", 800, 50, 8),
        register("gamma", "Gamma", "moon", "zeta", 300, 80, 3),
        "LEADERBOARD metric=radius top=3",
        "LEADERBOARD metric=radius kind=moon top=1",
        "LEADERBOARD metric=orbit top=2",
        "LEADERBOARD metric=period top=10",
        "EXIT",
    ]


def rollback_update_case():
    return BASE + [
        "UPDATE id=earth field=radius_km value=6400",
        "UPDATE id=earth field=name value=Gaia",
        "UPDATE id=mars field=orbit_km value=1",
        "INSPECT id=earth",
        "ROLLBACK steps=2",
        "INSPECT id=earth",
        "FILTER kind=planet sort=orbit order=desc",
        "ROLLBACK steps=1",
        "INSPECT id=earth",
        "EXIT",
    ]


def rollback_remove_case():
    return BASE + [
        register("moon", "Moon", "moon", "earth", 384400, 1737, 27),
        "REMOVE id=moon",
        "REMOVE id=mars",
        "FILTER parent=sun sort=name order=asc",
        "ROLLBACK steps=1",
        "INSPECT id=mars",
        "ROLLBACK steps=1",
        "INSPECT id=earth",
        "ROLLBACK steps=1",
        "INSPECT id=earth",
        "EXIT",
    ]


def parent_policy_case():
    return BASE + [
        "REMOVE id=sun",
        "REMOVE id=earth",
        register("orphan", "Orphan", "planet", "-", 10, 10, 10),
        register("lost", "Lost", "moon", "nowhere", 10, 10, 10),
        "UPDATE id=earth field=parent value=mars",
        "UPDATE id=mars field=parent value=earth",
        "UPDATE id=sun field=kind value=planet",
        "UPDATE id=earth field=kind value=star",
        "UPDATE id=earth field=name value=Earth",
        "REMOVE id=mars",
        "INSPECT id=sun",
        "EXIT",
    ]


def sort_orders_case():
    return BASE + [
        register("moon", "Moon", "moon", "earth", 384400, 1737, 27),
        register("ceres", "Ceres", "dwarf", "sun", 413700000, 473, 1682),
        "FILTER sort=name order=desc",
        "FILTER sort=name order=asc limit=3",
        "FILTER sort=radius order=asc",
        "FILTER sort=period order=desc limit=4",
        "FILTER sort=orbit order=asc kind=planet",
        "EXIT",
    ]


def empty_case():
    return [
        "",
        "FILTER",
        "LEADERBOARD metric=radius",
        "INSPECT id=none",
        "REMOVE id=none",
        "ROLLBACK steps=1",
        "FILTER kind=planet",
        "EXIT",
    ]


def threshold_case():
    return [
        register("sol", "Sol", "star", "-", 0, 1, 0),
        register("edge", "Edge", "planet", "sol", 0, 1, 0),
        register("far", "Far", "moon", "sol", 10000000000, 10000000, 1000000),
        register("bad0", "Bad0", "planet", "sol", 0, 0, 0),
        register("bad1", "Bad1", "planet", "sol", 0, 10000001, 0),
        register("bad2", "Bad2", "planet", "sol", 10000000001, 1, 0),
        register("bad3", "Bad3", "planet", "sol", 0, 1, 1000001),
        "FILTER sort=radius order=asc",
        "LEADERBOARD metric=orbit top=2",
        "ROLLBACK steps=1",
        "INSPECT id=far",
        "EXIT",
    ]


def extremes_case():
    return [
        "REGISTER id=-1 name=X kind=planet parent=sol orbit_km=1 radius_km=1 period_days=1",
        "REGISTER id=One name=Bad_Name kind=planet parent=sol orbit_km=1 radius_km=1 period_days=1",
        register("sol", "Sol", "star", "-", 0, 1, 0),
        register("neg", "Neg", "planet", "sol", -1, 1, 1),
        register("plus", "Plus", "planet", "sol", +1, 1, 1),
        "REGISTER id=sp name=Two_Words kind=planet parent=sol orbit_km=1 radius_km=1 period_days=1",
        "REGISTER id=dup name=Dup kind=planet parent=sol orbit_km=1 radius_km=1 period_days=1 orbit_km=2",
        register("tiny", "Tiny", "moon", "sol", 0, 1, 0),
        "FILTER limit=0",
        "FILTER limit=1001",
        "LEADERBOARD metric=radius top=0",
        "LEADERBOARD metric=bogus",
        "EXIT",
    ]


def ties_case():
    return [
        register("sol", "Sol", "star", "-", 0, 100, 0),
        register("b", "Same", "planet", "sol", 10, 5, 10),
        "LEADERBOARD metric=radius top=1",
        "FILTER sort=radius order=desc limit=1",
        "FILTER sort=name order=desc limit=1",
        "FILTER limit=1",
        "INSPECT id=b",
        "EXIT",
    ]


def early_exit_case():
    return BASE + [
        "  ",
        "lower id=sun",
        "EXIT extra=1",
        "EXIT",
        "REGISTER id=ignored name=Ignored kind=planet parent=sun orbit_km=1 radius_km=1 period_days=1",
    ]


def loop_control_case():
    lines = BASE + [
        "REGISTER id=x name=Bad kind=planet parent=- orbit_km=1 radius_km=1 period_days=1",
        "UPDATE id=earth field=kind value=planet",
        "FILTER kind=planet sort=radius order=desc limit=2",
        "LEADERBOARD metric=radius top=2",
        "REMOVE id=mercury",
        "ROLLBACK steps=1",
        "FILTER kind=planet sort=name order=asc",
        "QUIT",
        "FILTER kind=moon",
    ]
    return lines


def syntax_case():
    return [
        register("sol", "Sol", "star", "-", 0, 10, 0),
        "REGISTER",
        "REGISTER id=sun name=Sun kind=star parent=- orbit_km=0 radius_km=1 period_days=0 extra=1",
        "REGISTER id=sun name=Sun kind=star parent=- orbit_km=0 orbit_km=1 radius_km=1 period_days=0",
        "REGISTER id=naked name=N",
        "UPDATE id=sol",
        "UPDATE id=sol field=id value=sun",
        "FILTER sort=bogus",
        "LEADERBOARD metric=radius top=0",
        "ROLLBACK steps=0",
        "ROLLBACK steps=1",
        "NOPE",
        "EXIT now=1",
        "EXIT",
    ]


def domain_recovery_case():
    return BASE + [
        register("sun", "Sun2", "star", "-", 0, 10, 0),
        "UPDATE id=none field=name value=Nope",
        register("child", "Child", "moon", "earth", 1, 1, 1),
        "REMOVE id=earth",
        register("orphan", "Orphan", "planet", "missing", 1, 1, 1),
        "UPDATE id=earth field=parent value=earth",
        "UPDATE id=earth field=name value=Earth2",
        "REMOVE id=child",
        "REMOVE id=earth",
        "ROLLBACK steps=2",
        "INSPECT id=earth",
        "FILTER kind=moon",
        "EXIT",
    ]


def stress_scale_case():
    lines = [register("sun", "Sun", "star", "-", 0, 696340, 0)]
    for index in range(400):
        kind = "planet" if index % 5 else "dwarf"
        orbit = RNG.randint(0, 10_000_000_000)
        radius = RNG.randint(1, 10_000_000)
        period = RNG.randint(0, 1_000_000)
        lines.append(register(f"b{index:03d}", f"Body_{index:03d}", kind, "sun", orbit, radius, period))
    for index in range(50):
        body = RNG.randrange(400)
        field, value = RNG.choice([
            ("radius_km", str(RNG.randint(1, 10_000_000))),
            ("orbit_km", str(RNG.randint(0, 10_000_000_000))),
            ("period_days", str(RNG.randint(0, 1_000_000))),
            ("name", f"Renamed_{index:03d}"),
        ])
        lines.append(f"UPDATE id=b{body:03d} field={field} value={value}")
    for index in range(150):
        body = RNG.randrange(400)
        action = index % 5
        if action == 0:
            lines.append("FILTER kind=planet sort=radius order=desc limit=7")
        elif action == 1:
            lines.append("LEADERBOARD metric=orbit top=5")
        elif action == 2:
            lines.append(f"INSPECT id=b{body:03d}")
        elif action == 3:
            lines.append("FILTER parent=sun sort=name order=asc limit=9")
        else:
            lines.append("ROLLBACK steps=1")
    lines.append("EXIT")
    return lines


def stress_churn_case():
    lines = [register("sun", "Sun", "star", "-", 0, 696340, 0)]
    cursor = 0
    alive = 0
    for cycle in range(160):
        body = f"c{cursor:03d}"
        lines.append(register(body, f"Churn_{cursor:03d}", "planet", "sun",
                              RNG.randint(0, 10_000_000_000), RNG.randint(1, 10_000_000),
                              RNG.randint(0, 1_000_000)))
        cursor += 1
        alive += 1
        lines.append(f"UPDATE id={body} field=radius_km value={RNG.randint(1, 10_000_000)}")
        if cycle % 3 == 0:
            lines.append(f"REMOVE id={body}")
            alive -= 1
            lines.append("ROLLBACK steps=1")
            alive += 1
        elif cycle % 3 == 1:
            lines.append("FILTER parent=sun sort=orbit order=desc limit=4")
        else:
            lines.append("LEADERBOARD metric=period top=3")
        if cycle % 7 == 0:
            lines.append("ROLLBACK steps=2")
            alive = max(1, alive - 1)
    lines.append("FILTER kind=planet sort=name order=asc limit=10")
    lines.append("LEADERBOARD metric=radius top=10")
    lines.append("EXIT")
    return lines


SPECS = [
    ("01_smoke_basic", "smoke", basic_case, "basic registration, inspect, filter, and ranking"),
    ("02_smoke_workflow", "smoke", workflow_case, "multi-command workflow with rollback"),
    ("03_func_register_inspect", "functional", register_inspect_case, "registration and entity inspection"),
    ("04_func_update_fields", "functional", update_fields_case, "all mutable fields and entity views"),
    ("05_func_filter_ranges", "functional", filter_case, "predicate combinations and limits"),
    ("06_func_leaderboard_ties", "functional", leaderboard_case, "metric ranking with id tie breaks"),
    ("07_func_rollback_update", "functional", rollback_update_case, "multi-step update rollback"),
    ("08_func_rollback_remove", "functional", rollback_remove_case, "remove and repeated undo"),
    ("09_func_parent_policy", "functional", parent_policy_case, "hierarchy, cycle, and removal constraints"),
    ("10_func_sort_orders", "functional", sort_orders_case, "all sort keys in both orders"),
    ("11_edge_empty", "boundary", empty_case, "empty catalog and empty history"),
    ("12_edge_thresholds", "boundary", threshold_case, "exact numeric bounds"),
    ("13_edge_zero_neg_extremes", "boundary", extremes_case, "zero, negative, and malformed values"),
    ("14_edge_single_and_ties", "boundary", ties_case, "single-item views and equal keys"),
    ("15_cf_early_exits", "control_flow", early_exit_case, "blank lines, bad exit, and stop"),
    ("16_cf_loop_continue_break", "control_flow", loop_control_case, "errors followed by continued work"),
    ("17_err_syntax_args", "error_handling", syntax_case, "syntax, argument, and range errors"),
    ("18_err_domain_recovery", "error_handling", domain_recovery_case, "domain errors followed by recovery"),
    ("19_stress_scale", "stress", stress_scale_case, "551 registrations and mixed queries"),
    ("20_stress_adversarial_churn", "stress", stress_churn_case, "interleaved create/update/remove/rollback"),
]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p153_solar_system_explorer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, builder, description in SPECS:
        lines = builder()
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        (CASES / in_name).write_text("\n".join(lines) + "\n", encoding="utf-8")
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
