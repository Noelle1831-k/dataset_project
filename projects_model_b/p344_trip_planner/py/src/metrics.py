"""Statistical rollups and canonical protocol output formatting."""
from registry import Registry


def render_route(route):
    """Render one filtered route line."""
    return (f"ROUTE id={route.route_id} from={route.origin} to={route.destination} "
            f"km={route.distance} min={route.duration} cost={route.cost} "
            f"mode={route.mode} xfers={route.transfers} score={route.score()}")


def render_plan(rank, route):
    """Render one ranked plan candidate."""
    return (f"PLAN {rank} id={route.route_id} score={route.score()} "
            f"min={route.duration} cost={route.cost} mode={route.mode}")


def median(values):
    """Return the lower-middle integer median."""
    if not values:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def build_report(registry):
    """Compute the deterministic one-line fleet report."""
    count = registry.count()
    if count == 0:
        return "REPORT count=0 avg_cost=0 avg_min=0 median_min=0 max_km=0 best=NONE"
    routes = registry.values()
    best = sorted(routes, key=lambda r: (-r.score(), r.route_id))[0]
    avg_cost = sum(r.cost for r in routes) // count
    avg_min = sum(r.duration for r in routes) // count
    med = median([r.duration for r in routes])
    max_km = registry.max_distance()
    return (f"REPORT count={count} avg_cost={avg_cost} avg_min={avg_min} "
            f"median_min={med} max_km={max_km} best={best.route_id}")
