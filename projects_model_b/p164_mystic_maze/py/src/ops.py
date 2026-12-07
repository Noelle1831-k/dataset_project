"""Stateful maze operations: registration, movement, combat and upgrades."""

from domain import MAX_ARMOR, MAX_POWER, STATUS_FALLEN, THREAT_KINDS, build_hero
from lexer import CommandError, parse_id, parse_uint, reject_extra, require_keys


class OperationEngine:
    """Applies policy-checked mutations against a Registry."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _record(self, op):
        self.journal.record(op, self.registry.snapshot())

    def _live_hero(self, params):
        require_keys(params, ("id",))
        hero_id = parse_id(params["id"])
        hero = self.registry.find(hero_id)
        if hero is None:
            raise CommandError("NO_HERO")
        if not hero.alive():
            raise CommandError("HERO_FALLEN")
        return hero

    def register(self, params):
        require_keys(params, ("id", "hp", "power", "armor"))
        reject_extra(params, ("id", "hp", "power", "armor", "cell"))
        hero_id = parse_id(params["id"])
        if self.registry.has(hero_id):
            raise CommandError("DUP_ID")
        hp = parse_uint(params["hp"], 1, 999)
        power = parse_uint(params["power"], 1, 999)
        armor = parse_uint(params["armor"], 0, 999)
        cell = parse_uint(params["cell"], 0, 99) if "cell" in params else 0
        hero = build_hero(hero_id, hp, power, armor, cell)
        self._record("REGISTER")
        self.registry.add(hero)
        return [f"OK REGISTER id={hero_id} cell={cell} hp={hp}"]

    def move(self, params):
        require_keys(params, ("id", "dir", "steps"))
        reject_extra(params, ("id", "dir", "steps"))
        hero = self._live_hero(params)
        direction = params["dir"].upper()
        if direction not in ("N", "S", "E", "W"):
            raise CommandError("BAD_ARG")
        steps = parse_uint(params["steps"], 1, 9)
        floor = hero.floor()
        room = hero.room()
        if direction == "N":
            floor -= steps
        elif direction == "S":
            floor += steps
        elif direction == "W":
            room -= steps
        else:
            room += steps
        if floor < 0 or floor >= 10 or room < 0 or room >= 10:
            raise CommandError("WALL")
        self._record("MOVE")
        hero.cell = floor * 10 + room
        hero.moves += 1
        return [f"OK MOVE id={hero.hero_id} cell={hero.cell} floor={floor} room={room}"]

    def engage(self, params):
        require_keys(params, ("id", "threat", "kind"))
        reject_extra(params, ("id", "threat", "kind"))
        hero = self._live_hero(params)
        threat = parse_uint(params["threat"], 1, 99)
        kind = params["kind"].lower()
        if kind not in THREAT_KINDS:
            raise CommandError("BAD_ARG")
        damage = (threat * THREAT_KINDS[kind]) // 10000 - hero.armor
        if damage < 1:
            damage = 1
        self._record("ENGAGE")
        hero.hp = max(0, hero.hp - damage)
        hero.kills += 1
        hero.score += threat * 10 + hero.power
        if hero.hp == 0:
            hero.status = STATUS_FALLEN
        return [
            f"OK ENGAGE id={hero.hero_id} damage={damage} hp={hero.hp} "
            f"kills={hero.kills} score={hero.score} status={hero.status}"
        ]

    def upgrade(self, params):
        require_keys(params, ("id", "power", "armor"))
        reject_extra(params, ("id", "power", "armor"))
        hero = self._live_hero(params)
        power_delta = parse_uint(params["power"], 0, 50)
        armor_delta = parse_uint(params["armor"], 0, 50)
        if power_delta + armor_delta < 1:
            raise CommandError("BAD_ARG")
        cost = power_delta * 3 + armor_delta * 2
        if hero.score < cost:
            raise CommandError("INSUFFICIENT")
        self._record("UPGRADE")
        hero.power = min(MAX_POWER, hero.power + power_delta)
        hero.armor = min(MAX_ARMOR, hero.armor + armor_delta)
        hero.score -= cost
        return [f"OK UPGRADE id={hero.hero_id} power={hero.power} armor={hero.armor} score={hero.score}"]
