"""Stateful placement, linking, removal and rollback policy rules."""

from domain import build_tile, parse_kind
from lexer import decode_uint, require_id


class EngineError(Exception):
    """An expected domain rejection rendered as one canonical ERR line."""

    def __init__(self, line):
        super().__init__(line)
        self.line = line


class OperationEngine:
    """Coordinate a registry and its mutation journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def ensure_active(self):
        """Raise the stable state error when INIT has not run."""
        if not self.registry.active:
            raise EngineError("ERR STATE")

    def init(self, fields):
        """Reset the map and clear every history snapshot."""
        width = decode_uint(fields["width"], "width", 1, 50)
        height = decode_uint(fields["height"], "height", 1, 50)
        budget = decode_uint(fields["budget"], "budget", 1, 9999)
        self.registry.reset(width, height, budget)
        self.journal.clear()
        return ["OK INIT width={} height={} budget={}".format(
            width, height, budget)]

    def place(self, fields):
        """Validate policy and insert one in-bounds, unoccupied tile."""
        self.ensure_active()
        tile_id = require_id(fields, "id")
        kind = parse_kind(fields["kind"])
        if kind is None:
            raise EngineError("ERR KIND K={}".format(fields["kind"]))
        x = decode_uint(fields["x"], "x")
        y = decode_uint(fields["y"], "y")
        value = decode_uint(fields["value"], "value", 0, 1000)
        risk = decode_uint(fields["risk"], "risk", 0, 100)
        if x >= self.registry.width or y >= self.registry.height:
            raise EngineError("ERR BOUNDS id={}".format(tile_id))
        if self.registry.get(tile_id) is not None:
            raise EngineError("ERR DUP id={}".format(tile_id))
        for other in self.registry.tiles.values():
            if other.x == x and other.y == y:
                raise EngineError("ERR OCCUPIED x={} y={}".format(x, y))
        tile = build_tile(tile_id, kind, x, y, value, risk)
        cost = tile.cost()
        if cost > self.registry.remaining():
            raise EngineError("ERR BUDGET needed={} remaining={}".format(
                cost, self.registry.remaining()))
        self.journal.push(self.registry)
        self.registry.add(tile)
        return ["OK PLACE id={} cost={} score={}".format(
            tile_id, cost, tile.score(0))]

    def link(self, fields):
        """Connect two eligible tiles with a unique short edge."""
        self.ensure_active()
        first = require_id(fields, "from")
        second = require_id(fields, "to")
        if first == second:
            raise EngineError("ERR ARG field=to")
        for tile_id in (first, second):
            if self.registry.get(tile_id) is None:
                raise EngineError("ERR NOT_FOUND id={}".format(tile_id))
        one = self.registry.get(first)
        two = self.registry.get(second)
        distance = abs(one.x - two.x) + abs(one.y - two.y)
        if distance > 3:
            raise EngineError("ERR RANGE distance={}".format(distance))
        if self.registry.has_link(first, second):
            raise EngineError("ERR LINKED from={} to={}".format(first, second))
        self.journal.push(self.registry)
        self.registry.link(first, second)
        return ["OK LINK from={} to={} links={}".format(
            first, second, len(self.registry.links))]

    def remove(self, fields):
        """Delete a tile, its incident links and its reserved budget."""
        self.ensure_active()
        tile_id = require_id(fields, "id")
        if self.registry.get(tile_id) is None:
            raise EngineError("ERR NOT_FOUND id={}".format(tile_id))
        self.journal.push(self.registry)
        freed, removed = self.registry.remove(tile_id)
        return ["OK REMOVE id={} freed={} links_removed={}".format(
            tile_id, freed, removed)]

    def rollback(self, fields):
        """Rewind a bounded number of successful mutations."""
        self.ensure_active()
        steps = decode_uint(fields.get("steps", "1"), "steps", 1, 20)
        if self.journal.size() == 0:
            raise EngineError("ERR EMPTY")
        actual = self.journal.rollback(self.registry, steps)
        return ["OK ROLLBACK steps={} cells={}".format(
            actual, len(self.registry.tiles))]
