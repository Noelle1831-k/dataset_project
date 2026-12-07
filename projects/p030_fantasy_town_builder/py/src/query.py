"""Building filters and deterministic listing scans."""
import ranking
import store


def filter_buildings(town, type_filter, min_level):
    matches = []
    for item in town.buildings:
        if type_filter != "ALL" and item["type"] != type_filter:
            continue
        if item["level"] < min_level:
            continue
        matches.append(item)
    matches.sort(key=lambda item: item["id"])
    return matches


def query_rows(town, type_filter, min_level):
    rows = []
    for item in filter_buildings(town, type_filter, min_level):
        score = ranking.score_of(town, item)
        rows.append((item["id"], item["type"], item["slot"],
                     item["level"], score))
    return rows


def count_by_type(town):
    counts = {}
    for name in store.TYPE_NAMES:
        counts[name] = 0
    for item in town.buildings:
        counts[item["type"]] += 1
    return counts
