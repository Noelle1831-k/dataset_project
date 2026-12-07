"""Create, move, and combat state transitions with invariant checks."""

from parser import parse_int, valid_id, in_range
from store import Entity, find_entity, MAX_ENTITIES
from history import push_history


def add_entity(game, tokens):
    """Validate and insert one monster or treasure."""
    if not game.inited:
        return ["ERR NO_INIT"]
    if len(tokens) != 8:
        return ["ERR BAD_ARGS"]
    entity_id = tokens[1]
    kind = tokens[2]
    values = []
    for text in tokens[3:]:
        number = parse_int(text)
        if number is None:
            return ["ERR BAD_INT"]
        values.append(number)
    if not valid_id(entity_id):
        return ["ERR BAD_ID"]
    if find_entity(game, entity_id) is not None:
        return ["ERR DUP_ID"]
    if kind != "M" and kind != "T":
        return ["ERR BAD_TYPE"]
    x, y, hp, atk, gold = values
    if not in_range(x, 0, game.width - 1) or not in_range(y, 0, game.height - 1):
        return ["ERR OUT_OF_BOUNDS"]
    if kind == "M":
        if hp < 1 or atk < 1 or gold < 0:
            return ["ERR BAD_VALUE"]
    else:
        if hp != 0 or atk != 0 or gold < 1:
            return ["ERR BAD_VALUE"]
    if len(game.entities) >= MAX_ENTITIES:
        return ["ERR CAPACITY"]
    push_history(game)
    game.entities.append(Entity(entity_id, kind, x, y, hp, atk, gold))
    return ["OK ADD " + entity_id]


def move_hero(game, tokens):
    """Move the hero, collecting treasure on the destination tile."""
    if not game.inited:
        return ["ERR NO_INIT"]
    if len(tokens) != 2:
        return ["ERR BAD_ARGS"]
    direction = tokens[1]
    if direction not in ("U", "D", "L", "R"):
        return ["ERR BAD_DIR"]
    if game.hero_hp <= 0:
        return ["ERR HERO_DEAD"]
    push_history(game)
    if direction == "U" and game.pos_y > 0:
        game.pos_y -= 1
    elif direction == "D" and game.pos_y < game.height - 1:
        game.pos_y += 1
    elif direction == "L" and game.pos_x > 0:
        game.pos_x -= 1
    elif direction == "R" and game.pos_x < game.width - 1:
        game.pos_x += 1
    game.turns += 1
    for entity in game.entities:
        if entity.alive and entity.kind == "T":
            if entity.x == game.pos_x and entity.y == game.pos_y:
                entity.alive = False
                game.gold += entity.gold
    return ["OK MOVE %d %d" % (game.pos_x, game.pos_y)]


def attack_monster(game, tokens):
    """Apply one deterministic combat exchange."""
    if not game.inited:
        return ["ERR NO_INIT"]
    if len(tokens) != 2:
        return ["ERR BAD_ARGS"]
    entity_id = tokens[1]
    if not valid_id(entity_id):
        return ["ERR BAD_ID"]
    if game.hero_hp <= 0:
        return ["ERR HERO_DEAD"]
    monster = find_entity(game, entity_id)
    if monster is None or not monster.alive:
        return ["ERR NOT_FOUND"]
    if monster.kind != "M":
        return ["ERR NOT_MONSTER"]
    distance = abs(monster.x - game.pos_x) + abs(monster.y - game.pos_y)
    if distance > 1:
        return ["ERR NOT_ADJACENT"]
    push_history(game)
    game.turns += 1
    monster.hp -= game.hero_atk
    if monster.hp <= 0:
        monster.hp = 0
        monster.alive = False
        game.kills += 1
        game.gold += monster.gold
        return ["OK ATTACK %s KILL %d" % (entity_id, monster.gold)]
    game.hero_hp -= monster.atk
    if game.hero_hp <= 0:
        game.hero_hp = 0
        return ["OK ATTACK %s HIT %d 0 DEAD" % (entity_id, monster.hp)]
    return ["OK ATTACK %s HIT %d %d" % (entity_id, monster.hp, game.hero_hp)]
