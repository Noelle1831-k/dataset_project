"""Predicate filtering, inclusive price scans and deterministic ranking."""

import domain
import metrics


def matching_listings(reg, cat, max_price):
    rows = []
    for listing in reg.listings.values():
        if not domain.category_matches(cat, listing["cat"]):
            continue
        if listing["price"] > max_price:
            continue
        rows.append(listing)
    return rows


def rank_rows(reg, listings):
    rows = []
    for listing in listings:
        rating = metrics.rating_bps(
            reg.player(listing["seller"])["rating_sum"],
            reg.player(listing["seller"])["rating_count"],
        )
        rows.append({"listing": listing, "rating": rating})
    rows.sort(key=lambda row: (row["listing"]["price"], -row["rating"],
                               row["listing"]["id"]))
    return rows


def query_board(reg, cat, max_price, limit):
    matched = matching_listings(reg, cat, max_price)
    ranked = rank_rows(reg, matched)
    total = len(ranked)
    return ranked[:limit], total
