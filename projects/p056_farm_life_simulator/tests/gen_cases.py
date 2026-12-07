import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
WEATHERS = ("SUNNY", "CLOUDY", "RAIN", "STORM")
CROP_GROW = {"WHEAT": 3, "CARROT": 4, "CORN": 5}
CROP_COST = {"WHEAT": 2, "CARROT": 3, "CORN": 5}
CASES = []


def add(case_id, tag, lines, description, raw=None):
    CASES.append({
        "id": case_id, "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": description,
    })
    text = raw if raw is not None else "\n".join(lines) + "\n"
    (CASES_DIR / ("%s.in" % case_id)).write_text(text, encoding="utf-8")


def smoke_cases():
    add("01_smoke_basic", "smoke", [
        "INIT 100 20 SPRING", "STATE", "PLANT WHEAT 2", "STATE",
        "QUERY MARKET", "QUIT",
    ], "Initialization, state display and market listing.")
    add("02_smoke_workflow", "smoke", [
        "INIT 200 40 SUMMER", "PLANT CARROT 3", "BUY CHICKEN 2",
        "STEP 4", "QUERY CROPS", "HARVEST 1", "SELL CARROT 15",
        "STATE", "STATS", "QUIT",
    ], "End-to-end plant, livestock, harvest and sale workflow.")


def functional_cases():
    add("03_func_init_state", "functional", [
        "STATE", "STATS", "INIT 75 10 AUTUMN", "STATE", "QUERY CROPS",
        "QUERY INVENTORY", "INIT 0 0 WINTER", "STATE", "QUIT",
    ], "INIT reset semantics and pre-init guards.")
    add("04_func_plant_harvest", "functional", [
        "INIT 60 20 SPRING", "PLANT CORN 2", "PLANT WHEAT 1", "PLANT CARROT 1",
        "STEP 2", "HARVEST 1", "STEP 3", "HARVEST 1", "HARVEST 2",
        "HARVEST 3", "SELL CORN 16", "SELL WHEAT 4", "SELL CARROT 5",
        "QUERY INVENTORY", "QUIT",
    ], "All crop catalogs, maturity boundary and harvest yields.")
    add("05_func_step_seasons", "functional", [
        "INIT 200 200 WINTER", "PLANT CORN 1", "STEP 1", "STEP 15",
        "STEP 14", "STATE", "STEP 6", "STEP 6", "QUERY MARKET",
        "HARVEST 1", "QUIT",
    ], "Weather cycling and season advance at day 30.")
    add("06_func_animals_produce", "functional", [
        "INIT 300 200 SPRING", "BUY CHICKEN 3", "BUY COW 2", "BUY SHEEP 1",
        "STEP 1", "QUERY ANIMALS", "STEP 3", "QUERY INVENTORY",
        "SELL EGG 3", "SELL MILK 4", "SELL WOOL 1", "STATS", "QUIT",
    ], "Livestock maturity, production intervals and stock sales.")
    add("07_func_market", "functional", [
        "INIT 1000 200 SPRING", "PLANT WHEAT 5", "PLANT CARROT 5",
        "PLANT CORN 5", "STEP 5", "HARVEST 1", "HARVEST 2", "HARVEST 3",
        "QUERY INVENTORY", "QUERY MARKET", "SELL WHEAT 20", "STEP 30",
        "QUERY MARKET", "SELL CARROT 25", "QUIT",
    ], "Seasonal and weather market price changes.")
    add("08_func_undo_rollback", "functional", [
        "INIT 50 10 SPRING", "PLANT WHEAT 2", "UNDO", "STATE",
        "PLANT WHEAT 2", "STEP 2", "UNDO", "STATE", "BUY CHICKEN 1",
        "SELL WHEAT 1", "UNDO", "STATE", "UNDO", "STATE", "UNDO", "QUIT",
    ], "Nested undo snapshots and inverse state replay.")
    add("09_func_queries", "functional", [
        "INIT 400 100 SPRING", "PLANT WHEAT 1", "PLANT CARROT 2",
        "PLANT CORN 3", "BUY CHICKEN 2", "BUY COW 1", "STEP 4",
        "QUERY CROPS GROWING", "QUERY CROPS READY", "QUERY ANIMALS YOUNG",
        "QUERY ANIMALS PRODUCING", "QUERY INVENTORY", "QUERY MARKET",
        "STATS", "QUIT",
    ], "Filtered queries across every entity category.")
    add("10_func_stats_churn", "functional", [
        "INIT 500 100 AUTUMN", "PLANT WHEAT 2", "PLANT CARROT 1",
        "BUY COW 1", "STEP 2", "QUERY CROPS", "HARVEST 1",
        "STEP 3", "SELL MILK 4", "QUERY INVENTORY", "STATS",
        "UNDO", "STATE", "SELL WHEAT 8", "BUY SHEEP 2", "STEP 4",
        "QUERY ANIMALS", "STATS", "QUIT",
    ], "Cross-command state across harvest, animals and rollback.")


def boundary_cases():
    add("11_edge_empty", "boundary", [], "Empty and whitespace-only stdin exits zero.", raw=" \n\t\n\n   \n")
    add("12_edge_thresholds", "boundary", [
        "INIT 5 10 SPRING", "PLANT CORN 1", "STATE", "STEP 5",
        "HARVEST 1", "SELL CORN 8", "INIT 4 10 SPRING", "PLANT CORN 1",
        "PLANT WHEAT 1", "INIT 2 1 SPRING", "PLANT WHEAT 1",
        "PLANT WHEAT 1", "STEP 3", "HARVEST 1", "SELL WHEAT 4", "QUIT",
    ], "Exact cash, energy and growth threshold sweeps.")
    add("13_edge_zero_neg", "boundary", [
        "INIT -1 10 SPRING", "INIT 10 -1 SPRING", "INIT 10 10 SPRING",
        "PLANT WHEAT 0", "STEP 0", "STEP -3", "HARVEST -1", "BUY COW 0",
        "SELL WHEAT -5", "SELL WHEAT 1", "UNDO", "PLANT WHEAT 1",
        "SELL WHEAT 4", "STEP 3", "HARVEST 1", "SELL WHEAT 4", "QUIT",
    ], "Zero, negative and recovery after domain errors.")
    add("14_edge_single_ties", "boundary", [
        "INIT 100 20 SPRING", "PLANT WHEAT 1", "PLANT WHEAT 1",
        "PLANT CORN 2", "BUY CHICKEN 1", "BUY SHEEP 1", "STEP 5",
        "QUERY CROPS", "QUERY ANIMALS", "QUERY INVENTORY", "STATS", "QUIT",
    ], "Single entities and deterministic ranking ties.")


def control_cases():
    add("15_cf_early_exits", "control_flow", [
        "INIT 30 5 SPRING", "PLANT CORN 2", "STEP 2", "HARVEST 1",
        "BUY CHICKEN 1", "SELL EGG 1", "QUERY CROPS READY", "UNDO",
        "QUERY ANIMALS", "QUIT", "PLANT CORN 9", "STEP 40",
    ], "Guard clauses, early exits and ignored post-QUIT input.")
    add("16_cf_loop_continue_break", "control_flow", [
        "INIT 100 50 SUMMER", "PLANT WHEAT 1", "PLANT WHEAT 1",
        "PLANT WHEAT 1", "STEP 1", "STEP 1", "STEP 1", "HARVEST 1",
        "HARVEST 2", "HARVEST 3", "SELL WHEAT 12", "UNDO",
        "QUERY INVENTORY", "SELL WHEAT 12", "STEP 6", "QUERY CROPS",
        "STATS", "QUIT",
    ], "Loop-driven growth, harvest drains and undo continuation.")


def error_cases():
    add("17_err_syntax_args", "error_handling", [
        "QUERY", "PLANT", "PLANT WHEAT", "INIT 10 10 SPRING extra",
        "INIT abc 10 SPRING", "INIT 10 10 MONSOON", "INIT 50 10 SPRING",
        "PLANT ORANGE 1", "PLANT WHEAT x", "STEP 1.5", "HARVEST 1.0",
        "BUY DRAGON 2", "SELL GOLD 1", "QUERY SOIL",
        "QUERY CROPS EXTRA", "UNDO extra", "HARVEST", "QUIT",
    ], "Syntax, type, arity and unknown-name validation.")
    add("18_err_domain_recovery", "error_handling", [
        "INIT 10 2 SPRING", "PLANT CORN 1", "PLANT CORN 1",
        "PLANT CORN 1", "STEP 5", "HARVEST 1", "HARVEST 2",
        "HARVEST 99", "SELL WHEAT 1", "SELL CORN 17", "SELL CORN 16",
        "BUY COW 1", "BUY SHEEP 99", "UNDO", "QUERY INVENTORY",
        "STATS", "QUIT",
    ], "Cash, stock and missing-ID errors followed by recovery.")


def stress_planner(seed, count):
    rng = random.Random(seed)
    cash = 100000
    energy = 200
    day = 0
    season = 0
    next_crop = 1
    crops = []
    animals = []
    stock = {"EGG": 0, "MILK": 0, "WOOL": 0}
    lines = ["INIT 100000 200 SPRING"]
    next_animal = 1
    while len(lines) < count:
        choice = rng.randrange(100)
        if choice < 22 and len(crops) < 120:
            kind = ("WHEAT", "CARROT", "CORN")[rng.randrange(3)]
            qty = 1 + rng.randrange(3)
            lines.append("PLANT %s %d" % (kind, qty))
            cash -= CROP_COST[kind] * qty
            energy -= qty
            crops.append({"id": next_crop, "kind": kind, "age": 0, "qty": qty})
            next_crop += 1
        elif choice < 48:
            days = 1 + rng.randrange(3)
            lines.append("STEP %d" % days)
            for _ in range(days):
                day += 1
                energy = min(200, energy + 3)
                if day % 30 == 0:
                    season = (season + 1) % 4
                growth = 2 if WEATHERS[day % 4] == "RAIN" else 0
                if WEATHERS[day % 4] in ("SUNNY", "CLOUDY"):
                    growth = 1
                for crop in crops:
                    crop["age"] = min(CROP_GROW[crop["kind"]], crop["age"] + growth)
                for animal in animals:
                    animal["age"] += 1
                    interval = (2, 3, 4)[animal["kind"]]
                    product = ("EGG", "MILK", "WOOL")[animal["kind"]]
                    if animal["age"] >= (2, 3, 4)[animal["kind"]] and animal["age"] % interval == 0:
                        stock[product] += (1, 2, 1)[animal["kind"]] * animal["qty"]
        elif choice < 64:
            ready = [c for c in crops if c["age"] >= CROP_GROW[c["kind"]]]
            if ready:
                crop = ready[0]
                lines.append("HARVEST %d" % crop["id"])
                crops.remove(crop)
        elif choice < 72:
            animal = ("CHICKEN", "COW", "SHEEP")[rng.randrange(3)]
            qty = 1 + rng.randrange(2)
            lines.append("BUY %s %d" % (animal, qty))
            animals.append({"kind": ("CHICKEN", "COW", "SHEEP").index(animal),
                            "qty": qty, "age": 0, "id": next_animal})
            next_animal += 1
        elif choice < 84:
            good = ("WHEAT", "CARROT", "CORN", "EGG", "MILK", "WOOL")[rng.randrange(6)]
            qty = 1
            if good in stock and stock[good] >= qty:
                lines.append("SELL %s %d" % (good, qty))
                stock[good] -= qty
            else:
                lines.append("QUERY MARKET")
        elif choice < 89:
            lines.append("UNDO")
        elif choice < 96:
            lines.append("QUERY CROPS")
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return lines


def stress_cases():
    add("19_stress_scale", "stress", stress_planner(2026, 600),
        "600 deterministic commands at scale with valid state transitions.")
    add("20_stress_adversarial_churn", "stress", stress_planner(77, 300),
        "Interleaved add, grow, harvest, buy, sell, undo and query churn.")


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0", "task_id": "p056_farm_life_simulator",
        "default_timeout_ms": 2000, "float_tol": None, "cases": CASES,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
