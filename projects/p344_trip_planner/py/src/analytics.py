"""Aggregate network statistics using exact integer arithmetic."""


def compute_stats(store):
    routes = store.sorted_routes()
    count = len(routes)
    if count == 0:
        return (0, 0, 0, 0, 0, 0)
    total_distance = 0
    total_minutes = 0
    total_cost = 0
    max_traffic = 0
    for route in routes:
        total_distance += route.distance
        total_minutes += route.minutes
        total_cost += route.cost
        if route.traffic > max_traffic:
            max_traffic = route.traffic
    mean_minutes = total_minutes // count
    minutes = sorted(route.minutes for route in routes)
    median_index = (count - 1) // 2
    median_minutes = minutes[median_index]
    return (count, total_distance, mean_minutes,
            median_minutes, total_cost, max_traffic)


def stats_report(store):
    values = compute_stats(store)
    return ["STATS %d %d %d %d %d %d" % values]
