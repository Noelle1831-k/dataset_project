import history
import store


def _blocked(game):
    if not game.ready:
        return "ERR STATE"
    if game.dead:
        return "ERR DEAD"
    if not history.can_record(game):
        return "ERR LIMIT"
    return None


def add_room(game, rid, depth, threat, reward):
    problem = _blocked(game)
    if problem is not None:
        return problem
    if game.find(rid) is not None:
        return "ERR EXISTS"
    if len(game.rooms) >= game.capacity:
        return "ERR FULL"
    room = store.Room(rid, depth, threat, reward)
    game.insert(room)
    history.record_add(game, rid)
    return "OK ADD " + rid


def update_room(game, rid, threat, reward):
    problem = _blocked(game)
    if problem is not None:
        return problem
    room = game.find(rid)
    if room is None:
        return "ERR NOTFOUND"
    if room.status != store.STATUS_UNEXPLORED:
        return "ERR STATE"
    history.record_update(game, room)
    room.threat = threat
    room.reward = reward
    return "OK UPDATE " + rid


def remove_room(game, rid):
    problem = _blocked(game)
    if problem is not None:
        return problem
    room = game.find(rid)
    if room is None:
        return "ERR NOTFOUND"
    snapshot = room.clone()
    game.remove(rid)
    history.record_remove(game, snapshot)
    return "OK REMOVE " + rid


def delve(game, rid, power):
    problem = _blocked(game)
    if problem is not None:
        return problem
    room = game.find(rid)
    if room is None:
        return "ERR NOTFOUND"
    if room.status != store.STATUS_UNEXPLORED:
        return "ERR STATE"
    history.record_delve(game, room, game.gold, game.hp, game.dead)
    if power >= room.threat:
        loot = room.reward + room.depth * 10
        damage = room.threat // 4
        room.status = store.STATUS_CLEARED
        game.gold += loot
        result = "CLEARED"
    else:
        loot = 0
        damage = room.threat - power
        if damage < 1:
            damage = 1
        room.status = store.STATUS_FAILED
        result = "FAILED"
    game.hp -= damage
    if game.hp <= 0:
        game.hp = 0
        game.dead = True
    return "OK " + result + " " + rid + " +" + str(loot) + " -" + str(damage) + " gold=" + str(game.gold) + " hp=" + str(game.hp)
