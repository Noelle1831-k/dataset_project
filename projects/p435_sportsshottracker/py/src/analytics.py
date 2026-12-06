from store import points_for_type


ZONE_NAMES = ("PAINT", "MID", "LONG", "DEEP")


def zone_index(distance):
    if distance <= 3:
        return 0
    if distance <= 15:
        return 1
    if distance <= 23:
        return 2
    return 3


def aggregate_players(shots):
    players = {}
    for shot in shots:
        name = shot["player"]
        if name not in players:
            players[name] = {
                "player": name,
                "attempts": 0,
                "made": 0,
                "points": 0,
            }
        agg = players[name]
        agg["attempts"] += 1
        if shot["made"] == 1:
            agg["made"] += 1
            agg["points"] += points_for_type(shot["type"])
    for agg in players.values():
        attempts = agg["attempts"]
        agg["acc_bp"] = (agg["made"] * 10000) // attempts if attempts else 0
    return players


def shot_stats(shots):
    attempts = 0
    made = 0
    points = 0
    distance_sum = 0
    zones = [[0, 0] for _ in ZONE_NAMES]
    for shot in shots:
        attempts += 1
        distance_sum += shot["distance"]
        slot = zones[zone_index(shot["distance"])]
        slot[0] += 1
        if shot["made"] == 1:
            made += 1
            points += points_for_type(shot["type"])
            slot[1] += 1
    ordered = sorted(shots, key=lambda item: item["seq"])
    current_streak = 0
    best_streak = 0
    for shot in ordered:
        if shot["made"] == 1:
            current_streak += 1
            if current_streak > best_streak:
                best_streak = current_streak
        else:
            current_streak = 0
    accuracy = (made * 10000) // attempts if attempts else 0
    average = (distance_sum * 100) // attempts if attempts else 0
    return {
        "attempts": attempts,
        "made": made,
        "points": points,
        "distance_sum": distance_sum,
        "acc_bp": accuracy,
        "avg_dist_x100": average,
        "streak": best_streak,
        "zones": zones,
    }


def stats_for_scope(store, scope):
    shots = store.active()
    if scope != "*":
        shots = [shot for shot in shots if shot["player"] == scope]
        if not shots:
            return None
    return shot_stats(shots)


def print_stats(scope, stats):
    zones = stats["zones"]
    print(
        "STATS {} attempts={} made={} points={} acc_bp={} avg_dist_x100={} streak={}".format(
            scope,
            stats["attempts"],
            stats["made"],
            stats["points"],
            stats["acc_bp"],
            stats["avg_dist_x100"],
            stats["streak"],
        )
    )
    for index, name in enumerate(ZONE_NAMES):
        print("ZONE {} {} {}".format(name, zones[index][0], zones[index][1]))
    best = -1
    best_made = -1
    best_attempts = -1
    for index, slot in enumerate(zones):
        if slot[1] > best_made or (slot[1] == best_made and slot[0] > best_attempts):
            best = index
            best_made = slot[1]
            best_attempts = slot[0]
    if stats["attempts"] == 0:
        print("HOT NONE")
    else:
        print("HOT {}".format(ZONE_NAMES[best]))
