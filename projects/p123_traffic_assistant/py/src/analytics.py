"""Network-wide aggregate statistics."""

from store import sorted_roads

CONGESTED_FLOW = 7000


def network_stats(state):
    rows = sorted_roads(state)
    if not rows:
        return "STATS 0 0 0 0 0 -"
    total_flow = 0
    total_accidents = 0
    total_quality = 0
    congested = 0
    busiest_id = rows[0]["id"]
    busiest_flow = rows[0]["flow"]
    for road in rows:
        total_flow += road["flow"]
        total_accidents += road["accident"]
        total_quality += road["quality"]
        if road["flow"] >= CONGESTED_FLOW:
            congested += 1
        if road["flow"] > busiest_flow:
            busiest_flow = road["flow"]
            busiest_id = road["id"]
    average = total_quality // len(rows)
    return "STATS " + " ".join([
        str(len(rows)), str(total_flow), str(total_accidents),
        str(average), str(congested), busiest_id,
    ])


def command_stats(state, args):
    if args:
        return ["ERR ARGS"]
    return [network_stats(state)]
