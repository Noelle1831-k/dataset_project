#!/usr/bin/env python3
"""Generate the deterministic 20-case Shape Transformer acceptance suite."""

import json
import random
import textwrap
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)
ENTRIES = []


def add(case_id, tag, body, description):
    """Write one .in file and register its manifest metadata."""
    text = textwrap.dedent(body).strip()
    path = CASES / (case_id + ".in")
    path.write_text(text + "\n", encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", """
    REPORT
    REGISTER id=hero type=rect x=2 y=3 w=10 h=20
    INSPECT id=hero
    TRANSFORM id=hero op=move dx=-5 dy=7
    REPORT
    EXIT
""", "Empty report, one rectangle, inspect, move, and final rollup.")

add("02_smoke_workflow", "smoke", """
    REGISTER id=disc type=circle r=12
    REGISTER id=box type=rect w=20 h=30
    TRANSFORM id=disc op=scale factor=150
    FILTER sort=area_desc
    REPORT top=2
    ROLLBACK version=1
    INSPECT id=box
    EXIT
""", "Circle and rectangle workflow with a rollback checkpoint.")

add("03_func_register", "functional", """
    REGISTER id=r1 type=rect x=-4 y=9 w=7 h=13
    REGISTER id=c1 type=circle x=8 y=-2 r=9
    REGISTER id=p1 type=polygon x=0 y=0 w=6 h=6 sides=7
    INSPECT id=r1
    INSPECT id=c1
    INSPECT id=p1
    REPORT
    FILTER type=polygon
""", "Registration and inspection of all three supported shape families.")

add("04_func_move", "functional", """
    REGISTER id=m1 type=rect x=0 y=0 w=8 h=9
    TRANSFORM id=m1 op=move dx=12
    INSPECT id=m1
    TRANSFORM id=m1 op=move dy=-20
    INSPECT id=m1
    TRANSFORM id=m1 op=move dx=-5 dy=6
    FILTER type=rect sort=id_asc
    REPORT
    EXIT
""", "Partial and combined translations preserve geometry while moving origin.")

add("05_func_scale", "functional", """
    REGISTER id=s1 type=rect w=10 h=12
    TRANSFORM id=s1 op=scale factor=10
    INSPECT id=s1
    TRANSFORM id=s1 op=scale factor=400
    INSPECT id=s1
    TRANSFORM id=s1 op=scale factor=150
    REPORT top=1
    EXIT
""", "Absolute scale factors replace prior scale rather than compounding it.")

add("06_func_composite", "functional", """
    REGISTER id=t1 type=polygon w=8 h=11 sides=6
    TRANSFORM id=t1 op=rotate angle=100
    TRANSFORM id=t1 op=rotate angle=300
    INSPECT id=t1
    TRANSFORM id=t1 op=skew sx=-40
    TRANSFORM id=t1 op=distort amount=25
    INSPECT id=t1
    TRANSFORM id=t1 op=skew sx=35
    TRANSFORM id=t1 op=distort amount=0
    REPORT top=2
    EXIT
""", "Cumulative rotation plus absolute skew and distortion changes area.")

add("07_func_filter", "functional", """
    REGISTER id=q4 type=circle r=5
    REGISTER id=q3 type=rect w=4 h=4
    REGISTER id=q2 type=polygon w=5 h=8 sides=4
    REGISTER id=q1 type=rect w=9 h=9
    REGISTER id=q5 type=circle r=10
    FILTER sort=id_asc
    FILTER sort=id_desc
    FILTER sort=area_asc min_area=20 max_area=100
    FILTER sort=area_desc type=rect top=2
    FILTER type=circle min_area=90
    REPORT
    EXIT
""", "Every filter sort, type predicate, area range, and top bound.")

add("08_func_rollback", "functional", """
    REGISTER id=a type=rect w=5 h=6
    REGISTER id=b type=circle r=7
    REGISTER id=c type=polygon w=9 h=9 sides=3
    TRANSFORM id=b op=scale factor=200
    REMOVE id=a
    REPORT
    ROLLBACK version=2
    INSPECT id=a
    INSPECT id=b
    REGISTER id=d type=rect w=2 h=50
    ROLLBACK version=0
    REPORT
    EXIT
""", "Rollback restores removed entities and truncates abandoned future versions.")

add("09_func_remove", "functional", """
    REGISTER id=temp type=rect w=3 h=7
    TRANSFORM id=temp op=rotate angle=45
    REMOVE id=temp
    INSPECT id=temp
    REGISTER id=temp type=circle r=8
    INSPECT id=temp
    TRANSFORM id=temp op=distort amount=50
    REPORT
    EXIT
""", "Removal invalidates lookup, then the identifier can be registered again.")

add("10_func_report", "functional", """
    REGISTER id=k1 type=rect w=100 h=10
    REGISTER id=k2 type=circle r=10
    REGISTER id=k3 type=polygon w=10 h=10 sides=5
    TRANSFORM id=k3 op=scale factor=400
    TRANSFORM id=k2 op=skew sx=50
    TRANSFORM id=k1 op=distort amount=30
    REPORT top=3
    FILTER sort=area_desc top=2
    REPORT
    EXIT
""", "Aggregate report statistics and deterministic leaderboard ordering.")

add("11_edge_empty", "boundary", """
    REPORT
    FILTER

    FILTER sort=area_desc top=1

    ROLLBACK version=0
    REPORT
    EXIT
""", "Queries over an empty registry, blank lines, and the empty checkpoint.")

add("12_edge_thresholds", "boundary", """
    REGISTER id=t99 type=rect w=1 h=99
    REGISTER id=t100 type=rect w=1 h=100
    REGISTER id=tmax type=rect w=200 h=10000
    REGISTER id=tover type=rect w=201 h=10000
    REGISTER id=zero type=circle r=1
    TRANSFORM id=zero op=scale factor=10
    INSPECT id=t99
    INSPECT id=t100
    INSPECT id=tmax
    INSPECT id=tover
    TRANSFORM id=t100 op=scale factor=10
    TRANSFORM id=t100 op=scale factor=100
    FILTER min_area=99 max_area=100
    REPORT
    EXIT
""", "Exact tiny/normal and normal/large area threshold sweeps.")

add("13_edge_zero_neg_extremes", "boundary", """
    REGISTER id=n1 type=circle x=-10000 y=10000 r=1
    TRANSFORM id=n1 op=scale factor=10
    TRANSFORM id=n1 op=skew sx=-80
    TRANSFORM id=n1 op=distort amount=50
    TRANSFORM id=n1 op=rotate angle=-3600
    INSPECT id=n1
    REGISTER id=n2 type=polygon x=10000 y=-10000 w=1 h=1 sides=3
    TRANSFORM id=n2 op=scale factor=10
    TRANSFORM id=n2 op=rotate angle=3599
    TRANSFORM id=n2 op=skew sx=80
    INSPECT id=n2
    FILTER min_area=0
    REPORT
    EXIT
""", "Negative coordinates, zero-area floors, extreme rotation, skew, and distortion.")

add("14_edge_single_and_ties", "boundary", """
    REGISTER id=zz type=rect w=10 h=10
    REGISTER id=aa type=rect w=20 h=5
    REGISTER id=mm type=polygon w=5 h=5 sides=8
    FILTER sort=area_desc
    FILTER sort=area_asc top=2
    FILTER sort=id_desc top=2
    REGISTER id=solo type=circle r=1
    FILTER type=circle
    REPORT top=1
    EXIT
""", "Identical areas exercise deterministic id tie-breaks and top-K cuts.")

add("15_cf_early_exits", "control_flow", """
    REGISTER id=e1 type=rect w=2 h=2
    EXIT extra=bad
    REPORT
    EXIT
    REGISTER id=late type=rect w=1 h=1
""", "Invalid EXIT arguments do not stop the loop; a clean EXIT suppresses tail input.")

add("16_cf_loop_continue_break", "control_flow", """
    REGISTER id=loop type=rect w=6 h=6

    BOGUS x=1
    INSPECT id=missing
    TRANSFORM id=loop op=move dx=1 dy=2

    FILTER top=1
    QUIT
    REGISTER id=after type=circle r=99
    REPORT
""", "Blank and error lines continue the loop while QUIT breaks before trailing input.")

add("17_err_syntax_args", "error_handling", """
    BOGUS a=1
    REGISTER id=a type=rect w=1 h=1 junk=2
    REGISTER id=b type=rect w=1
    REGISTER id=c type=blob w=2 h=3
    REGISTER id=d type=circle r=0
    REGISTER id=e type=polygon w=2 h=2 sides=13
    TRANSFORM id=a op=scale factor=9
    TRANSFORM id=a op=move dx=1 extra=2
    INSPECT id=a extra=x
    FILTER min_area=5 max_area=1
    FILTER sort=nope
    REPORT top=11
    EXIT
""", "Malformed tokens, missing keys, bad types, ranges, and unknown arguments.")

add("18_err_domain_recovery", "error_handling", """
    REGISTER id=live type=rect w=10 h=10
    REGISTER id=live type=circle r=4
    TRANSFORM id=ghost op=scale factor=200
    INSPECT id=ghost
    REMOVE id=ghost
    ROLLBACK version=99
    TRANSFORM id=live op=scale factor=150
    REPORT
    ROLLBACK version=0
    REPORT
    REGISTER id=recover type=polygon w=4 h=6 sides=5
    FILTER type=polygon
    EXIT
""", "Domain errors leave state intact and valid commands recover immediately.")

case19 = []
for wave in range(120):
    first = "s%03d_a" % wave
    second = "s%03d_b" % wave
    if wave % 3 == 0:
        case19.append("REGISTER id=%s type=rect x=%d y=%d w=%d h=%d" % (
            first, RNG.randint(-50, 50), RNG.randint(-50, 50),
            RNG.randint(1, 80), RNG.randint(1, 80)))
    else:
        case19.append("REGISTER id=%s type=circle x=%d y=%d r=%d" % (
            first, RNG.randint(-50, 50), RNG.randint(-50, 50),
            RNG.randint(1, 40)))
    if wave % 2 == 0:
        case19.append("REGISTER id=%s type=polygon w=%d h=%d sides=%d" % (
            second, RNG.randint(1, 60), RNG.randint(1, 60), RNG.randint(3, 12)))
    else:
        case19.append("REGISTER id=%s type=circle r=%d" % (
            second, RNG.randint(1, 50)))
    choice = RNG.randrange(4)
    if choice == 0:
        case19.append("TRANSFORM id=%s op=scale factor=%d" % (
            first, RNG.randint(10, 400)))
    elif choice == 1:
        case19.append("TRANSFORM id=%s op=rotate angle=%d" % (
            first, RNG.randint(-720, 720)))
    elif choice == 2:
        case19.append("TRANSFORM id=%s op=skew sx=%d" % (
            first, RNG.randint(-80, 80)))
    else:
        case19.append("TRANSFORM id=%s op=distort amount=%d" % (
            first, RNG.randint(0, 50)))
    query = RNG.choice(["rect", "circle", "polygon"])
    case19.append("FILTER type=%s sort=area_desc top=3" % query)
    case19.append("REPORT")
case19.append("REPORT top=5")
case19.append("EXIT")
add("19_stress_scale", "stress", "\n".join(case19),
    "Six hundred generated mutations and queries over 240 live shapes.")

case20 = []
version = 0
for round_no in range(60):
    alpha = "c%03d_a" % round_no
    beta = "c%03d_b" % round_no
    case20.append("REGISTER id=%s type=rect w=%d h=%d" % (
        alpha, RNG.randint(1, 40), RNG.randint(1, 40)))
    version += 1
    case20.append("TRANSFORM id=%s op=scale factor=%d" % (
        alpha, RNG.randint(10, 400)))
    version += 1
    case20.append("FILTER sort=area_desc top=2")
    case20.append("REPORT")
    case20.append("REMOVE id=%s" % alpha)
    version += 1
    case20.append("REGISTER id=%s type=circle r=%d" % (
        beta, RNG.randint(1, 30)))
    version += 1
    case20.append("TRANSFORM id=%s op=skew sx=%d" % (
        beta, RNG.randint(-70, 70)))
    version += 1
    case20.append("INSPECT id=%s" % beta)
    target = max(0, version - 2)
    case20.append("ROLLBACK version=%d" % target)
    version = target
    case20.append("FILTER type=circle")
case20.append("REGISTER id=final type=polygon w=9 h=12 sides=6")
case20.append("REPORT top=3")
case20.append("EXIT")
add("20_stress_adversarial_churn", "stress", "\n".join(case20),
    "Sixty create/transform/remove/rollback cycles with interleaved queries.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p095_shape_transformer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(ENTRIES))
