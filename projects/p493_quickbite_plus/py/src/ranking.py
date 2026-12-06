"""Deterministic ranking: scoring, stable insertion sort, meal-kit selection."""

AFFINITY_POINTS = 400
QUALITY_FACTOR = 10
WALLET_POINTS = 300
WALLET_PENALTY_DIV = 100
SPEED_POINTS = 200
SPEED_DIV = 5


def wallet_points(price, budget):
    """Reward dishes a user can afford, decay gently when they cannot."""
    if price <= budget:
        return WALLET_POINTS
    over = price - budget
    penalty = (over * 3) // WALLET_PENALTY_DIV
    points = WALLET_POINTS - penalty
    if points < 0:
        return 0
    return points


def speed_points(prep):
    """Faster kitchens earn more points, never below zero."""
    points = SPEED_POINTS - prep // SPEED_DIV
    if points < 0:
        return 0
    return points


def cuisine_of(store, dish):
    house = store.restaurant(dish.rid)
    if house is None:
        return ""
    return house.cuisine


def recommend_score(store, user, dish):
    affinity = 0
    if cuisine_of(store, dish) == user.cuisine:
        affinity = AFFINITY_POINTS
    quality = dish.score * QUALITY_FACTOR
    wallet = wallet_points(dish.price, user.budget)
    speed = speed_points(dish.prep)
    return affinity + quality + wallet + speed


def better_menu(left, right):
    """Menu order: score desc, price asc, id asc."""
    if left.score != right.score:
        return left.score > right.score
    if left.price != right.price:
        return left.price < right.price
    return left.did < right.did


def better_kit(left, right):
    """Kit order: score desc, prep asc, id asc."""
    if left.score != right.score:
        return left.score > right.score
    if left.prep != right.prep:
        return left.prep < right.prep
    return left.did < right.did


def better_recommend(left, right):
    if left["total"] != right["total"]:
        return left["total"] > right["total"]
    if left["dish"].score != right["dish"].score:
        return left["dish"].score > right["dish"].score
    if left["dish"].price != right["dish"].price:
        return left["dish"].price < right["dish"].price
    return left["dish"].did < right["dish"].did


def stable_order(items, better):
    """Insertion sort keeps the comparator explicit and language neutral."""
    result = list(items)
    index = 1
    while index < len(result):
        current = result[index]
        scan = index - 1
        while scan >= 0 and better(current, result[scan]):
            result[scan + 1] = result[scan]
            scan -= 1
        result[scan + 1] = current
        index += 1
    return result


def rank_recommend(store, user, dishes):
    rows = []
    for dish in dishes:
        rows.append({"dish": dish, "total": recommend_score(store, user, dish)})
    return stable_order(rows, better_recommend)


def plan_kit(store, weeks, budget):
    """Greedy meal-kit fill; skipped dishes are simply left for later."""
    candidates = stable_order(store.dishes, better_kit)
    picks = []
    spend = 0
    score_sum = 0
    limit = weeks * 4
    cursor = 0
    while cursor < len(candidates):
        if len(picks) >= limit:
            break
        dish = candidates[cursor]
        cursor += 1
        line_total = dish.price * weeks
        if spend + line_total > budget:
            continue
        picks.append((dish, weeks, line_total))
        spend += line_total
        score_sum += dish.score * weeks
    return (picks, spend, score_sum)
