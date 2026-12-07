"""State transitions for battles, economy actions, and deterministic AI turns."""

from store import terrain_bonus, recount, find_region, neighbor_ids, get_faction


def battle(game, source, target, sent):
    attack = sent * 100 + source["income"] * 2 + (game["turn"] % 3) * 4
    defend = target["troops"] * 100 + target["defense"] * 13 + terrain_bonus(target["terrain"]) * 9 + (game["turn"] % 2) * 3
    if attack > defend:
        survivors = sent - target["troops"] // 2
        if survivors < 1:
            survivors = 1
        previous_owner = target["owner"]
        target["owner"] = source["owner"]
        target["troops"] = survivors
        source["troops"] -= sent
        return True, previous_owner
    target["troops"] = max(1, target["troops"] - sent // 4)
    source["troops"] -= sent
    return False, target["owner"]


def march_text(prefix, payload):
    return (prefix + " from=" + str(payload["from"]) + " to=" + str(payload["to"]) +
            " result=" + payload["result"] + " owner=" + payload["owner"] +
            " troops=" + str(payload["troops"]) + " attacker=" + str(payload["attacker"]) +
            " turn=" + str(payload["turn"]))


def do_march(game, source_id, target_id, sent):
    source = find_region(game, source_id)
    if source is None:
        return "ERR UNKNOWN_TERRITORY", None
    target = find_region(game, target_id)
    if target is None:
        return "ERR UNKNOWN_TERRITORY", None
    if source["owner"] != "P1":
        return "ERR NOT_OWNER", None
    if source_id == target_id:
        return "ERR SAME_TERRITORY", None
    if target_id not in source["neighbors"]:
        return "ERR NOT_ADJACENT", None
    if sent <= 0:
        return "ERR RANGE", None
    if sent >= source["troops"]:
        return "ERR NOT_ENOUGH_TROOPS", None
    if target["owner"] == source["owner"]:
        previous_owner = target["owner"]
        target["troops"] += sent
        source["troops"] -= sent
        recount(game)
        payload = {"from": source_id, "to": target_id, "result": "MOVE", "owner": target["owner"],
                   "troops": target["troops"], "attacker": source["troops"], "turn": game["turn"],
                   "previous": previous_owner}
        return None, payload
    captured, previous_owner = battle(game, source, target, sent)
    recount(game)
    payload = {"from": source_id, "to": target_id, "result": "CAPTURE" if captured else "REPELLED",
               "owner": target["owner"], "troops": target["troops"], "attacker": source["troops"],
               "turn": game["turn"], "previous": previous_owner}
    return None, payload


def do_recruit(game, territory_id, amount):
    region = find_region(game, territory_id)
    if region is None:
        return "ERR UNKNOWN_TERRITORY", None
    if region["owner"] != "P1":
        return "ERR NOT_OWNER", None
    if amount <= 0 or amount > 50:
        return "ERR RANGE", None
    faction = get_faction(game, "P1")
    cost = amount * 3
    if faction["gold"] < cost:
        return "ERR NOT_ENOUGH_GOLD", None
    faction["gold"] -= cost
    region["troops"] += amount
    recount(game)
    return None, {"id": territory_id, "troops": region["troops"], "gold": faction["gold"]}


def do_fortify(game, territory_id, points):
    region = find_region(game, territory_id)
    if region is None:
        return "ERR UNKNOWN_TERRITORY", None
    if region["owner"] != "P1":
        return "ERR NOT_OWNER", None
    if points <= 0 or points > 10:
        return "ERR RANGE", None
    if region["defense"] >= 60:
        return "ERR DEFENSE_CAP", None
    faction = get_faction(game, "P1")
    cost = points * 5
    if faction["gold"] < cost:
        return "ERR NOT_ENOUGH_GOLD", None
    faction["gold"] -= cost
    region["defense"] = min(60, region["defense"] + points)
    return None, {"id": territory_id, "defense": region["defense"], "gold": faction["gold"]}


def choose_ai_move(game, owner):
    best = None
    for source in game["regions"]:
        if source["owner"] != owner or source["troops"] < 6:
            continue
        for target_id in source["neighbors"]:
            target = find_region(game, target_id)
            if target is None or target["owner"] == owner:
                continue
            priority = target["defense"] * 5 + target["troops"] * 2 - terrain_bonus(target["terrain"]) * 3
            candidate = (priority, target_id, source["id"], source, target)
            if best is None or candidate[:3] < best[:3]:
                best = candidate
    return best


def ai_phase(game):
    lines = []
    for owner in ("A1", "A2"):
        choice = choose_ai_move(game, owner)
        if choice is None:
            continue
        source = choice[3]
        target = choice[4]
        sent = source["troops"] * 3 // 5
        if sent < 2:
            sent = 2
        if sent >= source["troops"]:
            sent = source["troops"] - 1
        captured, previous_owner = battle(game, source, target, sent)
        recount(game)
        payload = {"from": source["id"], "to": target["id"], "result": "CAPTURE" if captured else "REPELLED",
                   "owner": target["owner"], "troops": target["troops"], "attacker": source["troops"],
                   "turn": game["turn"], "previous": previous_owner}
        lines.append(march_text("AI MARCH", payload))
    return lines


def do_step(game):
    if game["turn"] >= game["max_turns"]:
        return "ERR MAX_TURNS", None, 0, []
    game["turn"] += 1
    p1_gain = get_faction(game, "P1")["income"]
    for faction in game["factions"]:
        faction["gold"] += faction["income"]
    recount(game)
    ai_lines = ai_phase(game)
    return None, p1_gain, len(ai_lines), ai_lines
