"""Aggregate history and fleet statistics with exact integer division."""


def median_cost(events):
    if len(events) == 0:
        return 0
    costs = []
    for event in events:
        costs.append(event.cost)
    costs.sort()
    middle = len(costs) // 2
    if len(costs) % 2 == 1:
        return costs[middle]
    return (costs[middle - 1] + costs[middle]) // 2


def history_summary(vehicle):
    count = len(vehicle.events)
    total = vehicle.total_cost
    average = 0
    if count > 0:
        average = total // count
    last_type = "NONE"
    if count > 0:
        last_type = vehicle.events[-1].stype
    median = median_cost(vehicle.events)
    return count, total, average, median, last_type


def history_header(vehicle):
    count, total, average, median, last_type = history_summary(vehicle)
    return "HIST %s %d %d %d %d %s" % (
        vehicle.vid, count, total, average, median, last_type)


def fleet_summary(store):
    events = 0
    cost = 0
    for vehicle in store.all_vehicles():
        events += vehicle.service_count
        cost += vehicle.total_cost
    average = 0
    if events > 0:
        average = cost // events
    return events, cost, average


def rank_header(shown, store):
    events, cost, average = fleet_summary(store)
    return "RANK %d %d %d %d" % (shown, events, cost, average)
