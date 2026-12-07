from ranking import score_of


def stats(store, args):
    if not store.active:
        return ["ERR UNINIT"]
    if len(args) != 0:
        return ["ERR ARG"]
    count = len(store.realms)
    owners = [0, 0, 0]
    troops = 0
    gold = 0
    defense = 0
    troop_values = []
    best = None
    best_score = -1
    for realm in store.realms:
        if 0 <= realm.owner < 3:
            owners[realm.owner] += 1
        troops += realm.troops
        gold += realm.gold
        defense += realm.defense
        troop_values.append(realm.troops)
        current = score_of(realm)
        if current > best_score or (current == best_score and realm.rid < best.rid):
            best = realm
            best_score = current
    mean = troops // count if count else 0
    troop_values.sort()
    median = troop_values[(count - 1) // 2] if count else 0
    best_id = best.rid if best is not None else 0
    best_value = best_score if best_score > 0 else 0
    line = "STATS " + str(store.turn) + " " + str(count)
    line += " " + str(owners[1]) + " " + str(owners[2]) + " " + str(owners[0])
    line += " " + str(troops) + " " + str(gold) + " " + str(defense)
    line += " " + str(mean) + " " + str(median)
    line += " " + str(best_id) + " " + str(best_value)
    return [line]


def summary_counts(store):
    result = {"player": 0, "enemy": 0, "neutral": 0}
    for realm in store.realms:
        if realm.owner == 1:
            result["player"] += 1
        elif realm.owner == 2:
            result["enemy"] += 1
        else:
            result["neutral"] += 1
    return result
