"""Itinerary listing and predicate based site search."""

from parser import parse_int, valid_country, valid_kind


def visit_rows(state, trip):
    rows = []
    for visit in trip["visits"]:
        site = state.site(visit["site"])
        if site is None:
            continue
        rows.append((visit["day"], site))
    rows.sort(key=lambda row: (row[0], -row[1]["rating"], row[1]["id"]))
    return rows


def cmd_query(state, parts):
    if len(parts) != 2:
        return "ERR SYNTAX"
    trip = state.trip(parts[1])
    if trip is None:
        return "ERR NO_TRIP"
    lines = []
    head = "TRIP %s %s %d %d %d" % (
        trip["id"],
        trip["country"],
        trip["days"],
        state.spent(trip),
        len(trip["visits"]),
    )
    lines.append(head)
    for day, site in visit_rows(state, trip):
        lines.append(
            "V %d %s %s %d %d %d"
            % (day, site["id"], site["kind"], site["rating"], site["fee"], site["duration"])
        )
    return "\n".join(lines)


def cmd_find(state, parts):
    if len(parts) != 5:
        return "ERR SYNTAX"
    country = parts[1]
    kind = parts[2]
    if not valid_country(country):
        return "ERR ARG"
    if kind != "*" and not valid_kind(kind):
        return "ERR KIND"
    max_fee = parse_int(parts[3], 0, 100000000)
    min_rating = parse_int(parts[4], 0, 10000)
    if max_fee is None or min_rating is None:
        return "ERR RANGE"
    matched = []
    for site in state.site_list():
        if site["country"] != country:
            continue
        if kind != "*" and site["kind"] != kind:
            continue
        if site["fee"] > max_fee or site["rating"] < min_rating:
            continue
        matched.append(site)
    matched.sort(key=lambda site: (-site["rating"], site["id"]))
    lines = ["FIND %d" % len(matched)]
    for site in matched:
        lines.append(
            "F %s %d %d %d" % (site["id"], site["rating"], site["fee"], site["duration"])
        )
    return "\n".join(lines)
