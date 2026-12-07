from store import HISTORY_LIMIT, restore, snapshot


def depth(game):
    return len(game["history"])


def record(game, name):
    if depth(game) >= HISTORY_LIMIT:
        del game["history"][0]
    entry = (snapshot(game), name)
    game["history"].append(entry)


def has_snapshot(game):
    if depth(game) <= 0:
        return False
    return True


def undo(game):
    if not has_snapshot(game):
        return None
    entry = game["history"].pop()
    restore(game, entry[0])
    return entry[1]


def clear(game):
    while depth(game) > 0:
        game["history"].pop()
