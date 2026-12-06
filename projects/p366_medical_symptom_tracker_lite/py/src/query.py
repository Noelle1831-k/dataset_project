"""Filtering, prefix scans and deterministic listing order."""

import parser
import store


def matches(item, selector):
    """A record is listed when the selector is '*' or a symptom prefix."""
    if selector == "*":
        return True
    return parser.starts_with(item["symptom"], selector)


def collect(ctx, selector):
    """Gather every live record accepted by the selector."""
    found = []
    records = ctx["store"]["records"]
    index = 0
    while index < len(records):
        item = records[index]
        if matches(item, selector):
            found.append(item)
        index += 1
    return found


def listing_key(item):
    """Severity desc, duration desc, id asc: unique and total."""
    return (-item["severity"], -item["duration"], item["id"])


def sort_listing(items):
    return sorted(items, key=listing_key)


def format_row(item):
    return "R {0} {1} {2} {3} {4}".format(
        item["id"], item["day"], item["symptom"],
        item["severity"], item["duration"],
    )


def handle_list(ctx, toks):
    """LIST <symptom|*> emits rows followed by END <count>."""
    selector = toks[1]
    if not parser.is_selector(selector):
        return ["ERR BAD_SYMPTOM"]
    rows = sort_listing(collect(ctx, selector))
    out = []
    for item in rows:
        out.append(format_row(item))
    out.append("END " + str(len(rows)))
    return out


def count_symptoms(ctx):
    """Count distinct symptom names without any hash container."""
    names = []
    for item in ctx["store"]["records"]:
        if item["symptom"] not in names:
            names.append(item["symptom"])
    return len(names)
