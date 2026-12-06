"""Read-only queries: detail lookup, top-K and threat range scans."""

import ranking
import store


def enemy_detail(state, enemy_id):
    enemy = store.find_enemy(state, enemy_id)
    if enemy is None:
        return ["ERR NO_TARGET"]
    return [
        "ENEMY %d hp=%d/%d armor=%d threat=%d alive=%d"
        % (
            enemy["id"],
            enemy["hp"],
            enemy["max_hp"],
            enemy["armor"],
            enemy["threat"],
            enemy["alive"],
        )
    ]


def top_report(state, k):
    picked = ranking.top_k(state, k)
    if picked is None:
        return ["ERR RANGE"]
    lines = []
    place = 1
    for enemy in picked:
        lines.append("TOP %d %d %d" % (place, enemy["id"], enemy["threat"]))
        place += 1
    lines.append("END TOP %d" % len(picked))
    return lines


def range_report(state, low, high):
    if low > high:
        return ["ERR RANGE"]
    hits = []
    for enemy in store.alive_enemies(state):
        if low <= enemy["threat"] <= high:
            hits.append(enemy)
    hits.sort(key=lambda record: record["id"])
    lines = []
    for enemy in hits:
        lines.append("RANGE %d %d" % (enemy["id"], enemy["threat"]))
    lines.append("END RANGE %d" % len(hits))
    return lines


def dispatch(state, tokens, parse_int):
    if len(tokens) < 2:
        return ["ERR ARGS"]
    verb = tokens[1]
    if verb == "TOP":
        if len(tokens) != 3:
            return ["ERR ARGS"]
        k = parse_int(tokens[2])
        if k is None:
            return ["ERR ARGS"]
        return top_report(state, k)
    if verb == "RANGE":
        if len(tokens) != 4:
            return ["ERR ARGS"]
        low = parse_int(tokens[2])
        high = parse_int(tokens[3])
        if low is None or high is None:
            return ["ERR ARGS"]
        return range_report(state, low, high)
    if len(tokens) == 2:
        enemy_id = parse_int(tokens[1])
        if enemy_id is None:
            return ["ERR ARGS"]
        return enemy_detail(state, enemy_id)
    return ["ERR QUERY"]
