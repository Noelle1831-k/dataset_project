"""Stateful travel operations, policy checks, and command responses."""
import metrics
import search
from domain import LIMITS, MODE_SET, ROUTE_FIELDS, build_route, replace_route
from journal import JournalLog
from lexer import parse_uint, valid_name


def _shape(pairs, required, optional=()):
    allowed = set(required) | set(optional)
    if any(key not in pairs for key in required):
        return "ERR ARG"
    if any(key not in allowed for key in pairs):
        return "ERR FIELD"
    return None


class OperationEngine:
    """Coordinates validation, repository mutation, and history recording."""

    def __init__(self, registry):
        self.registry = registry
        self.journal = JournalLog()

    def add(self, pairs):
        err = _shape(
            pairs,
            ("id", "from", "to", "mode", "minutes", "km", "cost", "safety"),
        )
        if err:
            return [err]
        rid, src, dst = pairs["id"], pairs["from"], pairs["to"]
        if not all(valid_name(x) for x in (rid, src, dst)):
            return ["ERR ARG"]
        mode = pairs["mode"].upper()
        numbers = {field: parse_uint(pairs[field]) for field in ROUTE_FIELDS}
        route, err = build_route(
            rid, src, dst, mode,
            numbers["minutes"], numbers["km"], numbers["cost"], numbers["safety"],
        )
        if err:
            return [err]
        err = self.registry.add(route)
        if err:
            return [err]
        self.journal.record_add(route)
        return [metrics.render_route("OK ADD", route)]

    def update(self, pairs):
        err = _shape(pairs, ("id",), ROUTE_FIELDS + ("mode",))
        if err:
            return [err]
        if len(pairs) < 2:
            return ["ERR ARG"]
        route = self.registry.get(pairs["id"])
        if route is None:
            return ["ERR NOT_FOUND"]
        updated = route.clone()
        for field, text in pairs.items():
            if field == "id":
                continue
            if field == "mode":
                updated, err = replace_route(updated, field, text.upper())
            else:
                updated, err = replace_route(updated, field, parse_uint(text))
            if err:
                return [err]
        self.registry.routes[updated.rid] = updated
        self.registry.updates += 1
        self.journal.record_update(updated)
        return [metrics.render_route("OK UPDATE", updated)]

    def remove(self, pairs):
        err = _shape(pairs, ("id",))
        if err:
            return [err]
        err = self.registry.remove(pairs["id"])
        if err:
            return [err]
        self.journal.record_remove(pairs["id"])
        return ["OK REMOVE id=" + pairs["id"]]

    def plan(self, pairs):
        err = _shape(pairs, ("from", "to"), ("mode",))
        if err:
            return [err]
        src, dst = pairs["from"], pairs["to"]
        if not valid_name(src) or not valid_name(dst) or src == dst:
            return ["ERR ARG"]
        mode = pairs.get("mode", "").upper() if "mode" in pairs else None
        if mode is not None and mode not in MODE_SET:
            return ["ERR MODE"]
        legs, err = search.plan_path(self.registry.routes, src, dst, mode)
        if err:
            return [err]
        return metrics.render_plan(src, dst, legs)

    def filter(self, pairs):
        err = _shape(
            pairs, (), ("mode", "max_minutes", "min_safety", "sort", "limit")
        )
        if err:
            return [err]
        matched, shown, err = search.filter_routes(self.registry.routes, pairs)
        if err:
            return [err]
        lines = [f"OK FILTER matched={matched} shown={len(shown)}"]
        lines.extend(metrics.render_route("ROUTE", route) for route in shown)
        lines.append(metrics.render_stats(shown))
        return lines

    def rollback(self, pairs):
        err = _shape(pairs, ("version",))
        if err:
            return [err]
        target = parse_uint(pairs["version"], 0, 1000000)
        if target is None:
            return ["ERR BOUNDS"]
        err = self.journal.restore(self.registry, target)
        if err:
            return [err]
        return [f"OK ROLLBACK version={target} count={self.registry.count()}"]
