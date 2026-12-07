"""Filtered range scans over the swatch index."""

from ranking import score_of
from parser import in_range

ERR_RANGE = "ERR RANGE"


def matches(item, hue_lo, hue_hi, min_sat):
    if item["hue"] < hue_lo or item["hue"] > hue_hi:
        return False
    if item["sat"] < min_sat:
        return False
    return True


def run_query(store, hue_lo, hue_hi, min_sat):
    ordered = []
    for item_id in store.sorted_ids():
        item = store.get(item_id)
        if matches(item, hue_lo, hue_hi, min_sat):
            ordered.append(item)
    lines = ["RESULT %d" % len(ordered)]
    for item in ordered:
        lines.append("ITEM %s %d %d %d %d %s" % (
            item["id"], item["hue"], item["sat"], item["bri"],
            score_of(item), item["name"]))
    return lines


def validate_range(lo, hi, min_sat):
    if not in_range(lo, 0, 359) or not in_range(hi, 0, 359):
        return None
    if lo > hi:
        return None
    if not in_range(min_sat, 0, 1000):
        return None
    return (lo, hi, min_sat)
