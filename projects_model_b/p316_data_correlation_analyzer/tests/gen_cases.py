"""Deterministic case generator for the Data Correlation Analyzer CLI.

Produces tests/cases/*.in plus tests/manifest.json. The binary oracle files
(*.out) are recorded by infra/smoke_runner.py --record-oracle.
"""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
MAX_OBS = 400
VAR = ["v1", "v2", "v3", "v4", "v5"]
SEED = 7777


def isqrt(value):
    """Floor integer square root, matching the engine implementations."""
    if value <= 0:
        return 0
    if value < 4:
        return 1
    guess = value // 2
    while True:
        nxt = (guess + value // guess) // 2
        if nxt >= guess:
            return guess
        guess = nxt


def coefficient(xs, ys):
    """Basis-point Pearson coefficient, or None when variance is degenerate."""
    n = len(xs)
    sx = sum(xs)
    sy = sum(ys)
    sxx = sum(x * x for x in xs)
    syy = sum(y * y for y in ys)
    sxy = sum(x * y for x, y in zip(xs, ys))
    ax = n * sxx - sx * sx
    ay = n * syy - sy * sy
    if ax <= 0 or ay <= 0:
        return None
    rx = isqrt(ax)
    ry = isqrt(ay)
    if rx == 0 or ry == 0:
        return None
    num = n * sxy - sx * sy
    mag = min(abs(num) * 10000 // (rx * ry), 10000)
    return -mag if num < 0 else mag


def hunt(target, seed):
    """Search deterministic datasets flanking a class threshold."""
    rng = random.Random(seed)
    below = None
    above = None
    for _ in range(24000):
        xs = [rng.randint(-40, 40) for _ in range(5)]
        ys = [rng.randint(-40, 40) for _ in range(5)]
        r = coefficient(xs, ys)
        if r is None:
            continue
        mag = abs(r)
        if mag < target and (below is None or mag > below[0]):
            below = (mag, xs, ys)
        if mag >= target and (above is None or mag < above[0]):
            above = (mag, xs, ys)
        if below is not None and above is not None and below[0] == target - 1:
            pass
    return below, above


def reg(oid, **cols):
    """Render one REGISTER line."""
    parts = ["REGISTER", "id=" + oid]
    for key in sorted(cols):
        parts.append("{0}={1}".format(key, cols[key]))
    return " ".join(parts)


def build_smoke():
    return [
        "REGISTER id=s1 x=10 y=20",
        "REGISTER id=s2 x=20 y=40",
        "REGISTER id=s3 x=30 y=60",
        "CORRELATE x y",
        "REPORT var=y",
        "EXIT",
    ]


def build_workflow():
    return [
        "REGISTER id=w1 load=40 latency=12",
        "REGISTER id=w2 load=55 latency=15",
        "REGISTER id=w3 load=70 latency=19",
        "REGISTER id=w4 load=85 latency=23",
        "UPDATE id=w2 load=56 latency=16",
        "CORRELATE load latency",
        "RANK k=2",
        "REPORT var=load",
        "REMOVE id=w4",
        "ROLLBACK n=1",
        "REPORT var=load",
        "QUIT",
    ]


def build_register_update():
    lines = [
        "REGISTER id=a1 temp=12 pressure=30",
        "REGISTER id=a2 temp=15 pressure=33",
        "REGISTER id=a3 temp=22 pressure=40",
        "REGISTER id=a4 temp=27 pressure=44",
        "UPDATE id=a1 temp=18 pressure=31",
        "UPDATE id=a3 temp=22 pressure=41",
        "UPDATE id=a4 temp=27 pressure=44",
        "CORRELATE temp pressure",
        "REPORT var=temp",
        "REPORT var=pressure",
    ]
    return lines


def build_remove_recompute():
    return [
        "REGISTER id=r1 x=-8 y=-4 z=9",
        "REGISTER id=r2 x=-4 y=-2 z=4",
        "REGISTER id=r3 x=0 y=0 z=0",
        "REGISTER id=r4 x=4 y=2 z=-4",
        "REGISTER id=r5 x=8 y=4 z=-9",
        "CORRELATE x y",
        "CORRELATE x z",
        "REMOVE id=r3",
        "CORRELATE x y",
        "CORRELATE x z",
        "ROLLBACK n=1",
        "CORRELATE x z",
    ]


def build_positive():
    return [
        "REGISTER id=p1 m=1 n=3",
        "REGISTER id=p2 m=2 n=6",
        "REGISTER id=p3 m=3 n=9",
        "REGISTER id=p4 m=4 n=12",
        "REGISTER id=p5 m=5 n=15",
        "CORRELATE m n",
        "REPORT var=m",
        "REPORT var=n",
    ]


def build_negative():
    return [
        "REGISTER id=n1 m=-10 n=100",
        "REGISTER id=n2 m=-5 n=50",
        "REGISTER id=n3 m=0 n=0",
        "REGISTER id=n4 m=5 n=-50",
        "REGISTER id=n5 m=10 n=-100",
        "CORRELATE m n",
        "RANK k=1",
    ]


def build_rank_ties():
    return [
        "REGISTER id=t1 a=1 b=2 c=-1",
        "REGISTER id=t2 a=2 b=4 c=-2",
        "REGISTER id=t3 a=3 b=6 c=-3",
        "REGISTER id=t4 a=4 b=8 c=-4",
        "CORRELATE a b",
        "CORRELATE a c",
        "RANK k=10",
    ]


def build_report_stats():
    return [
        "REGISTER id=m1 s=7",
        "REGISTER id=m2 s=-3",
        "REGISTER id=m3 s=15",
        "REGISTER id=m4 s=15",
        "REGISTER id=m5 s=2",
        "REPORT var=s",
        "REGISTER id=m6 s=31",
        "REPORT var=s",
        "REMOVE id=m1",
        "REPORT var=s",
    ]


def build_rollback_chain():
    return [
        "REGISTER id=c1 k=1 j=1",
        "REGISTER id=c2 k=2 j=4",
        "UPDATE id=c2 k=5 j=25",
        "REGISTER id=c3 k=3 j=9",
        "ROLLBACK n=1",
        "REPORT var=k",
        "ROLLBACK n=2",
        "REPORT var=k",
        "ROLLBACK",
        "REPORT var=k",
        "ROLLBACK n=9",
        "REPORT var=j",
    ]


def build_cross_state():
    return [
        "REGISTER id=x1 u=4 w=2",
        "REGISTER id=x2 u=8 w=4",
        "REGISTER id=x3 u=12 w=7",
        "CORRELATE u w",
        "UPDATE id=x3 w=24",
        "CORRELATE u w",
        "ROLLBACK n=1",
        "CORRELATE u w",
        "RANK k=3",
        "REMOVE id=x2",
        "CORRELATE u w",
        "REPORT var=u",
    ]


def build_edge_empty():
    return [
        "",
        "   ",
        "",
        "RANK",
        "RANK k=4",
        "ROLLBACK",
        "REPORT var=x",
        "CORRELATE x y",
        "",
        "EXIT",
    ]


def build_edge_thresholds():
    """Six datasets that sit just under / just over the 2000/5000/8000 cuts."""
    lines = []
    specs = [(2000, 7777), (5000, 7788), (8000, 7799)]
    cursor = 0
    for target, seed in specs:
        below, above = hunt(target, seed)
        if below is None or above is None:
            continue
        for side in (below, above):
            cursor += 1
            p = "p{0}".format(cursor)
            q = "q{0}".format(cursor)
            for index, (xv, yv) in enumerate(zip(side[1], side[2])):
                lines.append(reg("b{0}_{1}".format(cursor, index), **{p: xv, q: yv}))
            lines.append("CORRELATE {0} {1}".format(p, q))
    lines.append("RANK k=6")
    return lines


def build_zero_neg_extremes():
    return [
        "REGISTER id=z1 h=-1000 i=-1000",
        "REGISTER id=z2 h=-1000 i=1000",
        "REGISTER id=z3 h=1000 i=1000",
        "REGISTER id=z4 h=1000 i=-1000",
        "CORRELATE h i",
        "CORRELATE i h",
        "REGISTER id=z5 flat=5 i2=1",
        "REGISTER id=z6 flat=5 i2=2",
        "CORRELATE flat i2",
        "REPORT var=h",
        "REPORT var=i",
        "RANK k=2",
    ]


def build_single_ties():
    return [
        "REGISTER id=q1 e=5 f=5",
        "CORRELATE e f",
        "REGISTER id=q2 e=6 f=-6",
        "CORRELATE e f",
        "REGISTER id=q3 e=7 f=-7",
        "CORRELATE e f",
        "CORRELATE e e",
        "RANK k=2",
        "REPORT var=f",
    ]


def build_early_exits():
    return [
        "REGISTER id=e1 a=1 b=2",
        "REGISTER id=e2 a=2 b=4",
        "EXIT",
        "REGISTER id=e3 a=3 b=6",
        "CORRELATE a b",
        "RANK k=3",
        "REGISTER id=e4 a=4 b=8",
    ]


def build_loop_guards():
    return [
        "REGISTER id=g1 v=2 w=9",
        "BOGUS z=1",
        "REGISTER id=g1 v=3 w=9",
        "UPDATE id=g9 v=1",
        "REGISTER id=g2 v=4 w=18",
        "",
        "REGISTER id=g3 v=6 w=27",
        "REPORT var=missing",
        "REGISTER id=g4 v=8 w=36",
        "CORRELATE v w",
        "REMOVE id=g1",
        "CORRELATE v w",
        "REMOVE id=g1",
        "REPORT var=w",
        "ROLLBACK n=2",
        "REPORT var=w",
    ]


def build_err_syntax():
    return [
        "REGISTER",
        "REGISTER id=",
        "REGISTER id=a1 x=",
        "REGISTER id=a1 x=abc",
        "REGISTER id=a1 x=1001",
        "REGISTER id=a1 x=-1001",
        "REGISTER id=1bad! x=5",
        "REGISTER id=a1 x=1 x=2",
        "REGISTER id=a1 9x=4",
        "register id=a1 x=7",
        "CORRELATE a",
        "CORRELATE a b c",
        "RANK k=0",
        "RANK k=11",
        "RANK k=x",
        "RANK z=2",
        "REPORT",
        "REPORT var=",
        "REPORT var=zz",
        "ROLLBACK n=0",
        "ROLLBACK n=-2",
        "ROLLBACK",
        "REMOVE",
        "REMOVE id=",
        "REMOVE id=a1 extra=1",
        "UPDATE",
        "EXIT",
    ]


def build_err_recovery():
    return [
        "REGISTER id=d1 x=1 y=2",
        "REGISTER id=d1 x=9 y=9",
        "REGISTER id=d2 x=3 y=6",
        "UPDATE id=d9 x=4",
        "REMOVE id=d9",
        "CORRELATE d1 d2",
        "CORRELATE x nope",
        "RANK k=2",
        "REGISTER id=d3 x=5 y=10",
        "REPORT var=y",
        "ROLLBACK n=2",
        "CORRELATE x y",
        "REGISTER id=d3 x=5 y=10",
        "CORRELATE x y",
        "EXIT",
    ]


def build_stress_scale():
    rng = random.Random(SEED)
    lines = []
    count = 0
    for index in range(200):
        cols = {}
        for name in VAR:
            cols[name] = rng.randint(-400, 400)
        cols[VAR[0]] = index % 37 - 18
        cols[VAR[1]] = (index % 37) * 2 - 36
        lines.append(reg("s{0:03d}".format(index), **cols))
        count += 1
    for _ in range(120):
        oid = "s{0:03d}".format(rng.randint(0, 199))
        lines.append("UPDATE id={0} {1}={2}".format(oid, VAR[2], rng.randint(-400, 400)))
        count += 1
    for _ in range(100):
        a, b = VAR[rng.randint(0, 4)], VAR[rng.randint(0, 4)]
        if a == b:
            b = VAR[(VAR.index(a) + 1) % 5]
        lines.append("CORRELATE {0} {1}".format(a, b))
        count += 1
    for _ in range(40):
        lines.append("RANK k={0}".format(rng.randint(1, 10)))
        count += 1
    for _ in range(40):
        lines.append("REPORT var={0}".format(VAR[rng.randint(0, 4)]))
        count += 1
    for _ in range(60):
        lines.append("REMOVE id=s{0:03d}".format(rng.randint(0, 199)))
        count += 1
    for _ in range(20):
        lines.append("ROLLBACK n={0}".format(rng.randint(1, 4)))
        count += 1
    for _ in range(40):
        lines.append("CORRELATE bad{0} {1}".format(rng.randint(0, 9), VAR[1]))
        count += 1
    lines.append("RANK k=5")
    lines.append("EXIT")
    return lines


def build_churn():
    rng = random.Random(SEED + 1)
    lines = []
    for cycle in range(14):
        for slot in range(4):
            oid = "c{0:02d}{1}".format(cycle, slot)
            lines.append(
                "REGISTER id={0} a={1} b={2} c={3}".format(
                    oid, rng.randint(-60, 60), rng.randint(-60, 60), rng.randint(-60, 60)
                )
            )
        for slot in range(3):
            oid = "c{0:02d}{1}".format(cycle, slot)
            lines.append("UPDATE id={0} a={1}".format(oid, rng.randint(-60, 60)))
        lines.append("CORRELATE a b")
        lines.append("CORRELATE a c")
        lines.append("RANK k=3")
        lines.append("REPORT var=a")
        for slot in range(3):
            oid = "c{0:02d}{1}".format(cycle, slot)
            lines.append("REMOVE id=" + oid)
        lines.append("ROLLBACK n=2")
        lines.append("REPORT var=b")
        lines.append("CORRELATE a b")
        lines.append("REMOVE id=c{0:02d}3".format(cycle))
        lines.append("ROLLBACK n=1")
        lines.append("RANK k=2")
    lines.append("EXIT")
    return lines


def case_specs():
    specs = [
        ("01_smoke_basic", "smoke", "Two-variable perfect positive correlation.", build_smoke),
        ("02_smoke_workflow", "smoke", "Full register/update/rank/remove/rollback arc.", build_workflow),
        ("03_func_register_update", "functional", "Register then patch columns and recompute.", build_register_update),
        ("04_func_remove_recompute", "functional", "Removal changes the paired sample set.", build_remove_recompute),
        ("05_func_correlate_positive", "functional", "Monotone positive slope reports +10000 bp.", build_positive),
        ("06_func_correlate_negative", "functional", "Descending series reports a negative coefficient.", build_negative),
        ("07_func_rank_ties", "functional", "Tie-break: magnitude desc, signed desc, name asc.", build_rank_ties),
        ("08_func_report_stats", "functional", "Mean/median/spread across odd and even counts.", build_report_stats),
        ("09_func_rollback_chain", "functional", "Layered rollback of one, two and many frames.", build_rollback_chain),
        ("10_func_cross_state", "functional", "Update, rollback and removal keep state coherent.", build_cross_state),
        ("11_edge_empty", "boundary", "Blank lines and queries on an empty registry.", build_edge_empty),
        ("12_edge_thresholds", "boundary", "Coefficients just under and just over 2000/5000/8000.", build_edge_thresholds),
        ("13_edge_zero_neg_extremes", "boundary", "Extreme values, zero variance and sign symmetry.", build_zero_neg_extremes),
        ("14_edge_single_and_ties", "boundary", "Single sample, identical variables and rank ties.", build_single_ties),
        ("15_cf_early_exits", "control_flow", "EXIT short-circuits the remaining script.", build_early_exits),
        ("16_cf_loop_continue_break", "control_flow", "Guards keep the loop alive across failures.", build_loop_guards),
        ("17_err_syntax_args", "error_handling", "Syntax, type, range and arity faults stay graceful.", build_err_syntax),
        ("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.", build_err_recovery),
        ("19_stress_scale", "stress", "600+ deterministic commands over 200 observations.", build_stress_scale),
        ("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback cycles.", build_churn),
    ]
    return specs


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = []
    for cid, tag, description, builder in case_specs():
        lines = builder()
        body = "\n".join(lines)
        if body and not body.endswith("\n"):
            body += "\n"
        path = os.path.join(CASES_DIR, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)
        cases.append(
            {
                "id": cid,
                "tag": tag,
                "in_file": "cases/" + cid + ".in",
                "out_file": "cases/" + cid + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": description,
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p316_data_correlation_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    print("generated {0} cases".format(len(cases)))


if __name__ == "__main__":
    main()
