from parser import parse_int
from query import find_owned


def score_of(realm):
    return realm.troops * 3 + realm.gold * 2 + realm.defense * 5


def rank(store, args):
    if not store.active:
        return ["ERR UNINIT"]
    if len(args) != 1:
        return ["ERR ARG"]
    limit = parse_int(args[0])
    if limit is None or limit < 1 or limit > 1000:
        return ["ERR ARG"]
    rows = find_owned(store)
    rows.sort(key=lambda realm: (-score_of(realm), realm.rid))
    if len(rows) > limit:
        rows = rows[:limit]
    out = ["RANK " + str(len(rows))]
    for realm in rows:
        out.append(str(realm.rid) + " " + str(score_of(realm)))
    return out


def leader(store):
    if not store.realms:
        return None
    best = store.realms[0]
    best_score = score_of(best)
    for realm in store.realms[1:]:
        current = score_of(realm)
        if current > best_score or (current == best_score and realm.rid < best.rid):
            best = realm
            best_score = current
    return best
