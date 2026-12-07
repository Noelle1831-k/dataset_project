"""Deterministically generate the 20-case test corpus and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
KINDS = ("shape", "icon", "image", "label")
STYLES = ("flat", "outline", "shadow", "accent")
entries = []


def add(eid, kind, x, y, w, h, layer, style, label=None):
    text = "ADD id={} kind={} x={} y={} w={} h={} layer={} style={}".format(
        eid, kind, x, y, w, h, layer, style)
    return text if label is None else text + " label=" + label


def case(cid, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (cid + ".in")
    text = "\n".join(lines).rstrip("\n") + "\n"
    path.write_text(text, encoding="utf-8")
    entries.append({
        "id": cid, "tag": tag, "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


def threshold_case():
    return [
        "GRID cols=1 rows=100 cell=500 gap=100",
        "GRID cols=100 rows=1 cell=1 gap=0",
        add("left", "shape", 0, 0, 1, 1, 0, "flat", "edge0"),
        add("right", "image", 9999, 9990, 1, 10, 99, "accent", "edge1"),
        add("badw", "icon", 9999, 0, 2, 1, 0, "outline"),
        add("badh", "label", 0, 9991, 1, 10, 0, "shadow"),
        "GRID cols=101 rows=0 cell=0 gap=101",
        "FILTER minx=0 maxx=9999 sort=x order=desc",
        "FILTER layer=99",
        "STATS",
        "EXIT",
    ]


def error_syntax_case():
    return [
        "ADD",
        "ADD id=x kind=shape x=1 y=2 w=3 h=4 layer=0 style=flat extra=1",
        "ADD id=y kind=shape x=1 y=2 w=3 h=4 layer=00 style=flat",
        "ADD id=z kind=shape x=1 y=2 w=3 h=4 layer=0 layer=1 style=flat",
        "GRID cols=4 rows=3 cell=100",
        "UPDATE id=q",
        "FILTER sort=name",
        "STATS now=1",
        "ADD id=recover kind=label x=5 y=5 w=8 h=2 layer=3 style=accent label=ok",
        "FILTER sort=id",
        "STATS",
        "EXIT",
    ]


def error_domain_case():
    return [
        add("dup", "shape", 1, 2, 3, 4, 0, "flat", "first"),
        add("dup", "icon", 1, 2, 3, 4, 0, "flat"),
        add("neg", "shape", -1, 2, 3, 4, 0, "flat"),
        add("zero", "shape", 1, 2, 0, 4, 0, "flat"),
        add("wide", "image", 9000, 2, 1001, 4, 0, "flat"),
        "UPDATE id=missing x=7",
        "REMOVE id=missing",
        "ROLLBACK steps=9",
        "FILTER sort=id",
        "UPDATE id=dup label=recovered",
        "STATS",
        "ROLLBACK",
        "STATS",
        "EXIT",
    ]


def scale_case():
    lines = ["GRID cols=12 rows=10 cell=64 gap=4"]
    ids = []
    for i in range(300):
        eid = "s{:03d}".format(i)
        ids.append(eid)
        lines.append(add(
            eid, KINDS[i % 4], RNG.randint(0, 9000), RNG.randint(0, 9000),
            RNG.randint(1, 160), RNG.randint(1, 160), RNG.randint(0, 12),
            STYLES[(i * 3) % 4], "tag{}".format(i % 9)))
    for i in range(150):
        eid = ids[i % len(ids)]
        lines.append("UPDATE id={} x={} layer={}".format(
            eid, RNG.randint(0, 9500), RNG.randint(0, 20)))
    for _ in range(30):
        kind = KINDS[RNG.randrange(4)]
        lines.append("FILTER kind={} sort=x order=asc limit=12".format(kind))
    for _ in range(10):
        lines.append("STATS")
    for i in range(60):
        lines.append("REMOVE id=" + ids[100 + i])
    for _ in range(20):
        lines.append("ROLLBACK steps=1")
    for _ in range(30):
        lines.append("FILTER kind=shape sort=area order=desc limit=8")
    return lines + ["EXIT"]


def churn_case():
    lines = ["GRID cols=6 rows=6 cell=90 gap=6"]
    for cycle in range(60):
        a = "ca{:03d}".format(cycle)
        b = "cb{:03d}".format(cycle)
        c = "cc{:03d}".format(cycle)
        x = RNG.randint(0, 7000)
        y = RNG.randint(0, 7000)
        lines.append(add(a, KINDS[cycle % 4], x, y, 40 + cycle % 30,
                         30 + cycle % 40, cycle % 8, STYLES[cycle % 4]))
        lines.append(add(b, "icon", min(x + 50, 9900), y, 20, 20,
                         99 - cycle % 5, "shadow", "b"))
        lines.append("UPDATE id={} style={} label=c{}".format(
            a, STYLES[(cycle + 2) % 4], cycle))
        lines.append("FILTER layer={} sort=id limit=5".format(cycle % 8))
        lines.append("REMOVE id=" + b)
        lines.append("ROLLBACK steps=1")
        lines.append("STATS")
        lines.append("FILTER sort=area order=desc limit=3")
        lines.append(add(c, "image" if cycle % 2 else "label", 100 + cycle,
                         200 + cycle, 12, 12, 1, "outline"))
        lines.append("UPDATE id={} w={} h={}".format(c, 10 + cycle % 7, 9))
    return lines + ["EXIT"]


case("01_smoke_basic", "smoke",
     "Grid setup, one add, filter, and stats.", [
         "GRID cols=4 rows=3 cell=120 gap=8",
         add("hero", "shape", 10, 20, 30, 40, 2, "flat", "main"),
         "FILTER sort=id",
         "STATS",
         "EXIT",
     ])
case("02_smoke_workflow", "smoke",
     "Add-update-remove-rollback workflow.", [
         add("a", "shape", 5, 5, 25, 20, 1, "flat"),
         add("b", "icon", 80, 10, 16, 16, 3, "shadow", "pin"),
         "UPDATE id=a x=7 w=30",
         "REMOVE id=b",
         "FILTER sort=x order=desc",
         "ROLLBACK steps=2",
         "STATS",
         "EXIT",
     ])
case("03_func_crud_lifecycle", "functional",
     "Full create/read/update/delete sequence.", [
         "GRID cols=5 rows=5 cell=80 gap=0",
         add("one", "image", 0, 0, 20, 20, 0, "outline"),
         add("two", "label", 40, 10, 10, 8, 1, "accent", "note"),
         "UPDATE id=two y=12 style=flat label=notes",
         "FILTER kind=label",
         "REMOVE id=one",
         "FILTER sort=layer",
         "STATS",
         "EXIT",
     ])
case("04_func_update_fields", "functional",
     "Every UPDATE field and accumulated rectangle changes.", [
         add("u", "shape", 1, 1, 10, 10, 0, "flat", "start"),
         "UPDATE id=u x=5 y=6 w=20 h=30",
         "UPDATE id=u kind=icon style=shadow layer=9",
         "UPDATE id=u label=changed",
         "FILTER sort=id",
         "UPDATE id=u x=0 y=0 w=100 h=100",
         "STATS",
         "EXIT",
     ])
case("05_func_filter_predicates", "functional",
     "Combined kind/style/layer/coordinate predicates.", [
         "GRID cols=3 rows=2 cell=200 gap=10",
         add("s1", "shape", 10, 10, 40, 20, 2, "flat"),
         add("s2", "shape", 90, 10, 40, 20, 2, "outline"),
         add("i1", "icon", 10, 50, 10, 10, 2, "shadow"),
         add("l1", "label", 300, 0, 20, 10, 5, "accent"),
         "FILTER kind=shape style=flat",
         "FILTER style=shadow layer=2",
         "FILTER minx=50 maxx=100 sort=x",
         "FILTER maxx=49",
         "EXIT",
     ])
case("06_func_sort_ties", "functional",
     "Equal keys and id tie-breaking in both orders.", [
         add("c", "shape", 10, 10, 10, 10, 1, "flat"),
         add("a", "shape", 10, 20, 10, 10, 1, "flat"),
         add("b", "shape", 20, 10, 10, 10, 1, "flat"),
         add("d", "shape", 10, 10, 5, 20, 1, "flat"),
         "FILTER sort=x order=asc",
         "FILTER sort=x order=desc",
         "FILTER sort=y order=desc",
         "FILTER sort=area order=desc",
         "FILTER sort=layer order=desc",
         "EXIT",
     ])
case("07_func_rollback_chain", "functional",
     "Nested rollback across update and removal history.", [
         add("r1", "shape", 2, 2, 8, 8, 1, "flat"),
         add("r2", "icon", 20, 2, 8, 8, 2, "flat"),
         "UPDATE id=r1 w=9",
         "UPDATE id=r1 w=10",
         "REMOVE id=r2",
         "ROLLBACK steps=2",
         "FILTER sort=id",
         "ROLLBACK steps=2",
         "FILTER sort=id",
         "ROLLBACK steps=1",
         "STATS",
         "EXIT",
     ])
case("08_func_grid_templates", "functional",
     "Grid replacement and capacity reporting.", [
         "GRID cols=2 rows=2 cell=10 gap=1",
         add("g", "shape", 0, 0, 10, 10, 0, "flat"),
         "STATS",
         "GRID cols=100 rows=1 cell=500 gap=100",
         "STATS",
         "GRID cols=1 rows=100 cell=1 gap=0",
         "FILTER sort=id",
         "EXIT",
     ])
case("09_func_remove_and_restore", "functional",
     "Removal rollback recovery and EOF termination.", [
         add("keep", "image", 12, 13, 14, 15, 4, "accent"),
         add("gone", "label", 30, 30, 6, 7, 4, "accent", "x"),
         "REMOVE id=gone",
         "FILTER label=x",
         "ROLLBACK steps=1",
         "FILTER style=accent sort=area order=asc",
         "REMOVE id=keep",
         "STATS",
     ])
case("10_func_full_cross_state", "functional",
     "Cross-command state spanning grid, churn, filters, stats.", [
         "GRID cols=7 rows=7 cell=50 gap=3",
         add("m1", "label", 3, 4, 25, 9, 1, "outline", "alpha"),
         add("m2", "icon", 60, 7, 12, 12, 1, "accent"),
         add("m3", "shape", 10, 40, 30, 30, 6, "shadow"),
         "UPDATE id=m1 layer=8 w=40",
         "FILTER sort=area order=desc limit=2",
         "REMOVE id=m2",
         "UPDATE id=m3 style=flat",
         "ROLLBACK steps=1",
         "STATS",
         "ROLLBACK steps=2",
         "FILTER minx=3 maxx=60 sort=y order=desc",
         "EXIT",
     ])
case("11_edge_empty", "boundary",
     "Empty stream, blanks, and no-match outputs.", [
         "",
         "   ",
         "GRID cols=1 rows=1 cell=1 gap=0",
         "FILTER",
         "STATS",
         "ROLLBACK",
         "REMOVE id=none",
         "STATS",
         "EXIT",
     ])
case("12_edge_thresholds", "boundary",
     "Inclusive bounds, exact limits, and one-unit violations.", threshold_case())
case("13_edge_zero_neg_extremes", "boundary",
     "Zero, negative, and extreme integer validation.", [
         add("z", "shape", 0, 0, 1, 1, 0, "flat"),
         add("bad0", "shape", 0, 0, 0, 1, 0, "flat"),
         add("bad1", "shape", -1, 0, 1, 1, 0, "flat"),
         add("bad2", "shape", 0, -1, 1, 1, 0, "flat"),
         add("bad3", "shape", 0, 0, 1, 1, -1, "flat"),
         add("bad4", "shape", 0, 0, 1, 1, 100, "flat"),
         "UPDATE id=z x=-5",
         "UPDATE id=z w=0",
         "UPDATE id=z layer=999",
         "FILTER minx=9999 maxx=0",
         "FILTER layer=99",
         "STATS",
         "EXIT",
     ])
case("14_edge_single_and_ties", "boundary",
     "Single-item statistics and equal-area ordering.", [
         add("solo", "image", 9998, 9998, 1, 1, 99, "accent", "end"),
         "STATS",
         "FILTER sort=x order=desc",
         "ROLLBACK",
         "ROLLBACK",
         add("t1", "shape", 0, 0, 10, 10, 0, "flat"),
         add("t2", "icon", 10, 10, 10, 10, 0, "flat"),
         add("t3", "label", 20, 20, 10, 10, 0, "flat"),
         "FILTER sort=area order=desc limit=2",
         "STATS",
         "EXIT",
     ])
case("15_cf_early_exits", "control_flow",
     "Invalid EXIT arguments followed by a valid QUIT stop.", [
         add("x", "shape", 1, 1, 4, 4, 0, "flat"),
         "EXIT extra=1",
         "STATS",
         "QUIT",
         add("ignored", "shape", 0, 0, 1, 1, 0, "flat"),
         "STATS",
     ])
case("16_cf_loop_continue_break", "control_flow",
     "Alternating predicates, empty results, and limit short-circuiting.", [
         "GRID cols=4 rows=4 cell=40 gap=2",
         add("c0", "shape", 0, 0, 4, 4, 0, "flat"),
         "FILTER kind=icon",
         add("c1", "shape", 10, 0, 8, 8, 1, "flat"),
         "FILTER kind=shape order=asc limit=0",
         "FILTER kind=shape sort=area order=desc limit=1",
         add("c2", "icon", 20, 0, 8, 8, 0, "shadow"),
         "FILTER kind=shape style=flat layer=1",
         "FILTER kind=shape style=flat layer=0",
         "FILTER maxx=9 sort=y order=desc limit=2",
         "STATS",
         "EXIT",
     ])
case("17_err_syntax_args", "error_handling",
     "Syntax, duplicate keys, missing fields, recovered by valid commands.",
     error_syntax_case())
case("18_err_domain_recovery", "error_handling",
     "Domain and empty-history errors with state-preserving recovery.",
     error_domain_case())
case("19_stress_scale", "stress",
     "Six hundred commands over a 300-element collection.", scale_case())
case("20_stress_adversarial_churn", "stress",
     "Sixty interleaved add/update/remove/rollback/query cycles.", churn_case())

manifest = {
    "schema_version": "2.0", "task_id": "p190_graphicorganizer",
    "default_timeout_ms": 2000, "float_tol": None, "cases": entries,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated {} cases".format(len(entries)))
