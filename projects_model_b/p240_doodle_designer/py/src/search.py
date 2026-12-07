"""Layer predicates, multi-key ordering and leaderboards."""

from functools import cmp_to_key


def _compare_left_right(left, right, field, descending):
    a = getattr(left, "layer_id" if field == "id" else field)
    b = getattr(right, "layer_id" if field == "id" else field)
    if a != b:
        if a < b:
            return -1 if not descending else 1
        return 1 if not descending else -1
    if left.z != right.z:
        return -1 if left.z < right.z else 1
    if left.layer_id != right.layer_id:
        return -1 if left.layer_id < right.layer_id else 1
    return 0


def filter_layers(registry, minimum, maximum, z_filter, id_filter, sort_key, descending, limit):
    """Filter by inclusive coverage/z bounds and return canonical MATCH rows."""
    selected = []
    for layer in registry.layers.values():
        if layer.coverage < minimum or layer.coverage > maximum:
            continue
        if z_filter is not None and layer.z != z_filter:
            continue
        if id_filter is not None and layer.layer_id != id_filter:
            continue
        selected.append(layer)
    comparator = lambda left, right: _compare_left_right(left, right, sort_key, descending)
    selected.sort(key=cmp_to_key(comparator))
    selected = selected[:limit]
    if not selected:
        return ["EMPTY"]
    return ["MATCH id=%s coverage=%d z=%d" % (item.layer_id, item.coverage, item.z)
            for item in selected]


def leaderboard(registry, top_count):
    """Return the highest-ink layers with deterministic tie breaks."""
    ranked = sorted(registry.layers.values(),
                    key=lambda item: (-item.coverage, item.z, item.layer_id))
    return ranked[:top_count]
