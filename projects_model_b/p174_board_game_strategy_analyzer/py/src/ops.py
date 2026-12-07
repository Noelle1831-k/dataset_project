"""Stateful mutation operations and domain policy gates."""
from lexer import CliError, as_int, require
from domain import ARCHETYPES, check_delta, make_strategy, public_row
class OperationEngine:
    """Coordinates registry, journal and validated commands."""
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
    def register(self, fields):
        require(fields, ("id", "name", "archetype", "games", "wins"))
        sid, name = fields["id"], fields["name"]
        arch = fields["archetype"].upper()
        try:
            item = make_strategy(sid, name, arch, as_int(fields["games"]), as_int(fields["wins"]))
        except ValueError as exc:
            raise CliError(str(exc))
        if self.registry.get(sid) is not None:
            raise CliError("ERR DOMAIN")
        self.journal.record(self.registry)
        self.registry.put(item)
        return [f"OK REGISTERED {sid}"]
    def update(self, fields):
        require(fields, ("id", "games", "wins"))
        sid = fields["id"]
        item = self.registry.get(sid)
        if item is None:
            raise CliError("ERR NOT_FOUND")
        try:
            ng, nw = check_delta(item["games"], item["wins"], as_int(fields["games"]), as_int(fields["wins"]))
            updated = make_strategy(sid, item["name"], item["archetype"], ng, nw)
        except ValueError as exc:
            raise CliError(str(exc))
        self.journal.record(self.registry)
        self.registry.put(updated)
        return [f"OK UPDATED {sid} rate={updated['rate']} games={ng} wins={nw}"]
    def remove(self, fields):
        require(fields, ("id",))
        sid = fields["id"]
        if self.registry.get(sid) is None:
            raise CliError("ERR NOT_FOUND")
        self.journal.record(self.registry)
        self.registry.remove(sid)
        return [f"OK REMOVED {sid}"]
    def rollback(self, fields):
        require(fields, ("n",))
        try:
            steps = as_int(fields["n"])
        except ValueError as exc:
            raise CliError(str(exc))
        if steps < 0:
            raise CliError("ERR ARG")
        actual = self.journal.rollback(self.registry, steps)
        return [f"OK ROLLED_BACK n={actual} depth={self.journal.depth()}"]
    def detail(self, fields):
        require(fields, ("id",))
        item = self.registry.get(fields["id"])
        if item is None:
            raise CliError("ERR NOT_FOUND")
        return [f"OK STRATEGY {public_row(item)}"]
