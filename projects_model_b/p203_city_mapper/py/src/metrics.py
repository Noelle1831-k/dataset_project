"""Integer statistical rollups and canonical output formatting."""


def summarize(station_count, routes):
    """Compute floor mean, lower median, nearest-rank p90, and totals."""
    count = len(routes)
    if count == 0:
        return {"routes": 0, "stations": station_count, "avg": 0, "median": 0,
                "p90": 0, "fare": 0, "distance": 0, "emission": 0}
    minutes = sorted(route["minutes"] for route in routes)
    total_minutes = sum(minutes)
    median_index = (count - 1) // 2
    p90_index = (90 * count + 99) // 100 - 1
    return {
        "routes": count,
        "stations": station_count,
        "avg": total_minutes // count,
        "median": minutes[median_index],
        "p90": minutes[p90_index],
        "fare": sum(route["fare"] for route in routes),
        "distance": sum(route["distance"] for route in routes),
        "emission": sum(route["emission"] for route in routes),
    }


def format_report(stats):
    """Render one canonical REPORT summary line."""
    return ("REPORT routes=" + str(stats["routes"]) +
            " stations=" + str(stats["stations"]) +
            " avg_min=" + str(stats["avg"]) +
            " median_min=" + str(stats["median"]) +
            " p90_min=" + str(stats["p90"]) +
            " total_fare=" + str(stats["fare"]) +
            " total_distance=" + str(stats["distance"]) +
            " emission=" + str(stats["emission"]))


def format_route(route):
    """Render a route row in a stable field order."""
    return ("ROUTE id=" + route["id"] + " from=" + route["from"] +
            " to=" + route["to"] + " mode=" + route["mode"] +
            " minutes=" + str(route["minutes"]) +
            " traffic=" + str(route["traffic"]) +
            " status=" + route["status"] +
            " fare=" + str(route["fare"]) +
            " distance=" + str(route["distance"]) +
            " emission=" + str(route["emission"]))


def format_filter(routes):
    """Render the header and all selected route rows."""
    lines = ["FILTER count=" + str(len(routes))]
    lines.extend(format_route(route) for route in routes)
    return lines
