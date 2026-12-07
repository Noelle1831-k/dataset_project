"""Statistical rollups and deterministic REPORT formatting."""
from lexer import check_schema


def median(values):
    """Return an exact integer median for sorted or unsorted values."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_90(values):
    """Return the nearest-rank 90th percentile."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (90 * len(ordered) + 99) // 100 - 1
    if index < 0:
        index = 0
    return ordered[index]


def summarize(repository):
    """Build all scalar aggregates used by REPORT."""
    confirmed = [menu for menu in repository.all_menus()
                 if menu.status == "CONFIRMED"]
    active = [menu for menu in repository.all_menus()
              if menu.status in ("DRAFT", "SCHEDULED")]
    revenue = sum(menu.total_cents for menu in confirmed)
    totals = [menu.total_cents for menu in confirmed]
    etas = [menu.eta_min for menu in confirmed]
    by_restaurant = {}
    for menu in confirmed:
        by_restaurant[menu.rid] = by_restaurant.get(menu.rid, 0) + menu.total_cents
    top_rid = "-"
    top_revenue = 0
    if by_restaurant:
        top_rid = min(by_restaurant, key=lambda rid: (-by_restaurant[rid], rid))
        top_revenue = by_restaurant[top_rid]
    restaurants, dishes, menus = repository.counts()
    mean_total = revenue // len(confirmed) if confirmed else 0
    return {
        "restaurants": restaurants, "dishes": dishes, "menus": menus,
        "active": len(active), "confirmed": len(confirmed),
        "revenue": revenue, "mean": mean_total,
        "median": median(totals), "p90": percentile_90(etas),
        "top_rid": top_rid, "top_revenue": top_revenue,
    }


def report_command(repository, pairs):
    """Execute REPORT with strict no-argument validation."""
    err = check_schema(pairs, ())
    if err:
        return ["ERR " + err]
    data = summarize(repository)
    return [
        "OK REPORT restaurants=%d dishes=%d menus=%d active=%d confirmed=%d "
        "revenue_cents=%d mean_total_cents=%d median_total_cents=%d p90_eta_min=%d"
        % (data["restaurants"], data["dishes"], data["menus"], data["active"],
           data["confirmed"], data["revenue"], data["mean"], data["median"],
           data["p90"]),
        "TOP r=%s revenue_cents=%d" % (data["top_rid"], data["top_revenue"]),
    ]
