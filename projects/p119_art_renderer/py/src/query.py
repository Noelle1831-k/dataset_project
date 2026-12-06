"""Pixel scans, ordered value views and layer collection helpers."""

INK_LEVEL = 127


def scan_layer(layer):
    pixels = layer.pixels
    count = len(pixels)
    if count == 0:
        return {"count": 0, "low": 0, "high": 0, "total": 0, "ink": 0}
    low = pixels[0]
    high = pixels[0]
    total = 0
    ink = 0
    index = 0
    while index < count:
        value = pixels[index]
        if value < low:
            low = value
        elif value > high:
            high = value
        total += value
        if value > INK_LEVEL:
            ink += 1
        index += 1
    return {"count": count, "low": low, "high": high, "total": total, "ink": ink}


def sorted_values(layer):
    values = list(layer.pixels)
    values.sort()
    return values


def ink_bps(metrics):
    if metrics["count"] == 0:
        return 0
    return metrics["ink"] * 10000 // metrics["count"]


def layer_header(layer):
    return "LAYER %s %d %d %s" % (layer.lid, layer.w, layer.h, layer.palette)


def collect_layers(store, keep_all=True):
    entries = []
    for lid in store.layers:
        layer = store.layers[lid]
        if keep_all or layer.edits > 0:
            entries.append(layer)
    entries.sort(key=lambda item: item.lid)
    return entries
