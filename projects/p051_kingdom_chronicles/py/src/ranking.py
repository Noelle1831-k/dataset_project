"""Deterministic scoring and multi-key ranking."""

def score_of(realm):
    return (realm.gold + realm.food + realm.wood + realm.stone
            + 10 * realm.territory
            + 6 * realm.army()
            + 8 * realm.buildings()
            + 15 * realm.techs())


def rank_key(realm):
    """Ascending key: highest score, widest realm, largest army, then id."""
    return (-score_of(realm), -realm.territory, -realm.army(), realm.kid)


def ranked(store):
    realms = store.all()
    realms.sort(key=rank_key)
    return realms


def top_k(store, limit):
    ordered = ranked(store)
    if limit > len(ordered):
        limit = len(ordered)
    return ordered[:limit]


def rank_lines(store, limit):
    ordered = top_k(store, limit)
    lines = []
    position = 0
    for realm in ordered:
        position += 1
        lines.append("RANK " + str(position) + " " + realm.kid + " "
                     + str(score_of(realm)) + " " + str(realm.territory))
    lines.append("TOTAL " + str(len(ordered)))
    return lines
