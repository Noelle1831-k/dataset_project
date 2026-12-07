"""Deterministic spend aggregation and top-K category ranking."""

import parser


def collect_spend(store):
    """Total expense cents per category, keyed by category name."""
    spend = {}
    for ent in store.items.values():
        if ent.kind != "exp":
            continue
        spend[ent.cat] = spend.get(ent.cat, 0) + ent.amount
    return spend


def usage_bps(spent, limit):
    """Budget utilisation in basis points; zero when no limit is configured."""
    if limit <= 0:
        return 0
    return spent * 10000 // limit


def rank_rows(store, k):
    spend = collect_spend(store)
    pairs = sorted(spend.items(), key=lambda row: (-row[1], row[0]))
    total = sum(spend.values())
    lines = []
    for index, pair in enumerate(pairs[:k], 1):
        cat = pair[0]
        amount = pair[1]
        limit = store.limit_of(cat)
        lines.append("%d %s %d %d %d" % (index, cat, amount, limit, usage_bps(amount, limit)))
    lines.append("SUM %d" % total)
    return lines


def run_rank(store, toks):
    if len(toks) != 2:
        return ("E_ARG", [])
    k = parser.parse_int(toks[1])
    if k is None or k < 1 or k > 100:
        return ("E_ARG", [])
    return (None, rank_rows(store, k))
