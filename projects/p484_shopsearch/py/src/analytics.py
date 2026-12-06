"""Aggregate catalog statistics with integer means and a lower-median price."""

import query
import store


def summarize(state, category):
    pool = query.eligible(state, category)
    count = len(pool)
    if count == 0:
        return {
            "count": 0,
            "min": 0,
            "max": 0,
            "avg": 0,
            "median": 0,
            "avg_rating": 0,
            "offers": 0,
        }
    prices = []
    rating_total = 0
    for product in pool:
        prices.append(store.best_price(product))
        rating_total += store.effective_rating(product)
    prices.sort()
    total = sum(prices)
    return {
        "count": count,
        "min": prices[0],
        "max": prices[-1],
        "avg": total // count,
        "median": prices[(count - 1) // 2],
        "avg_rating": rating_total // count,
        "offers": query.total_offers(state, category),
    }


def stats_line(state, category):
    summary = summarize(state, category)
    return "STATS {} {} {} {} {} {} {}".format(
        summary["count"],
        summary["min"],
        summary["max"],
        summary["avg"],
        summary["median"],
        summary["avg_rating"],
        summary["offers"],
    )
