"""Aggregate territory performance statistics."""


def median_lower(values):
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def best_region(territories):
    totals = {}
    for territory in territories:
        totals[territory.region] = totals.get(territory.region, 0) + territory.revenue
    winner = "NONE"
    best = -1
    for region in sorted(totals.keys()):
        value = totals[region]
        if value > best:
            best = value
            winner = region
    return winner


def compute_stats(store):
    territories = store.values()
    count = len(territories)
    revenue = 0
    customers = 0
    quota = 0
    assigned = 0
    revenues = []
    for territory in territories:
        revenue += territory.revenue
        customers += territory.customers
        quota += territory.quota
        revenues.append(territory.revenue)
        if territory.is_assigned():
            assigned += 1
    attainment = 0 if quota == 0 else (revenue * 10000) // quota
    mean_rev = 0 if count == 0 else revenue // count
    median_rev = median_lower(revenues)
    top = best_region(territories)
    return {
        "count": count,
        "revenue": revenue,
        "customers": customers,
        "quota": quota,
        "attainment": attainment,
        "mean_rev": mean_rev,
        "median_rev": median_rev,
        "top_region": top,
        "assigned": assigned,
        "unassigned": count - assigned,
    }


def stats_lines(store):
    data = compute_stats(store)
    return [
        "COUNT " + str(data["count"]),
        "REVENUE " + str(data["revenue"]),
        "CUSTOMERS " + str(data["customers"]),
        "QUOTA " + str(data["quota"]),
        "ATTAINMENT " + str(data["attainment"]),
        "MEAN_REV " + str(data["mean_rev"]),
        "MEDIAN_REV " + str(data["median_rev"]),
        "TOP_REGION " + data["top_region"],
        "ASSIGNED " + str(data["assigned"]),
        "UNASSIGNED " + str(data["unassigned"]),
    ]
