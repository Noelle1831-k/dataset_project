"""Spatial predicates, range scans and listing queries."""

import parser
import store

QUERY_RADIUS_MAX = 30


def chebyshev(ax, ay, bx, by):
    dx = ax - bx
    if dx < 0:
        dx = -dx
    dy = ay - by
    if dy < 0:
        dy = -dy
    if dx > dy:
        return dx
    return dy


def in_radius(enemy, cx, cy, radius):
    return chebyshev(enemy["x"], enemy["y"], cx, cy) <= radius


def scan(state, cx, cy, radius):
    hits = []
    for enemy in store.alive_enemies(state):
        dist = chebyshev(enemy["x"], enemy["y"], cx, cy)
        if dist <= radius:
            hits.append((dist, enemy["id"], enemy))
    index = 1
    while index < len(hits):
        cursor = hits[index]
        pos = index
        while pos > 0 and hits[pos - 1][0] > cursor[0]:
            hits[pos] = hits[pos - 1]
            pos -= 1
        while pos > 0 and hits[pos - 1][0] == cursor[0] and hits[pos - 1][1] > cursor[1]:
            hits[pos] = hits[pos - 1]
            pos -= 1
        hits[pos] = cursor
        index += 1
    return hits


def op_query(state, args):
    if state["width"] == 0:
        return parser.fail("NO_INIT")
    if len(args) != 3:
        return parser.fail("ARGS")
    cx = parser.bounded_uint(args[0], 0, state["width"] - 1)
    cy = parser.bounded_uint(args[1], 0, state["height"] - 1)
    radius = parser.bounded_uint(args[2], 0, QUERY_RADIUS_MAX)
    if cx is None or cy is None or radius is None:
        return parser.fail("DOMAIN")
    hits = scan(state, cx, cy, radius)
    lines = ["QUERY {}".format(len(hits))]
    for dist, eid, enemy in hits:
        lines.append("E {} {} {} {} {}".format(eid, enemy["x"], enemy["y"], enemy["hp"], dist))
    return "\n".join(lines)


def nearest(state, cx, cy):
    best = None
    best_dist = 0
    for enemy in store.alive_enemies(state):
        dist = chebyshev(enemy["x"], enemy["y"], cx, cy)
        if best is None or dist < best_dist:
            best = enemy
            best_dist = dist
        elif dist == best_dist and enemy["id"] < best["id"]:
            best = enemy
    return best
