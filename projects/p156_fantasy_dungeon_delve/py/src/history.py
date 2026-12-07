import store


def can_record(game):
    return len(game.history) < store.HISTORY_LIMIT


def record_add(game, rid):
    game.history.append({"kind": "add", "id": rid})


def record_update(game, room):
    game.history.append({
        "kind": "update",
        "id": room.rid,
        "threat": room.threat,
        "reward": room.reward,
    })


def record_remove(game, room):
    game.history.append({"kind": "remove", "id": room.rid, "room": room.clone()})


def record_delve(game, room, gold, hp, dead):
    game.history.append({
        "kind": "delve",
        "id": room.rid,
        "status": room.status,
        "gold": gold,
        "hp": hp,
        "dead": dead,
    })


def undo(game):
    if len(game.history) == 0:
        return "ERR LIMIT"
    action = game.history.pop()
    kind = action["kind"]
    rid = action["id"]
    if kind == "add":
        game.remove(rid)
    elif kind == "update":
        room = game.find(rid)
        if room is None:
            return "ERR STATE"
        room.threat = action["threat"]
        room.reward = action["reward"]
    elif kind == "remove":
        game.insert(action["room"].clone())
    elif kind == "delve":
        room = game.find(rid)
        if room is None:
            return "ERR STATE"
        room.status = action["status"]
        game.gold = action["gold"]
        game.hp = action["hp"]
        game.dead = action["dead"]
    else:
        return "ERR STATE"
    return "OK UNDO " + kind.upper() + " " + rid
