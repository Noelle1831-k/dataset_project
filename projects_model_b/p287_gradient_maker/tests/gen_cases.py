"""Deterministic test-case generator for the gradient maker CLI (seed 7777)."""
import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")

HEX = "%06X"


def header(gid, gtype, angle):
    """Build a DEFINE command line."""
    return "DEFINE id=%s type=%s angle=%d" % (gid, gtype, angle)


def stop(gid, at, color, alpha):
    """Build a STOP command line."""
    return "STOP id=%s at=%d color=%s alpha=%d" % (gid, at, color, alpha)


def stress_scale():
    """600 deterministic commands over a twelve-gradient working set."""
    rng = random.Random(7777)
    lines = []
    for i in range(12):
        lines.append(header("S%02d" % i, "linear" if i % 2 == 0 else "radial", (i * 30) % 360))
    for i in range(147):
        gid = "S%02d" % (i % 12)
        lines.append(stop(gid, rng.randrange(0, 10001), HEX % rng.randrange(0, 1 << 24), rng.randrange(0, 256)))
        lines.append("SAMPLE id=%s at=%d" % (gid, rng.randrange(0, 10001)))
        lines.append("UPDATE id=%s angle=%d opacity=%d" % (gid, rng.randrange(0, 360), rng.randrange(0, 101)))
        pick = rng.randrange(0, 4)
        if pick == 0:
            lines.append("FILTER sort=angle limit=%d" % rng.randrange(1, 8))
        elif pick == 1:
            lines.append("FILTER mode=stats min_stops=%d" % rng.randrange(0, 5))
        elif pick == 2:
            lines.append("ROLLBACK n=%d" % rng.randrange(1, 5))
        else:
            lines.append("FILTER type=radial")
    lines.append("EXIT")
    return lines


def stress_churn():
    """Interleaved create/update/remove/rollback/query cycles."""
    rng = random.Random(7777)
    lines = []
    for index in range(5):
        gid = "A%d" % (index + 1)
        lines.append(header(gid, "radial" if index % 2 else "linear", rng.randrange(0, 360)))
    for cycle in range(24):
        gid = "A%d" % (cycle % 5 + 1)
        lines.append(stop(gid, rng.randrange(0, 10001), HEX % rng.randrange(0, 1 << 24), rng.randrange(0, 256)))
        lines.append("UPDATE id=%s angle=%d" % (gid, rng.randrange(0, 360)))
        lines.append("SAMPLE id=%s at=%d" % (gid, rng.randrange(0, 10001)))
        lines.append("ROLLBACK n=%d" % rng.randrange(1, 4))
        lines.append("FILTER sort=stops limit=%d" % rng.randrange(1, 6))
        if cycle % 6 == 5:
            lines.append("REMOVE id=%s" % gid)
            lines.append(header(gid, "linear", 45))
            lines.append("FILTER mode=stats")
    lines.append("QUIT")
    return lines


def static_cases():
    """Return the ordered (id, tag, description, lines) tuple list."""
    items = []

    def add(cid, tag, desc, text):
        items.append((cid, tag, desc, [line.rstrip() for line in text.strip("\n").split("\n")]))

    add("01_smoke_basic", "smoke", "Define one linear gradient, two stops, samples and listing.",
        """
DEFINE id=Sunset type=linear angle=0
STOP id=Sunset at=0 color=FF0000 alpha=255
STOP id=Sunset at=10000 color=0000FF alpha=255
SAMPLE id=Sunset at=0
SAMPLE id=Sunset at=10000
FILTER
EXIT
""")
    add("02_smoke_workflow", "smoke", "Radial gradient patched to linear, sampled, listed, rolled back.",
        """
DEFINE id=Radial1 type=radial angle=90
STOP id=Radial1 at=2500 color=102030 alpha=200
STOP id=Radial1 at=7500 color=AABBCC alpha=50
UPDATE id=Radial1 type=linear angle=180 opacity=75
SAMPLE id=Radial1 at=5000
FILTER sort=stops
FILTER mode=stats
ROLLBACK n=1
FILTER type=linear
QUIT
""")
    add("03_func_define_stops", "functional", "Upsert semantics: a repeated position replaces colour instead of growing the stop list.",
        """
DEFINE id=Alpha type=linear angle=10
DEFINE id=Beta type=radial angle=200
STOP id=Alpha at=1000 color=112233 alpha=10
STOP id=Alpha at=5000 color=445566 alpha=20
STOP id=Alpha at=1000 color=778899 alpha=30
FILTER sort=stops
STOP id=Beta at=0 color=FFFFFF alpha=255
FILTER sort=angle
""")
    add("04_func_update_paths", "functional", "Single and combined attribute patches with opacity rollups.",
        """
DEFINE id=U1 type=linear angle=15 opacity=100
DEFINE id=U2 type=radial angle=90
UPDATE id=U1 angle=270
UPDATE id=U2 type=linear opacity=0
UPDATE id=U2 angle=0 opacity=100
UPDATE id=U1 angle=45 opacity=33
FILTER sort=id
FILTER mode=stats
UPDATE id=U1 angle=45 opacity=33
""")
    add("05_func_remove_lookup", "functional", "Removal removes lookups; identifiers may be reused afterwards.",
        """
DEFINE id=Gone type=linear angle=0
STOP id=Gone at=0 color=ABCDEF alpha=255
REMOVE id=Gone
FILTER
SAMPLE id=Gone at=0
DEFINE id=Gone type=radial angle=300
SAMPLE id=Gone at=0
FILTER mode=stats
""")
    add("06_func_sample_interp", "functional", "Three-stop interpolation across even spans including exact hits.",
        """
DEFINE id=Tri type=linear angle=0
STOP id=Tri at=0 color=000000 alpha=255
STOP id=Tri at=5000 color=FF0000 alpha=128
STOP id=Tri at=10000 color=FFFFFF alpha=0
SAMPLE id=Tri at=2500
SAMPLE id=Tri at=5000
SAMPLE id=Tri at=7500
SAMPLE id=Tri at=3333
SAMPLE id=Tri at=6666
""")
    add("07_func_sample_clamp", "functional", "Clamping outside the first and last stop plus exact endpoints.",
        """
DEFINE id=Band type=radial angle=44
STOP id=Band at=4000 color=020406 alpha=200
STOP id=Band at=6000 color=0A0C0E alpha=100
SAMPLE id=Band at=0
SAMPLE id=Band at=3999
SAMPLE id=Band at=4000
SAMPLE id=Band at=5000
SAMPLE id=Band at=6000
SAMPLE id=Band at=10000
""")
    add("08_func_filter_range", "functional", "Type, stop-count and angle predicates combined with limits.",
        """
DEFINE id=F1 type=linear angle=0
DEFINE id=F2 type=linear angle=180
DEFINE id=F3 type=radial angle=359
DEFINE id=F4 type=radial angle=90
STOP id=F1 at=0 color=111111 alpha=1
STOP id=F1 at=9999 color=222222 alpha=2
STOP id=F2 at=0 color=333333 alpha=3
STOP id=F3 at=0 color=444444 alpha=4
STOP id=F3 at=5000 color=555555 alpha=5
STOP id=F4 at=0 color=666666 alpha=6
STOP id=F4 at=2500 color=777777 alpha=7
STOP id=F4 at=9000 color=888888 alpha=8
FILTER type=linear
FILTER type=radial min_stops=2
FILTER min_angle=90 max_angle=359 sort=angle
FILTER min_stops=0 max_stops=1 sort=stops
FILTER type=radial limit=1
FILTER min_stops=2
""")
    add("09_func_sort_ties", "functional", "Multi-key ordering with identifier tie-breaks and truncation.",
        """
DEFINE id=T3 type=linear angle=90
DEFINE id=T1 type=linear angle=90
DEFINE id=T2 type=radial angle=90
DEFINE id=T0 type=linear angle=10
STOP id=T3 at=0 color=000001 alpha=1
STOP id=T1 at=0 color=000002 alpha=2
STOP id=T1 at=10000 color=000003 alpha=3
STOP id=T2 at=0 color=000004 alpha=4
STOP id=T2 at=10000 color=000005 alpha=5
FILTER sort=stops
FILTER sort=stops limit=2
FILTER sort=angle
FILTER sort=angle limit=3
FILTER sort=id
""")
    add("10_func_stats_rollup", "functional", "Mean, median, p90 and opacity rollups over four gradients.",
        """
DEFINE id=M1 type=linear angle=0 opacity=100
DEFINE id=M2 type=linear angle=10 opacity=90
DEFINE id=M3 type=radial angle=20 opacity=80
DEFINE id=M4 type=radial angle=30 opacity=70
STOP id=M1 at=0 color=000000 alpha=0
STOP id=M2 at=0 color=000000 alpha=0
STOP id=M2 at=10000 color=FFFFFF alpha=255
STOP id=M3 at=0 color=101010 alpha=10
STOP id=M3 at=5000 color=202020 alpha=20
STOP id=M3 at=10000 color=303030 alpha=30
STOP id=M4 at=0 color=404040 alpha=40
STOP id=M4 at=3000 color=505050 alpha=50
STOP id=M4 at=6000 color=606060 alpha=60
STOP id=M4 at=9000 color=707070 alpha=70
FILTER mode=stats
FILTER mode=stats type=radial
FILTER mode=stats min_stops=3
""")
    add("11_func_rollback_chain", "functional", "Snapshot stack: successive rollbacks, clamped depth and non-mutating reads.",
        """
DEFINE id=R1 type=linear angle=0
STOP id=R1 at=0 color=010101 alpha=1
STOP id=R1 at=5000 color=020202 alpha=2
UPDATE id=R1 angle=180
SAMPLE id=R1 at=2500
ROLLBACK n=1
FILTER sort=id
ROLLBACK n=1
SAMPLE id=R1 at=2500
ROLLBACK n=1
FILTER
ROLLBACK n=9
ROLLBACK n=1
""")
    add("12_edge_empty", "boundary", "Blank input lines only; no domain state is ever created.",
        """
EXIT
""")
    add("13_edge_thresholds", "boundary", "Exact inclusive bounds versus one-step violations.",
        """
DEFINE id=E0 type=linear angle=0
DEFINE id=E9 type=radial angle=359
DEFINE id=E1 type=linear angle=360
STOP id=E0 at=0 color=000000 alpha=0
STOP id=E0 at=10000 color=FFFFFF alpha=255
STOP id=E0 at=10001 color=FFFFFF alpha=255
STOP id=E0 at=5000 color=123456 alpha=256
UPDATE id=E0 opacity=0
UPDATE id=E0 opacity=100
UPDATE id=E0 opacity=101
FILTER min_stops=2 max_stops=2
FILTER min_angle=0 max_angle=0
FILTER limit=1
SAMPLE id=E0 at=0
SAMPLE id=E0 at=10000
""")
    add("14_edge_zero_neg_extremes", "boundary", "Signed, empty, oversized and zero-padded numeric tokens.",
        """
DEFINE id=N0 type=linear angle=0
STOP id=N0 at=-1 color=FFFFFF alpha=255
STOP id=N0 at=+1 color=FFFFFF alpha=255
STOP id=N0 at=007 color=FFFFFF alpha=255
STOP id=N0 at=9223372036854775807 color=FFFFFF alpha=255
STOP id=N0 at= color=FFFFFF alpha=255
STOP id=N0 at=0 color=FFFFFF alpha=0
STOP id=N0 at=0 color=FFFFFF alpha=255
SAMPLE id=N0 at=0
DEFINE id=N1 type=linear angle=-0
FILTER sort=stops
FILTER mode=stats
""")
    add("15_edge_single_ties", "boundary", "Single-stop sampling degenerates to exact and clamp modes.",
        """
DEFINE id=One type=linear angle=0
STOP id=One at=6000 color=00FF00 alpha=64
SAMPLE id=One at=0
SAMPLE id=One at=6000
SAMPLE id=One at=10000
DEFINE id=Two type=linear angle=0
STOP id=Two at=6000 color=00FF01 alpha=64
FILTER sort=stops
FILTER sort=angle
FILTER mode=stats
""")
    add("16_edge_max_stops", "boundary", "Sixteen stops fill the policy budget; a seventeenth is rejected while replacement succeeds.",
        """
DEFINE id=Cap type=radial angle=12
STOP id=Cap at=0 color=000000 alpha=0
STOP id=Cap at=600 color=000001 alpha=1
STOP id=Cap at=1200 color=000002 alpha=2
STOP id=Cap at=1800 color=000003 alpha=3
STOP id=Cap at=2400 color=000004 alpha=4
STOP id=Cap at=3000 color=000005 alpha=5
STOP id=Cap at=3600 color=000006 alpha=6
STOP id=Cap at=4200 color=000007 alpha=7
STOP id=Cap at=4800 color=000008 alpha=8
STOP id=Cap at=5400 color=000009 alpha=9
STOP id=Cap at=6000 color=00000A alpha=10
STOP id=Cap at=6600 color=00000B alpha=11
STOP id=Cap at=7200 color=00000C alpha=12
STOP id=Cap at=7800 color=00000D alpha=13
STOP id=Cap at=8400 color=00000E alpha=14
STOP id=Cap at=9000 color=00000F alpha=15
STOP id=Cap at=9600 color=000010 alpha=16
STOP id=Cap at=3000 color=FFFFFF alpha=255
FILTER mode=stats
SAMPLE id=Cap at=9300
""")
    add("17_cf_early_exits", "control_flow", "EXIT short-circuits the loop; trailing junk is never parsed.",
        """
DEFINE id=X1 type=linear angle=0

   
STOP id=X1 at=0 color=010203 alpha=4
EXIT
DEFINE id=X2 type=linear angle=0
BOGUS
""")
    add("18_cf_guard_shortcircuit", "control_flow", "Range guards short-circuit inverted bounds before equality sweeps.",
        """
DEFINE id=C1 type=linear angle=45
DEFINE id=C2 type=radial angle=45
DEFINE id=C3 type=linear angle=46
STOP id=C1 at=0 color=000000 alpha=0
STOP id=C2 at=0 color=000000 alpha=0
FILTER min_stops=3 max_stops=1
FILTER min_angle=300 max_angle=10
FILTER min_stops=1 max_stops=1 type=linear
FILTER min_angle=45 max_angle=45
FILTER min_angle=46 max_angle=46 sort=id
FILTER type=radial max_angle=45
FILTER min_stops=0 max_stops=0
""")
    add("19_cf_loop_continue", "control_flow", "Errors and blank lines are skipped while later commands still execute.",
        """
DEFINE id=L1 type=linear angle=0

   STOP id=L1 at=0 color=FFFFFF
REMOVE id=Missing
SAMPLE id=L1 at=0

define id=L2 type=radial angle=90
STOP id=L2 at=0 color=FF0000 alpha=255
FILTER sort=id
definitely_not_a_command
FILTER mode=stats
QUIT
STOP id=L2 at=1 color=000000 alpha=0
""")
    add("20_err_syntax_args", "error_handling", "Malformed keywords, arity, keys, colour tokens and numeric tokens.",
        """
FOO
DEFINE id=Bad type=linear angle
DEFINE id=Bad type=linear angle=90 extra=1
DEFINE id=Bad type=linear angle=90 angle=90
DEFINE id=Bad type=cone angle=90
DEFINE id=1Bad type=linear angle=90
DEFINE id=Bad type=linear angle=abc
DEFINE id=Bad type=linear angle=400
DEFINE id=Bad type=linear angle=90
STOP id=Bad at=0 color=12345 alpha=255
STOP id=Bad at=0 color=GGGGGG alpha=255
STOP id=Bad at=0 color=123456 alpha=255
STOP id=Bad at=10001 color=123456 alpha=255
STOP id=Bad at=0 color=123456 alpha=256
STOP id=Bad at=0 color=123456
UPDATE id=Bad
UPDATE id=Bad angle=-5
REMOVE
UPDATE
SAMPLE id=Bad
FILTER sort=bogus
FILTER mode=bogus
FILTER limit=0
FILTER type=linear min_stops=5 max_stops=2
FILTER
""")
    add("21_err_domain_recovery", "error_handling", "Duplicate, missing and empty-state failures followed by successful recovery.",
        """
DEFINE id=Rec type=linear angle=0
DEFINE id=Rec type=radial angle=1
SAMPLE id=Rec at=5000
STOP id=Rec at=5000 color=808080 alpha=128
SAMPLE id=Rec at=5000
STOP id=Ghost at=0 color=FFFFFF alpha=1
REMOVE id=Ghost
REMOVE id=Rec
FILTER
DEFINE id=Rec type=radial angle=270 opacity=55
FILTER sort=id
UPDATE id=Ghost opacity=50
FILTER mode=stats
STOP id=Rec at=0 color=000000 alpha=0
STOP id=Rec at=10000 color=FFFFFF alpha=255
SAMPLE id=Rec at=5000
""")
    items.append(("22_stress_scale", "stress", "Six hundred deterministic commands across twelve gradients.", stress_scale()))
    items.append(("23_stress_adversarial_churn", "stress", "Twenty-four churn cycles mixing creation, removal and rollback.", stress_churn()))
    return items


def write_all():
    """Write every .in file and the manifest."""
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = static_cases()
    manifest_cases = []
    for cid, tag, desc, lines in entries:
        path = os.path.join(CASES_DIR, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + ("\n" if lines else ""))
        manifest_cases.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p287_gradient_maker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(manifest_cases)


if __name__ == "__main__":
    print("cases generated: %d" % write_all())
