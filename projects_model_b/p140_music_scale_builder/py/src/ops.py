"""Stateful scale operations: define, mutate, rollback and policy guards."""
from domain import (
    can_add, CODE_BAD_ARGS, CODE_BAD_VALUE, CODE_DUPLICATE,
    CODE_EMPTY, CODE_NOT_FOUND, LABEL_LIMIT, OCTAVE_MAX, OCTAVE_MIN,
    PITCH_MAX, PITCH_MIN, make_scale, note_label,
)
from lexer import bounded, require_keys, split_fields, tokenize_line, valid_token


class OperationEngine:
    """Applies validated protocol commands to registry and journal state."""

    __slots__ = ("registry", "journal")

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _fields(self, tokens, required, optional=()):
        fields, _ = split_fields(tokens)
        if not require_keys(fields, required, optional):
            return None
        return fields

    def define(self, tokens):
        """Create a uniquely named scale with a root and octave budget."""
        fields = self._fields(tokens, ("id", "name", "root", "octaves"))
        if fields is None:
            return "ERR " + CODE_BAD_ARGS
        sid = fields["id"]
        name = fields["name"]
        if not valid_token(sid, 16) or not valid_token(name, 24):
            return "ERR " + CODE_BAD_VALUE
        root = bounded(fields["root"], PITCH_MIN, PITCH_MAX)
        octaves = bounded(fields["octaves"], OCTAVE_MIN, OCTAVE_MAX)
        if root is None or octaves is None:
            return "ERR " + CODE_BAD_VALUE
        if self.registry.has(sid):
            return "ERR " + CODE_DUPLICATE + " id=" + sid
        scale = make_scale(sid, name, root, octaves)
        if scale is None or not self.registry.add(scale):
            return "ERR " + CODE_BAD_VALUE
        return "OK DEFINE id=" + sid + " name=" + name + " root=" + str(root) + " octaves=" + str(octaves)

    def add(self, tokens):
        """Append a unique pitch and journal its previous state."""
        fields = self._fields(tokens, ("id", "pitch"), ("label",))
        if fields is None:
            return "ERR " + CODE_BAD_ARGS
        sid = fields["id"]
        pitch = bounded(fields["pitch"], PITCH_MIN, PITCH_MAX)
        if not valid_token(sid, 16) or pitch is None:
            return "ERR " + CODE_BAD_VALUE
        scale = self.registry.get(sid)
        if scale is None:
            return "ERR " + CODE_NOT_FOUND + " id=" + sid
        label = fields.get("label")
        if label is not None and not valid_token(label, LABEL_LIMIT, "#"):
            return "ERR " + CODE_BAD_VALUE
        if label is None:
            label = note_label(pitch)
        if pitch in scale.pitches:
            return "ERR " + CODE_DUPLICATE + " id=" + sid + " pitch=" + str(pitch)
        if not can_add(scale, pitch):
            return "ERR " + CODE_BAD_VALUE
        self.journal.record(sid, scale.snapshot())
        scale.pitches[pitch] = label
        scale.version += 1
        return "OK ADD id=" + sid + " pitch=" + str(pitch) + " label=" + label + " count=" + str(len(scale.pitches))

    def remove(self, tokens):
        """Delete a pitch and journal its pre-mutation state."""
        fields = self._fields(tokens, ("id", "pitch"))
        if fields is None:
            return "ERR " + CODE_BAD_ARGS
        sid = fields["id"]
        pitch = bounded(fields["pitch"], PITCH_MIN, PITCH_MAX)
        if not valid_token(sid, 16) or pitch is None:
            return "ERR " + CODE_BAD_VALUE
        scale = self.registry.get(sid)
        if scale is None:
            return "ERR " + CODE_NOT_FOUND + " id=" + sid
        if pitch not in scale.pitches:
            return "ERR " + CODE_NOT_FOUND + " id=" + sid + " pitch=" + str(pitch)
        self.journal.record(sid, scale.snapshot())
        del scale.pitches[pitch]
        scale.version += 1
        return "OK REMOVE id=" + sid + " pitch=" + str(pitch) + " count=" + str(len(scale.pitches))

    def rollback(self, tokens):
        """Restore one pre-mutation frame, or report an empty journal."""
        fields = self._fields(tokens, ("id",))
        if fields is None:
            return "ERR " + CODE_BAD_ARGS
        sid = fields["id"]
        if not valid_token(sid, 16):
            return "ERR " + CODE_BAD_VALUE
        scale = self.registry.get(sid)
        if scale is None:
            return "ERR " + CODE_NOT_FOUND + " id=" + sid
        count = self.journal.rollback(scale)
        if count is None:
            return "ERR " + CODE_EMPTY + " id=" + sid
        return "OK ROLLBACK id=" + sid + " count=" + str(count)
