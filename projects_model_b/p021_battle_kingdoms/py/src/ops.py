"""Stateful kingdom operations: founding, construction, training and raids."""
from domain import (
    BUILD_CAP,
    BUILD_FIELD,
    KINDS,
    RESOURCE_CAP,
    STATUS_FALLEN,
    TERRAIN_BP,
    TERRAINS,
    UNIT_CAP,
    UNIT_FIELD,
    UNITS,
    build_price,
    make_kingdom,
    recruit_price,
    scaled_strength,
)
from lexer import BUILD_LIMIT, RECRUIT_LIMIT, ArgError, parse_choice, parse_int, parse_name, require_args


def _require_active(registry, name):
    """Resolve a kingdom that must exist and must not have fallen."""
    kingdom = registry.lookup(name)
    if kingdom is None:
        raise ArgError("NOT_FOUND")
    if kingdom.status == STATUS_FALLEN:
        raise ArgError("FALLEN")
    return kingdom


def _charge(kingdom, bill):
    """Validate a three-resource bill without mutating the treasury."""
    if kingdom.gold < bill[0]:
        raise ArgError("GOLD")
    if kingdom.wood < bill[1]:
        raise ArgError("WOOD")
    if kingdom.stone < bill[2]:
        raise ArgError("STONE")


def _settle_status(kingdom):
    """Mark a kingdom fallen once it has neither troops nor walls."""
    if kingdom.total_troops() == 0 and kingdom.walls == 0:
        kingdom.status = STATUS_FALLEN


def _loot(winner, loser):
    """Transfer a fixed share of the loser's stores, capped by storage."""
    shares = []
    for field in ("gold", "wood", "stone"):
        raw = getattr(loser, field) * 3000 // 10000
        room = RESOURCE_CAP - getattr(winner, field)
        gain = raw if raw < room else room
        if gain < 0:
            gain = 0
        setattr(loser, field, getattr(loser, field) - gain)
        setattr(winner, field, getattr(winner, field) + gain)
        shares.append(gain)
    return tuple(shares)


def init_kingdom(registry, journal, tokens):
    """Found a new kingdom with a starting treasury."""
    require_args(tokens, 4)
    name = parse_name(tokens[0])
    gold = parse_int(tokens[1], 0, RESOURCE_CAP)
    wood = parse_int(tokens[2], 0, RESOURCE_CAP)
    stone = parse_int(tokens[3], 0, RESOURCE_CAP)
    if registry.lookup(name) is not None:
        raise ArgError("EXISTS")
    journal.capture("INIT:" + name, registry)
    registry.insert(make_kingdom(name, gold, wood, stone))
    registry.tick += 1
    return ["OK INIT {0} tick={1}".format(name, registry.tick)]


def build(registry, journal, tokens):
    """Spend resources to raise a batch of buildings."""
    require_args(tokens, 3)
    name = parse_name(tokens[0])
    kind = parse_choice(tokens[1], KINDS, "KIND")
    count = parse_int(tokens[2], 1, BUILD_LIMIT)
    kingdom = _require_active(registry, name)
    field = BUILD_FIELD[kind]
    if getattr(kingdom, field) + count > BUILD_CAP:
        raise ArgError("LIMIT")
    bill = build_price(kind, count)
    _charge(kingdom, bill)
    journal.capture("BUILD:" + name, registry)
    setattr(kingdom, field, getattr(kingdom, field) + count)
    kingdom.gold -= bill[0]
    kingdom.wood -= bill[1]
    kingdom.stone -= bill[2]
    registry.tick += 1
    return ["OK BUILD {0} {1} {2} tick={3}".format(name, kind, count, registry.tick)]


def recruit(registry, journal, tokens):
    """Spend resources to train a batch of units."""
    require_args(tokens, 3)
    name = parse_name(tokens[0])
    unit = parse_choice(tokens[1], UNITS, "UNIT")
    count = parse_int(tokens[2], 1, RECRUIT_LIMIT)
    kingdom = _require_active(registry, name)
    field = UNIT_FIELD[unit]
    if getattr(kingdom, field) + count > UNIT_CAP:
        raise ArgError("LIMIT")
    bill = recruit_price(unit, count)
    _charge(kingdom, bill)
    journal.capture("RECRUIT:" + name, registry)
    setattr(kingdom, field, getattr(kingdom, field) + count)
    kingdom.gold -= bill[0]
    kingdom.wood -= bill[1]
    kingdom.stone -= bill[2]
    registry.tick += 1
    return ["OK RECRUIT {0} {1} {2} tick={3}".format(name, unit, count, registry.tick)]


def raid(registry, journal, tokens):
    """Resolve one deterministic battle between two kingdoms."""
    require_args(tokens, 3)
    atk_name = parse_name(tokens[0])
    def_name = parse_name(tokens[1])
    terrain = parse_choice(tokens[2], TERRAINS, "TERRAIN")
    attacker = _require_active(registry, atk_name)
    defender = registry.lookup(def_name)
    if defender is None:
        raise ArgError("NOT_FOUND")
    if defender.status == STATUS_FALLEN:
        raise ArgError("FALLEN")
    if atk_name == def_name:
        raise ArgError("SELF_RAID")
    if attacker.attack_power() == 0:
        raise ArgError("NO_TROOPS")
    atk_bp, def_bp = TERRAIN_BP[terrain]
    atk_str = scaled_strength(attacker.attack_power(), atk_bp)
    def_str = scaled_strength(defender.defense_power(), def_bp)
    high = max(atk_str, def_str)
    low = min(atk_str, def_str)
    closeness = 0 if high == 0 else low * 10000 // high
    win = atk_str > def_str
    winner_loss = 1000 + closeness * 2000 // 10000
    loser_loss = 2500 + closeness * 3000 // 10000
    atk_before = attacker.total_troops()
    def_before = defender.total_troops()
    journal.capture("RAID:{0}>{1}".format(atk_name, def_name), registry)
    if win:
        attacker.apply_losses(winner_loss)
        defender.apply_losses(loser_loss)
        attacker.raids_won += 1
        defender.raids_lost += 1
        shares = _loot(attacker, defender)
    else:
        attacker.apply_losses(loser_loss)
        defender.apply_losses(winner_loss)
        defender.raids_won += 1
        attacker.raids_lost += 1
        shares = (0, 0, 0)
    _settle_status(attacker)
    _settle_status(defender)
    registry.tick += 1
    atk_loss = atk_before - attacker.total_troops()
    def_loss = def_before - defender.total_troops()
    return [
        "OK RAID {0} {1} outcome={2} terrain={3} atk_str={4} def_str={5} "
        "loot={6}/{7}/{8} atk_loss={9} def_loss={10} tick={11}".format(
            atk_name,
            def_name,
            "WIN" if win else "LOSS",
            terrain,
            atk_str,
            def_str,
            shares[0],
            shares[1],
            shares[2],
            atk_loss,
            def_loss,
            registry.tick,
        )
    ]


def rollback(registry, journal, tokens):
    """Replay the journal backwards by an explicit number of transactions."""
    require_args(tokens, 1)
    steps = parse_int(tokens[0], 1, 9999)
    reverted = journal.rollback(steps, registry)
    return ["OK ROLLBACK reverted={0} tick={1}".format(reverted, registry.tick)]
