"""Undo snapshots and inverse state replay."""

from store import Entity

MAX_HISTORY = 1024


def capture(game):
    """Make an immutable snapshot without copying the history itself."""
    rows = []
    for entity in game.entities:
        rows.append((entity.id, entity.kind, entity.x, entity.y,
                     entity.hp, entity.atk, entity.gold, entity.alive))
    return {
        "width": game.width, "height": game.height,
        "hero_hp": game.hero_hp, "hero_max": game.hero_max,
        "hero_atk": game.hero_atk, "pos_x": game.pos_x, "pos_y": game.pos_y,
        "gold": game.gold, "turns": game.turns, "kills": game.kills,
        "entities": rows,
    }


def push_history(game):
    """Save the state immediately before a successful mutation."""
    if len(game.history) >= MAX_HISTORY:
        game.history.pop(0)
    game.history.append(capture(game))


def restore(game, snapshot):
    """Replay a captured state while preserving the undo stack."""
    game.width = snapshot["width"]
    game.height = snapshot["height"]
    game.hero_hp = snapshot["hero_hp"]
    game.hero_max = snapshot["hero_max"]
    game.hero_atk = snapshot["hero_atk"]
    game.pos_x = snapshot["pos_x"]
    game.pos_y = snapshot["pos_y"]
    game.gold = snapshot["gold"]
    game.turns = snapshot["turns"]
    game.kills = snapshot["kills"]
    restored = []
    for row in snapshot["entities"]:
        entity = Entity(*row[:7])
        entity.alive = row[7]
        restored.append(entity)
    game.entities = restored


def run_undo(game, tokens):
    """Parse and apply UNDO [N], returning output lines."""
    from parser import parse_int, in_range
    if not game.inited:
        return ["ERR NO_INIT"]
    if len(tokens) not in (1, 2):
        return ["ERR BAD_COUNT"]
    amount = 1
    if len(tokens) == 2:
        amount = parse_int(tokens[1])
        if amount is None:
            return ["ERR BAD_INT"]
        if not in_range(amount, 1, 1000):
            return ["ERR BAD_COUNT"]
    if amount > len(game.history):
        return ["ERR NO_UNDO"]
    for _ in range(amount):
        restore(game, game.history.pop())
    return ["OK UNDO %d turn=%d" % (amount, game.turns)]
