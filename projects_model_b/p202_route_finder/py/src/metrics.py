"""Integer statistical rollups and canonical report rendering."""


def median_lower(values):
    """Return the lower median of an ascending list, or zero when empty."""
    if not values:
        return 0
    return values[(len(values) - 1) // 2]


def percentile_nearest(values, numerator, denominator):
    """Nearest-rank percentile for an ascending list of integers."""
    if not values:
        return 0
    rank = (numerator * len(values) + denominator - 1) // denominator
    return values[rank - 1]


def build_report(repository):
    """Aggregate road count, node count, distance and traffic statistics."""
    roads = repository.all_roads()
    traffic = sorted(road.traffic for road in roads)
    if roads:
        total_quality = sum(road.quality for road in roads)
        average_quality = total_quality // len(roads)
        top = sorted(roads, key=lambda road: (-road.quality, road.rid))[0].rid
    else:
        average_quality = 0
        top = "-"
    return {
        "roads": len(roads),
        "nodes": repository.node_count(),
        "distance": sum(road.distance for road in roads),
        "avg_quality": average_quality,
        "median_traffic": median_lower(traffic),
        "p90_traffic": percentile_nearest(traffic, 9, 10),
        "top": top,
    }


def render_report(data):
    """Render the single stable REPORT line."""
    return ("OK REPORT "
            f"roads={data['roads']} nodes={data['nodes']} "
            f"distance={data['distance']} avg_quality={data['avg_quality']} "
            f"median_traffic={data['median_traffic']} "
            f"p90_traffic={data['p90_traffic']} top={data['top']}")
