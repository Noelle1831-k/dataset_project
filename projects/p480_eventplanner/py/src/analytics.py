"""Integer aggregate statistics over a deterministic plan."""

import parser
import ranking


def median_price(prices):
    """Floor median; even counts average the two middle values."""
    if not prices:
        return 0
    ordered = sorted(prices)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def cmd_stats(store, toks):
    if len(toks) != 2:
        return ["ERR SYNTAX"]
    eid = parser.parse_int(toks[1], 1, 9999)
    if eid is None:
        return ["ERR ARG"]
    event = store.event(eid)
    if event is None:
        return ["ERR NOT_FOUND"]
    assigned, missed, remaining = ranking.plan_event(store, event)
    prices = []
    top_rating = 0
    for _category, vendor in assigned:
        prices.append(vendor.price)
        if vendor.rating > top_rating:
            top_rating = vendor.rating
    count = len(prices)
    spent = event.budget - remaining
    util = spent * 10000 // event.budget
    mean = spent // count if count > 0 else 0
    return ["STATS %d %d %d %d %d %d %d %d %d %d %d"
            % (eid, event.guests, event.budget, len(event.reqs), count,
               spent, remaining, util, mean, median_price(prices), top_rating)]
