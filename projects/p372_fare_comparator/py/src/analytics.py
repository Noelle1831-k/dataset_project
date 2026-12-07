import query


def ceil_div(value, divisor):
    return (value + divisor - 1) // divisor


def compute_total(plan, trip):
    kilometres = ceil_div(trip["distance"], 1000)
    minutes = ceil_div(trip["duration"], 60)
    subtotal = plan["base"] + plan["per_km"] * kilometres
    subtotal += plan["per_min"] * minutes
    discounted = (subtotal * (10000 - plan["discount"])) // 10000
    return discounted * trip["passengers"]


def empty_stats(plan_count, trip_count):
    return {
        "plans": plan_count,
        "trips": trip_count,
        "quotes": 0,
        "minimum": 0,
        "maximum": 0,
        "total": 0,
        "average": 0,
        "modes": query.mode_counts([]),
    }


def summarize(store, mode):
    plans = query.visible_plans(store, mode)
    trips = query.visible_trips(store)
    counts = query.mode_counts(plans)
    stats = empty_stats(len(plans), len(trips))
    stats["modes"] = counts
    if not plans or not trips:
        return stats
    total = 0
    minimum = None
    maximum = 0
    quotes = 0
    for trip in trips:
        for plan in plans:
            fare = compute_total(plan, trip)
            total += fare
            quotes += 1
            if minimum is None or fare < minimum:
                minimum = fare
            if fare > maximum:
                maximum = fare
    stats["quotes"] = quotes
    stats["minimum"] = minimum if minimum is not None else 0
    stats["maximum"] = maximum
    stats["total"] = total
    stats["average"] = total // quotes
    return stats


def format_stats(stats):
    counts = stats["modes"]
    lines = []
    lines.append("PLANS " + str(stats["plans"]))
    lines.append("TRIPS " + str(stats["trips"]))
    lines.append("QUOTES " + str(stats["quotes"]))
    lines.append("MIN " + str(stats["minimum"]))
    lines.append("MAX " + str(stats["maximum"]))
    lines.append("TOTAL " + str(stats["total"]))
    lines.append("AVG " + str(stats["average"]))
    lines.append("MODES " + str(counts["PUBLIC"]) + " " + str(counts["RIDESHARE"]) + " " + str(counts["TAXI"]))
    return lines
