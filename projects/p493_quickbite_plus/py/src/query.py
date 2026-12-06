"""Listing, filtering and top-K projections rendered as protocol lines."""

from ranking import better_menu, plan_kit, rank_recommend, stable_order


def menu_lines(store, rid, max_price, limit):
    pool = []
    for dish in store.dishes:
        if dish.rid != rid:
            continue
        if dish.price > max_price:
            continue
        pool.append(dish)
    ranked = stable_order(pool, better_menu)
    rows = []
    for dish in ranked[:limit]:
        rows.append("DISH %s %s %s %d %d %d" % (
            dish.did, dish.rid, dish.name, dish.price, dish.score, dish.prep))
    return (rows, len(rows))


def recommend_lines(store, user, k):
    ranked = rank_recommend(store, user, store.dishes)
    rows = []
    count = 0
    for entry in ranked:
        if count >= k:
            break
        dish = entry["dish"]
        rows.append("REC %s %d %d %d" % (dish.did, entry["total"], dish.price, dish.score))
        count += 1
    return (rows, len(rows))


def kit_lines(store, weeks, budget):
    picks, spend, score_sum = plan_kit(store, weeks, budget)
    rows = []
    for dish, qty, line_total in picks:
        rows.append("ITEM %s %d %d" % (dish.did, qty, line_total))
    tail = "END %d %d %d" % (len(picks), spend, score_sum)
    return (rows, tail)
