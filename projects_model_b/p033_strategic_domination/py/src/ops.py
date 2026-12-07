"""Stateful campaign operations, policy checks, and threshold rules."""
from domain import (MAX_INTEL, MAX_SUPPLY, MAX_TROOPS, TERRAINS, Territory,
                    score_of, status_of)
from journal import JournalLog
from lexer import FACTION_RE, ID_RE, ParseError, decode_int
from registry import Registry


def _keys(pairs, required, optional=()):
    allowed = set(required) | set(optional) | {"id"}
    if set(pairs) - allowed:
        raise ParseError("ARG")
    for key in required:
        if key not in pairs:
            raise ParseError("ARG")


def _num(pairs, key, low, high, default=None):
    if key not in pairs:
        if default is None:
            raise ParseError("ARG")
        return default
    value = decode_int(pairs[key])
    if value < low or value > high:
        raise ParseError("RANGE")
    return value


def _terrain(value):
    if value not in TERRAINS:
        raise ParseError("ARG")
    return value


class OperationEngine:
    """Applies mutations atomically and journals only successful states."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.round = 1
        self.name = "frontier"
        self.journal.push([], self.round)

    def _commit(self):
        self.journal.push(self.registry.all(), self.round)

    def init(self, pairs):
        name = pairs.get("name", "frontier")
        if not FACTION_RE.match(name) or set(pairs) - {"name"}:
            raise ParseError("ARG")
        self.name, self.round = name, 1
        self.registry.clear()
        self.journal = JournalLog()
        self.journal.push([], self.round)
        return f"OK INIT name={name} round=1 count=0"

    def register(self, pairs):
        _keys(pairs, ("id", "faction", "terrain", "troops", "supply"), ("intel",))
        tid, faction = pairs["id"], pairs["faction"]
        if not ID_RE.match(tid) or not FACTION_RE.match(faction):
            raise ParseError("ARG")
        item = Territory(tid, faction, _terrain(pairs["terrain"]),
                         _num(pairs, "troops", 0, MAX_TROOPS),
                         _num(pairs, "supply", 0, MAX_SUPPLY),
                         _num(pairs, "intel", 0, MAX_INTEL, 0))
        if self.registry.has(tid):
            raise ParseError("DUP")
        if not self.registry.add(item):
            raise ParseError("FULL")
        self._commit()
        return f"OK REGISTER id={tid} count={self.registry.count()}"

    def update(self, pairs):
        _keys(pairs, ("id",), ("troops", "supply", "intel", "terrain"))
        item = self.registry.get(pairs["id"])
        if item is None:
            raise ParseError("NOTFOUND")
        if len(pairs) == 1:
            raise ParseError("ARG")
        troops, supply, intel, terrain = item.troops, item.supply, item.intel, item.terrain
        if "troops" in pairs:
            troops = _num(pairs, "troops", 0, MAX_TROOPS)
        if "supply" in pairs:
            supply = _num(pairs, "supply", 0, MAX_SUPPLY)
        if "intel" in pairs:
            intel = _num(pairs, "intel", 0, MAX_INTEL)
        if "terrain" in pairs:
            terrain = _terrain(pairs["terrain"])
        item.troops, item.supply, item.intel, item.terrain = troops, supply, intel, terrain
        self._commit()
        return f"OK UPDATE id={item.tid} score={score_of(item)} status={status_of(item)}"

    def advance(self, pairs):
        _keys(pairs, ("id", "op"), ("amount",))
        item = self.registry.get(pairs["id"])
        if item is None:
            raise ParseError("NOTFOUND")
        op = pairs["op"]
        amount = _num(pairs, "amount", 10, 500, 100)
        if op == "assault":
            if item.troops < amount:
                raise ParseError("STATE")
            item.troops -= amount
            item.supply = min(MAX_SUPPLY, item.supply + amount * 2)
        elif op == "recon":
            cost = amount // 2
            if item.supply < cost:
                raise ParseError("STATE")
            item.supply -= cost
            item.intel = min(MAX_INTEL, item.intel + amount // 3)
        elif op == "fortify":
            cost = amount * 2
            if item.supply < cost:
                raise ParseError("STATE")
            item.supply -= cost
            item.troops = min(MAX_TROOPS, item.troops + amount * 3)
        else:
            raise ParseError("ARG")
        self.round += 1
        self._commit()
        return (f"OK ADVANCE id={item.tid} op={op} amount={amount} round={self.round} "
                f"score={score_of(item)} status={status_of(item)}")

    def remove(self, pairs):
        _keys(pairs, ("id",))
        if not self.registry.remove(pairs["id"]):
            raise ParseError("NOTFOUND")
        self._commit()
        return f"OK REMOVE id={pairs['id']} count={self.registry.count()}"

    def rollback(self, pairs):
        if set(pairs) - {"steps"}:
            raise ParseError("ARG")
        steps = _num(pairs, "steps", 1, 64, 1)
        restored = self.journal.rollback(steps)
        if restored is None:
            raise ParseError("EMPTY")
        self.round, items = restored
        self.registry.clear()
        for item in items:
            self.registry.add(item)
        return f"OK ROLLBACK steps={steps} round={self.round} count={self.registry.count()}"
