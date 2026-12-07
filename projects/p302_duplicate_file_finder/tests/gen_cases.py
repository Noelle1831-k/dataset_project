"""Generate deterministic semantic-preservation cases for the duplicate finder."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
rng = random.Random(2026)
items = []


def add(cid, tag, description, lines, timeout=2000):
    text = "\n".join(lines)
    if not text.endswith("\n"):
        text += "\n"
    items.append((cid, tag, description, text, timeout))


add("01_smoke_basic", "smoke", "Add, range listing and statistics", [
    "ADD 1 alpha 100 h1 dirA",
    "ADD 2 beta 200 h2 dirB",
    "LIST 0 1000",
    "STATS",
    "QUIT",
])
add("02_smoke_workflow", "smoke", "Duplicate scan, delete and undo", [
    "ADD 1 photo 300 aa d1",
    "ADD 2 copy 300 aa d2",
    "DUPS content",
    "DELETE 2",
    "UNDO",
    "LIST 0 500",
    "QUIT",
])
add("03_func_add_update", "functional", "Insert and replace entity fields", [
    "ADD 10 first 5 hx d0",
    "ADD 11 second 12 hy d1",
    "UPDATE 10 revised 25 hz d2",
    "LIST 0 30",
    "STATS",
    "QUIT",
])
add("04_func_delete_list", "functional", "Deletion shrinks range and aggregate", [
    "ADD 5 a 7 aa root",
    "ADD 6 b 8 bb root",
    "ADD 7 c 9 cc root",
    "DELETE 6",
    "LIST 0 20",
    "STATS",
    "DELETE 99",
    "QUIT",
])
add("05_func_undo_chain", "functional", "Layered undo restores snapshots", [
    "ADD 1 a 10 h1 d1",
    "ADD 2 b 20 h1 d2",
    "UPDATE 2 b2 25 h2 d3",
    "DELETE 1",
    "UNDO",
    "UNDO",
    "LIST 0 40",
    "UNDO",
    "STATS",
    "QUIT",
])
add("06_func_list_filter_ties", "functional", "Inclusive filter and multi-key ordering", [
    "ADD 4 zeta 50 h4 a",
    "ADD 3 alpha 50 h3 b",
    "ADD 2 beta 10 h2 c",
    "ADD 1 gamma 50 h1 d",
    "LIST 10 50",
    "LIST 11 49",
    "LIST 50 50",
    "QUIT",
])
add("07_func_dups_content", "functional", "Content identity and reclaim ranking", [
    "ADD 1 a 100 same d1",
    "ADD 2 b 100 same d2",
    "ADD 3 c 100 other d3",
    "ADD 4 d 200 same d4",
    "ADD 5 e 100 same d5",
    "DUPS content",
    "STATS",
    "QUIT",
])
add("08_func_dups_name", "functional", "Name groups with unequal member sizes", [
    "ADD 1 report 10 h1 a",
    "ADD 2 report 50 h2 b",
    "ADD 3 report 20 h3 c",
    "ADD 4 notes 5 h4 d",
    "ADD 5 notes 9 h5 e",
    "ADD 6 lone 80 h6 f",
    "DUPS name",
    "STATS",
    "QUIT",
])
add("09_func_dups_size", "functional", "Size groups ignore names and hashes", [
    "ADD 1 one 64 a hh1",
    "ADD 2 two 64 b hh2",
    "ADD 3 three 64 c hh1",
    "ADD 4 four 65 d hh1",
    "ADD 5 five 20 e hh9",
    "ADD 6 six 20 f hh8",
    "DUPS size",
    "DUPS content",
    "QUIT",
])
add("10_func_cross_state", "functional", "Mutations and scans share one state", [
    "ADD 1 old 30 hh x",
    "ADD 2 old 30 hh y",
    "ADD 3 older 30 hh z",
    "UPDATE 2 new 60 hh y",
    "DELETE 3",
    "DUPS content",
    "LIST 0 100",
    "UNDO",
    "DUPS size",
    "STATS",
    "QUIT",
])
add("11_func_dups_tie_break", "functional", "Equal reclaim ordered by textual key", [
    "ADD 11 b-name 10 b1 q",
    "ADD 12 b-name 10 b2 q",
    "ADD 13 a-name 10 a1 q",
    "ADD 14 a-name 10 a2 q",
    "ADD 15 c-name 10 c1 q",
    "ADD 16 c-name 10 c2 q",
    "DUPS name",
    "STATS",
    "QUIT",
])
add("12_edge_empty", "boundary", "Blank and whitespace-only input", [
    "   ",
    "",
    "\t",
])
add("13_edge_thresholds", "boundary", "Exact size and range boundaries", [
    "ADD 1 zero 0 h0 d",
    "ADD 2 one 1 h1 d",
    "ADD 3 nine 9 h9 d",
    "ADD 4 ten 10 h10 d",
    "ADD 5 eleven 11 h11 d",
    "ADD 6 huge 1000000000 hmax d",
    "LIST 9 10",
    "LIST 10 11",
    "LIST 10 10",
    "LIST 0 0",
    "ADD 7 too-big 1000000001 hx d",
    "QUIT",
])
add("14_edge_zero_neg_extremes", "boundary", "Zero, negative and out-of-domain values", [
    "ADD 1 z 0 hz d",
    "ADD 2 z2 0 hz d",
    "ADD -1 neg 4 h d",
    "ADD 3 neg-size -4 h d",
    "ADD 0 zero-id 4 h d",
    "DUPS content",
    "LIST 0 0",
    "DELETE 2",
    "UNDO",
    "STATS",
    "QUIT",
])
add("15_edge_single_and_ties", "boundary", "Singleton inventory and equal-sized files", [
    "ADD 9 solo 42 hh home",
    "LIST 0 100",
    "DUPS content",
    "DUPS name",
    "DUPS size",
    "STATS",
    "ADD 3 second 42 hh home",
    "DUPS content",
    "STATS",
    "QUIT",
])
add("16_cf_early_exits", "control_flow", "QUIT stops before trailing commands", [
    "ADD 1 a 3 h d",
    "LIST 0 10",
    "QUIT",
    "ADD 2 ignored 9 x y",
    "STATS",
])
add("17_cf_loop_continue_break", "control_flow", "Invalid commands do not abort the scan loop", [
    "BOGUS",
    "ADD 1 a 10 hh d",
    "ADD bad b 9 hh d",
    "ADD 2 b 10 hh d",
    "LIST 0 9",
    "ADD 3 c 10 hh d",
    "LIST 0 10",
    "DUPS nope",
    "DUPS content",
    "STATS",
    "DELETE 99",
    "UNDO",
    "LIST 0 100",
    "QUIT",
])
add("18_err_syntax_args", "error_handling", "Malformed command arity and recovery", [
    "NOPE 1",
    "ADD 1 a 3 h",
    "ADD 1 a 3 h d extra",
    "UPDATE 1",
    "DELETE",
    "LIST 1",
    "DUPS",
    "STATS extra",
    "UNDO extra",
    "ADD 1 a 3 h d",
    "LIST 0 5",
    "QUIT",
])
add("19_err_domain_recovery", "error_handling", "Invalid scalars and identifiers then recovery", [
    "ADD x a 3 h d",
    "ADD 1 a x h d",
    "ADD 1 a -1 h d",
    "ADD 2 b 4 h d",
    "ADD 2 c 5 h d",
    "UPDATE 9 q 1 h d",
    "DELETE 0",
    "LIST 5 1",
    "LIST 0 10",
    "UNDO",
    "UNDO",
    "DUPS name",
    "STATS",
    "QUIT",
])
scale = []
live = []
next_id = 1
for step in range(700):
    choice = step % 10
    if choice in (0, 1, 2) and next_id <= 380:
        size = rng.randint(0, 500)
        h = "h%d" % rng.randint(1, 30)
        name = "n%d" % rng.randint(1, 20)
        scale.append("ADD %d %s %d %s d%d" % (next_id, name, size, h, next_id % 7))
        live.append(next_id)
        next_id += 1
    elif choice == 3 and live:
        ident = live[rng.randrange(len(live))]
        scale.append("UPDATE %d edit%d %d h%d d" % (ident, ident, rng.randint(0, 600), rng.randint(1, 40)))
    elif choice == 4 and live:
        ident = live.pop(rng.randrange(len(live)))
        scale.append("DELETE %d" % ident)
    elif choice == 5:
        low = rng.randint(0, 100)
        scale.append("LIST %d %d" % (low, low + rng.randint(50, 500)))
    elif choice == 6:
        scale.append("DUPS %s" % rng.choice(["content", "name", "size"]))
    elif choice == 7:
        scale.append("STATS")
    elif choice == 8:
        scale.append("UNDO")
    else:
        scale.append("ADD n%d n%d %d h%d d" % (next_id, next_id, rng.randint(0, 500), rng.randint(1, 30)))
        live.append(next_id)
        next_id += 1
scale.append("STATS")
scale.append("QUIT")
add("20_stress_scale", "stress", "Seven hundred mixed deterministic operations", scale, 3000)

churn = []
live = []
for ident in range(1, 81):
    churn.append("ADD %d f%d %d h%d d%d" % (ident, ident % 7, ident % 19, ident % 5, ident % 3))
    live.append(ident)
for step in range(520):
    choice = step % 12
    if choice in (0, 1) and live:
        ident = live[rng.randrange(len(live))]
        churn.append("UPDATE %d u%d %d h%d q" % (ident, step, rng.randint(0, 99), step % 11))
    elif choice == 2:
        ident = 81 + step
        churn.append("ADD %d new%d %d h%d x" % (ident, step, rng.randint(0, 99), step % 9))
        live.append(ident)
    elif choice == 3:
        churn.append("DELETE %d" % (rng.randint(1, 1000)))
    elif choice == 4:
        churn.append("UNDO")
    elif choice == 5:
        churn.append("DUPS %s" % rng.choice(["content", "size"]))
    elif choice == 6:
        churn.append("LIST %d %d" % (rng.randint(0, 50), rng.randint(50, 150)))
    elif choice == 7:
        churn.append("STATS")
    elif choice == 8 and live:
        ident = live[rng.randrange(len(live))]
        churn.append("DELETE %d" % ident)
    elif choice == 9:
        churn.append("UPDATE 9999 missing 1 h d")
    elif choice == 10:
        churn.append("ADD ? bad 1 h d")
    else:
        churn.append("DUPS name")
churn.append("LIST 0 100")
churn.append("QUIT")
add("21_stress_adversarial_churn", "stress", "Interleaved add, update, delete, undo and scans", churn, 3000)

os.makedirs(CASES, exist_ok=True)
manifest_cases = []
for cid, tag, description, text, timeout in items:
    with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write(text)
    manifest_cases.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })
manifest = {
    "schema_version": "2.0",
    "task_id": "p302_duplicate_file_finder",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
print("generated %d cases" % len(items))
