"""Stateful operations, validation policy and rollback triggers."""
from domain import WEIGHT_MAX, WEIGHT_MIN, changed_sample, make_sample
from lexer import (
    LexError,
    ensure_keys,
    parse_identifier,
    parse_int,
)


class OperationEngine:
    """Apply validated mutations to a registry and its journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, pairs):
        ensure_keys(pairs, required=("id", "group", "value"), optional=("weight",))
        sample_id = parse_identifier(pairs["id"], 32)
        group = parse_identifier(pairs["group"], 24)
        value = parse_int(pairs["value"], -1000000, 1000000)
        weight = parse_int(pairs.get("weight", "1"), WEIGHT_MIN, WEIGHT_MAX)
        if self.registry.contains(sample_id):
            raise LexError("DUPLICATE")
        sample = make_sample(sample_id, group, value, weight)
        self.registry.add(sample)
        self.journal.record_register(sample)
        return "OK REGISTERED id={} score={}".format(sample_id, sample.score)

    def update(self, pairs):
        ensure_keys(pairs, required=("id",), optional=("value", "weight"))
        if "value" not in pairs and "weight" not in pairs:
            raise LexError("ARG")
        sample_id = parse_identifier(pairs["id"], 32)
        current = self.registry.get(sample_id)
        if current is None:
            raise LexError("NOT_FOUND")
        value = current.value
        weight = current.weight
        if "value" in pairs:
            value = parse_int(pairs["value"], -1000000, 1000000)
        if "weight" in pairs:
            weight = parse_int(pairs["weight"], WEIGHT_MIN, WEIGHT_MAX)
        replacement = changed_sample(current, value, weight)
        self.registry.replace(replacement)
        self.journal.record_update(current, replacement)
        return "OK UPDATED id={} value={} weight={} score={}".format(
            sample_id, replacement.value, replacement.weight, replacement.score
        )

    def remove(self, pairs):
        ensure_keys(pairs, required=("id",))
        sample_id = parse_identifier(pairs["id"], 32)
        current = self.registry.get(sample_id)
        if current is None:
            raise LexError("NOT_FOUND")
        self.registry.remove(sample_id)
        self.journal.record_remove(current)
        return "OK REMOVED id={}".format(sample_id)

    def rollback(self, pairs):
        ensure_keys(pairs, required=("n",))
        count = parse_int(pairs["n"], 1, 100000)
        available = self.journal.length()
        if available == 0:
            raise LexError("EMPTY")
        if count > available:
            raise LexError("ROLLBACK")
        undone = self.journal.replay_undo(count, self.registry)
        return "OK ROLLBACK undone={} count={}".format(undone, self.registry.size())
