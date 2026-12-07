"""Reproducible ShapeMaster protocol corpus and manifest builder."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"
RNG = random.Random(7777)

KINDS = ("RECT", "CIRCLE", "TRI", "POLY")
TINTS = ("RED", "BLUE", "GREEN", "GOLD", "GRAY")
SORTS = ("id", "area", "layer")


def static_cases():
    """Return hand-shaped cases covering every semantic branch."""
    return [
        ("01_smoke_basic", "smoke", "Two shapes, report and area ordering.",
         ["DEFINE id=r1 kind=RECT x=0 y=0 w=10 h=5",
          "DEFINE id=c1 kind=CIRCLE x=2 y=2 w=8 h=8 tint=BLUE layer=2",
          "REPORT", "FILTER sort=area", "EXIT"]),
        ("02_smoke_workflow", "smoke", "Define, update, filter and one-step rollback.",
         ["DEFINE id=a kind=RECT x=1 y=1 w=20 h=10", "UPDATE id=a w=30",
          "FILTER kind=RECT", "ROLLBACK steps=1", "REPORT", "EXIT"]),
        ("03_func_define_update", "functional", "Kind changes recompute area estimates.",
         ["DEFINE id=p kind=POLY x=-4 y=6 w=10 h=10 layer=1 tint=GOLD",
          "UPDATE id=p kind=TRI x=0 y=0 w=7 h=5 layer=4 tint=RED",
          "FILTER sort=id", "REPORT", "EXIT"]),
        ("04_func_remove_rollback", "functional", "Removal is reversible through the journal.",
         ["DEFINE id=a kind=RECT w=4 h=5", "DEFINE id=b kind=TRI w=8 h=6",
          "DEFINE id=c kind=CIRCLE w=6 h=6", "REMOVE id=b",
          "FILTER sort=id", "ROLLBACK steps=1", "FILTER sort=id", "EXIT"]),
        ("05_func_filter_kind_layer", "functional", "Combined kind, layer and tint predicates.",
         ["DEFINE id=a kind=RECT w=10 h=10 layer=1 tint=RED",
          "DEFINE id=b kind=CIRCLE w=8 h=8 layer=2 tint=BLUE",
          "DEFINE id=c kind=TRI w=9 h=6 layer=2 tint=BLUE",
          "DEFINE id=d kind=POLY w=10 h=10 layer=1 tint=GOLD",
          "DEFINE id=e kind=RECT w=6 h=5 layer=2 tint=RED", "FILTER kind=RECT layer=1",
          "FILTER kind=RECT layer=2 tint=RED",
          "FILTER kind=TRI tint=RED", "REPORT", "EXIT"]),
        ("06_func_filter_area_sort", "functional", "Area windows and descending area ranking.",
         ["DEFINE id=a kind=RECT x=0 y=0 w=10 h=10 layer=1",
          "DEFINE id=b kind=TRI x=0 y=0 w=20 h=10 layer=2",
          "DEFINE id=c kind=CIRCLE x=0 y=0 w=16 h=16 layer=3",
          "DEFINE id=d kind=POLY x=0 y=0 w=15 h=15 layer=4",
          "FILTER min_area=100 max_area=180 sort=area",
          "FILTER min_w=16 sort=area", "FILTER max_w=15 min_area=150", "EXIT"]),
        ("07_func_filter_limit_ties", "functional", "Tie breaks, limit truncation and layer ranking.",
         ["DEFINE id=a kind=RECT w=5 h=5 layer=1",
          "DEFINE id=b kind=RECT w=1 h=25 layer=2",
          "DEFINE id=c kind=RECT w=25 h=1 layer=2",
          "DEFINE id=d kind=TRI w=10 h=5 layer=3",
          "DEFINE id=e kind=CIRCLE w=6 h=6 layer=3",
          "FILTER sort=area limit=3", "FILTER sort=layer limit=2",
          "FILTER min_area=25 max_area=25 sort=id", "REPORT", "EXIT"]),
        ("08_func_report_stats", "functional", "Even count median floor and nearest-rank p90.",
         ["DEFINE id=a kind=RECT w=3 h=3 layer=1",
          "DEFINE id=b kind=RECT w=5 h=4 layer=2",
          "DEFINE id=c kind=TRI w=9 h=9 layer=5",
          "DEFINE id=d kind=CIRCLE w=7 h=7 layer=3", "REPORT", "EXIT"]),
        ("09_func_rollback_chain", "functional", "Multi-step rewind then future-history truncation.",
         ["DEFINE id=a kind=RECT w=10 h=10", "DEFINE id=b kind=RECT w=4 h=5",
          "UPDATE id=a w=20", "REMOVE id=b", "ROLLBACK steps=2",
          "FILTER sort=id", "ROLLBACK steps=1", "REPORT",
          "DEFINE id=c kind=TRI w=6 h=6", "FILTER sort=area", "EXIT"]),
        ("10_func_cross_state", "functional", "Restored clones accept subsequent updates.",
         ["DEFINE id=a kind=RECT x=0 y=0 w=10 h=10", "UPDATE id=a w=20",
          "REMOVE id=a", "ROLLBACK steps=2", "FILTER sort=id",
          "UPDATE id=a h=30", "REPORT", "EXIT"]),
        ("11_edge_empty", "boundary", "Empty queries, missing ids and first recovery.",
         ["", "FILTER", "REPORT", "REMOVE id=ghost", "ROLLBACK steps=1",
          "DEFINE id=only kind=POLY x=0 y=0 w=5 h=5", "FILTER", "REPORT", "EXIT"]),
        ("12_edge_thresholds", "boundary", "Exact area and layer boundary sweeps.",
         ["DEFINE id=t kind=TRI w=2 h=1 layer=9",
          "DEFINE id=r kind=RECT w=1 h=1 layer=9",
          "DEFINE id=z kind=CIRCLE w=1 h=1 layer=0",
          "FILTER min_area=1 max_area=1", "FILTER max_area=0",
          "FILTER layer=9 sort=id", "UPDATE id=r w=10000 h=10000",
          "FILTER min_area=100000000", "REPORT", "EXIT"]),
        ("13_edge_zero_neg_extremes", "boundary", "Signed coordinate and size extremes.",
         ["DEFINE id=low kind=RECT x=-10000 y=-10000 w=1 h=1 layer=0 tint=GRAY",
          "DEFINE id=wide kind=TRI x=10000 y=10000 w=10000 h=10000 layer=9 tint=RED",
          "DEFINE id=tall kind=RECT x=0 y=-10000 w=2 h=10000 layer=5",
          "FILTER layer=0 sort=id", "FILTER min_area=49999999 max_area=50000000",
          "REPORT", "EXIT"]),
        ("14_edge_single_and_ties", "boundary", "Single-shape report and equal-area ordering.",
         ["DEFINE id=solo kind=CIRCLE x=0 y=0 w=7 h=7 layer=4", "REPORT",
          "DEFINE id=a kind=RECT x=0 y=0 w=3 h=7 layer=2",
          "DEFINE id=b kind=RECT x=0 y=0 w=7 h=3 layer=2",
          "DEFINE id=c kind=TRI x=0 y=0 w=7 h=6 layer=2",
          "FILTER sort=area", "FILTER sort=layer limit=1", "REPORT", "EXIT"]),
        ("15_cf_early_exits", "control_flow", "EXIT short-circuits all trailing input.",
         ["DEFINE id=keep kind=RECT x=0 y=0 w=2 h=3", "EXIT",
          "DEFINE id=late kind=RECT x=0 y=0 w=9 h=9", "REPORT"]),
        ("16_cf_loop_continue_break", "control_flow", "Blank continue, error recovery and QUIT break.",
         ["", "DEFINE id=r kind=RECT x=0 y=0 w=4 h=4", "",
          "NOOP", "UPDATE id=missing x=1", "FILTER", "QUIT",
          "DEFINE id=late kind=RECT x=0 y=0 w=9 h=9"]),
        ("17_err_syntax_args", "error_handling", "Bad syntax and malformed arguments recover.",
         ["DEFINE", "DEFINE id=a",
          "DEFINE id=a kind=SQUARE x=0 y=0 w=1 h=1",
          "DEFINE id=a kind=RECT x=oops y=0 w=1 h=1",
          "DEFINE id=a kind=RECT x=0 y=0 w=0 h=1",
          "DEFINE id=a id=a kind=RECT x=0 y=0 w=1 h=1",
          "DEFINE id=a kind=RECT x=0 y=0 w=1 h=1 extra=1",
          "DEFINE id=a kind=RECT x=0 y=0 w=1 h=1 junk",
          "FILTER sort=banana", "UPDATE id=a", "REMOVE",
          "DEFINE id=ok kind=TRI x=0 y=0 w=6 h=4", "REPORT", "EXIT"]),
        ("18_err_domain_recovery", "error_handling", "Duplicate, missing, range and predicate failures.",
         ["DEFINE id=base kind=RECT x=0 y=0 w=5 h=5",
          "DEFINE id=base kind=RECT x=1 y=1 w=5 h=5",
          "UPDATE id=ghost x=1", "REMOVE id=ghost", "ROLLBACK steps=0",
          "ROLLBACK steps=99", "FILTER kind=NOPE", "FILTER limit=0",
          "FILTER min_area=10 max_area=5", "UPDATE id=base w=8 h=3",
          "FILTER sort=area", "REPORT", "EXIT"]),
    ]


def stress_scale():
    """Generate a 500-command scale workload with every command family."""
    lines = []
    for index in range(140):
        kind = RNG.choice(KINDS)
        x = RNG.randint(-10000, 10000)
        y = RNG.randint(-10000, 10000)
        w = RNG.randint(1, 10000)
        h = RNG.randint(1, 10000)
        layer = RNG.randint(0, 9)
        tint = RNG.choice(TINTS)
        lines.append("DEFINE id=s{} kind={} x={} y={} w={} h={} layer={} tint={}".format(
            index, kind, x, y, w, h, layer, tint))
    for index in range(140):
        field = RNG.choice(("x", "y", "w", "h", "layer", "kind", "tint"))
        if field == "kind":
            value = RNG.choice(KINDS)
        elif field == "tint":
            value = RNG.choice(TINTS)
        elif field == "layer":
            value = RNG.randint(0, 9)
        elif field in ("w", "h"):
            value = RNG.randint(1, 10000)
        else:
            value = RNG.randint(-10000, 10000)
        lines.append("UPDATE id=s{} {}={}".format(index, field, value))
    for index in range(70):
        lines.append("REMOVE id=s{}".format(index))
    for index in range(100):
        order = SORTS[index % len(SORTS)]
        style = index % 5
        if style == 0:
            lines.append("FILTER sort={} limit={}".format(order, index % 9 + 1))
        elif style == 1:
            lines.append("FILTER kind={} sort={}".format(KINDS[index % 4], order))
        elif style == 2:
            lines.append("FILTER layer={} sort={}".format(index % 10, order))
        elif style == 3:
            lines.append("FILTER min_w={} max_w=10000 sort={}".format(index % 50 + 1, order))
        else:
            lines.append("FILTER min_area={} sort={}".format(index * 1000, order))
    for _ in range(30):
        lines.append("ROLLBACK steps=1")
    for _ in range(20):
        lines.append("REPORT")
    lines.append("EXIT")
    return lines


def stress_churn():
    """Generate 600 interleaved mutation, rewind and query commands."""
    lines = []
    for index in range(100):
        ident = "churn{}".format(index)
        lines.append("DEFINE id={} kind={} x={} y={} w={} h={} layer={} tint={}".format(
            ident, KINDS[index % 4], index % 20, -(index % 20), index % 40 + 1,
            (index * 3) % 40 + 1, index % 10, TINTS[index % 5]))
        lines.append("UPDATE id={} w={} h={} layer={}".format(
            ident, index % 60 + 1, (index * 2) % 60 + 1, (index + 3) % 10))
        lines.append("FILTER kind={} sort=area limit={}".format(
            KINDS[index % 4], index % 5 + 1))
        lines.append("ROLLBACK steps=1")
        lines.append("REMOVE id={}".format(ident))
        lines.append("REPORT")
    lines.append("EXIT")
    return lines


def make_manifest(cases):
    """Compose the required schema-2.0 manifest."""
    entries = []
    for cid, tag, description, _lines in cases:
        entries.append({
            "id": cid, "tag": tag,
            "in_file": "cases/{}.in".format(cid),
            "out_file": "cases/{}.out".format(cid),
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": description,
        })
    return {"schema_version": "2.0", "task_id": "p143_shapemaster",
            "default_timeout_ms": 2000, "float_tol": None, "cases": entries}


def main():
    """Write all inputs and the manifest deterministically."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    cases = static_cases()
    cases.append(("19_stress_scale", "stress",
                  "Five hundred deterministic mixed commands.", stress_scale()))
    cases.append(("20_stress_adversarial_churn", "stress",
                  "Six hundred interleaved churn cycles.", stress_churn()))
    for cid, _tag, _description, lines in cases:
        text = "\n".join(lines)
        if text:
            text += "\n"
        (CASES_DIR / "{}.in".format(cid)).write_text(text, encoding="utf-8")
    manifest = make_manifest(cases)
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(cases)))


if __name__ == "__main__":
    main()
