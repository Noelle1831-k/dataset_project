"""Deterministic case generator for the Dungeon Mapper Model-B cohort."""

import json
import os
import random

SEED = 7777
ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")


def block(lines):
    """Join command lines with one trailing newline."""
    return "\n".join(lines).strip("\n") + "\n"


def case_01():
    return block([
        "INIT width=12 height=9 budget=120",
        "PLACE id=entry kind=room x=1 y=1 value=20 risk=10",
        "PLACE id=hall kind=corridor x=2 y=1 value=8 risk=5",
        "LINK from=entry to=hall",
        "PLACE id=coin kind=treasure x=3 y=1 value=40 risk=20",
        "QUERY kind=all sort=score top=5",
        "REPORT",
        "EXIT",
    ])


def case_02():
    return block([
        "INIT width=10 height=10 budget=180",
        "PLACE id=r1 kind=room x=0 y=0 value=50 risk=30",
        "PLACE id=c1 kind=corridor x=1 y=0 value=6 risk=10",
        "PLACE id=t1 kind=trap x=2 y=0 value=0 risk=90",
        "PLACE id=t2 kind=treasure x=3 y=0 value=90 risk=15",
        "LINK from=r1 to=c1",
        "LINK from=c1 to=t1",
        "LINK from=c1 to=t2",
        "QUERY kind=all min_value=1 max_risk=95 sort=risk top=4",
        "REMOVE id=t1",
        "REPORT",
        "ROLLBACK steps=2",
        "REPORT",
        "EXIT",
    ])


def case_03():
    return block([
        "INIT width=8 height=8 budget=90",
        "PLACE id=alpha kind=room x=0 y=0 value=12 risk=4",
        "PLACE id=beta kind=corridor x=1 y=0 value=0 risk=0",
        "PLACE id=gamma kind=trap x=2 y=0 value=7 risk=70",
        "PLACE id=delta kind=treasure x=3 y=0 value=100 risk=50",
        "REPORT",
        "INIT width=4 height=4 budget=30",
        "PLACE id=fresh kind=corridor x=0 y=0 value=2 risk=1",
        "QUERY kind=corridor top=2",
        "EXIT",
    ])


def case_04():
    return block([
        "INIT width=12 height=6 budget=150",
        "PLACE id=a kind=room x=0 y=0 value=10 risk=20",
        "PLACE id=b kind=room x=1 y=0 value=10 risk=20",
        "PLACE id=c kind=room x=2 y=0 value=10 risk=20",
        "PLACE id=d kind=room x=5 y=0 value=10 risk=20",
        "LINK from=a to=b",
        "LINK from=b to=c",
        "LINK from=c to=d",
        "QUERY kind=room sort=score top=4",
        "REPORT",
        "EXIT",
    ])


def case_05():
    return block([
        "INIT width=10 height=10 budget=200",
        "PLACE id=r0 kind=room x=0 y=0 value=5 risk=10",
        "PLACE id=r1 kind=room x=1 y=0 value=30 risk=70",
        "PLACE id=r2 kind=room x=2 y=0 value=60 risk=20",
        "PLACE id=c0 kind=corridor x=3 y=0 value=2 risk=5",
        "PLACE id=t0 kind=trap x=4 y=0 value=40 risk=55",
        "PLACE id=x0 kind=treasure x=5 y=0 value=80 risk=35",
        "QUERY kind=room min_value=10 max_risk=65 sort=value top=10",
        "QUERY kind=all min_value=30 max_risk=60 sort=score top=2",
        "QUERY kind=treasure top=1",
        "EXIT",
    ])


def case_06():
    return block([
        "INIT width=8 height=8 budget=120",
        "PLACE id=zeta kind=room x=0 y=0 value=20 risk=40",
        "PLACE id=alpha kind=room x=1 y=0 value=20 risk=40",
        "PLACE id=beta kind=trap x=2 y=0 value=20 risk=80",
        "PLACE id=gamma kind=treasure x=3 y=0 value=20 risk=10",
        "QUERY kind=all sort=value top=20",
        "QUERY kind=all sort=risk top=20",
        "QUERY kind=all sort=id top=20",
        "QUERY kind=all sort=score top=2",
        "EXIT",
    ])


def case_07():
    return block([
        "INIT width=9 height=5 budget=100",
        "PLACE id=h0 kind=room x=0 y=0 value=10 risk=10",
        "PLACE id=h1 kind=corridor x=1 y=0 value=10 risk=10",
        "PLACE id=h2 kind=corridor x=2 y=0 value=10 risk=10",
        "PLACE id=h3 kind=treasure x=3 y=0 value=10 risk=10",
        "LINK from=h0 to=h1",
        "LINK from=h1 to=h2",
        "LINK from=h2 to=h3",
        "REMOVE id=h1",
        "REPORT",
        "REMOVE id=h3",
        "REPORT",
        "EXIT",
    ])


def case_08():
    return block([
        "INIT width=7 height=7 budget=80",
        "PLACE id=p1 kind=room x=0 y=0 value=6 risk=6",
        "PLACE id=p2 kind=corridor x=1 y=0 value=6 risk=6",
        "LINK from=p1 to=p2",
        "PLACE id=p3 kind=trap x=2 y=0 value=6 risk=60",
        "LINK from=p1 to=p3",
        "REMOVE id=p3",
        "PLACE id=p4 kind=treasure x=3 y=0 value=6 risk=6",
        "ROLLBACK steps=3",
        "REPORT",
        "ROLLBACK steps=9",
        "REPORT",
        "EXIT",
    ])


def case_09():
    return block([
        "INIT width=12 height=3 budget=100",
        "PLACE id=m1 kind=room x=0 y=0 value=10 risk=10",
        "PLACE id=m2 kind=room x=1 y=0 value=20 risk=20",
        "PLACE id=m3 kind=room x=2 y=0 value=30 risk=30",
        "PLACE id=m4 kind=room x=3 y=0 value=40 risk=40",
        "LINK from=m1 to=m2",
        "LINK from=m2 to=m3",
        "QUERY kind=room sort=score top=9",
        "REPORT",
        "EXIT",
    ])


def case_10():
    return block([
        "INIT width=11 height=7 budget=140",
        "PLACE id=n1 kind=room x=0 y=0 value=40 risk=20",
        "PLACE id=n2 kind=corridor x=1 y=0 value=8 risk=10",
        "PLACE id=n3 kind=treasure x=2 y=0 value=70 risk=30",
        "LINK from=n1 to=n2",
        "LINK from=n2 to=n3",
        "REMOVE id=n2",
        "QUERY kind=all sort=score top=5",
        "REPORT",
        "INIT width=3 height=3 budget=20",
        "QUERY kind=all top=5",
        "REPORT",
        "EXIT",
    ])


def case_11():
    return block([
        "INIT width=5 height=5 budget=20",
        "REPORT",
        "QUERY kind=all min_value=0 max_risk=100 sort=id top=10",
        "ROLLBACK",
        "REMOVE id=missing",
        "EXIT",
    ])


def case_12():
    return block([
        "INIT width=12 height=12 budget=100",
        "PLACE id=a kind=room x=0 y=0 value=10 risk=59",
        "PLACE id=b kind=corridor x=3 y=0 value=10 risk=60",
        "PLACE id=c kind=trap x=6 y=0 value=0 risk=100",
        "PLACE id=d kind=treasure x=9 y=0 value=10 risk=0",
        "QUERY kind=all min_value=10 max_risk=60 sort=risk top=10",
        "QUERY kind=all min_value=0 max_risk=59 sort=value top=10",
        "LINK from=a to=b",
        "LINK from=a to=c",
        "INIT width=12 height=12 budget=30",
        "PLACE id=a2 kind=room x=0 y=0 value=1 risk=0",
        "PLACE id=b2 kind=corridor x=1 y=0 value=1 risk=0",
        "PLACE id=c2 kind=trap x=2 y=0 value=1 risk=0",
        "PLACE id=d2 kind=treasure x=3 y=0 value=1 risk=0",
        "PLACE id=e2 kind=room x=4 y=0 value=1 risk=0",
        "EXIT",
    ])


def case_13():
    return block([
        "INIT width=6 height=6 budget=50",
        "PLACE id=neg kind=room x=-1 y=0 value=1 risk=0",
        "PLACE id=negv kind=room x=0 y=0 value=-1 risk=0",
        "PLACE id=highr kind=trap x=1 y=0 value=0 risk=101",
        "PLACE id=far kind=corridor x=50 y=0 value=1 risk=1",
        "PLACE id=zero kind=corridor x=0 y=0 value=0 risk=0",
        "PLACE id=maxr kind=trap x=1 y=0 value=0 risk=100",
        "PLACE id=maxv kind=treasure x=2 y=0 value=1000 risk=0",
        "QUERY kind=all sort=value top=0",
        "ROLLBACK steps=0",
        "ROLLBACK",
        "REPORT",
        "EXIT",
    ])


def case_14():
    return block([
        "INIT width=6 height=6 budget=40",
        "PLACE id=solo kind=room x=0 y=0 value=9 risk=1",
        "REPORT",
        "INIT width=6 height=6 budget=90",
        "PLACE id=aaa kind=room x=0 y=0 value=10 risk=20",
        "PLACE id=bbb kind=room x=1 y=0 value=10 risk=20",
        "PLACE id=ccc kind=trap x=2 y=0 value=10 risk=20",
        "PLACE id=ddd kind=treasure x=3 y=0 value=10 risk=20",
        "QUERY kind=all sort=score top=20",
        "QUERY kind=all sort=id top=2",
        "REPORT",
        "EXIT",
    ])


def case_15():
    return block([
        "",
        "INIT width=5 height=5 budget=25",
        "PLACE id=first kind=room x=0 y=0 value=4 risk=2",
        "",
        "EXIT extra=1",
        "PLACE id=second kind=corridor x=1 y=0 value=4 risk=2",
        "REPORT",
        "QUIT",
        "PLACE id=ignored kind=treasure x=2 y=0 value=9 risk=0",
    ])


def case_16():
    return block([
        "INIT width=7 height=7 budget=60",
        "PLACE id=one kind=room x=0 y=0 value=10 risk=10",
        "tokens not=valid",
        "PLACE id=two kind=corridor x=1 y=0 value=10 risk=10",
        "LINK from=one to=two",
        "LINK from=one to=two",
        "NOPE key=value",
        "PLACE id=two kind=corridor x=1 y=0 value=10 risk=10",
        "REMOVE id=one",
        "REMOVE id=one",
        "QUERY sort=missing top=3",
        "REPORT",
        "EXIT",
    ])


def case_17():
    return block([
        "INIT width=10 height=10",
        "INIT width=abc height=10 budget=50",
        "PLACE id=9bad kind=room x=0 y=0 value=1 risk=1",
        "PLACE id=ok kind= room x=0 y=0 value=1 risk=1",
        "INIT width=10 height=10 budget=50 extra=1",
        "ROAM x=1",
        "INIT width=10 height=10 budget=50",
        "PLACE id=ok kind=room x=0 y=0 value=1 risk=1",
        "QUERY min_value=-2 top=3",
        "REPORT",
        "EXIT",
    ])


def case_18():
    return block([
        "PLACE id=early kind=room x=0 y=0 value=1 risk=1",
        "REPORT",
        "INIT width=8 height=4 budget=14",
        "PLACE id=room1 kind=room x=0 y=0 value=10 risk=10",
        "PLACE id=room1 kind=corridor x=1 y=0 value=1 risk=1",
        "PLACE id=room2 kind=corridor x=0 y=0 value=1 risk=1",
        "PLACE id=room3 kind=trap x=8 y=0 value=1 risk=1",
        "PLACE id=room4 kind=treasure x=1 y=0 value=1 risk=1",
        "LINK from=room1 to=ghost",
        "LINK from=room1 to=room1",
        "PLACE id=far kind=room x=5 y=3 value=1 risk=1",
        "LINK from=room1 to=far",
        "LINK from=room1 to=room2",
        "LINK from=room1 to=room2",
        "REMOVE id=ghost",
        "ROLLBACK",
        "REPORT",
        "QUERY kind=all top=3",
        "EXIT",
    ])


def case_19():
    rng = random.Random(SEED)
    width = 24
    height = 24
    budget = 4000
    kinds = ["room", "corridor", "trap", "treasure"]
    lines = ["INIT width={} height={} budget={}".format(
        width, height, budget)]
    placed = []
    for index in range(260):
        tile_id = "s{:03d}".format(index)
        kind = kinds[rng.randrange(len(kinds))]
        x = rng.randrange(width)
        y = rng.randrange(height)
        value = rng.randrange(0, 101)
        risk = rng.randrange(0, 101)
        lines.append("PLACE id={} kind={} x={} y={} value={} risk={}".format(
            tile_id, kind, x, y, value, risk))
        placed.append((tile_id, x, y))
    for _ in range(160):
        first = placed[rng.randrange(len(placed))]
        second = placed[rng.randrange(len(placed))]
        lines.append("LINK from={} to={}".format(first[0], second[0]))
    for step in range(120):
        mode = step % 4
        if mode == 0:
            lines.append("QUERY kind=all sort=score top={}".format(
                1 + rng.randrange(0, 8)))
        elif mode == 1:
            lines.append("ROLLBACK steps={}".format(1 + rng.randrange(0, 3)))
        elif mode == 2:
            lines.append("REPORT")
        else:
            victim = placed[rng.randrange(len(placed))][0]
            lines.append("REMOVE id={}".format(victim))
    lines.append("EXIT")
    return block(lines)


def case_20():
    rng = random.Random(SEED)
    width = 18
    height = 18
    lines = ["INIT width={} height={} budget={}".format(width, height, 2500)]
    live = []
    for cycle in range(10):
        for slot in range(12):
            tile_id = "c{}{}".format(cycle, slot)
            kind = ["room", "trap", "treasure", "corridor"][slot % 4]
            x = (cycle * 3 + slot) % width
            y = (slot * 2 + cycle) % height
            lines.append(
                "PLACE id={} kind={} x={} y={} value={} risk={}".format(
                    tile_id, kind, x, y,
                    (cycle + 1) * 3 + slot, (slot * 7 + cycle) % 101))
            live.append(tile_id)
        for slot in range(0, 12, 2):
            lines.append("LINK from={} to={}".format(
                live[cycle * 12 + slot], live[cycle * 12 + slot + 1]))
        lines.append("QUERY kind=all sort=score top=4")
        remove_count = 3
        for slot in range(remove_count):
            lines.append("REMOVE id={}".format(live[cycle * 12 + slot]))
        lines.append("ROLLBACK steps={}".format(1 + rng.randrange(0, 3)))
        lines.append("REPORT")
        for slot in range(4):
            tile_id = "r{}{}".format(cycle, slot)
            lines.append(
                "PLACE id={} kind=room x={} y={} value={} risk={}".format(
                    tile_id, (cycle + slot) % width, (slot + 2) % height,
                    slot + 1, (slot + cycle) % 80))
    lines.append("EXIT")
    return block(lines)


BUILDERS = [
    ("01_smoke_basic", "smoke", "Basic INIT, PLACE, LINK, QUERY and REPORT.",
     case_01),
    ("02_smoke_workflow", "smoke", "Complete place, link, remove and rollback flow.",
     case_02),
    ("03_func_init_place", "functional", "All tile kinds and INIT reset.",
     case_03),
    ("04_func_link_scores", "functional", "Link degree changes tile scores.",
     case_04),
    ("05_func_query_filter", "functional", "Filter predicates and alternative sorts.",
     case_05),
    ("06_func_query_sort", "functional", "Value, risk, id and score ordering with ties.",
     case_06),
    ("07_func_remove_budget", "functional", "Removal refunds cost and drops links.",
     case_07),
    ("08_func_rollback_chain", "functional", "Partial and exhaustive snapshot rollback.",
     case_08),
    ("09_func_report_stats", "functional", "Mean, even median, p90 and link rollups.",
     case_09),
    ("10_func_cross_state", "functional", "Cross-command state and INIT reset.",
     case_10),
    ("11_edge_empty", "boundary", "Empty board reports, queries and errors.",
     case_11),
    ("12_edge_thresholds", "boundary", "Exact risk, distance and budget thresholds.",
     case_12),
    ("13_edge_zero_neg_extremes", "boundary", "Zero, maximum and negative inputs.",
     case_13),
    ("14_edge_single_and_ties", "boundary", "Single-tile report and stable ties.",
     case_14),
    ("15_cf_early_exits", "control_flow", "Blank lines and EXIT/QUIT short-circuit.",
     case_15),
    ("16_cf_loop_continue_break", "control_flow", "Recoverable errors continue the loop.",
     case_16),
    ("17_err_syntax_args", "error_handling", "Syntax, key, id and integer failures.",
     case_17),
    ("18_err_domain_recovery", "error_handling", "Domain errors followed by recovery.",
     case_18),
    ("19_stress_scale", "stress", "542 deterministic high-volume commands.",
     case_19),
    ("20_stress_adversarial_churn", "stress", "Interleaved churn and rollback cycles.",
     case_20),
]


def main():
    """Write every generated input and the strict manifest."""
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for case_id, tag, description, builder in BUILDERS:
        text = builder()
        input_name = case_id + ".in"
        with open(os.path.join(CASES, input_name), "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + input_name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p253_dungeon_mapper",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=True)
        handle.write("\n")
    print("generated {} cases".format(len(entries)))


if __name__ == "__main__":
    main()
