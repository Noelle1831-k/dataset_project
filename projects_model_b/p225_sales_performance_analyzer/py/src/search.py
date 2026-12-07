"""Predicate filtering, multi-key ordering and leaderboard ranking."""

from domain import SORT_KEYS, STATUSES, REGIONS
from lexer import MAX_AMOUNT, LexError, decode_choice, decode_int

FILTER_FIELDS = ("region", "status", "min", "max", "sort", "desc", "limit")
DEFAULT_LIMIT = 50
MAX_LIMIT = 50
MAX_K = 20


def _reject_unknown(fields, allowed):
    for key in fields:
        if key not in allowed:
            raise LexError("ERR BAD_ARG", "unknown:" + key)


def parse_filter(fields):
    """Decode the optional FILTER predicate into a normalized criteria tuple."""
    _reject_unknown(fields, FILTER_FIELDS)
    region = None
    status = None
    low = 0
    high = MAX_AMOUNT
    if "region" in fields:
        region = decode_choice(fields["region"], REGIONS, "region")
    if "status" in fields:
        status = decode_choice(fields["status"], STATUSES, "status")
    if "min" in fields:
        low = decode_int(fields["min"], 0, MAX_AMOUNT, "min")
    if "max" in fields:
        high = decode_int(fields["max"], 0, MAX_AMOUNT, "max")
    if low > high:
        raise LexError("ERR BAD_ARG", "range")
    key = "ID"
    if "sort" in fields:
        key = decode_choice(fields["sort"], ("AMOUNT", "UNITS", "ID", "REP"), "sort")
    descending = 0
    if "desc" in fields:
        descending = decode_int(fields["desc"], 0, 1, "desc")
    limit = DEFAULT_LIMIT
    if "limit" in fields:
        limit = decode_int(fields["limit"], 1, MAX_LIMIT, "limit")
    return (region, status, low, high, key.lower(), descending, limit)


def matches(deal, region, status, low, high):
    """Evaluate one deal against the decoded predicate."""
    if region is not None and deal.region != region:
        return False
    if status is not None and deal.status != status:
        return False
    if deal.amount < low or deal.amount > high:
        return False
    return True


def _primary(deal, sort_key):
    """Extract the ordering attribute for the requested sort key."""
    if sort_key == "amount":
        return deal.amount
    if sort_key == "units":
        return deal.units
    if sort_key == "rep":
        return deal.rep
    return deal.deal_id


def order_deals(deals, sort_key, descending):
    """Sort by primary key then by ascending id, stably."""
    ranked = sorted(deals, key=lambda deal: deal.deal_id)
    ranked.sort(key=lambda deal: _primary(deal, sort_key), reverse=bool(descending))
    return ranked


def select(registry, fields):
    """Filter, order and truncate the registry contents."""
    region, status, low, high, sort_key, descending, limit = parse_filter(fields)
    picked = [deal for deal in registry.all_deals() if matches(deal, region, status, low, high)]
    ranked = order_deals(picked, sort_key, descending)
    return ranked[:limit]


def leaderboard(registry, fields):
    """Aggregate realized revenue per rep and rank the top K."""
    _reject_unknown(fields, ("k",))
    if "k" not in fields:
        raise LexError("ERR BAD_ARG", "missing:k")
    k = decode_int(fields["k"], 1, MAX_K, "k")
    buckets = {}
    for deal in registry.all_deals():
        if deal.status != "CLOSED":
            continue
        bucket = buckets.get(deal.rep)
        if bucket is None:
            bucket = [0, 0]
            buckets[deal.rep] = bucket
        bucket[0] += deal.amount
        bucket[1] += 1
    rows = [(rep, bucket[0], bucket[1]) for rep, bucket in buckets.items()]
    rows.sort(key=lambda row: (-row[1], -row[2], row[0]))
    return rows[:k]
