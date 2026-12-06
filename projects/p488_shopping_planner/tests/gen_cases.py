"""Deterministic generator for the 23 semantic-preservation cases."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
CASES = []

CATEGORIES = ["produce", "dairy", "bakery", "pantry", "drinks", "household", "frozen"]
ZONES = [0, 1, 2, 3, 4, 5, 6, 8, 9, 12, 15, 18, 21, 24, 30]


def add_case(case_id, tag, description, lines):
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
            "_body": lines,
        }
    )


def build_stress_scale():
    """Roughly 600 commands: seven lists, 420 items, interleaved queries."""
    rng = random.Random(2026)
    lines = []
    for list_id in range(1, 8):
        lines.append("LIST_ADD %d trip%d 70" % (list_id, list_id))
    added = []
    checked = {}
    for step in range(1, 421):
        list_id = 1 + (step % 7)
        item_id = 1000 + step
        zone = ZONES[rng.randrange(len(ZONES))]
        qty = 1 + rng.randrange(0, 9)
        price = 25 * rng.randrange(0, 400)
        priority = rng.randrange(0, 10)
        category = CATEGORIES[rng.randrange(len(CATEGORIES))]
        lines.append(
            "ITEM_ADD %d %d item%d %s %d %d %d %d"
            % (item_id, list_id, step, category, qty, price, zone, priority)
        )
        added.append(item_id)
        if step % 9 == 0:
            lines.append("TOTAL %d" % list_id)
        if step % 23 == 0:
            lines.append("ROUTE %d" % list_id)
        if step % 31 == 0:
            lines.append("TOP %d 5" % list_id)
        if step % 37 == 0:
            lines.append("STATS %d" % list_id)
        if step % 13 == 0:
            victim = added[rng.randrange(len(added))]
            if victim not in checked:
                lines.append("CHECK %d" % victim)
                checked[victim] = 1
    for list_id in range(1, 8):
        lines.append("TOTAL %d" % list_id)
        lines.append("ROUTE %d" % list_id)
        lines.append("TOP %d 3" % list_id)
        lines.append("STATS %d" % list_id)
        lines.append("FILTER %d %s" % (list_id, CATEGORIES[list_id % len(CATEGORIES)]))
    lines.append("QUIT")
    return lines


def build_stress_churn():
    """Interleaved add/update/remove/check/undo/query churn over four lists."""
    rng = random.Random(2026)
    lines = []
    for list_id in range(1, 5):
        lines.append("LIST_ADD %d churn%d 60" % (list_id, list_id))
    active = []
    serial = 0
    for step in range(360):
        roll = rng.randrange(100)
        if roll < 46 or not active:
            list_id = 1 + rng.randrange(4)
            serial += 1
            item_id = 5000 + serial
            qty = 1 + rng.randrange(0, 9)
            price = 40 * rng.randrange(0, 250)
            priority = rng.randrange(0, 10)
            category = CATEGORIES[rng.randrange(len(CATEGORIES))]
            zone = ZONES[rng.randrange(len(ZONES))]
            lines.append(
                "ITEM_ADD %d %d c%d %s %d %d %d %d"
                % (item_id, list_id, serial, category, qty, price, zone, priority)
            )
            active.append((item_id, list_id))
        elif roll < 61:
            item_id, list_id = active[rng.randrange(len(active))]
            lines.append(
                "ITEM_UPDATE %d %d %d %d"
                % (item_id, 1 + rng.randrange(0, 9), 40 * rng.randrange(0, 250), rng.randrange(0, 10))
            )
        elif roll < 71:
            pos = rng.randrange(len(active))
            item_id, list_id = active.pop(pos)
            lines.append("ITEM_REMOVE %d" % item_id)
        elif roll < 81:
            item_id, list_id = active[rng.randrange(len(active))]
            lines.append("CHECK %d" % item_id)
        elif roll < 89:
            lines.append("UNDO")
        elif roll < 93:
            lines.append("TOTAL %d" % (1 + rng.randrange(4)))
        elif roll < 96:
            lines.append("TOP %d 4" % (1 + rng.randrange(4)))
        elif roll < 99:
            category = CATEGORIES[rng.randrange(len(CATEGORIES))]
            lines.append("FILTER %d %s" % (1 + rng.randrange(4), category))
        else:
            lines.append("ROUTE %d" % (1 + rng.randrange(4)))
    lines.append("QUIT")
    return lines


# --- CASE DEFINITIONS ---

add_case(
    "01_smoke_basic",
    "smoke",
    "Create one list, add three items and read aggregate totals.",
    [
        "LIST_ADD 1 weekly 6",
        "ITEM_ADD 101 1 milk dairy 2 350 3 5",
        "ITEM_ADD 102 1 bread bakery 1 220 1 3",
        "ITEM_ADD 103 1 soap household 3 480 5 2",
        "TOTAL 1",
        "STATS 1",
        "QUIT",
    ],
)

add_case(
    "02_smoke_workflow",
    "smoke",
    "Full trip: route, ranking, check, reroute, receipt and undo.",
    [
        "LIST_ADD 7 trip 10",
        "ITEM_ADD 201 7 apples produce 4 125 2 4",
        "ITEM_ADD 202 7 pasta pantry 2 190 4 6",
        "ITEM_ADD 203 7 water drinks 6 90 1 8",
        "ROUTE 7",
        "TOP 7 2",
        "CHECK 203",
        "ROUTE 7",
        "TOTAL 7",
        "FILTER 7 drinks",
        "UNDO",
        "FILTER 7 drinks",
        "QUIT",
    ],
)

add_case(
    "03_func_crud_lists",
    "functional",
    "Two independent lists, duplicate list and duplicate item guards.",
    [
        "LIST_ADD 1 alpha 3",
        "LIST_ADD 2 beta 4",
        "LIST_ADD 1 alpha_two 5",
        "ITEM_ADD 11 1 milk dairy 2 300 4 5",
        "ITEM_ADD 12 2 rice pantry 5 150 0 1",
        "ITEM_ADD 11 1 milk2 dairy 1 300 4 5",
        "TOTAL 2",
        "TOTAL 1",
        "STATS 2",
        "ITEM_ADD 13 2 tea drinks 2 500 3 2",
        "TOTAL 2",
        "QUIT",
    ],
)

add_case(
    "04_func_item_lifecycle",
    "functional",
    "Add, update, check, remove and rewind each transition.",
    [
        "LIST_ADD 1 life 5",
        "ITEM_ADD 20 1 pen office 3 120 2 2",
        "ITEM_UPDATE 20 7 130 5",
        "TOTAL 1",
        "CHECK 20",
        "CHECK 20",
        "UNDO",
        "STATS 1",
        "ITEM_REMOVE 20",
        "STATS 1",
        "UNDO",
        "STATS 1",
        "UNDO",
        "STATS 1",
        "QUIT",
    ],
)

add_case(
    "05_func_total_discount",
    "functional",
    "Bulk discount only for lines of five or more units.",
    [
        "LIST_ADD 1 bill 8",
        "ITEM_ADD 1 1 a1 c1 4 250 0 1",
        "ITEM_ADD 2 1 a2 c2 5 250 1 1",
        "ITEM_ADD 3 1 a3 c1 10 99 2 1",
        "ITEM_ADD 4 1 a4 c3 1 0 3 0",
        "TOTAL 1",
        "ITEM_UPDATE 2 4 250 1",
        "TOTAL 1",
        "ITEM_UPDATE 2 5 250 1",
        "TOTAL 1",
        "QUIT",
    ],
)

add_case(
    "06_func_route_order",
    "functional",
    "Route ties resolved by zone, then priority, then ascending id.",
    [
        "LIST_ADD 1 route 10",
        "ITEM_ADD 1 1 z9 c 1 100 9 1",
        "ITEM_ADD 2 1 z3b c 1 100 3 1",
        "ITEM_ADD 3 1 z3a c 1 100 3 5",
        "ITEM_ADD 4 1 z0 c 1 100 0 2",
        "ITEM_ADD 5 1 z5 c 1 100 5 7",
        "CHECK 5",
        "ROUTE 1",
        "UNDO",
        "ROUTE 1",
        "QUIT",
    ],
)

add_case(
    "07_func_top_ranking",
    "functional",
    "Top-K ordering by cost, then priority, then id.",
    [
        "LIST_ADD 1 top 10",
        "ITEM_ADD 1 1 x1 food 2 500 1 3",
        "ITEM_ADD 2 1 x2 food 4 250 1 3",
        "ITEM_ADD 3 1 x3 food 1 1000 1 9",
        "ITEM_ADD 4 1 x4 food 3 100 2 0",
        "ITEM_ADD 5 1 x5 food 5 500 3 1",
        "TOP 1 3",
        "TOP 1 10",
        "CHECK 5",
        "TOP 1 2",
        "QUIT",
    ],
)

add_case(
    "08_func_stats_median",
    "functional",
    "Median, floor average and distinct category counts.",
    [
        "LIST_ADD 1 st 10",
        "ITEM_ADD 1 1 a c1 1 101 0 1",
        "ITEM_ADD 2 1 b c2 1 203 0 1",
        "ITEM_ADD 3 1 c c1 1 307 0 1",
        "ITEM_ADD 4 1 d c3 1 409 0 1",
        "STATS 1",
        "CHECK 2",
        "STATS 1",
        "ITEM_ADD 5 1 e c2 1 1000 0 1",
        "STATS 1",
        "QUIT",
    ],
)

add_case(
    "09_func_filter_scan",
    "functional",
    "Category filters, wildcard matching and checked-item exclusion.",
    [
        "LIST_ADD 1 f 10",
        "ITEM_ADD 1 1 a dairy 1 100 0 1",
        "ITEM_ADD 2 1 b dairy 1 100 0 1",
        "ITEM_ADD 3 1 c bakery 1 100 0 1",
        "CHECK 2",
        "FILTER 1 dairy",
        "FILTER 1 *",
        "FILTER 1 meat",
        "FILTER 1 Dairy",
        "FILTER 1 bad*",
        "QUIT",
    ],
)

add_case(
    "10_func_undo_chain",
    "functional",
    "Five stacked mutations unwound one at a time down to empty history.",
    [
        "LIST_ADD 1 u 5",
        "ITEM_ADD 1 1 a c 2 100 1 1",
        "ITEM_ADD 2 1 b c 3 200 2 2",
        "ITEM_ADD 3 1 c c 4 300 3 3",
        "UNDO",
        "TOTAL 1",
        "UNDO",
        "STATS 1",
        "UNDO",
        "STATS 1",
        "UNDO",
        "TOTAL 1",
        "UNDO",
        "QUIT",
    ],
)

add_case(
    "11_edge_empty",
    "boundary",
    "Whitespace-only stdin must terminate silently at EOF.",
    ["", "   ", "\t", ""],
)


add_case(
    "12_edge_thresholds",
    "boundary",
    "Exact inclusive limits and one-past-the-limit rejections.",
    [
        "LIST_ADD 1 t 2",
        "ITEM_ADD 1 1 a c 1 0 0 0",
        "ITEM_ADD 2 1 b c 999 100000000 999 9",
        "ITEM_ADD 3 1 c c 1 0 1000 0",
        "ITEM_ADD 4 1 d c 1000 0 0 0",
        "ITEM_ADD 5 1 e c 1 100000001 0 0",
        "TOTAL 1",
        "TOP 1 2",
        "STATS 1",
        "ROUTE 1",
        "UNDO",
        "CHECK 2",
        "QUIT",
    ],
)

add_case(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Zero prices, leading zeros, negative tokens and oversized ids.",
    [
        "LIST_ADD 0 zero 3",
        "LIST_ADD 1 zero_list 3",
        "ITEM_ADD 001 1 lead c 01 000 0 0",
        "ITEM_ADD -5 1 neg c 1 100 0 0",
        "ITEM_ADD 6 1 neg c -1 100 0 0",
        "ITEM_ADD 7 1 neg c 1 -100 0 0",
        "ITEM_ADD 8 1 neg c 1 100 -3 0",
        "ITEM_ADD 9 1 neg c 1 100 0 -1",
        "ITEM_ADD 999999999999 1 big c 1 100 0 0",
        "LIST_ADD 2 bad@name 3",
        "TOTAL 1",
        "STATS 1",
        "FILTER 1 c",
        "QUIT",
    ],
)

add_case(
    "14_edge_single_and_ties",
    "boundary",
    "Single-slot capacity, single stop route and a fully tied pair.",
    [
        "LIST_ADD 1 one 1",
        "ITEM_ADD 1 1 solo misc 1 500 7 0",
        "TOTAL 1",
        "ROUTE 1",
        "TOP 1 1",
        "STATS 1",
        "FILTER 1 misc",
        "ITEM_ADD 2 1 twin misc 1 500 0 0",
        "CHECK 1",
        "ROUTE 1",
        "TOP 1 1",
        "QUIT",
    ],
)

add_case(
    "15_cf_early_exits",
    "control_flow",
    "Guard clauses return before later validation and state changes.",
    [
        "LIST_ADD 1 cf 5",
        "ITEM_ADD 1 1 a c 1 100 1 1",
        "LIST_ADD 1 cf2 5",
        "LIST_ADD bad 1 1",
        "LIST_ADD 2 bad@name 5",
        "LIST_ADD 2 okname 0",
        "LIST_ADD 2 okname 1001",
        "LIST_ADD 2 okname 5",
        "ITEM_ADD 2 99 x c 1 100 0 0",
        "ITEM_ADD 2 1 x bad@c 1 100 0 0",
        "ITEM_ADD 2 1 x c 0 100 0 0",
        "ITEM_ADD 2 1 x c 1 100 1000 0",
        "ITEM_ADD 2 1 x c 1 100 0 10",
        "ITEM_ADD 2 1 x c 1 100 0 0",
        "CHECK 77",
        "ITEM_REMOVE 77",
        "ITEM_UPDATE 77 1 100 0",
        "UNDO",
        "TOTAL 1",
        "QUIT",
    ],
)

add_case(
    "16_cf_loop_continue_break",
    "control_flow",
    "Empty scans, repeated checks and a QUIT that stops the stream.",
    [
        "LIST_ADD 1 lf 6",
        "ITEM_ADD 1 1 a c1 1 100 1 1",
        "ITEM_ADD 2 1 b c2 2 200 2 2",
        "ITEM_ADD 3 1 c c1 3 300 3 3",
        "FILTER 1 nope",
        "FILTER 1 c1",
        "CHECK 1",
        "FILTER 1 c1",
        "TOTAL 1",
        "UNDO",
        "UNDO",
        "STATS 1",
        "ITEM_ADD 4 1 d c3 4 400 4 4",
        "QUIT",
        "ITEM_ADD 5 1 e c4 5 500 5 5",
    ],
)

add_case(
    "17_err_syntax_args",
    "error_handling",
    "Arities, unknown verbs, lowercase verbs and non-numeric arguments.",
    [
        "LIST_ADD",
        "LIST_ADD 1",
        "LIST_ADD 1 name",
        "LIST_ADD 1 name 5 extra",
        "LIST_ADD x name 5",
        "LIST_ADD 1 name five",
        "FLUSH",
        "list_add 1 name 5",
        "ITEM_ADD 1 1 a c 1 100 1 1 1",
        "ITEM_UPDATE 1 1 100",
        "ITEM_UPDATE 1 a 100 1",
        "CHECK",
        "CHECK 1 2",
        "UNDO 1",
        "ROUTE",
        "TOP 1",
        "STATS",
        "FILTER 1",
        "LIST_ADD 1 ok 5",
        "QUIT",
    ],
)

add_case(
    "18_err_domain_recovery",
    "error_handling",
    "Missing list, capacity, repeat check and undo recovery interleaved.",
    [
        "ITEM_ADD 1 1 a c 1 100 0 0",
        "LIST_ADD 1 small 2",
        "ITEM_ADD 1 1 a c 1 100 0 0",
        "ITEM_ADD 2 1 b c 1 100 0 0",
        "ITEM_ADD 3 1 c c 1 100 0 0",
        "CHECK 1",
        "CHECK 1",
        "ITEM_REMOVE 2",
        "ITEM_ADD 3 1 c c 1 100 0 0",
        "UNDO",
        "TOTAL 1",
        "UNDO",
        "TOTAL 1",
        "UNDO",
        "TOTAL 1",
        "UNDO",
        "TOTAL 1",
        "ITEM_REMOVE 1",
        "UNDO",
        "ROUTE 1",
        "QUIT",
    ],
)

add_case(
    "19_stress_scale",
    "stress",
    "Seven lists, 420 items and about 600 interleaved commands.",
    build_stress_scale(),
)

add_case(
    "20_stress_adversarial_churn",
    "stress",
    "Churn of add/update/remove/check/undo mixed with every query.",
    build_stress_churn(),
)

add_case(
    "21_func_cross_state",
    "functional",
    "Per-list isolation across three lists with repeated totals.",
    [
        "LIST_ADD 1 one 5",
        "LIST_ADD 2 two 5",
        "LIST_ADD 3 three 5",
        "ITEM_ADD 1 1 a c 2 100 1 1",
        "ITEM_ADD 2 2 b c 3 200 2 2",
        "ITEM_ADD 3 3 c c 4 300 3 3",
        "TOTAL 1",
        "TOTAL 2",
        "TOTAL 3",
        "CHECK 2",
        "TOTAL 2",
        "ROUTE 3",
        "STATS 3",
        "FILTER 2 c",
        "FILTER 2 *",
        "TOP 3 5",
        "QUIT",
    ],
)

add_case(
    "22_edge_capacity_full",
    "boundary",
    "Capacity boundary, removal and refill with a duplicate id guard.",
    [
        "LIST_ADD 1 cap 2",
        "ITEM_ADD 1 1 a c 1 100 0 1",
        "ITEM_ADD 2 1 b c 1 100 1 1",
        "ITEM_ADD 3 1 c c 1 100 2 1",
        "ITEM_REMOVE 1",
        "ITEM_ADD 3 1 c c 1 100 2 1",
        "ITEM_ADD 4 1 d c 1 100 3 1",
        "TOTAL 1",
        "STATS 1",
        "UNDO",
        "TOTAL 1",
        "UNDO",
        "TOTAL 1",
        "QUIT",
    ],
)

add_case(
    "23_cf_mixed_guards",
    "control_flow",
    "Alternating valid and invalid lines with compound filter guards.",
    [
        "LIST_ADD 1 mix 4",
        "ITEM_ADD 1 1 a c1 3 100 2 1",
        "ITEM_ADD 2 1 b c2 5 200 4 2",
        "ITEM_ADD 3 1 c c1 1 300 6 3",
        "ITEM_ADD 4 1 d c1 7 50 8 0",
        "ITEM_ADD 5 1 e c1 1 50 8 0",
        "CHECK 3",
        "FILTER 1 c1",
        "ROUTE 1",
        "TOTAL 1",
        "TOP 1 2",
        "ITEM_UPDATE 3 2 300 9",
        "FILTER 1 c1",
        "STATS 1",
        "UNDO",
        "UNDO",
        "TOTAL 1",
        "FILTER 1 *",
        "QUIT",
    ],
)


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for spec in CASES:
        body = spec["_body"]
        text = "\n".join(body) + "\n" if body else "\n"
        (ROOT / spec["in_file"]).write_text(text)
        entry = dict(spec)
        del entry["_body"]
        manifest_cases.append(entry)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p488_shopping_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
