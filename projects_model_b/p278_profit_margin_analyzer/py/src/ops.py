"""Stateful ledger operations, policy checks, and threshold annotations."""

from lexer import ensure_keys, read_int
from domain import (MAX_AMOUNT, MAX_ENTITIES, build_entity, valid_id)


def render_entity(prefix, entity):
    """Canonical single-line projection shared by mutation responses."""
    return ("%s id=%s revenue=%d cost=%d profit=%d margin_bps=%d grade=%s alert=%s"
            % (prefix, entity.id, entity.revenue, entity.cost, entity.profit,
               entity.bps, entity.grade, entity.alert))


class OperationEngine:
    """Applies validated mutations while maintaining registry and undo history."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _id(self, params):
        raw = params.get("id")
        if raw is None or not valid_id(raw):
            return None, "ERR ARG"
        return raw, None

    def register(self, params):
        error = ensure_keys(params, {"id", "revenue", "cost"})
        if error:
            return [error]
        entity_id, error = self._id(params)
        if error:
            return [error]
        revenue, error = read_int(params, "revenue", required=True, minimum=0,
                                   maximum=MAX_AMOUNT)
        if error:
            return [error]
        cost, error = read_int(params, "cost", required=True, minimum=0,
                               maximum=MAX_AMOUNT)
        if error:
            return [error]
        if self.registry.contains(entity_id):
            return ["ERR DUPLICATE"]
        if self.registry.count() >= MAX_ENTITIES:
            return ["ERR CAPACITY"]
        entity = build_entity(entity_id, revenue, cost)
        if not self.registry.add(entity):
            return ["ERR DUPLICATE"]
        self.journal.record_register(entity)
        return [render_entity("OK REGISTER", entity)]

    def update(self, params):
        error = ensure_keys(params, {"id", "revenue", "cost"})
        if error:
            return [error]
        entity_id, error = self._id(params)
        if error:
            return [error]
        if "revenue" not in params and "cost" not in params:
            return ["ERR ARG"]
        current = self.registry.find(entity_id)
        if current is None:
            return ["ERR NOT_FOUND"]
        revenue, error = read_int(params, "revenue", default=current.revenue,
                                   minimum=0, maximum=MAX_AMOUNT)
        if error:
            return [error]
        cost, error = read_int(params, "cost", default=current.cost,
                               minimum=0, maximum=MAX_AMOUNT)
        if error:
            return [error]
        updated = build_entity(entity_id, revenue, cost)
        self.journal.record_update(current, updated)
        self.registry.replace(updated)
        return [render_entity("OK UPDATE", updated)]

    def remove(self, params):
        error = ensure_keys(params, {"id"})
        if error:
            return [error]
        entity_id, error = self._id(params)
        if error:
            return [error]
        entity = self.registry.find(entity_id)
        if entity is None:
            return ["ERR NOT_FOUND"]
        self.journal.record_remove(entity)
        self.registry.remove(entity_id)
        return ["OK REMOVE id=%s" % entity_id]

    def rollback(self, params):
        error = ensure_keys(params, {"steps"})
        if error:
            return [error]
        steps, error = read_int(params, "steps", default=1, minimum=1,
                                maximum=MAX_ENTITIES)
        if error:
            return [error]
        ok, error = self.journal.rollback(self.registry, steps)
        if not ok:
            return [error]
        return ["OK ROLLBACK steps=%d remaining=%d" % (steps, self.registry.count())]
