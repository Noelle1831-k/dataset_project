def stats_report(store):
    active = store.active_heroes()
    power_total = 0
    score_total = 0
    for hero in active:
        power_total += hero.power
        score_total += hero.score
    count = len(active)
    average = power_total // count if count > 0 else 0
    best = None
    for hero in active:
        if best is None:
            best = hero
        elif hero.score > best.score:
            best = hero
        elif hero.score == best.score and hero.id < best.id:
            best = hero
    best_id = best.id if best is not None else "NONE"
    best_score = best.score if best is not None else 0
    return "STATS %d %d %d %d %s %d" % (
        count, power_total, average, score_total, best_id, best_score)


def count_active(store):
    total = 0
    for hero in store.heroes:
        if hero.active:
            total += 1
    return total


def total_score(store):
    total = 0
    for hero in store.active_heroes():
        total += hero.score
    return total
