"""Filtering and deterministic territory listing."""

from parser import require_arity, require_identifier


def sort_for_list(territories):
    return sorted(territories, key=lambda item: (item.region, item.id))


def select_territories(store, region):
    if region == "ALL":
        return sort_for_list(store.values())
    selected = []
    for territory in store.values():
        if territory.region == region:
            selected.append(territory)
    return sort_for_list(selected)


def format_row(territory):
    return " ".join([
        "TERRITORY",
        territory.id,
        territory.region,
        territory.segment,
        territory.product,
        territory.rep,
        str(territory.quota),
        str(territory.revenue),
        str(territory.customers),
        str(territory.attainment()),
    ])


def list_query(store, args):
    require_arity(args, 1)
    region = require_identifier(args[0])
    selected = select_territories(store, region)
    lines = []
    for territory in selected:
        lines.append(format_row(territory))
    return lines
