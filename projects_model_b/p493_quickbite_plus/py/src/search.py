"""Predicate scans, deterministic multi-key ordering, and plan selection."""

import domain


def matches(dish, max_price, min_rating, cuisine, diet, active):
    if dish.price > max_price or dish.rating < min_rating:
        return False
    if dish.active != active:
        return False
    if cuisine is not None and dish.cuisine != cuisine:
        return False
    if diet is not None and dish.diet != diet:
        return False
    return True


def filter_dishes(reg, max_price, min_rating, cuisine, diet, active, sort_name, order):
    """Scan the registry, then order by the requested key with id tie-breaks."""
    rows = [dish for dish in reg.ordered_dishes()
            if matches(dish, max_price, min_rating, cuisine, diet, active)]
    if sort_name == "id":
        rows.sort(key=lambda dish: dish.id, reverse=(order == "desc"))
        return rows
    rows.sort(key=lambda dish: dish.id)
    if sort_name == "rating":
        rows.sort(key=lambda dish: dish.rating, reverse=(order == "desc"))
    elif sort_name == "price":
        rows.sort(key=lambda dish: dish.price, reverse=(order == "desc"))
    elif sort_name == "prep":
        rows.sort(key=lambda dish: dish.prep, reverse=(order == "desc"))
    else:
        rows.sort(key=lambda dish: dish.value(), reverse=(order == "desc"))
    return rows


def plan_key(dish):
    """Min-sort key: best value, best rating, cheapest, fastest, then id."""
    return (-dish.value(), -dish.rating, dish.price, dish.prep, dish.id)


def select_plan(reg, budget, count, cuisine, diet, fee):
    """Greedy budget fill; each pass rechecks affordability of every candidate."""
    remaining = budget - fee
    candidates = [dish for dish in reg.active_dishes()
                  if (cuisine is None or dish.cuisine == cuisine)
                  and (diet is None or dish.diet == diet)]
    chosen = []
    spend = 0
    value = 0
    for _ in range(count):
        affordable = [dish for dish in candidates
                      if dish.price <= remaining and dish.id not in {item.id for item in chosen}]
        if not affordable:
            break
        best = min(affordable, key=plan_key)
        chosen.append(best)
        remaining -= best.price
        spend += best.price
        value += best.value()
    return chosen, spend, value
