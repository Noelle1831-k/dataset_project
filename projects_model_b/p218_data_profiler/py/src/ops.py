"""Stateful dataset mutations, capacity policy and rollback handling."""

from domain import MAX_SAMPLES, apply_append, apply_replace, build_dataset
from lexer import CommandError, decode_id, decode_int, decode_label, decode_value, require, reject_unknown


class OperationEngine:
    """Coordinates validated mutations with the registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, params):
        """Create an empty named dataset."""
        reject_unknown(params, {"id", "name", "group"})
        require(params, ("id", "name"))
        ident = decode_id(params["id"])
        name = decode_label(params["name"])
        group = decode_label(params.get("group", "default"))
        dataset = build_dataset(ident, name, group)
        if self.registry.get(ident) is not None:
            raise CommandError("EXISTS")
        self.journal.record("REGISTER " + ident, self.registry)
        self.registry.add(dataset)
        return "OK REGISTER id={} name={} group={}".format(ident, name, group)

    def update(self, params):
        """Append a sample or replace one indexed sample."""
        reject_unknown(params, {"id", "add", "index", "value"})
        require(params, ("id",))
        ident = decode_id(params["id"])
        dataset = self.registry.get(ident)
        if dataset is None:
            raise CommandError("NOT_FOUND")
        if "add" in params and "index" not in params and "value" not in params:
            value = decode_value(params["add"])
            if len(dataset.values) >= MAX_SAMPLES:
                raise CommandError("LIMIT")
            self.journal.record("UPDATE " + ident, self.registry)
            apply_append(dataset, value)
        elif "index" in params and "value" in params and "add" not in params:
            index = decode_int(params["index"], "index", 1, MAX_SAMPLES)
            value = decode_value(params["value"])
            if index > len(dataset.values):
                raise CommandError("NOT_FOUND")
            self.journal.record("UPDATE " + ident, self.registry)
            apply_replace(dataset, index, value)
        else:
            raise CommandError("BAD_ARG")
        present = sum(1 for value in dataset.values if value is not None)
        return "OK UPDATE id={} count={} present={}".format(ident, len(dataset.values), present)

    def remove(self, params):
        """Delete a dataset, freeing its id for later registration."""
        reject_unknown(params, {"id"})
        require(params, ("id",))
        ident = decode_id(params["id"])
        if self.registry.get(ident) is None:
            raise CommandError("NOT_FOUND")
        self.journal.record("REMOVE " + ident, self.registry)
        self.registry.remove(ident)
        return "OK REMOVE id={}".format(ident)

    def rollback(self, params):
        """Replay a stored snapshot without adding a new checkpoint."""
        reject_unknown(params, {"steps"})
        require(params, ("steps",))
        steps = decode_int(params["steps"], "steps", 1, 2500)
        restored = self.journal.undo(steps, self.registry)
        return "OK ROLLBACK steps={} restored={}".format(steps, restored)
