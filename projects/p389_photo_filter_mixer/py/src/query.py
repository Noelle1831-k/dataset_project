"""Insertion-order listing and whole-registry scans."""

import history

def total_pixels(store):
    total = 0
    for iid in store.image_order:
        img = store.find_image(iid)
        if img is not None:
            total += img.n
    return total

def list_images(store):
    rows = []
    for iid in store.image_order:
        img = store.find_image(iid)
        if img is None:
            continue
        rows.append("IMG %s %d %d %s" % (img.id, img.w, img.h, history.summary(img)))
    return rows

def list_filters(store):
    rows = []
    for fid in store.filter_order:
        filt = store.find_filter(fid)
        if filt is None:
            continue
        rows.append("FIL %s %s" % (filt.id, filt.op))
    return rows

def cmd_list(store):
    head = "LIST images=%d filters=%d pixels=%d" % (
        len(store.image_order), len(store.filter_order), total_pixels(store))
    lines = [head]
    lines.extend(list_images(store))
    lines.extend(list_filters(store))
    return lines

def count_revisions(store):
    """Sum of revisions across images, a cheap state-freshness probe."""
    revs = 0
    for iid in store.image_order:
        img = store.find_image(iid)
        if img is not None:
            revs += img.rev
    return revs
