"""Aggregate traffic inventory statistics with integer basis-point averages."""


def cmd_stats(store, args):
    if args:
        return "ERR ARGS"
    roads = 0
    total_distance = 0
    total_congestion = 0
    max_congestion = 0
    accident_roads = 0
    total_accidents = 0
    for road in store.roads:
        if not road.active:
            continue
        roads += 1
        total_distance += road.distance
        total_congestion += road.congestion
        total_accidents += road.accidents
        if road.congestion > max_congestion:
            max_congestion = road.congestion
        if road.accidents > 0:
            accident_roads += 1
    average = 0
    if roads > 0:
        average = total_congestion * 10000 // roads
    return "STATS {0} {1} {2} {3} {4} {5}".format(
        roads,
        total_distance,
        average,
        max_congestion,
        accident_roads,
        total_accidents,
    )
