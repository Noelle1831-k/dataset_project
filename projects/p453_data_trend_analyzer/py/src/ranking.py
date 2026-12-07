"""Deterministic multi-key filtering and ranking of trend scores."""

import analytics
import query


def build_entries(store):
    entries = []
    for series in store.ordered():
        entries.append({"series": series, "trend": analytics.trend_metrics(series)})
    return entries


def sort_entries(entries, direction):
    entries.sort(key=lambda entry: query.order_key(entry, direction))
    return entries


def truncate(entries, limit):
    if limit <= 0:
        return []
    return entries[:limit]


def rows(entries):
    result = []
    for index, entry in enumerate(entries, 1):
        trend = entry["trend"]
        series = entry["series"]
        result.append("ROW %d %d %s score=%d vol=%d"
                      % (index, series.id, series.name,
                         trend["score"], trend["vol"]))
    return result


def rank(store, direction, limit):
    entries = query.collect(build_entries(store), direction)
    ordered = sort_entries(entries, direction)
    return truncate(ordered, limit)
