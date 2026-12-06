"""Aggregate network statistics formatted as one integer-only report line."""



def busiest_stop(store):
    """Stop with the largest out-degree; ascending id breaks ties."""
    best_id = None
    best_value = 0
    for stop_id in store.stop_ids():
        value = store.out_degree(stop_id)
        if value > best_value:
            best_value = value
            best_id = stop_id
        elif value == best_value and value > 0:
            if best_id is None or stop_id < best_id:
                best_id = stop_id
    return best_id


def isolated_count(store):
    count = 0
    for stop_id in store.stop_ids():
        if store.out_degree(stop_id) == 0 and store.in_degree(stop_id) == 0:
            count += 1
    return count


def summarize(store):
    """Build the STATS token list without any floating-point arithmetic."""
    total_minutes = 0
    total_fare = 0
    total_dist = 0
    max_minutes = 0
    for route_id in store.route_ids():
        route = store.routes[route_id]
        total_minutes += route["minutes"]
        total_fare += route["fare"]
        total_dist += route["dist"]
        if route["minutes"] > max_minutes:
            max_minutes = route["minutes"]
    routes = store.route_count()
    avg_fare = total_fare // routes if routes > 0 else 0
    busiest = busiest_stop(store)
    if busiest is None:
        busiest = "-"
    return (
        "STATS stops=" + str(store.stop_count())
        + " routes=" + str(routes)
        + " zones=" + str(store.zone_count())
        + " minutes=" + str(total_minutes)
        + " fare=" + str(total_fare)
        + " dist=" + str(total_dist)
        + " avg_fare=" + str(avg_fare)
        + " max_minutes=" + str(max_minutes)
        + " busiest=" + busiest
        + " isolated=" + str(isolated_count(store))
    )
