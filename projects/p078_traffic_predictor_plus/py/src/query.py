"""Prediction scans, travel-cost probes and Dijkstra route search."""

import heapq

MAX_SCORE = 20000
INCIDENT_WINDOW = 4


def hour_average(segment, hour):
    """Mean observed flow of one hour bucket, floored (0 when unobserved)."""
    count = segment.obs_cnt[hour]
    if count <= 0:
        return 0
    return segment.obs_sum[hour] // count


def incident_penalty(segment, hour):
    """Summed severity pressure of incidents still inside the decay window."""
    penalty = 0
    for entry in segment.incidents:
        ih, severity = entry
        if ih > hour:
            continue
        distance = hour - ih
        if distance > INCIDENT_WINDOW:
            continue
        value = severity * 400 - distance * 80
        if value > 0:
            penalty += value
    return penalty


def predict_score(segment, hour):
    """Integer congestion score in basis points for one segment and hour."""
    average = hour_average(segment, hour)
    base = (average * 10000) // segment.capacity
    if base > 15000:
        base = 15000
    trend = 0
    if hour > 0 and segment.obs_cnt[hour - 1] > 0:
        previous = hour_average(segment, hour - 1)
        delta = average - previous
        if delta >= 0:
            trend = (delta * 3000) // segment.capacity
        else:
            magnitude = ((-delta) * 3000) // segment.capacity
            trend = -magnitude
    score = base + trend + incident_penalty(segment, hour)
    if score < 0:
        score = 0
    if score > MAX_SCORE:
        score = MAX_SCORE
    return score


def travel_cost(segment, hour):
    """Predicted traversal cost in length-millis, always at least one."""
    cost = (segment.length * (1000 + predict_score(segment, hour))) // 1000
    if cost < 1:
        cost = 1
    return cost


def shortest_path(store, source, target, hour):
    """Dijkstra over (cost, hops) with node-id tie-break in the heap."""
    if source == target:
        return 0, 0, [source]
    best = {source: (0, 0)}
    parent = {source: None}
    heap = [(0, 0, source)]
    while heap:
        cost, hops, node = heapq.heappop(heap)
        if node == target:
            break
        if best.get(node) != (cost, hops):
            continue
        for segment in store.outgoing(node):
            ncost = cost + travel_cost(segment, hour)
            nhops = hops + 1
            label = (ncost, nhops)
            previous = best.get(segment.to)
            if previous is None or label < previous:
                best[segment.to] = label
                parent[segment.to] = node
                heapq.heappush(heap, (ncost, nhops, segment.to))
    if target not in best:
        return None
    path = []
    cursor = target
    while cursor is not None:
        path.append(cursor)
        cursor = parent[cursor]
    path.reverse()
    return best[target][0], best[target][1], path
