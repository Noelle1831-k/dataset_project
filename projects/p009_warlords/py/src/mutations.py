"""State-changing Warlords commands: creation, recruiting and raids."""

import history
import parser
import store


def _reject(code):
    """Return a uniform unsuccessful mutation result."""
    return False, code


def add_command(world, tokens):
    """Validate and create a province from ADD command tokens."""
    if len(tokens) != 7:
        return _reject("ARGS")
    province_id = parser.parse_positive(tokens[1])
    if province_id is None:
        return _reject("ID")
    name = tokens[2]
    owner = tokens[3]
    terrain = tokens[4]
    troops = parser.parse_amount(tokens[5])
    gold = parser.parse_amount(tokens[6])
    if not parser.is_ident(name):
        return _reject("NAME")
    if not parser.is_ident(owner):
        return _reject("OWNER")
    if not parser.is_terrain(terrain):
        return _reject("TERRAIN")
    if troops is None or troops > store.terrain_capacity(terrain):
        return _reject("TROOPS")
    if gold is None:
        return _reject("GOLD")
    if store.get_province(world, province_id) is not None:
        return _reject("DUP_ID")
    if store.province_count(world) >= store.MAX_PROVINCES:
        return _reject("CAPACITY")
    history.record(world)
    store.add_record(world, province_id, name, owner, terrain, troops, gold)
    return True, "ADD %d" % province_id


def _find_target(world, tokens):
    """Resolve the shared BUILD province id validation."""
    if len(tokens) != 3:
        return None, _reject("ARGS")
    province_id = parser.parse_positive(tokens[1])
    if province_id is None:
        return None, _reject("ID")
    province = store.get_province(world, province_id)
    if province is None:
        return None, _reject("ID_NOT_FOUND")
    return province, None


def build_command(world, tokens):
    """Recruit a bounded number of soldiers for gold at one province."""
    province, error = _find_target(world, tokens)
    if error is not None:
        return error
    requested = parser.parse_positive(tokens[2])
    if requested is None:
        return _reject("TROOPS")
    room = store.terrain_capacity(province["terrain"]) - province["troops"]
    if room <= 0:
        return _reject("NO_CAPACITY")
    affordable = province["gold"] // 3
    recruited = min(requested, room, affordable)
    if recruited <= 0:
        return _reject("NO_GOLD")
    cost = recruited * 3
    history.record(world)
    province["troops"] += recruited
    province["gold"] -= cost
    message = "BUILD %d %d %d %d %d" % (
        province["id"], recruited, cost, province["troops"], province["gold"])
    return True, message


def _combat_power(source, target, sent):
    """Compute both integer combat totals without floating-point math."""
    attack = sent * 2 + store.terrain_attack(source["terrain"])
    defense = target["troops"] + store.terrain_defense(target["terrain"])
    return attack, defense


def raid_command(world, tokens):
    """Resolve one deterministic raid and apply all resulting state edits."""
    if len(tokens) != 4:
        return _reject("ARGS")
    source_id = parser.parse_positive(tokens[1])
    target_id = parser.parse_positive(tokens[2])
    sent = parser.parse_positive(tokens[3])
    if source_id is None or target_id is None:
        return _reject("ID")
    if sent is None:
        return _reject("TROOPS")
    if source_id == target_id:
        return _reject("SAME_OWNER")
    source = store.get_province(world, source_id)
    target = store.get_province(world, target_id)
    if source is None or target is None:
        return _reject("ID_NOT_FOUND")
    if source["owner"] == target["owner"]:
        return _reject("SAME_OWNER")
    if sent > source["troops"]:
        return _reject("TROOPS")
    attack, defense = _combat_power(source, target, sent)
    history.record(world)
    source["troops"] -= sent
    if attack > defense:
        losses = defense // 3 + 1
        survivors = sent - losses
        if survivors < 0:
            survivors = 0
        loot = target["gold"]
        target["owner"] = source["owner"]
        target["troops"] = survivors
        target["gold"] = 0
        result = "win"
        captured = 1
    else:
        remaining_losses = attack // 2
        target["troops"] -= remaining_losses
        if target["troops"] < 0:
            target["troops"] = 0
        result = "lose"
        captured = 0
        loot = 0
    message = "RAID %d %d %s %d %d" % (
        source_id, target_id, result, captured, loot)
    return True, message
