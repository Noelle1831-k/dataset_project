"""Predicate filtering, multi-key ordering and top-K selection."""

import functools

from lexer import LexError, decode_enum, decode_int, decode_ints, reject_extra
from domain import KINDS, STYLES

FILTER_KEYS = {"kind", "style", "minw", "maxw", "zone", "sort", "order", "top"}
SORT_KEYS = ("id", "x", "y", "w", "area")


def parse_criteria(pairs):
    """Decode FILTER arguments into a plain criteria dictionary."""
    reject_extra(pairs, FILTER_KEYS)
    criteria = {"kind": "", "style": "", "minw": 0, "maxw": 1000,
                "zone": None, "sort": "id", "desc": False, "top": 0}
    if "kind" in pairs:
        criteria["kind"] = decode_enum(pairs["kind"], KINDS)
    if "style" in pairs:
        criteria["style"] = decode_enum(pairs["style"], STYLES)
    if "minw" in pairs:
        criteria["minw"] = decode_int(pairs["minw"], 0, 1000)
    if "maxw" in pairs:
        criteria["maxw"] = decode_int(pairs["maxw"], 0, 1000)
    if criteria["minw"] > criteria["maxw"]:
        raise LexError("BAD_ARG")
    if "zone" in pairs:
        x0, y0, x1, y1 = decode_ints(pairs["zone"], 4)
        if x0 < 0 or y0 < 0 or x1 > 1000 or y1 > 1000:
            raise LexError("BAD_ARG")
        if x1 < x0 or y1 < y0:
            raise LexError("BAD_ARG")
        criteria["zone"] = (x0, y0, x1, y1)
    if "sort" in pairs:
        criteria["sort"] = decode_enum(pairs["sort"], SORT_KEYS)
    if "order" in pairs:
        criteria["desc"] = decode_enum(pairs["order"], ("asc", "desc")) == "desc"
    if "top" in pairs:
        criteria["top"] = decode_int(pairs["top"], 0, 1000)
    return criteria


def matches(element, criteria):
    """Apply every active predicate with short-circuit guards."""
    if criteria["kind"] and element.kind != criteria["kind"]:
        return False
    if criteria["style"] and element.style != criteria["style"]:
        return False
    if element.w < criteria["minw"] or element.w > criteria["maxw"]:
        return False
    zone = criteria["zone"]
    if zone is not None:
        if element.x < zone[0] or element.y < zone[1]:
            return False
        if element.x + element.w > zone[2] or element.y + element.h > zone[3]:
            return False
    return True


def sort_key(name):
    """Map a public sort name onto an integer/string extractor."""
    if name == "x":
        return lambda element: element.x
    if name == "y":
        return lambda element: element.y
    if name == "w":
        return lambda element: element.w
    if name == "area":
        return lambda element: element.area()
    return lambda element: element.eid


def order_elements(items, name, desc):
    """Stable multi-key sort: primary key first, element id always ascending."""
    primary = sort_key(name)

    def compare(left, right):
        a_value = primary(left)
        b_value = primary(right)
        if a_value != b_value:
            result = -1 if a_value < b_value else 1
            return -result if desc else result
        if left.eid == right.eid:
            return 0
        return -1 if left.eid < right.eid else 1

    return sorted(items, key=functools.cmp_to_key(compare))


def run_filter(registry, pairs):
    """Execute FILTER and render the canonical row block."""
    criteria = parse_criteria(pairs)
    selected = [element for element in registry.elements()
                if matches(element, criteria)]
    matched = len(selected)
    ordered = order_elements(selected, criteria["sort"], criteria["desc"])
    top = criteria["top"]
    shown = ordered if top == 0 or top >= matched else ordered[:top]
    lines = ["OK FILTER matched=%d shown=%d" % (matched, len(shown))]
    for element in shown:
        lines.append("ROW id=%s kind=%s x=%d y=%d w=%d h=%d style=%s area=%d" % (
            element.eid, element.kind, element.x, element.y, element.w,
            element.h, element.style, element.area()))
    return lines
