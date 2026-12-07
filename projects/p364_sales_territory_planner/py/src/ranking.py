"""Multi-key deterministic top-K ranking."""

from parser import parse_int, require_arity


def rank_key(territory):
    return (-territory.attainment(), -territory.revenue, territory.id)


def rank_territories(store, limit):
    ordered = sorted(store.values(), key=rank_key)
    return ordered[:limit]


def rank_query(store, args):
    require_arity(args, 1)
    limit = parse_int(args[0], 0, 1000)
    selected = rank_territories(store, limit)
    lines = []
    for position, territory in enumerate(selected, 1):
        lines.append(" ".join([
            "RANK",
            str(position),
            territory.id,
            territory.rep,
            str(territory.attainment()),
            str(territory.revenue),
        ]))
    return lines
