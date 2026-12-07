"""Integer-only aggregate statistics and stable report formatting."""

import store as store_mod


def layer_bucket(store):
    buckets = {}
    for item in store_mod.all_items(store):
        layer = item["layer"]
        if layer not in buckets:
            buckets[layer] = [0, 0, 0]
        area = store_mod.clipped_area(store, item)
        buckets[layer][0] += 1
        buckets[layer][1] += area
        buckets[layer][2] += area * item["opacity"]
    return buckets


def blend_bucket(store):
    buckets = {}
    for item in store_mod.all_items(store):
        name = item["blend"]
        if name not in buckets:
            buckets[name] = [0, 0, 0]
        area = store_mod.clipped_area(store, item)
        buckets[name][0] += 1
        buckets[name][1] += area
        buckets[name][2] += area * item["opacity"]
    return buckets


def median_size(items):
    if not items:
        return 0
    values = sorted(item["size"] for item in items)
    mid = len(values) // 2
    if len(values) % 2 == 1:
        return values[mid]
    return (values[mid - 1] + values[mid]) // 2


def compute_stats(store):
    items = store_mod.all_items(store)
    count = len(items)
    total_area = sum(store_mod.clipped_area(store, item) for item in items)
    total_weight = sum(store_mod.stroke_weight(store, item) for item in items)
    opacity_sum = sum(item["opacity"] for item in items)
    opacity_avg = opacity_sum // count if count else 0
    median = median_size(items)
    layers = layer_bucket(store)
    blends = blend_bucket(store)
    best_layer = None
    best_count = 0
    for layer in sorted(layers):
        current = layers[layer][0]
        if current > best_count:
            best_layer = layer
            best_count = current
    lines = [
        "count " + str(count),
        "area " + str(total_area),
        "weight " + str(total_weight),
        "opacity_avg " + str(opacity_avg),
        "size_median " + str(median),
        "layers " + str(len(layers)),
    ]
    for layer in sorted(layers):
        values = layers[layer]
        lines.append("layer " + str(layer) + " " + str(values[0]) + " " +
                     str(values[1]) + " " + str(values[2]))
    lines.append("blends " + str(len(blends)))
    for name in sorted(blends):
        values = blends[name]
        lines.append("blend " + name + " " + str(values[0]) + " " +
                     str(values[1]) + " " + str(values[2]))
    if best_layer is None:
        lines.append("top_layer NONE 0")
    else:
        lines.append("top_layer " + str(best_layer) + " " + str(best_count))
    return lines
