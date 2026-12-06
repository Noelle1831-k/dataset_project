"""Generate deterministic semantic-preservation cases and their manifest."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(2026)
KINDS = ["plant", "animal", "fungus", "bird"]
HABITATS = ["forest", "meadow", "wetland", "mountain", "coast"]
FIELDS = ["kind", "habitat", "rarity", "count"]
SPECS = []


def put(name, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / (name + ".in")).write_text(text, encoding="utf-8")
    SPECS.append({
        "id": name, "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": description,
    })


def add(kind, habitat, rarity, count, name):
    return "ADD {} {} {} {} {}".format(kind, habitat, rarity, count, name)


put("01_smoke_basic", "smoke", "Create two observations and inspect list/statistics.", [
    add("plant", "forest", 30, 2, "fern"),
    add("bird", "wetland", 8, 1, "heron"),
    "LIST ALL ALL",
    "STATS ALL",
    "QUIT",
])
put("02_smoke_workflow", "smoke", "CRUD followed by ranking and two inverse actions.", [
    add("animal", "meadow", 55, 3, "fox"),
    add("fungus", "forest", 72, 2, "morel"),
    "UPDATE 1 count 7",
    "LIST ALL ALL",
    "RANK 2 ALL",
    "UNDO",
    "UNDO",
    "STATS ALL",
    "DEL 1",
    "UNDO",
    "STATS forest",
    "QUIT",
])
put("03_func_crud_order", "functional", "Automatic IDs, ordered deletion, and restoration.", [
    add("plant", "forest", 40, 2, "fern"),
    add("animal", "meadow", 65, 1, "fox"),
    add("bird", "wetland", 20, 4, "heron"),
    add("fungus", "mountain", 88, 1, "chanterelle"),
    "LIST ALL ALL",
    "UPDATE 2 rarity 70",
    "UPDATE 3 count 9",
    "DEL 4",
    "LIST ALL ALL",
    "UNDO",
    "LIST ALL ALL",
])
put("04_func_list_filters", "functional", "Enum, habitat, and minimum-rarity filtering.", [
    add("plant", "forest", 10, 1, "moss"),
    add("animal", "meadow", 80, 2, "fox"),
    add("bird", "wetland", 45, 3, "heron"),
    add("fungus", "forest", 70, 2, "morel"),
    add("plant", "mountain", 99, 1, "edelweiss"),
    add("animal", "coast", 5, 7, "crab"),
    add("bird", "meadow", 60, 5, "lark"),
    add("fungus", "wetland", 30, 4, "reed"),
    "LIST ALL ALL",
    "LIST plant ALL 0",
    "LIST ALL forest 0",
    "LIST ALL ALL 70",
    "LIST animal ALL 50",
    "LIST bird meadow",
    "LIST ALL ALL 100",
])
put("05_func_update_fields", "functional", "Every mutable field and cross-field invariants.", [
    add("plant", "forest", 20, 2, "fern"),
    add("animal", "meadow", 50, 1, "fox"),
    "UPDATE 1 kind animal",
    "UPDATE 1 habitat wetland",
    "UPDATE 1 rarity 21",
    "UPDATE 1 count 3",
    "UPDATE 1 name bracken",
    "UPDATE 2 kind bird",
    "UPDATE 2 habitat coast",
    "UPDATE 2 rarity 99",
    "UPDATE 2 count 8",
    "UPDATE 2 name gull",
    "LIST ALL ALL",
    "STATS ALL",
    "RANK 5 wetland",
])
put("06_func_rank_topk", "functional", "Top-K truncation, score ordering, and habitat filter.", [
    add("plant", "forest", 12, 9, "moss"),
    add("animal", "forest", 91, 1, "badger"),
    add("bird", "meadow", 44, 12, "lark"),
    add("fungus", "forest", 76, 4, "morel"),
    add("animal", "coast", 63, 2, "otter"),
    add("plant", "wetland", 88, 7, "cattail"),
    "RANK 1 ALL",
    "RANK 2 forest",
    "RANK 100 ALL",
    "LIST forest ALL",
])
put("07_func_rank_tiebreak", "functional", "Equal scores resolved by name then numeric ID.", [
    add("animal", "forest", 10, 5, "beta"),
    add("bird", "forest", 9, 105, "alpha"),
    add("plant", "forest", 8, 205, "alpha"),
    add("fungus", "forest", 7, 305, "gamma"),
    add("animal", "forest", 10, 5, "Alpha"),
    "RANK 10 forest",
    "RANK 3 ALL",
    "STATS forest",
])
put("08_func_stats_median", "functional", "Even/odd integer medians, unique names, and empty stats.", [
    add("plant", "forest", 10, 2, "a"),
    add("plant", "forest", 20, 3, "b"),
    add("plant", "forest", 30, 4, "a"),
    add("plant", "forest", 41, 5, "c"),
    add("bird", "meadow", 11, 1, "d"),
    add("bird", "meadow", 13, 2, "e"),
    add("bird", "meadow", 19, 3, "d"),
    "STATS forest",
    "STATS meadow",
    "STATS ALL",
    "STATS coast",
])
put("09_func_undo_chain", "functional", "LIFO replay of add, update, and delete actions.", [
    add("bird", "coast", 45, 2, "gull"),
    add("animal", "mountain", 77, 1, "ibex"),
    add("plant", "wetland", 32, 4, "reed"),
    "UPDATE 1 count 6",
    "DEL 2",
    "UNDO",
    "UNDO",
    "UNDO",
    "LIST ALL ALL",
    "STATS ALL",
    "UNDO",
    "UNDO",
    "LIST ALL ALL",
])
put("10_func_cross_state", "functional", "Ranking/stats after mixed transitions and rollback.", [
    add("animal", "forest", 52, 2, "deer"),
    add("plant", "forest", 77, 1, "orchid"),
    add("bird", "coast", 31, 8, "gull"),
    add("fungus", "wetland", 64, 3, "reed"),
    add("animal", "mountain", 90, 2, "ibex"),
    "RANK 5 ALL",
    "UPDATE 1 rarity 93",
    "UPDATE 4 habitat forest",
    "DEL 5",
    "STATS ALL",
    "UNDO",
    "DEL 2",
    "UNDO",
    "UNDO",
    "LIST ALL ALL",
    "RANK 2 forest",
    "STATS forest",
])
put("11_edge_empty", "boundary", "Whitespace-only stdin reaches EOF with no output.", [
    "   ", "\t", "", "  \t  ",
])
put("12_edge_thresholds", "boundary", "Exact 1/100 rarity, 1/999 count, and filter boundaries.", [
    add("plant", "coast", 1, 1, "a"),
    add("bird", "coast", 100, 999, "z"),
    add("animal", "forest", 99, 1, "b"),
    add("fungus", "meadow", 50, 500, "c"),
    "LIST ALL ALL 100",
    "LIST ALL ALL 1",
    "LIST ALL ALL 0",
    "RANK 1 ALL",
    "RANK 2 ALL",
    "UPDATE 3 rarity 50",
    "UPDATE 4 rarity 51",
    "STATS ALL",
])
put("13_edge_zero_neg_extremes", "boundary", "Zero, negative, malformed, and maximum domain values.", [
    add("plant", "forest", 0, 1, "zero"),
    add("plant", "forest", -5, 1, "neg"),
    add("plant", "forest", 1, 0, "zero"),
    add("plant", "forest", 1, -2, "neg"),
    add("plant", "forest", 1, 1000, "big"),
    add("plant", "forest", "abc", 1, "bad"),
    add("plant", "forest", 1, "xyz", "bad"),
    "UPDATE -1 rarity 5",
    "DEL 0",
    "RANK 0 ALL",
    "LIST ALL ALL -1",
    add("plant", "coast", 1, 1, "tiny"),
    add("animal", "coast", 100, 999, "huge"),
    "RANK 10 ALL",
    "STATS coast",
])
put("14_edge_single_and_ties", "boundary", "Single-record state and identical ranking keys.", [
    add("fungus", "mountain", 66, 1, "morel"),
    "LIST ALL ALL",
    "RANK 5 ALL",
    "STATS mountain",
    "UPDATE 1 count 999",
    "UPDATE 1 habitat forest",
    "STATS forest",
    "STATS ALL",
    add("plant", "forest", 10, 5, "beta"),
    add("bird", "forest", 9, 105, "alpha"),
    "RANK 10 ALL",
])
put("15_cf_early_exits", "control_flow", "Early guards, unknown command, empty undo, and QUIT.", [
    "",
    add("plant", "forest", 44, 2, "fern"),
    "BOGUS",
    "ADD animal forest 30",
    "UPDATE 99 rarity 3",
    "UNDO",
    "LIST ALL ALL 44",
    "RANK 1 ALL",
    "STATS coast",
    "QUIT",
])
put("16_cf_loop_continue_break", "control_flow", "Filter skips, empty pools, and short-circuit guards.", [
    add("plant", "forest", 12, 1, "moss"),
    add("plant", "forest", 91, 2, "fern"),
    add("plant", "mountain", 55, 3, "pine"),
    add("bird", "meadow", 18, 4, "lark"),
    add("bird", "meadow", 87, 5, "swift"),
    add("fungus", "wetland", 33, 6, "morel"),
    "LIST plant ALL 50",
    "LIST ALL meadow",
    "RANK 5 forest",
    "RANK 3 coast",
    "STATS ALL",
    add("animal", "coast", 75, 4, "gull"),
    "LIST ALL coast",
    "RANK 2 ALL",
    "STATS coast",
])
put("17_err_syntax_args", "error_handling", "Malformed arity and numeric syntax followed by recovery.", [
    "ADD plant forest 30 2",
    "ADD plant forest 30 2 fern extra",
    "UPDATE 1 rarity",
    "DEL",
    "LIST ALL",
    "RANK nine ALL",
    "RANK 2",
    "STATS",
    "UNDO now",
    "QUIT extra",
    add("animal", "meadow", 70, 3, "fox"),
    "UPDATE 1 count 7",
    "UNDO",
    "LIST ALL ALL",
    "QUIT",
])
put("18_err_domain_recovery", "error_handling", "Enum/range/field/ID errors with clean rollback.", [
    add("worm", "forest", 20, 1, "wiggle"),
    add("plant", "ocean", 20, 1, "kelp"),
    add("plant", "forest", 0, 1, "moss"),
    add("plant", "forest", 20, 0, "moss"),
    add("plant", "forest", 101, 1, "moss"),
    add("plant", "forest", 20, 1000, "moss"),
    add("plant", "forest", 20, 1, "bad$name"),
    "UPDATE 99 rarity 10",
    "UPDATE 1 color blue",
    "UPDATE 1 rarity 0",
    "UPDATE 1 rarity xx",
    "UPDATE 1 name bad$name",
    "DEL 42",
    "RANK 0 ALL",
    "RANK 10001 ALL",
    "RANK 2 ocean",
    "STATS desert",
    "LIST worm ALL",
    "LIST ALL ALL 101",
    "UNDO",
    "UDNO",
    add("animal", "meadow", 55, 2, "fox"),
    "UPDATE 1 count 4",
    "DEL 1",
    "UNDO",
    "UNDO",
    "UNDO",
    "LIST ALL ALL",
    "STATS ALL",
])

scale = []
active = []
for i in range(280):
    kind = KINDS[i % 4]
    habitat = HABITATS[i % 5]
    rarity = RNG.randint(1, 100)
    count = RNG.randint(1, 999)
    scale.append(add(kind, habitat, rarity, count, "leaf{:03d}".format(i)))
    active.append(i + 1)
for i in range(100):
    ident = active[(i * 17) % len(active)]
    field = FIELDS[i % 4]
    if field == "kind":
        value = KINDS[(i + 1) % 4]
    elif field == "habitat":
        value = HABITATS[(i + 2) % 5]
    elif field == "rarity":
        value = str(RNG.randint(1, 100))
    else:
        value = str(RNG.randint(1, 999))
    scale.append("UPDATE {} {} {}".format(ident, field, value))
for i in range(40):
    scale.append("RANK 10 {}".format("ALL" if i % 3 else HABITATS[i % 5]))
for i in range(30):
    scale.append("LIST {} {} 0".format(KINDS[i % 4], HABITATS[(i + 1) % 5]))
for i in range(20):
    scale.append("STATS {}".format("ALL" if i % 2 else HABITATS[i % 5]))
for i in range(80):
    scale.append("DEL " + str(active[i]))
for i in range(50):
    scale.append("UNDO")
put("19_stress_scale", "stress", "600 deterministic operations with large scans and top-K ranking.", scale)

churn = []
next_id = 1
active_ids = []
actions = []
for block in range(64):
    for side in range(2):
        kind = KINDS[(block + side) % 4]
        habitat = HABITATS[(block * 2 + side) % 5]
        churn.append(add(kind, habitat, RNG.randint(1, 100),
                         RNG.randint(1, 999), "c{:03d}_{}".format(block, side)))
        active_ids.append(next_id)
        active_ids.sort()
        actions.append(("ADD", next_id))
        next_id += 1
    ident = active_ids[(block * 3) % len(active_ids)]
    field = FIELDS[block % 4]
    if field == "kind":
        value = KINDS[(block + 3) % 4]
    elif field == "habitat":
        value = HABITATS[(block + 1) % 5]
    elif field == "rarity":
        value = str(RNG.randint(1, 100))
    else:
        value = str(RNG.randint(1, 999))
    churn.append("UPDATE {} {} {}".format(ident, field, value))
    actions.append(("UPDATE", ident))
    victim = active_ids[block % len(active_ids)]
    churn.append("DEL " + str(victim))
    active_ids.remove(victim)
    actions.append(("DEL", victim))
    churn.append("UNDO")
    undone = actions.pop()
    if undone[0] == "ADD":
        if undone[1] in active_ids:
            active_ids.remove(undone[1])
    elif undone[0] == "DEL":
        active_ids.append(undone[1])
        active_ids.sort()
    churn.append("RANK 8 ALL")
    churn.append("STATS ALL")
    churn.append("LIST plant ALL 20")
put("20_stress_adversarial_churn", "stress", "512 interleaved add/update/delete/undo/query operations.", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p477_nature_explorer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": SPECS,
}
(BASE / "manifest.json").write_text(
    json.dumps(manifest, indent=2, sort_keys=False) + "\n", encoding="utf-8")
print("generated {} cases".format(len(SPECS)))
