"""Undo stack: record action inverses and replay them in LIFO order."""


def push_spawn(game, tid):
    game.history.append({"kind": "SPAWN", "id": tid})


def push_shot(game, target):
    game.history.append(
        {
            "kind": "SHOT",
            "id": target["id"],
            "hp": target["hp"],
            "shots": target["shots"],
            "hits": target["hits"],
            "score": target["score"],
            "gscore": game.score,
            "gshots": game.shots,
            "ghits": game.hits,
        }
    )


def depth(game):
    return len(game.history)


def apply_shot_undo(game, record):
    target = game.find(record["id"])
    if target is None:
        return False
    target["hp"] = record["hp"]
    target["shots"] = record["shots"]
    target["hits"] = record["hits"]
    target["score"] = record["score"]
    game.score = record["gscore"]
    game.shots = record["gshots"]
    game.hits = record["ghits"]
    return True


def cmd_undo(game, toks):
    if not game.ready:
        return ["ERR NO_INIT"]
    if len(toks) != 1:
        return ["ERR BAD_ARGS"]
    if not game.history:
        return ["ERR EMPTY_STACK"]
    record = game.history.pop()
    if record["kind"] == "SPAWN":
        game.remove(record["id"])
        return ["OK UNDO SPAWN %d" % record["id"]]
    if not apply_shot_undo(game, record):
        return ["ERR NO_TARGET"]
    return ["OK UNDO SHOT %d" % record["id"]]
