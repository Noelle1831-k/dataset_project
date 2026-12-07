"""Deterministic top-K scoring with explicit tie-breaking."""

import store as store_mod


def metric_value(store, item, metric):
    area = store_mod.clipped_area(store, item)
    if metric == "area":
        return area
    if metric == "weight":
        return area * item["opacity"]
    if metric == "opacity":
        return item["opacity"]
    return item["size"]


def ranked_items(store, metric, layer):
    candidates = []
    for item in store_mod.all_items(store):
        if layer >= 0 and item["layer"] != layer:
            continue
        value = metric_value(store, item, metric)
        candidates.append((value, item["id"]))
    candidates.sort(key=lambda pair: (-pair[0], pair[1]))
    return candidates


def top_items(store, metric, k, layer):
    ranked = ranked_items(store, metric, layer)
    return ranked[:k]
