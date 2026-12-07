"""Integer statistical rollups and canonical output rendering."""


def render_route(prefix, route):
    """Render one route in the stable key order used by every language."""
    return (
        f"{prefix} id={route.rid} from={route.src} to={route.dst} "
        f"mode={route.mode} minutes={route.minutes} km={route.km} "
        f"cost={route.cost} safety={route.safety}"
    )


def _median(values):
    ordered = sorted(values)
    count = len(ordered)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def _p90(values):
    ordered = sorted(values)
    count = len(ordered)
    if count == 0:
        return 0
    rank = (9 * count + 9) // 10 - 1
    rank = max(0, min(rank, count - 1))
    return ordered[rank]


def render_stats(routes):
    """Build the shared aggregate line; all divisions are non-negative."""
    minutes = [route.minutes for route in routes]
    count = len(routes)
    total_minutes = sum(minutes)
    total_km = sum(route.km for route in routes)
    total_cost = sum(route.cost for route in routes)
    mean = total_minutes // count if count else 0
    return (
        f"STATS count={count} total_minutes={total_minutes} total_km={total_km} "
        f"total_cost={total_cost} mean_minutes={mean} "
        f"median_minutes={_median(minutes)} p90_minutes={_p90(minutes)} "
        f"min_minutes={min(minutes) if minutes else 0} "
        f"max_minutes={max(minutes) if minutes else 0}"
    )


def render_plan(src, dst, legs):
    """Render a successful plan with its legs and itinerary statistics."""
    total_minutes = sum(route.minutes for route in legs)
    total_km = sum(route.km for route in legs)
    total_cost = sum(route.cost for route in legs)
    lines = [
        f"OK PLAN from={src} to={dst} minutes={total_minutes} km={total_km} "
        f"cost={total_cost} hops={len(legs)}"
    ]
    for index, route in enumerate(legs, 1):
        lines.append(
            f"LEG {index} id={route.rid} from={route.src} to={route.dst} "
            f"mode={route.mode} minutes={route.minutes} km={route.km} "
            f"cost={route.cost} safety={route.safety}"
        )
    lines.append(render_stats(legs))
    return lines
