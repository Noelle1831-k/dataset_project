"""Integer production projections and aggregate colony statistics."""

import store


def compute_rates(state):
    """Compute nominal per-tick output and operating costs."""
    config = store.planet_config(state.planet)
    rates = {"metal": 0, "energy": 0, "food": 0, "science": 0,
             "energy_cost": 0, "food_cost": 0}
    for item in state.structures:
        level = item["level"]
        if item["type"] == 1:
            rates["metal"] += (3 + config["mine_bonus"]) * level
            rates["energy_cost"] += level
        elif item["type"] == 2:
            rates["energy"] += (4 + config["solar_bonus"]) * level
        elif item["type"] == 3:
            rates["food"] += (3 + config["farm_bonus"]) * level
            rates["energy_cost"] += level
        elif item["type"] == 4:
            rates["science"] += 2 * level
            rates["energy_cost"] += 2 * level
            rates["food_cost"] += level
    return rates


def compute_stats(state):
    count = len(state.structures)
    levels = sorted(item["level"] for item in state.structures)
    total_level = sum(levels)
    capacity = store.total_capacity(state)
    mean = total_level // count if count else 0
    median = levels[(count - 1) // 2] if count else 0
    counts = [0, 0, 0, 0, 0]
    for item in state.structures:
        counts[item["type"]] += 1
    best_type = -1
    best_count = 0
    for type_id in store.TYPE_ORDER:
        if counts[type_id] > best_count:
            best_count = counts[type_id]
            best_type = type_id
    dominant = "NONE" if best_type < 0 else store.type_name(best_type)
    score = sum(item["level"] * 1000 + (50, 40, 30, 20, 10)[item["type"]]
                for item in state.structures)
    return {"count": count, "levels": total_level, "capacity": capacity,
            "mean": mean, "median": median, "dominant": dominant,
            "score": score}
