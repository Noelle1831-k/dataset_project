"""Stateful pattern operations, policy thresholds, and recovery results."""
from dataclasses import replace
from domain import BLENDS, MOTIFS, Pattern, alert_label
from lexer import LexError, decode_choice, decode_id, decode_int, reject_unknown, require

DEFINE_KEYS = {"id", "motif", "scale", "rotation", "opacity", "blend", "tiles"}
EDIT_KEYS = {"id", "motif", "scale", "rotation", "opacity", "blend", "tiles"}


def _decode_entity(fields):
    """Decode all entity attributes from the shared registry vocabulary."""
    return {
        "pid": decode_id(require(fields, "id")),
        "motif": decode_choice(require(fields, "motif"), MOTIFS),
        "scale": decode_int(require(fields, "scale"), 10, 1000),
        "rotation": decode_int(require(fields, "rotation"), -180, 180),
        "opacity": decode_int(require(fields, "opacity"), 0, 10000),
        "blend": decode_choice(require(fields, "blend"), BLENDS),
        "tiles": decode_int(require(fields, "tiles"), 1, 64),
    }


class OperationEngine:
    """Apply mutations to a registry while preserving replayable history."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def define(self, fields):
        """Create one unique layer and report its derived score."""
        reject_unknown(fields, DEFINE_KEYS)
        data = _decode_entity(fields)
        if self.registry.exists(data["pid"]):
            raise LexError("ERR_EXISTS")
        self.journal.capture(self.registry)
        pattern = Pattern.build(data)
        self.registry.add(pattern)
        label = alert_label(pattern.score, pattern.opacity)
        return [f"OK DEFINE id={pattern.pid} rev={pattern.rev} score={pattern.score} alert={label}"]

    def update(self, fields):
        """Apply any non-empty subset of editable attributes atomically."""
        reject_unknown(fields, EDIT_KEYS)
        pid = decode_id(require(fields, "id"))
        if len(fields) == 1:
            raise LexError("ERR_ARG")
        current = self.registry.get(pid)
        if current is None:
            raise LexError("ERR_NOT_FOUND")
        if "motif" in fields:
            fields["motif"] = decode_choice(fields["motif"], MOTIFS)
        if "blend" in fields:
            fields["blend"] = decode_choice(fields["blend"], BLENDS)
        if "scale" in fields:
            fields["scale"] = decode_int(fields["scale"], 10, 1000)
        if "rotation" in fields:
            fields["rotation"] = decode_int(fields["rotation"], -180, 180)
        if "opacity" in fields:
            fields["opacity"] = decode_int(fields["opacity"], 0, 10000)
        if "tiles" in fields:
            fields["tiles"] = decode_int(fields["tiles"], 1, 64)
        changes = {key: value for key, value in fields.items() if key != "id"}
        self.journal.capture(self.registry)
        pattern = replace(current, **changes).changed()
        self.registry.replace(pattern)
        label = alert_label(pattern.score, pattern.opacity)
        return [f"OK UPDATE id={pattern.pid} rev={pattern.rev} score={pattern.score} alert={label}"]

    def remove(self, fields):
        """Remove an existing layer after journaling its prior state."""
        reject_unknown(fields, {"id"})
        pid = decode_id(require(fields, "id"))
        if not self.registry.exists(pid):
            raise LexError("ERR_NOT_FOUND")
        self.journal.capture(self.registry)
        self.registry.remove(pid)
        return [f"OK REMOVE id={pid}"]

    def rollback(self, fields):
        """Replay N snapshots and leave the journal ready for more work."""
        reject_unknown(fields, {"steps"})
        steps = decode_int(require(fields, "steps"), 1, 100000)
        if not self.journal.rollback(self.registry, steps):
            raise LexError("ERR_ROLLBACK_RANGE")
        return [f"OK ROLLBACK steps={steps} remaining={self.journal.remaining()}"]
