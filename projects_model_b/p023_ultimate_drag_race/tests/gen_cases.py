"""Deterministic case generator for the Ultimate Drag Race CLI (seed 7777)."""

import json
import pathlib
import random

ROOT = pathlib.Path(__file__).resolve().parent
CASES = ROOT / "cases"
TASK_ID = "p023_ultimate_drag_race"
RNG = random.Random(7777)
ENTRIES = []


def emit(case_id, tag, lines, description):
    """Write one .in file and append its manifest record."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    ENTRIES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def smoke_basic():
    lines = [
        "INIT track=400",
        "REGISTER id=apex accel=88 top=310 grip=64",
        "REGISTER id=bolt accel=72 top=240 grip=90",
        "LOADOUT id=apex nitro=2",
        "RUN id=apex",
        "RUN id=bolt",
        "LEADERBOARD limit=2",
        "EXIT",
    ]
    emit("01_smoke_basic", "smoke", lines, "init, register, loadout, run, rank")


def smoke_workflow():
    lines = [
        "INIT track=800",
        "REGISTER id=alpha accel=95 top=360 grip=40",
        "REGISTER id=beta accel=55 top=160 grip=95",
        "REGISTER id=gamma accel=70 top=220 grip=70",
        "LOADOUT id=beta nitro=3",
        "RUN id=gamma",
        "RUN id=beta",
        "RUN id=alpha",
        "ROLLBACK steps=1",
        "LEADERBOARD limit=3",
        "EXIT",
    ]
    emit("02_smoke_workflow", "smoke", lines, "multi-car workflow with rollback")


def func_register_classes():
    lines = [
        "INIT track=200",
        "REGISTER id=s1 accel=40 top=150 grip=30",
        "REGISTER id=g1 accel=50 top=180 grip=80",
        "REGISTER id=t1 accel=80 top=300 grip=20",
        "REGISTER id=t2 accel=99 top=399 grip=99",
        "REGISTER id=s1 accel=10 top=120 grip=10",
        "INIT track=1000",
        "REGISTER id=again accel=60 top=250 grip=60",
        "INIT track=2000",
        "LEADERBOARD",
        "EXIT",
    ]
    emit("03_func_register_classes", "functional", lines, "class branches, duplicate id, init reset")


def func_loadout_bounds():
    lines = [
        "INIT track=600",
        "REGISTER id=one accel=30 top=140 grip=40",
        "LOADOUT id=one nitro=0",
        "RUN id=one",
        "LOADOUT id=one nitro=3",
        "RUN id=one",
        "LOADOUT id=one nitro=1",
        "RUN id=one",
        "LOADOUT id=one nitro=4",
        "LOADOUT id=ghost nitro=2",
        "EXIT",
    ]
    emit("04_func_loadout_bounds", "functional", lines, "nitro sweep and loadout errors")


def func_run_physics():
    lines = ["INIT track=1200"]
    profiles = [
        ("slow", 5, 110, 5),
        ("mid", 45, 200, 35),
        ("fast", 90, 340, 60),
        ("grip", 25, 160, 100),
    ]
    for ident, accel, top, grip in profiles:
        lines.append(
            "REGISTER id=%s accel=%d top=%d grip=%d" % (ident, accel, top, grip)
        )
    for ident, _a, _t, _g in profiles:
        lines.append("RUN id=" + ident)
    lines += ["RUN id=fast", "RUN id=fast", "LEADERBOARD limit=4", "EXIT"]
    emit("05_func_run_physics", "functional", lines, "physics spread and improvement alerts")


def func_ties():
    lines = ["INIT track=400"]
    for ident in ("zz", "aa", "mm"):
        lines.append("REGISTER id=%s accel=80 top=320 grip=60" % ident)
    for ident in ("zz", "aa", "mm"):
        lines.append("RUN id=" + ident)
    lines += ["RUN id=aa", "RUN id=aa", "LEADERBOARD limit=3", "EXIT"]
    emit("06_func_ties", "functional", lines, "identical profiles and id tie-break")


def func_leaderboard_order():
    lines = ["INIT track=900"]
    tuned = [
        ("c1", 10, 100, 10),
        ("c2", 60, 200, 60),
        ("c3", 95, 380, 30),
        ("c4", 40, 160, 95),
        ("c5", 70, 260, 50),
    ]
    for ident, accel, top, grip in tuned:
        lines.append("REGISTER id=%s accel=%d top=%d grip=%d" % (ident, accel, top, grip))
    for ident in ("c5", "c3", "c1", "c4", "c2"):
        lines.append("RUN id=" + ident)
    lines += ["LEADERBOARD limit=2", "LEADERBOARD limit=5", "LEADERBOARD limit=1", "EXIT"]
    emit("07_func_leaderboard_order", "functional", lines, "top-K truncation and ordering")


def func_leaderboard_filter():
    lines = ["INIT track=700"]
    for ident, top in (("low", 110), ("mid", 240), ("high", 390)):
        lines.append("REGISTER id=%s accel=50 top=%d grip=50" % (ident, top))
    for ident in ("high", "mid", "low"):
        lines.append("RUN id=" + ident)
    lines += [
        "LEADERBOARD min_top=240",
        "LEADERBOARD min_top=390",
        "LEADERBOARD min_top=400",
        "LEADERBOARD min_top=100 limit=1",
        "LEADERBOARD min_top=99",
        "EXIT",
    ]
    emit("08_func_leaderboard_filter", "functional", lines, "range filter and empty ranking")


def func_rollback_chain():
    lines = [
        "INIT track=500",
        "REGISTER id=a accel=44 top=180 grip=50",
        "REGISTER id=b accel=66 top=260 grip=70",
        "RUN id=a",
        "LOADOUT id=b nitro=2",
        "RUN id=b",
        "ROLLBACK steps=1",
        "LEADERBOARD",
        "ROLLBACK steps=2",
        "RUN id=a",
        "REGISTER id=c accel=90 top=300 grip=20",
        "RUN id=c",
        "ROLLBACK steps=1",
        "LEADERBOARD limit=2",
        "EXIT",
    ]
    emit("09_func_rollback_chain", "functional", lines, "chained rewind and replay")


def func_cross_state():
    lines = [
        "INIT track=300",
        "REGISTER id=x accel=77 top=280 grip=33",
        "LOADOUT id=x nitro=1",
        "RUN id=x",
        "ROLLBACK steps=2",
        "RUN id=x",
        "INIT track=1800",
        "RUN id=x",
        "REGISTER id=x accel=55 top=190 grip=85",
        "RUN id=x",
        "RUN id=x",
        "LEADERBOARD",
        "INIT track=200",
        "REGISTER id=y accel=100 top=400 grip=100",
        "RUN id=y",
        "EXIT",
    ]
    emit("10_func_cross_state", "functional", lines, "state across rollback and re-init")


def edge_empty():
    lines = ["", "   ", "INIT track=1000", "LEADERBOARD", "", "EXIT"]
    emit("11_edge_empty", "boundary", lines, "blank lines and empty leaderboard")


def edge_thresholds():
    lines = [
        "INIT track=200",
        "REGISTER id=min accel=1 top=100 grip=1",
        "RUN id=min",
        "LOADOUT id=min nitro=3",
        "RUN id=min",
        "INIT track=2000",
        "REGISTER id=max accel=100 top=400 grip=100",
        "LOADOUT id=max nitro=3",
        "RUN id=max",
        "LEADERBOARD limit=64",
        "LEADERBOARD limit=65",
        "LEADERBOARD min_top=399",
        "LEADERBOARD min_top=400",
        "INIT track=199",
        "INIT track=2001",
        "REGISTER id=b1 accel=0 top=100 grip=1",
        "REGISTER id=b2 accel=101 top=100 grip=1",
        "REGISTER id=b3 accel=1 top=99 grip=1",
        "REGISTER id=b4 accel=1 top=401 grip=1",
        "REGISTER id=b5 accel=1 top=100 grip=0",
        "REGISTER id=b6 accel=1 top=100 grip=101",
        "EXIT",
    ]
    emit("12_edge_thresholds", "boundary", lines, "min/max sweeps on every bound")


def edge_extremes():
    lines = [
        "INIT track=2000",
        "REGISTER id=zero accel=1 top=100 grip=1 nitro=0",
        "REGISTER id=huge accel=100 top=400 grip=100",
        "LOADOUT id=huge nitro=0",
        "RUN id=zero",
        "RUN id=huge",
        "ROLLBACK steps=1",
        "ROLLBACK steps=2",
        "ROLLBACK steps=0",
        "ROLLBACK steps=999",
        "INIT track=200",
        "REGISTER id=neg1 accel=-5 top=150 grip=20",
        "REGISTER id=neg2 accel=20 top=150 grip=-9",
        "LOADOUT id=neg1 nitro=-1",
        "EXIT",
    ]
    emit("13_edge_zero_neg_extremes", "boundary", lines, "zero, negative and out-of-range sweeps")


def edge_single_ties():
    lines = ["INIT track=250"]
    for ident in ("one", "two", "three"):
        lines.append("REGISTER id=%s accel=70 top=250 grip=80" % ident)
    for ident in ("one", "two", "three"):
        lines.append("RUN id=" + ident)
        lines.append("RUN id=" + ident)
    lines += [
        "LEADERBOARD limit=1",
        "LEADERBOARD limit=3",
        "LEADERBOARD min_top=250",
        "EXIT",
    ]
    emit("14_edge_single_and_ties", "boundary", lines, "single survivor and full tie")


def control_early_exits():
    lines = [
        "INIT track=600",
        "REGISTER id=solo accel=65 top=220 grip=45",
        "RUN id=solo",
        "EXIT",
        "RUN id=solo",
        "LEADERBOARD",
    ]
    emit("15_cf_early_exits", "control_flow", lines, "EXIT short-circuits trailing commands")


def control_loop():
    lines = [
        "INIT track=1000",
        "REGISTER id=a accel=35 top=150 grip=60",
        "REGISTER id=a accel=35 top=150 grip=60",
        "REGISTER id=b accel=75 top=300 grip=40",
        "RUN id=missing",
        "RUN id=a",
        "LEADERBOARD min_top=1000",
        "RUN id=b",
        "LOADOUT id=b nitro=2",
        "RUN id=b",
        "RUN id=b",
        "ROLLBACK steps=9",
        "LEADERBOARD limit=1",
        "EXIT now",
        "RUN id=a",
        "EXIT",
    ]
    emit("16_cf_loop_continue_break", "control_flow", lines, "guard recovery across bad lines")


def err_syntax():
    lines = [
        "INIT track=500",
        "INIT",
        "INIT track=500 extra=1",
        "INIT track=500 track=600",
        "INIT track",
        "INIT track==500",
        "init track=500",
        "REGISTER id=a accel",
        "REGISTER id=a accel=40 top=180 grip=50 grip=60",
        "REGISTER id=a accel=40x top=180 grip=50",
        "REGISTER ID=a accel=40 top=180 grip=50",
        "RUN id=a b=2",
        "LEADERBOARD limit=10 limit=2",
        "DANCE",
        "REGISTER id=a accel=40 top=180 grip=50",
        "RUN id=a",
        "EXIT",
    ]
    emit("17_err_syntax_args", "error_handling", lines, "syntax, key-set and command errors then recovery")


def err_domain():
    lines = [
        "INIT track=400",
        "RUN id=none",
        "LOADOUT id=none nitro=1",
        "ROLLBACK steps=1",
        "LEADERBOARD",
        "REGISTER id=r1 accel=20 top=120 grip=20",
        "REGISTER id=r1 accel=20 top=120 grip=20",
        "RUN id=r1",
        "LEADERBOARD",
        "ROLLBACK steps=3",
        "RUN id=r1",
        "REGISTER id=r2 accel=90 top=400 grip=90",
        "LOADOUT id=r2 nitro=3",
        "RUN id=r2",
        "LEADERBOARD limit=1",
        "EXIT",
    ]
    emit("18_err_domain_recovery", "error_handling", lines, "domain errors followed by valid recovery")


def stress_scale():
    lines = ["INIT track=1500"]
    ids = []
    for index in range(1, 46):
        ident = "car%02d" % index
        ids.append(ident)
        accel = RNG.randint(5, 100)
        top = RNG.randint(100, 400)
        grip = RNG.randint(1, 100)
        lines.append(
            "REGISTER id=%s accel=%d top=%d grip=%d" % (ident, accel, top, grip)
        )
    for cycle in range(6):
        for ident in ids:
            lines.append("LOADOUT id=%s nitro=%d" % (ident, (cycle + len(ident)) % 4))
            lines.append("RUN id=" + ident)
    for step in range(10):
        lines.append("LEADERBOARD limit=%d" % (1 + step * 4))
    lines.append("LEADERBOARD min_top=350 limit=10")
    lines.append("ROLLBACK steps=4")
    lines.append("ROLLBACK steps=2")
    lines.append("LEADERBOARD min_top=200 limit=5")
    lines += ["RUN id=car45", "ROLLBACK steps=1", "LEADERBOARD limit=3", "EXIT"]
    emit("19_stress_scale", "stress", lines, "45 cars x 6 cycles plus leaderboard/rollback")


def stress_churn():
    lines = ["INIT track=300"]
    live = []
    for wave in range(14):
        for slot in range(2):
            ident = "w%02d_%d" % (wave, slot)
            accel = RNG.randint(10, 95)
            top = RNG.randint(120, 380)
            grip = RNG.randint(10, 95)
            lines.append(
                "REGISTER id=%s accel=%d top=%d grip=%d" % (ident, accel, top, grip)
            )
            live.append(ident)
        target = live[RNG.randrange(0, len(live))]
        lines.append("LOADOUT id=%s nitro=%d" % (target, RNG.randint(0, 3)))
        lines.append("RUN id=" + target)
        lines.append("RUN id=" + target)
        if wave % 3 == 0:
            lines.append("ROLLBACK steps=1")
        if wave % 5 == 0:
            lines.append("ROLLBACK steps=3")
        lines.append("LEADERBOARD limit=%d" % (1 + wave))
        if wave % 4 == 0:
            lines.append("REGISTER id=%s accel=50 top=200 grip=50" % target)
    lines += ["RUN id=w13_1", "LEADERBOARD min_top=300", "EXIT"]
    emit("20_stress_adversarial_churn", "stress", lines, "interleaved churn, rollback and ranked queries")


def main():
    """Generate all inputs and the manifest."""
    smoke_basic()
    smoke_workflow()
    func_register_classes()
    func_loadout_bounds()
    func_run_physics()
    func_ties()
    func_leaderboard_order()
    func_leaderboard_filter()
    func_rollback_chain()
    func_cross_state()
    edge_empty()
    edge_thresholds()
    edge_extremes()
    edge_single_ties()
    control_early_exits()
    control_loop()
    err_syntax()
    err_domain()
    stress_scale()
    stress_churn()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2, sort_keys=False) + "\n", encoding="utf-8"
    )
    print("generated", len(ENTRIES), "cases")


if __name__ == "__main__":
    main()
