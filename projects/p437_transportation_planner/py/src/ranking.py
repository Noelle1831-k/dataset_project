"""Deterministic multi-key ranking of routes by integer pace score."""

import query


def pace_score(route):
    """Integer metres travelled per minute; never divides by zero."""
    if route.dur <= 0:
        return 0
    return (route.dist * 1000) // route.dur


def order_key(route):
    return (-pace_score(route), route.cost, route.rid)


def top_k(state, mode, limit):
    routes = query.by_mode(state, mode)
    ordered = sorted(routes, key=order_key)
    if limit <= 0:
        return []
    return ordered[:limit]


def format_ranking(picked):
    if not picked:
        return "OK RANK 0 -"
    parts = []
    for route in picked:
        parts.append(route.rid + ":" + str(pace_score(route)))
    return "OK RANK " + str(len(picked)) + " " + ",".join(parts)


def rank_command(state, mode, limit):
    picked = top_k(state, mode, limit)
    return format_ranking(picked)
