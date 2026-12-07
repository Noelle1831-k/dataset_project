"""Predicate scans: identifier listings, filter selectors and luma histograms."""

import analytics

BUCKETS = 8
BUCKET_WIDTH = 32


def selected_ids(store, filter_name):
    ids = store.ids()
    if filter_name is None:
        return ids
    picked = []
    for ident in ids:
        image = store.get(ident)
        if image.last_filter == filter_name:
            picked.append(ident)
    return picked


def histogram(image, bucket):
    count = 0
    for idx in range(image.count):
        base = idx * 3
        tone = analytics.luma(image.pixels[base], image.pixels[base + 1], image.pixels[base + 2])
        if tone // BUCKET_WIDTH == bucket:
            count += 1
    return count
