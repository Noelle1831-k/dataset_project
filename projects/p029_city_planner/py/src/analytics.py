"""Aggregate metrics, deterministic scoring and STATS formatting."""
from parser import TYPE_NAMES, UPKEEP, join_fields
from store import building_distance

ROAD_CODE = 4
SERVED_RANGE = 4


def type_label(code):
    if code < 0 or code >= len(TYPE_NAMES):
        return "NONE"
    return TYPE_NAMES[code]


def upkeep_of(item):
    """Per-tick maintenance for one building."""
    return UPKEEP[item["type"]] * item["level"]


def unit_outputs(item, served):
    """Return (population, jobs, park points, pollution) for one building."""
    level = item["level"]
    btype = item["type"]
    if btype == 0:
        return (8 * level if served else 2 * level, 0, 0, 0)
    if btype == 1:
        return (0, 5 * level if served else level, 0, 0)
    if btype == 2:
        return (0, 7 * level if served else 2 * level, 0, 3 * level)
    if btype == 3:
        return (0, 0, 4 * level if served else level, 0)
    return (0, 0, 0, 0)


def contribution(item, served):
    """Ranking value of a building, always a non-negative integer."""
    pop, jobs, park, pol = unit_outputs(item, served)
    btype = item["type"]
    if btype == 0:
        return pop * 3
    if btype == 1:
        return jobs * 4
    if btype == 2:
        return jobs * 4 - pol
    if btype == 3:
        return park * 5
    return 1


def clamp_percent(value):
    if value < 0:
        return 0
    if value > 100:
        return 100
    return value


def metrics(city, dist):
    """Fold every building into city-wide totals using integer arithmetic."""
    pop = 0
    jobs = 0
    park = 0
    pollution = 0
    upkeep = 0
    for item in city.buildings:
        distance = building_distance(city, dist, item)
        served = 1 if (distance >= 0 and distance <= SERVED_RANGE) else 0
        one_pop, one_jobs, one_park, one_pol = unit_outputs(item, served)
        pop = pop + one_pop
        jobs = jobs + one_jobs
        park = park + one_park
        pollution = pollution + one_pol
        upkeep = upkeep + upkeep_of(item)
    employed = pop if pop < jobs else jobs
    unemp = 0 if pop == 0 else (pop - employed) * 10000 // pop
    happy = clamp_percent(50 + park - pollution - unemp // 200)
    revenue = pop * city.tax // 1000
    return {"pop": pop, "jobs": jobs, "emp": employed, "happy": happy,
            "rev": revenue, "upk": upkeep, "park": park, "pol": pollution}


def city_score(pop, jobs, happy, budget):
    """Single scalar used by STATS and ranking tie-break narratives."""
    return pop * 3 + jobs * 2 + happy * 10 + budget // 10


def do_stats(city, dist):
    """Emit the one-line city summary."""
    from store import road_distances
    if dist is None:
        dist = road_distances(city)
    values = metrics(city, dist)
    counts = [0, 0, 0, 0, 0]
    for item in city.buildings:
        counts[item["type"]] = counts[item["type"]] + 1
    score = city_score(values["pop"], values["jobs"], values["happy"], city.budget)
    fields = ["STATS", "TICK", city.tick, "BLD", city.count(),
              "RES", counts[0], "COM", counts[1], "IND", counts[2],
              "PARK", counts[3], "ROAD", counts[4],
              "POP", values["pop"], "JOBS", values["jobs"], "HAP", values["happy"],
              "BUDGET", city.budget, "TAX", city.tax, "REV", city.total_rev,
              "UPK", city.total_upk, "SCORE", score]
    return join_fields(fields)
