"""Stateful warlord operations, economy policy and battle resolution."""
from domain import (MAX_LEVEL, attack_modifier, build_warlord,
                    capacity, defense_modifier)
from journal import JOURNAL_LIMIT
from lexer import (MAX_GOLD, MAX_ID, MAX_TROOPS, in_range, parse_id,
                   parse_int, parse_terrain, valid_name)
from registry import Registry


def _integer_arg(token, low, high):
    value = parse_int(token)
    if value is None:
        return None, "ARGS"
    if not in_range(value, low, high):
        return None, "RANGE"
    return value, None


class OperationEngine:
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        if len(args) != 5:
            return "ARGS", None
        ident, code = _integer_arg(args[0], 1, MAX_ID)
        if code:
            return code, None
        if not valid_name(args[1]):
            return "NAME", None
        terrain = parse_terrain(args[2])
        if terrain is None:
            return "TERRAIN", None
        gold, code = _integer_arg(args[3], 0, MAX_GOLD)
        if code:
            return code, None
        troops, code = _integer_arg(args[4], 0, MAX_TROOPS)
        if code:
            return code, None
        if self.registry.get(ident) is not None:
            return "EXISTS", None
        if not self.registry.has_capacity():
            return "CAPACITY", None
        self.journal.record_register(ident)
        entity = build_warlord(ident, args[1], terrain, gold, troops)
        self.registry.add(entity)
        return None, (f"OK REGISTERED id={ident} name={args[1]} terrain={terrain} "
                      f"power={entity.power()}")

    def recruit(self, args):
        if len(args) != 2:
            return "ARGS", None
        ident, code = _integer_arg(args[0], 1, MAX_ID)
        if code:
            return code, None
        units, code = _integer_arg(args[1], 1, MAX_TROOPS)
        if code:
            return code, None
        entity = self.registry.get(ident)
        if entity is None:
            return "NOT_FOUND", None
        if not entity.active:
            return "STATE", None
        cost = units * 5
        if entity.gold < cost:
            return "FUNDS", None
        if entity.troops + units > capacity(entity.level):
            return "LIMIT", None
        self.journal.record_single(entity)
        entity.gold -= cost
        entity.troops += units
        return None, (f"OK RECRUITED id={ident} units={units} gold={entity.gold} "
                      f"troops={entity.troops} power={entity.power()}")

    def upgrade(self, args):
        if len(args) != 1:
            return "ARGS", None
        ident, code = _integer_arg(args[0], 1, MAX_ID)
        if code:
            return code, None
        entity = self.registry.get(ident)
        if entity is None:
            return "NOT_FOUND", None
        if not entity.active:
            return "STATE", None
        if entity.level >= MAX_LEVEL:
            return "LIMIT", None
        cost = entity.level * 200
        if entity.gold < cost:
            return "FUNDS", None
        self.journal.record_single(entity)
        entity.gold -= cost
        entity.level += 1
        return None, (f"OK UPGRADED id={ident} level={entity.level} "
                      f"gold={entity.gold} power={entity.power()}")

    def march(self, args):
        if len(args) != 3:
            return "ARGS", None
        attacker_id, code = _integer_arg(args[0], 1, MAX_ID)
        if code:
            return code, None
        target_id, code = _integer_arg(args[1], 1, MAX_ID)
        if code:
            return code, None
        sent, code = _integer_arg(args[2], 1, 9999)
        if code:
            return code, None
        if attacker_id == target_id:
            return "ARGS", None
        attacker = self.registry.get(attacker_id)
        target = self.registry.get(target_id)
        if attacker is None or target is None:
            return "NOT_FOUND", None
        if not attacker.active or not target.active:
            return "STATE", None
        if sent > attacker.troops:
            return "TROOPS", None
        attack = sent * attacker.level * attack_modifier(attacker.terrain)
        defense = target.troops * target.level * defense_modifier(target.terrain)
        self.journal.record_pair(attacker, target)
        if attack > defense:
            spoil = target.gold // 2
            attacker.gold += spoil
            attacker.troops -= sent
            attacker.territory += target.territory
            attacker.wins += 1
            target.gold -= spoil
            target.troops = 0
            target.territory = 0
            target.losses += 1
            target.active = False
            return None, (f"OK MARCH winner={attacker_id} loser={target_id} "
                          f"spoil={spoil} attack={attack} defense={defense} "
                          f"winner_power={attacker.power()}")
        casualties = min(target.troops, (sent * attacker.level) // 4)
        attacker.troops -= sent
        attacker.losses += 1
        target.troops -= casualties
        target.wins += 1
        return None, (f"OK MARCH winner={target_id} loser={attacker_id} "
                      f"casualties={casualties} attack={attack} defense={defense} "
                      f"winner_power={target.power()}")

    def rollback(self, args):
        if len(args) != 1:
            return "ARGS", None
        steps, code = _integer_arg(args[0], 1, JOURNAL_LIMIT)
        if code:
            return code, None
        if steps > self.journal.size():
            return "EMPTY", None
        self.journal.replay(self.registry, steps)
        return None, (f"OK ROLLBACK steps={steps} remaining={self.journal.size()} "
                      f"total={self.registry.count()}")
