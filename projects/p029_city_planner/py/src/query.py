"""Filtering, entity lookup and region scans over the building set."""
import analytics
from parser import TYPE_NAMES, format_err, join_fields, parse_int, parse_type
from store import road_distances


def select_by_type(city, btype):
    """Ascending-id selection; btype < 0 means 'every building'."""
    picked = []
    for item in city.buildings:
        if btype < 0 or item["type"] == btype:
            picked.append(item)
    picked.sort(key=lambda item: item["id"])
    return picked


def select_by_rect(city, x0, y0, x1, y1):
    """Inclusive bounding-box scan used by RANK's optional spatial filter."""
    picked = []
    for item in city.buildings:
        inside_x = item["x"] >= x0 and item["x"] <= x1
        inside_y = item["y"] >= y0 and item["y"] <= y1
        if inside_x and inside_y:
            picked.append(item)
    picked.sort(key=lambda item: item["id"])
    return picked


def do_query(city, tokens):
    """Detail record for a single building id."""
    if len(tokens) != 1:
        return format_err("ARGS")
    bid = parse_int(tokens[0])
    if bid is None:
        return format_err("ARGS")
    item = city.find(bid)
    if item is None:
        return format_err("NOENT")
    dist = road_distances(city)
    return building_line(city, dist, item)


def building_line(city, dist, item):
    """Render the shared B-record used by QUERY, LIST and RANK."""
    from store import building_distance
    distance = building_distance(city, dist, item)
    served = 1 if (distance >= 0 and distance <= analytics.SERVED_RANGE) else 0
    one_pop, one_jobs, _park, _pol = analytics.unit_outputs(item, served)
    value = analytics.contribution(item, served)
    fields = ["B", item["id"], analytics.type_label(item["type"]), item["x"],
              item["y"], "L" + str(item["level"]), "DIST", distance,
              "SERVED", served, "POP", one_pop, "JOBS", one_jobs,
              "UPK", analytics.upkeep_of(item), "VAL", value]
    return join_fields(fields)


def do_list(city, tokens):
    """List every building of one type as ids on a single line."""
    if len(tokens) != 1:
        return format_err("ARGS")
    btype = parse_type(tokens[0])
    if btype < 0:
        return format_err("TYPE")
    picked = select_by_type(city, btype)
    fields = ["LIST", TYPE_NAMES[btype], len(picked)]
    index = 0
    while index < len(picked):
        fields.append(picked[index]["id"])
        index = index + 1
    return join_fields(fields)
