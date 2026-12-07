"""Integer statistical rollups and canonical report renderers."""
from domain import BUILD_SPECS, building_score
from search import filter_buildings, rank_buildings

def compute_stats(registry):
    """Compute a dictionary of exact integer empire statistics."""
    count = registry.count()
    levels = sorted(item["level"] for item in registry.buildings.values())
    total_levels = sum(levels)
    mean_level = total_levels // count if count else 0
    if count == 0:
        median_level = 0
        p90_level = 0
    elif count % 2 == 1:
        median_level = levels[count // 2]
    else:
        median_level = (levels[count // 2 - 1] + levels[count // 2]) // 2
    if count:
        rank = (9 * count + 9) // 10
        p90_level = levels[max(0, rank - 1)]
    else:
        p90_level = 0
    construction = sum(building_score(item) for item in registry.buildings.values())
    score = registry.gold // 10 + registry.food // 20 + registry.army * 2 + construction
    power = registry.army + registry.barracks_count() * 20 + total_levels * 5
    return {"count": count, "levels": levels, "mean": mean_level,
            "median": median_level, "p90": p90_level,
            "high": sum(1 for level in levels if level >= 3),
            "score": score, "power": power, "construction": construction}

def render_state(registry):
    return ("STATE turn=%d gold=%d food=%d army=%d buildings=%d raids=%d "
            "wins=%d losses=%d alert=%d") % (
            registry.turn, registry.gold, registry.food, registry.army,
            registry.count(), registry.raids, registry.wins, registry.losses,
            registry.alerts)

def render_stats(registry):
    stats = compute_stats(registry)
    farms = registry.type_count("farm")
    mines = registry.type_count("mine")
    barracks = registry.barracks_count()
    return ("STATS score=%d buildings=%d farms=%d mines=%d barracks=%d power=%d "
            "mean_level=%d median_level=%d p90_level=%d high_level=%d raids=%d "
            "wins=%d losses=%d alert=%d") % (
            stats["score"], stats["count"], farms, mines, barracks, stats["power"],
            stats["mean"], stats["median"], stats["p90"], stats["high"],
            registry.raids, registry.wins, registry.losses, registry.alerts)

def render_filter(registry, kind=None, min_level=1):
    lines = []
    matches = filter_buildings(registry, kind, min_level)
    lines.append("FILTER count=%d" % len(matches))
    for item in matches:
        lines.append("ITEM id=%s type=%s level=%d score=%d" % (
            item["id"], item["type"], item["level"], building_score(item)))
    return lines

def render_rank(registry, top=3):
    items = rank_buildings(registry, top)
    if not items:
        return ["RANK none"]
    lines = []
    place = 1
    for item in items:
        lines.append("RANK rank=%d id=%s type=%s level=%d score=%d" % (
            place, item["id"], item["type"], item["level"], building_score(item)))
        place += 1
    return lines
