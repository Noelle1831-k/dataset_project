"""Point lookups and filtered listing."""

from analytics import value_of


def get_route(store, rid):
    leg = store.need(rid)
    return [
        "ROUTE %s %s %s %d %d %d %d %d %d" % (
            leg["id"], leg["name"], leg["mode"], leg["start"], leg["end"],
            leg["end"] - leg["start"], leg["dist"], leg["cost"], value_of(leg))
    ]


def selected(store, mode, max_cost):
    rows = []
    for rid in store.sorted_ids():
        leg = store.get(rid)
        if mode is not None and leg["mode"] != mode:
            continue
        if max_cost is not None and leg["cost"] > max_cost:
            continue
        rows.append(leg)
    return rows


def list_routes(store, mode, max_cost):
    rows = selected(store, mode, max_cost)
    lines = ["LIST %d" % len(rows)]
    for leg in rows:
        lines.append("ITEM %s %s %s %d %d %d %d %d" % (
            leg["id"], leg["name"], leg["mode"], leg["start"], leg["end"],
            leg["dist"], leg["cost"], value_of(leg)))
    lines.append("END")
    return lines
