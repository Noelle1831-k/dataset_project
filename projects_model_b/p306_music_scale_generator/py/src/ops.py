"""Stateful scale operations, policy checks and transactional mutations."""
from typing import Dict, List

from domain import build_entity, parse_root, transpose
from journal import JournalLog
from lexer import bounded_int, id_arg, lower_arg, require_keys, text_arg
from registry import Registry


class OperationEngine:
    """Coordinate registry mutations with pre-image journaling."""

    def __init__(self) -> None:
        self.registry = Registry()
        self.journal = JournalLog()

    def create(self, params: Dict[str, str]) -> Dict[str, object]:
        """Validate and register a generated scale."""
        require_keys(params, ("id", "root", "scale", "tempo"), ("id", "root", "scale"))
        entity_id = id_arg(params)
        root = parse_root(text_arg(params, "root"))
        scale = lower_arg(params, "scale")
        tempo = bounded_int(params, "tempo", 40, 240, 100)
        entity = build_entity(entity_id, root, scale, tempo)
        if self.registry.get(entity_id) is not None:
            from lexer import CommandError
            raise CommandError("DUPLICATE")
        self.journal.record(self.registry.snapshot())
        self.registry.add(entity)
        return {"action": "CREATED", "entity": entity}

    def transpose(self, params: Dict[str, str]) -> Dict[str, object]:
        """Apply a bounded signed root shift."""
        require_keys(params, ("id", "by"), ("id", "by"))
        entity_id = id_arg(params)
        semitones = bounded_int(params, "by", -24, 24)
        prior = self.registry.require(entity_id)
        shifted = transpose(prior, semitones)
        self.journal.record(self.registry.snapshot())
        self.registry.replace(shifted)
        return {"action": "TRANSPOSED", "entity": shifted, "by": semitones}

    def remove(self, params: Dict[str, str]) -> Dict[str, object]:
        """Delete a registered scale."""
        require_keys(params, ("id",), ("id",))
        entity_id = id_arg(params)
        prior = self.registry.require(entity_id)
        self.journal.record(self.registry.snapshot())
        self.registry.remove(entity_id)
        return {"action": "REMOVED", "entity": prior, "remaining": self.registry.count()}

    def rollback(self, params: Dict[str, str]) -> Dict[str, object]:
        """Atomically restore N pre-mutation checkpoints."""
        require_keys(params, ("steps",), ("steps",))
        steps = bounded_int(params, "steps", 0, 1000)
        self.journal.peek_steps(steps)
        for _ in range(steps):
            self.registry.restore(self.journal.restore_last())
        return {"action": "ROLLBACK", "steps": steps, "entity_count": self.registry.count()}

    def scale_inventory(self) -> List[str]:
        """Policy-visible list of scale names currently represented."""
        return sorted(self.registry.scale_counts())
