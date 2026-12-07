"""Stateful transport operations and policy rules."""
from lexer import CliError, decode_fields, parse_id, parse_int
from domain import REGISTER_KEYS, UPDATE_KEYS, build_route, score_route, update_route
from journal import JournalLog

class OperationEngine:
    """Applies validated mutations and commits them to the journal."""
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, tokens):
        """Create a route and record its initial snapshot."""
        fields = decode_fields(tokens, REGISTER_KEYS, REGISTER_KEYS)
        route = build_route(fields)
        self.registry.add(route)
        self.journal.commit("REGISTER " + route.id)
        return "OK REGISTER {} score={}".format(route.id, score_route(route))

    def update(self, tokens):
        """Apply a validated partial update."""
        allowed = ("id",) + UPDATE_KEYS
        fields = decode_fields(tokens, allowed, ("id",))
        route_id = parse_id(fields.pop("id"))
        if not fields:
            raise CliError("ERR_ARG")
        route = update_route(self.registry.get(route_id), fields)
        self.registry.replace(route)
        self.journal.commit("UPDATE " + route_id)
        return "OK UPDATE {} score={}".format(route_id, score_route(route))

    def remove(self, tokens):
        """Remove a route and journal the removal."""
        fields = decode_fields(tokens, ("id",), ("id",))
        route_id = parse_id(fields["id"])
        self.registry.remove(route_id)
        self.journal.commit("REMOVE " + route_id)
        return "OK REMOVE {}".format(route_id)

    def rollback(self, tokens):
        """Undo a bounded number of committed mutations."""
        fields = decode_fields(tokens, ("n",), ("n",))
        steps = parse_int(fields["n"], 1, 1000)
        self.journal.rollback(steps)
        return "OK ROLLBACK {} routes={}".format(steps, self.registry.count())
