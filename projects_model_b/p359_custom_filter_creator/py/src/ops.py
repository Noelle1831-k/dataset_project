"""Stateful preset operations, policy rules and mutation journaling."""

from domain import build_preset, check_invariants, is_valid_effect, score_of, transform_pixel, valid_param
from lexer import decode_bounded, decode_word
from registry import Registry


def valid_id(token):
    """Identifier guard: short ASCII alphanumeric with `_` or `-`."""
    if token is None or len(token) == 0 or len(token) > 24:
        return False
    for ch in token:
        lower = ch.lower()
        if lower.isalpha() and lower.isascii():
            continue
        if ch.isdigit() or ch == "_" or ch == "-":
            continue
        return False
    return True


class OperationEngine:
    """Applies create/set/apply/remove while keeping the journal coherent."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.applied_total = 0

    def create(self, fields):
        """Create a preset; the id must be new and well formed."""
        preset_id = fields.get("id")
        if preset_id is None:
            return [], "MISSING_ARG"
        if not valid_id(preset_id):
            return [], "BAD_VALUE"
        if self.registry.has(preset_id):
            return [], "EXISTS"
        name = fields.get("name", "unnamed")
        if name == "":
            return [], "BAD_VALUE"
        for key in fields:
            if key not in ("id", "name"):
                return [], "BAD_KEY"
        preset = build_preset(preset_id, name)
        self.journal.capture(self.registry)
        self.registry.add(preset)
        return ["OK CREATE id=%s" % preset_id], None

    def set_param(self, fields):
        """Update one numeric parameter or the effect enum."""
        preset_id = fields.get("id")
        key = fields.get("key")
        raw = fields.get("value")
        if preset_id is None or key is None or raw is None:
            return [], "MISSING_ARG"
        preset = self.registry.get(preset_id)
        if preset is None:
            return [], "NOT_FOUND"
        if valid_param(key):
            value, err = decode_bounded(raw, -100, 100)
            if err is not None:
                return [], err
            self.journal.capture(self.registry)
            preset[key] = value
            return ["OK SET id=%s key=%s value=%d" % (preset_id, key, value)], None
        if key == "effect":
            effect, err = decode_word(raw, ("NONE", "BLUR", "SHARPEN"))
            if err is not None:
                return [], err
            if effect == preset["effect"]:
                return ["OK SET id=%s key=effect value=%s" % (preset_id, effect)], None
            old_effect = preset["effect"]
            self.journal.capture(self.registry)
            preset["effect"] = effect
            self.registry.retag(preset, old_effect)
            return ["OK SET id=%s key=effect value=%s" % (preset_id, effect)], None
        return [], "BAD_KEY"

    def apply_pixel(self, fields):
        """Run the integer pixel pipeline for a single sample."""
        preset_id = fields.get("id")
        raw_px = fields.get("px")
        if preset_id is None or raw_px is None:
            return [], "MISSING_ARG"
        preset = self.registry.get(preset_id)
        if preset is None:
            return [], "NOT_FOUND"
        px, err = decode_bounded(raw_px, 0, 255)
        if err is not None:
            return [], err
        self.journal.capture(self.registry)
        preset["applies"] = preset["applies"] + 1
        self.applied_total += 1
        out = transform_pixel(preset, px)
        return ["APPLY id=%s out=%d score=%d" % (preset_id, out, score_of(preset))], None

    def remove(self, fields):
        """Delete a preset through the journaled path."""
        preset_id = fields.get("id")
        if preset_id is None:
            return [], "MISSING_ARG"
        if not self.registry.has(preset_id):
            return [], "NOT_FOUND"
        self.journal.capture(self.registry)
        self.registry.remove(preset_id)
        return ["OK REMOVE id=%s" % preset_id], None

    def inspect(self, fields):
        """Render the full preset record."""
        preset_id = fields.get("id")
        if preset_id is None:
            return [], "MISSING_ARG"
        preset = self.registry.get(preset_id)
        if preset is None:
            return [], "NOT_FOUND"
        invariant = check_invariants(preset)
        if invariant is not None:
            return [], invariant
        line = "INSPECT id=%s name=%s brightness=%d contrast=%d saturation=%d effect=%s score=%d applies=%d"
        text = line % (
            preset["id"],
            preset["name"],
            preset["brightness"],
            preset["contrast"],
            preset["saturation"],
            preset["effect"],
            score_of(preset),
            preset["applies"],
        )
        return [text], None

    def rollback(self, fields):
        """Undo the requested number of mutations."""
        raw = fields.get("steps")
        if raw is None:
            return [], "MISSING_ARG"
        steps, err = decode_bounded(raw, 0, 100000)
        if err is not None:
            return [], err
        undone = self.journal.rollback(steps, self.registry)
        return ["OK ROLLBACK steps=%d" % undone], None
