"""Deterministic multi-key ordering: keyword ranking, price scans and TOP scores."""

import query
import store


def composite_score(product):
    """Integer-only desirability score blending rating, buzz and value."""
    effective = store.effective_rating(product)
    review_avg = store.review_avg_bp(product)
    best = store.best_price(product)
    bonus = 1000 - best // 50
    if bonus < 0:
        bonus = 0
    buzz = product["reviews"] * 20
    if buzz > 2000:
        buzz = 2000
    return effective * 4 + review_avg * 3 + buzz + bonus


def search_order(pool):
    """Best-rated matches first; cheaper then lexicographically smaller id breaks ties."""
    pool.sort(key=lambda p: (-store.effective_rating(p), store.best_price(p), p["id"]))
    return pool


def filter_order(pool):
    pool.sort(key=lambda p: (store.best_price(p), -store.effective_rating(p), p["id"]))
    return pool


def top_products(state, k, category):
    pool = query.eligible(state, category)
    pool.sort(
        key=lambda p: (
            -composite_score(p),
            -p["reviews"],
            store.best_price(p),
            p["id"],
        )
    )
    if len(pool) > k:
        return pool[:k]
    return pool
