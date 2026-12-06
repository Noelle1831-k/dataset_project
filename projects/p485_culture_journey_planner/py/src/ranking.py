"""Deterministic site ranking with multi-key tie-breaking."""

from parser import parse_int, valid_country, valid_kind


def site_value(site):
    return (site["rating"] * 1000) // (site["duration"] + 50)


def rank_key(site):
    return (-site_value(site), site["fee"], site["id"])


def cmd_top(state, parts):
    if len(parts) < 2 or len(parts) > 4:
        return "ERR SYNTAX"
    limit = parse_int(parts[1], 1, 100)
    if limit is None:
        return "ERR RANGE"
    country = None
    kind = None
    if len(parts) >= 3:
        country = parts[2]
        if not valid_country(country):
            return "ERR ARG"
    if len(parts) == 4:
        kind = parts[3]
        if not valid_kind(kind):
            return "ERR KIND"
    candidates = []
    for site in state.site_list():
        if country is not None and site["country"] != country:
            continue
        if kind is not None and site["kind"] != kind:
            continue
        candidates.append(site)
    candidates.sort(key=rank_key)
    chosen = candidates[:limit]
    lines = ["TOP %d" % len(chosen)]
    position = 0
    for site in chosen:
        position += 1
        lines.append(
            "R %d %s %d %d" % (position, site["id"], site_value(site), site["rating"])
        )
    return "\n".join(lines)
