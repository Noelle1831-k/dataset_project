"""Read-only scans: listing, exact-field filtering, boxes and lookup."""

from parser import KINDS, is_color, is_ident
from store import intersects


def format_record(record):
    ident, asset, kind, color, x, y, scale, size = record
    return "D " + ident + " " + asset + " " + kind + " " + color + " " + str(x) + " " + str(y) + " " + str(scale) + " " + str(size)


def listing(records):
    lines = ["COUNT " + str(len(records))]
    for record in records:
        lines.append(format_record(record))
    return lines


def matches(record, field, value):
    if field == "kind":
        return record[2] == value
    if field == "color":
        return record[3] == value
    return record[1] == value


def run_query(store, args):
    sub = args[0]
    if sub == "list":
        return listing(store.all_records())
    if sub == "filter":
        field, value = args[1], args[2]
        if field == "kind" and value not in KINDS:
            return ["ERR KIND"]
        if field == "color" and not is_color(value):
            return ["ERR FORMAT"]
        if field == "asset" and not is_ident(value):
            return ["ERR FORMAT"]
        found = []
        for record in store.all_records():
            if matches(record, field, value):
                found.append(record)
        return listing(found)
    if sub == "box":
        x1, y1, x2, y2 = args[1], args[2], args[3], args[4]
        found = []
        for ident in store.deco_ids():
            deco = store.decos[ident]
            asset = store.assets[deco["asset"]]
            if intersects(asset, deco, x1, y1, x2, y2):
                found.append(store.record(ident))
        return listing(found)
    if sub == "find":
        ident = args[1]
        if ident not in store.decos:
            return ["ERR MISSING"]
        return ["DECO " + format_record(store.record(ident))[2:]]
    return ["ERR CMD"]
