"""Stateful route operations, policies and rollback orchestration."""

from lexer import CliError, parse_identifier, parse_uint, require_fields
from domain import COST_MAX, DISTANCE_MAX, build_route, render_route, route_score
import metrics
import search


class OperationEngine:
    """Translate decoded commands into mutations and canonical output lines."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _one_id(self, positionals):
        if len(positionals) != 1:
            raise CliError("SYNTAX")
        return parse_identifier(positionals[0])

    def register(self, positionals, fields):
        """Create a new route, rejecting duplicate identifiers."""
        rid = self._one_id(positionals)
        require_fields(fields, ("mode", "distance", "traffic", "cost"))
        if self.registry.has(rid):
            raise CliError("DUP_ID")
        route = build_route(rid, fields["mode"],
                            parse_uint(fields["distance"], 1, DISTANCE_MAX),
                            parse_uint(fields["traffic"], 0, 100),
                            parse_uint(fields["cost"], 0, COST_MAX))
        self.journal.record("register", rid, None)
        self.registry.put(route)
        return "OK REGISTER id=" + rid

    def update(self, positionals, fields):
        """Apply a partial, validated update to an existing route."""
        rid = self._one_id(positionals)
        if not fields:
            raise CliError("SYNTAX")
        allowed = {"mode", "distance", "traffic", "cost"}
        if any(key not in allowed for key in fields):
            raise CliError("BAD_ARGS")
        current = self.registry.get(rid)
        if current is None:
            raise CliError("NOT_FOUND")
        mode = current.mode if "mode" not in fields else fields["mode"]
        distance = current.distance if "distance" not in fields else parse_uint(fields["distance"], 1, DISTANCE_MAX)
        traffic = current.traffic if "traffic" not in fields else parse_uint(fields["traffic"], 0, 100)
        cost = current.cost if "cost" not in fields else parse_uint(fields["cost"], 0, COST_MAX)
        updated = build_route(rid, mode, distance, traffic, cost)
        self.journal.record("update", rid, current)
        self.registry.put(updated)
        return "OK UPDATE id=" + rid

    def remove(self, positionals, fields):
        """Delete one existing route while preserving an undo snapshot."""
        if fields:
            raise CliError("SYNTAX")
        rid = self._one_id(positionals)
        current = self.registry.get(rid)
        if current is None:
            raise CliError("NOT_FOUND")
        self.journal.record("remove", rid, current)
        self.registry.remove(rid)
        return "OK REMOVE id=" + rid

    def inspect(self, positionals, fields):
        """Read one route using the canonical route rendering."""
        if fields:
            raise CliError("SYNTAX")
        rid = self._one_id(positionals)
        current = self.registry.get(rid)
        if current is None:
            raise CliError("NOT_FOUND")
        return render_route(current)

    def plan(self, positionals, fields):
        """Filter, rank and cap routes under an explicit budget."""
        if positionals:
            raise CliError("SYNTAX")
        allowed = {"budget", "mode", "maxdistance", "maxtraffic", "limit"}
        if any(key not in allowed for key in fields):
            raise CliError("BAD_ARGS")
        if "budget" not in fields:
            raise CliError("SYNTAX")
        budget = parse_uint(fields["budget"], 0, COST_MAX)
        mode = None if "mode" not in fields else fields["mode"].upper()
        if mode is not None and mode not in ("WALK", "BUS", "CAR"):
            raise CliError("BAD_ARGS")
        maxdistance = DISTANCE_MAX if "maxdistance" not in fields else parse_uint(fields["maxdistance"], 0, DISTANCE_MAX)
        maxtraffic = 100 if "maxtraffic" not in fields else parse_uint(fields["maxtraffic"], 0, 100)
        limit = 5 if "limit" not in fields else parse_uint(fields["limit"], 1, 20)
        eligible, chosen = search.select_routes(self.registry.routes(), budget, mode, maxdistance, maxtraffic, limit)
        return search.render_plan(eligible, chosen, budget, route_score, render_route)

    def rollback(self, positionals, fields):
        """Undo the requested number of newest mutations."""
        if fields or len(positionals) != 1:
            raise CliError("SYNTAX")
        steps = parse_uint(positionals[0], 0, 100000)
        done = self.journal.rollback(steps, self.registry)
        return "OK ROLLBACK steps=%d remaining=%d" % (done, self.journal.depth())

    def report(self, positionals, fields):
        """Emit aggregate rollups over all live routes."""
        if positionals or fields:
            raise CliError("SYNTAX")
        return metrics.render_report(self.registry.routes())
