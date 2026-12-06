"""Deterministic scoring, top-K ranking and budget-constrained planning."""

import parser
import store as store_mod


def vendor_score(vendor, event):
    """Integer score in basis points; no floating point anywhere."""
    fit = min(10000, vendor.capacity * 10000 // (event.guests * 2))
    price_bp = 10000 - min(10000, vendor.price * 10000 // event.budget)
    return (vendor.rating * 5 + fit * 3 + price_bp * 2) // 10


def eligible(vendor, event):
    return vendor.capacity >= event.guests and vendor.price <= event.budget


def better(candidate, current, event):
    left = vendor_score(candidate, event)
    right = vendor_score(current, event)
    if left != right:
        return left > right
    if candidate.price != current.price:
        return candidate.price < current.price
    return candidate.vid < current.vid


def best_unused(store, event, category, used, remaining):
    best = None
    for vendor in store.vendors.values():
        if vendor.category != category or vendor.vid in used:
            continue
        if not eligible(vendor, event) or vendor.price > remaining:
            continue
        if best is None or better(vendor, best, event):
            best = vendor
    return best


def plan_event(store, event):
    """Greedy assignment in the sorted requirement order."""
    used = set()
    remaining = event.budget
    assigned = []
    missed = []
    for category in event.reqs:
        vendor = best_unused(store, event, category, used, remaining)
        if vendor is None:
            missed.append(category)
            continue
        used.add(vendor.vid)
        remaining -= vendor.price
        assigned.append((category, vendor))
    return assigned, missed, remaining


def cmd_plan(store, toks):
    if len(toks) != 2:
        return ["ERR SYNTAX"]
    eid = parser.parse_int(toks[1], 1, 9999)
    if eid is None:
        return ["ERR ARG"]
    event = store.event(eid)
    if event is None:
        return ["ERR NOT_FOUND"]
    assigned, missed, remaining = plan_event(store, event)
    spent = event.budget - remaining
    lines = ["PLAN %d" % eid]
    for category, vendor in assigned:
        lines.append("ASSIGN %s %d %s %d"
                     % (category, vendor.vid, vendor.name, vendor.price))
    for category in missed:
        lines.append("MISS %s" % category)
    lines.append("TOTAL %d %d" % (spent, remaining))
    return lines


def cmd_recommend(store, toks):
    if len(toks) != 4:
        return ["ERR SYNTAX"]
    eid = parser.parse_int(toks[1], 1, 9999)
    category = parser.parse_category(toks[2])
    limit = parser.parse_int(toks[3], 1, 20)
    if eid is None or category is None or limit is None:
        return ["ERR ARG"]
    event = store.event(eid)
    if event is None:
        return ["ERR NOT_FOUND"]
    picked = []
    for vendor in store.vendors.values():
        if vendor.category == category and eligible(vendor, event):
            picked.append(vendor)
    picked.sort(key=lambda v: (-vendor_score(v, event), v.price, v.vid))
    lines = []
    for rank, vendor in enumerate(picked[:limit], 1):
        lines.append("REC %d %d %s %d"
                     % (rank, vendor.vid, vendor.name, vendor_score(vendor, event)))
    lines.append("END %d" % min(limit, len(picked)))
    return lines
