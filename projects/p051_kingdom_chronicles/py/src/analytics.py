"""Aggregate kingdom statistics rendered as a single protocol line."""

from ranking import ranked, score_of


def summarize(store):
    totals = {
        "gold": 0,
        "food": 0,
        "wood": 0,
        "stone": 0,
        "army": 0,
        "territory": 0,
        "score": 0,
    }
    for realm in store.all():
        totals["gold"] += realm.gold
        totals["food"] += realm.food
        totals["wood"] += realm.wood
        totals["stone"] += realm.stone
        totals["army"] += realm.army()
        totals["territory"] += realm.territory
        totals["score"] += score_of(realm)
    return totals


def median_score(store):
    """Lower median of the score distribution, zero when no realm exists."""
    if store.count() == 0:
        return 0
    scores = []
    for realm in store.all():
        scores.append(score_of(realm))
    scores.sort()
    return scores[(len(scores) - 1) // 2]


def format_stats(store):
    realms = store.count()
    if realms == 0:
        return ("STATS kingdoms=0 gold=0 food=0 wood=0 stone=0 army=0 "
                "territory=0 avg=0 median=0 top=-")
    totals = summarize(store)
    average = totals["score"] // realms
    ordered = ranked(store)
    leader = ordered[0].kid
    return ("STATS kingdoms=" + str(realms)
            + " gold=" + str(totals["gold"])
            + " food=" + str(totals["food"])
            + " wood=" + str(totals["wood"])
            + " stone=" + str(totals["stone"])
            + " army=" + str(totals["army"])
            + " territory=" + str(totals["territory"])
            + " avg=" + str(average)
            + " median=" + str(median_score(store))
            + " top=" + leader)
