"""Deterministic generator for the Speed Master conformance suite (seed 7777)."""
import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(7777)
CLASSES = ("gt", "formula", "rally")


def add(manifest, ident, tag, lines, description):
    """Write one .in file and append its manifest record."""
    path = os.path.join(CASES, ident + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    manifest.append(
        {
            "id": ident,
            "tag": tag,
            "in_file": "cases/" + ident + ".in",
            "out_file": "cases/" + ident + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def stress_scale():
    """Build a 600+ command scale case from the seeded stream."""
    lines = []
    cars = ["sc%02d" % i for i in range(24)]
    tracks = ["st%02d" % i for i in range(8)]
    for i, car in enumerate(cars):
        lines.append(
            "REGISTER car=%s class=%s power=%d grip=%d"
            % (car, CLASSES[i % 3], RNG.randint(120, 1950), RNG.randint(500, 10000))
        )
    for i, track in enumerate(tracks):
        lines.append(
            "TRACK track=%s length=%d corners=%d par=%d"
            % (track, RNG.randint(500, 9000), RNG.randint(3, 18), RNG.randint(40000, 200000))
        )
    for step in range(560):
        car = RNG.choice(cars)
        track = RNG.choice(tracks)
        lines.append(
            "LAP car=%s track=%s time=%d boost=%d clean=%d"
            % (car, track, RNG.randint(1000, 900000), RNG.randint(0, 10), RNG.randint(0, 1))
        )
        if step % 35 == 34:
            lines.append("RANK track=%s k=%d" % (RNG.choice(tracks), RNG.randint(1, 20)))
        if step % 70 == 69:
            lines.append("FORM car=%s" % RNG.choice(cars))
        if step % 120 == 119:
            lines.append("REPORT")
    lines.append("EXIT")
    return lines


def stress_churn():
    """Build interleaved create/lap/rollback/query cycles."""
    lines = []
    cars = ["ch%02d" % i for i in range(10)]
    tracks = ["ct%02d" % i for i in range(4)]
    for i, track in enumerate(tracks):
        lines.append(
            "TRACK track=%s length=%d corners=%d par=%d"
            % (track, RNG.randint(600, 6000), RNG.randint(2, 16), RNG.randint(30000, 150000))
        )
    for cycle in range(14):
        car = cars[cycle % len(cars)]
        lines.append(
            "REGISTER car=%s class=%s power=%d grip=%d"
            % (car, CLASSES[cycle % 3], RNG.randint(200, 1800), RNG.randint(1000, 9800))
        )
        lines.append(
            "REGISTER car=%s class=%s power=%d grip=%d"
            % (car, CLASSES[cycle % 3], RNG.randint(200, 1800), RNG.randint(1000, 9800))
        )
        for _ in range(5):
            track = RNG.choice(tracks)
            lines.append(
                "LAP car=%s track=%s time=%d boost=%d clean=%d"
                % (car, track, RNG.randint(20000, 400000), RNG.randint(0, 10), RNG.randint(0, 1))
            )
        lines.append("RANK track=%s k=%d" % (RNG.choice(tracks), RNG.randint(1, 8)))
        lines.append("FORM car=%s" % car)
        if cycle % 2 == 0:
            lines.append("LAP car=%s track=%s time=999 boost=0 clean=0" % (car, tracks[0]))
        steps = RNG.randint(1, 3)
        lines.append("ROLLBACK steps=%d" % steps)
        lines.append("REPORT")
        if cycle % 4 == 3:
            lines.append("FORM car=%s" % car)
    lines.append("RANK track=%s k=5" % tracks[0])
    lines.append("EXIT")
    return lines


def build_manifest():
    """Assemble every tagged case and return the manifest document."""
    manifest = []
    add(manifest, "01_smoke_basic", "smoke", [
        "REGISTER car=apex class=gt power=620 grip=8100",
        "TRACK track=monza length=5793 corners=11 par=105000",
        "LAP car=apex track=monza time=104500 boost=1 clean=1",
        "RANK track=monza k=3",
        "FORM car=apex",
        "REPORT",
        "EXIT",
    ], "Basic register, track, lap, rank, form and report flow")

    add(manifest, "02_smoke_workflow", "smoke", [
        "REGISTER car=bolt class=formula power=980 grip=9300",
        "REGISTER car=crusher class=rally power=410 grip=6400",
        "TRACK track=algarve length=4692 corners=15 par=98000",
        "LAP car=bolt track=algarve time=97200 boost=0 clean=1",
        "LAP car=crusher track=algarve time=101400 boost=3 clean=0",
        "RANK track=algarve k=5",
        "FORM car=bolt",
        "ROLLBACK steps=1",
        "REPORT",
        "QUIT",
    ], "Two-car workflow ending in rollback and quit")

    add(manifest, "03_func_register_track", "functional", [
        "REGISTER car=GT_01 class=GT power=700 grip=8800",
        "REGISTER car=GT_01 class=gt power=700 grip=8800",
        "REGISTER car=F2 class=Formula power=900 grip=9100",
        "REGISTER car=R3 class=rally power=450 grip=6000",
        "REGISTER car=X1 class=truck power=100 grip=1000",
        "TRACK track=spa length=7004 corners=19 par=118000",
        "TRACK track=spa length=7004 corners=19 par=118000",
        "TRACK track=short length=99 corners=1 par=1000",
        "TRACK track=wide length=100000 corners=200 par=600000",
        "FORM car=F2",
        "REPORT",
        "EXIT",
    ], "Class normalisation, duplicate rejection and track range guards")

    add(manifest, "04_func_lap_records", "functional", [
        "REGISTER car=apex class=gt power=500 grip=7000",
        "REGISTER car=bolt class=rally power=520 grip=6600",
        "TRACK track=cliff length=3100 corners=9 par=96000",
        "LAP car=apex track=cliff time=93000 boost=1 clean=1",
        "LAP car=apex track=cliff time=91000 boost=2 clean=1",
        "LAP car=apex track=cliff time=92500 boost=0 clean=0",
        "LAP car=apex track=cliff time=91000 boost=1 clean=1",
        "LAP car=bolt track=cliff time=98000 boost=4 clean=1",
        "LAP car=bolt track=cliff time=99500 boost=2 clean=1",
        "RANK track=cliff k=5",
        "FORM car=apex",
        "REPORT",
        "EXIT",
    ], "Personal-best trigger only on a strict improvement")

    add(manifest, "05_func_rank_order", "functional", [
        "REGISTER car=zeta class=gt power=400 grip=5000",
        "REGISTER car=alpha class=gt power=400 grip=5000",
        "REGISTER car=mike class=gt power=400 grip=5000",
        "REGISTER car=delta class=gt power=400 grip=5000",
        "TRACK track=tie length=2500 corners=6 par=90000",
        "LAP car=zeta track=tie time=88000 boost=0 clean=1",
        "LAP car=alpha track=tie time=88000 boost=0 clean=1",
        "LAP car=mike track=tie time=88000 boost=0 clean=1",
        "LAP car=delta track=tie time=87000 boost=1 clean=1",
        "RANK track=tie k=10",
        "RANK track=tie k=2",
        "EXIT",
    ], "Leaderboard uses best time then car id as tie-break")

    add(manifest, "06_func_rank_limit", "functional", [
        "REGISTER car=a class=gt power=300 grip=4000",
        "REGISTER car=b class=gt power=300 grip=4000",
        "REGISTER car=c class=gt power=300 grip=4000",
        "TRACK track=lim length=1800 corners=4 par=60000",
        "LAP car=a track=lim time=62000 boost=0 clean=1",
        "LAP car=b track=lim time=61000 boost=1 clean=1",
        "LAP car=c track=lim time=63000 boost=0 clean=0",
        "LAP car=a track=lim time=60500 boost=0 clean=1",
        "RANK track=lim k=1",
        "RANK track=lim k=2",
        "RANK track=lim k=50",
        "FORM car=a",
        "EXIT",
    ], "Top-K slicing and per-car lap counters")

    add(manifest, "07_func_form_tiers", "functional", [
        "REGISTER car=s_class class=formula power=1900 grip=9900",
        "REGISTER car=a_class class=gt power=1200 grip=9000",
        "REGISTER car=b_class class=rally power=650 grip=8800",
        "REGISTER car=c_class class=gt power=200 grip=1200",
        "TRACK track=form length=4000 corners=10 par=110000",
        "LAP car=s_class track=form time=100000 boost=1 clean=1",
        "LAP car=a_class track=form time=112000 boost=0 clean=1",
        "LAP car=b_class track=form time=121000 boost=2 clean=1",
        "LAP car=c_class track=form time=145000 boost=4 clean=0",
        "FORM car=s_class",
        "FORM car=a_class",
        "FORM car=b_class",
        "FORM car=c_class",
        "REPORT",
        "EXIT",
    ], "Form score ladder across S, A, B and C cuts")

    add(manifest, "08_func_rollback_chain", "functional", [
        "REGISTER car=one class=gt power=600 grip=7200",
        "REGISTER car=two class=rally power=450 grip=5800",
        "TRACK track=t1 length=2800 corners=7 par=84000",
        "TRACK track=t2 length=1500 corners=4 par=48000",
        "LAP car=one track=t1 time=83000 boost=1 clean=1",
        "LAP car=one track=t1 time=82000 boost=1 clean=1",
        "LAP car=two track=t2 time=47000 boost=0 clean=1",
        "ROLLBACK steps=1",
        "RANK track=t2 k=1",
        "REPORT",
        "ROLLBACK steps=2",
        "RANK track=t1 k=1",
        "ROLLBACK steps=4",
        "REPORT",
        "ROLLBACK steps=3",
        "REGISTER car=recover class=gt power=100 grip=100",
        "TRACK track=recover length=200 length=200 corners=1 par=1000",
        "TRACK track=recover length=200 corners=1 par=1000",
        "FORM car=recover",
        "EXIT",
    ], "Chained rollbacks across nested snapshots plus recovery")

    add(manifest, "09_func_report_stats", "functional", [
        "REGISTER car=stat class=gt power=700 grip=6000",
        "TRACK track=stats length=3300 corners=8 par=100000",
        "LAP car=stat track=stats time=100000 boost=0 clean=1",
        "LAP car=stat track=stats time=120000 boost=0 clean=1",
        "LAP car=stat track=stats time=90000 boost=0 clean=0",
        "LAP car=stat track=stats time=110000 boost=0 clean=1",
        "LAP car=stat track=stats time=130000 boost=0 clean=0",
        "REPORT",
        "LAP car=stat track=stats time=95000 boost=0 clean=1",
        "REPORT",
        "EXIT",
    ], "Odd/even median, p90 slot and clean-lap counters")

    add(manifest, "10_func_cross_state", "functional", [
        "REGISTER car=one class=gt power=800 grip=7500",
        "REGISTER car=two class=rally power=600 grip=8200",
        "TRACK track=ridge length=5200 corners=14 par=120000",
        "TRACK track=loop length=900 corners=3 par=30000",
        "LAP car=one track=ridge time=118000 boost=2 clean=1",
        "LAP car=two track=loop time=31000 boost=1 clean=1",
        "RANK track=ridge k=3",
        "FORM car=two",
        "LAP car=one track=ridge time=117000 boost=0 clean=1",
        "ROLLBACK steps=1",
        "RANK track=ridge k=1",
        "REPORT",
        "FORM car=one",
        "EXIT",
    ], "Cross-command state after a rollback of the newest lap")

    add(manifest, "11_edge_empty", "boundary", [
        "",
        "   ",
        "REGISTER car=ghost class=gt power=1 grip=0",
        "TRACK track=empty length=100 corners=1 par=1000",
        "RANK track=empty k=1",
        "REPORT",
        "FORM car=ghost",
        "RANK track=missing k=1",
        "ROLLBACK steps=1",
        "EXIT",
    ], "Blank lines and empty-state commands")

    add(manifest, "12_edge_thresholds", "boundary", [
        "REGISTER car=min class=gt power=1 grip=0",
        "REGISTER car=max class=gt power=2000 grip=10000",
        "REGISTER car=over class=gt power=2001 grip=10000",
        "REGISTER car=under class=gt power=0 grip=0",
        "TRACK track=tmin length=100 corners=1 par=1000",
        "TRACK track=tmax length=100000 corners=200 par=600000",
        "TRACK track=tbad length=100001 corners=1 par=1000",
        "LAP car=min track=tmin time=1000 boost=0 clean=0",
        "LAP car=min track=tmin time=900000 boost=10 clean=1",
        "LAP car=min track=tmin time=999 boost=0 clean=0",
        "LAP car=min track=tmin time=1000 boost=11 clean=0",
        "LAP car=min track=tmin time=1000 boost=0 clean=2",
        "RANK track=tmin k=50",
        "FORM car=max",
        "ROLLBACK steps=100",
        "ROLLBACK steps=0",
        "EXIT",
    ], "Exact lower/upper bounds plus just-outside sweeps")

    add(manifest, "13_edge_zero_neg_extremes", "boundary", [
        "REGISTER car=zero class=gt power=1 grip=0",
        "TRACK track=tz length=100 corners=1 par=1000",
        "LAP car=zero track=tz time=001000 boost=00 clean=0",
        "LAP car=zero track=tz time=-100 boost=0 clean=0",
        "LAP car=zero track=tz time=1000 boost=-1 clean=0",
        "REGISTER car=neg class=gt power=-5 grip=-1",
        "LAP car=zero track=tz time=1000 boost=0 clean=0",
        "FORM car=zero",
        "REPORT",
        "EXIT",
    ], "Zero floors, leading zeros and negative literals")

    add(manifest, "14_edge_single_and_ties", "boundary", [
        "REGISTER car=b class=gt power=300 grip=5000",
        "REGISTER car=a class=gt power=300 grip=5000",
        "TRACK track=tt length=2000 corners=5 par=80000",
        "LAP car=b track=tt time=80000 boost=1 clean=1",
        "LAP car=a track=tt time=80000 boost=1 clean=1",
        "RANK track=tt k=2",
        "LAP car=b track=tt time=79999 boost=1 clean=1",
        "RANK track=tt k=2",
        "FORM car=a",
        "EXIT",
    ], "Identical times resolved by id, then by a one-ms improvement")

    add(manifest, "15_cf_early_exits", "control_flow", [
        "REGISTER car=e class=gt power=100 grip=100",
        "TRACK track=e length=100 corners=1 par=1000",
        "LAP car=e track=e time=50000 boost=0 clean=1",
        "EXIT",
        "REGISTER car=ignored class=gt power=100 grip=100",
        "THIS IS NOT A COMMAND",
    ], "EXIT stops the loop before trailing garbage is decoded")

    add(manifest, "16_cf_loop_continue_break", "control_flow", [
        "REGISTER car=loop class=gt power=700 grip=9000",
        "garbage line without equals",
        "TRACK track=flow length=2000 corners=5 par=70000",
        "FORM car=nope",
        "LAP car=loop track=flow time=69000 boost=2 clean=1",
        "LAP car=loop track=flow time=999999 boost=0 clean=0",
        "LAP car=loop track=flow time=68000 boost=1 clean=1",
        "RANK track=flow k=3",
        "QUIT",
        "LAP car=loop track=flow time=67000 boost=0 clean=1",
    ], "Guard clauses continue after failures and QUIT breaks the loop")

    add(manifest, "17_err_syntax_args", "error_handling", [
        "LAP car=a track",
        "REGISTER car=a class=gt power=500 grip=500 grip=600",
        "REGISTER car=a class=gt power=500",
        "REGISTER car=a class=gt power=5x0 grip=100",
        "FORM",
        "FORM car=",
        "REGISTER car=bad!id class=gt power=10 grip=10",
        "LAP car=a track=b time=1000 boost=0 clean=0 extra=1",
        "REGISTER car=a class=gt power=500 grip=500",
        "TRACK track=b length=2000 corners=5 par=60000",
        "LAP car=a track=b time=59000 boost=0 clean=1",
        "RANK track=b k=2",
        "EXIT",
    ], "Syntax, duplicate-key, missing-key, type and id failures then recovery")

    add(manifest, "18_err_domain_recovery", "error_handling", [
        "LAP car=ghost track=t time=50000 boost=0 clean=0",
        "FORM car=ghost",
        "REGISTER car=real class=gt power=800 grip=8600",
        "TRACK track=t length=3000 corners=7 par=85000",
        "LAP car=real track=t time=84000 boost=1 clean=1",
        "LAP car=ghost track=t time=50000 boost=0 clean=0",
        "LAP car=real track=none time=50000 boost=0 clean=0",
        "REGISTER car=real class=gt power=800 grip=8600",
        "TRACK track=t length=3000 corners=7 par=85000",
        "RANK track=fresh k=1",
        "TRACK track=fresh length=600 corners=2 par=20000",
        "RANK track=fresh k=1",
        "ROLLBACK steps=1",
        "RANK track=t k=1",
        "REPORT",
        "EXIT",
    ], "Not-found, duplicate and empty states followed by valid recovery")

    add(manifest, "19_stress_scale", "stress", stress_scale(),
        "560 seeded laps plus rank, form and report interleaving")

    add(manifest, "20_stress_adversarial_churn", "stress", stress_churn(),
        "Fourteen churn cycles mixing duplicates, laps and rollbacks")

    return {
        "schema_version": "2.0",
        "task_id": "p026_speed_master",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest,
    }


def main():
    """Write all inputs and the manifest."""
    os.makedirs(CASES, exist_ok=True)
    manifest = build_manifest()
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
