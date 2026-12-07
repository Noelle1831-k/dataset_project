"""Predicate matching, ID lookups, and inclusive rectangle scans."""

from parser import parse_int, valid_id, in_range
from store import find_entity, sorted_entities
from ranking import top_monsters


def format_entity(entity):
    return "ENTITY %s %s %d %d %d %d %d" % (
        entity.id, entity.kind, entity.x, entity.y,
        entity.hp, entity.atk, entity.gold,
    )


def emit_entities(entities):
    lines = [format_entity(entity) for entity in entities]
    lines.append("END %d" % len(entities))
    return lines


def run_query(game, tokens):
    """Dispatch QUERY subcommands while keeping output deterministic."""
    if not game.inited:
        return ["ERR NO_INIT"]
    if len(tokens) < 2:
        return ["ERR BAD_ARGS"]
    mode = tokens[1]
    if mode in ("ALL", "MONSTERS", "TREASURES"):
        if len(tokens) != 2:
            return ["ERR BAD_ARGS"]
        kind = None
        if mode == "MONSTERS":
            kind = "M"
        elif mode == "TREASURES":
            kind = "T"
        return emit_entities(sorted_entities(game, kind, True))
    if mode == "ID":
        if len(tokens) != 3:
            return ["ERR BAD_ARGS"]
        if not valid_id(tokens[2]):
            return ["ERR BAD_ID"]
        entity = find_entity(game, tokens[2])
        if entity is None or not entity.alive:
            return ["END 0"]
        return emit_entities([entity])
    if mode == "RANGE":
        if len(tokens) != 6:
            return ["ERR BAD_ARGS"]
        numbers = []
        for text in tokens[2:]:
            number = parse_int(text)
            if number is None:
                return ["ERR BAD_INT"]
            numbers.append(number)
        x1, y1, x2, y2 = numbers
        if not in_range(x1, 0, game.width - 1) or not in_range(x2, 0, game.width - 1):
            return ["ERR BAD_RANGE"]
        if not in_range(y1, 0, game.height - 1) or not in_range(y2, 0, game.height - 1):
            return ["ERR BAD_RANGE"]
        if x1 > x2 or y1 > y2:
            return ["ERR BAD_RANGE"]
        chosen = []
        for entity in sorted_entities(game, None, True):
            if x1 <= entity.x <= x2 and y1 <= entity.y <= y2:
                chosen.append(entity)
        return emit_entities(chosen)
    if mode == "RANK":
        if len(tokens) != 3:
            return ["ERR BAD_ARGS"]
        amount = parse_int(tokens[2])
        if amount is None:
            return ["ERR BAD_INT"]
        if not in_range(amount, 1, 100):
            return ["ERR BAD_COUNT"]
        return top_monsters(game, amount)
    return ["ERR BAD_MODE"]
