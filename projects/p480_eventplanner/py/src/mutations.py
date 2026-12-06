"""Create and update state transitions with invariant checks."""

import parser
import store as store_mod


def cmd_event(store, hist, toks):
    if len(toks) != 7:
        return ["ERR SYNTAX"]
    eid = parser.parse_int(toks[1], 1, 9999)
    etype = parser.parse_event_type(toks[2])
    guests = parser.parse_int(toks[3], 1, 100000)
    budget = parser.parse_int(toks[4], 1, 100000000)
    date = parser.parse_int(toks[5], 20000101, 20991231)
    req_ok, reqs = parser.parse_requirements(toks[6])
    if None in (eid, etype, guests, budget, date) or not req_ok:
        return ["ERR ARG"]
    if store.event(eid) is not None:
        return ["ERR DUP_ID"]
    if len(store.events) >= store_mod.MAX_EVENTS:
        return ["ERR LIMIT"]
    hist.push(store)
    event = store_mod.Event(eid, etype, guests, budget, date, reqs)
    store.add_event(event)
    return ["OK EVENT %d" % eid]


def cmd_vendor(store, hist, toks):
    if len(toks) != 8:
        return ["ERR SYNTAX"]
    vid = parser.parse_int(toks[1], 1, 9999)
    category = parser.parse_category(toks[2])
    name = parser.parse_name(toks[3])
    price = parser.parse_int(toks[4], 1, 100000000)
    capacity = parser.parse_int(toks[5], 1, 100000)
    rating = parser.parse_int(toks[6], 0, 10000)
    tags = parser.parse_tags(toks[7])
    if None in (vid, category, name, price, capacity, rating, tags):
        return ["ERR ARG"]
    if store.vendor(vid) is not None:
        return ["ERR DUP_ID"]
    if len(store.vendors) >= store_mod.MAX_VENDORS:
        return ["ERR LIMIT"]
    hist.push(store)
    vendor = store_mod.Vendor(vid, category, name, price, capacity, rating, tags)
    store.add_vendor(vendor)
    return ["OK VENDOR %d %s" % (vid, category)]


def cmd_remove(store, hist, toks):
    if len(toks) != 2:
        return ["ERR SYNTAX"]
    vid = parser.parse_int(toks[1], 1, 9999)
    if vid is None:
        return ["ERR ARG"]
    if store.vendor(vid) is None:
        return ["ERR NOT_FOUND"]
    hist.push(store)
    del store.vendors[vid]
    return ["OK REMOVE %d" % vid]


def cmd_update(store, hist, toks):
    if len(toks) != 5:
        return ["ERR SYNTAX"]
    vid = parser.parse_int(toks[1], 1, 9999)
    price = parser.parse_int(toks[2], 1, 100000000)
    capacity = parser.parse_int(toks[3], 1, 100000)
    rating = parser.parse_int(toks[4], 0, 10000)
    if None in (vid, price, capacity, rating):
        return ["ERR ARG"]
    vendor = store.vendor(vid)
    if vendor is None:
        return ["ERR NOT_FOUND"]
    hist.push(store)
    vendor.price = price
    vendor.capacity = capacity
    vendor.rating = rating
    return ["OK UPDATE %d" % vid]
