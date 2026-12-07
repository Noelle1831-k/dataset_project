"""Stateful create, update, remove, and rollback policy operations."""
from domain import (
    FIELD_ORDER, MAX_CONFIDENCE, MAX_CUES, MAX_OFFSET,
    MIN_CONFIDENCE, MIN_CUES, MIN_OFFSET, build_track,
)
from lexer import decode_id, decode_int, decode_lang

REG_KEYS = {"id", "lang", "cues", "offset", "confidence"}
UPD_KEYS = {"id", "lang", "cues", "offset", "confidence"}
REM_KEYS = {"id"}
ROLL_KEYS = {"steps"}


def _unknown(pairs, allowed):
    for key, _ in pairs:
        if key not in allowed:
            return "UNKNOWN_KEY"
    return None


def _decode_field(track, key, raw, registry):
    if key == "lang":
        value, error = decode_lang(raw)
        if error is None:
            track.lang = value
        return error
    limits = {
        "cues": (MIN_CUES, MAX_CUES),
        "offset": (MIN_OFFSET, MAX_OFFSET),
        "confidence": (MIN_CONFIDENCE, MAX_CONFIDENCE),
    }[key]
    value, error = decode_int(raw, limits[0], limits[1])
    if error is None:
        setattr(track, key, value)
    return error


class OperationEngine:
    """Apply validated mutations against a registry and journal."""
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def execute(self, command, pairs):
        """Dispatch one mutation and return (lines, error_code)."""
        if command == "REGISTER":
            return self._register(pairs)
        if command == "UPDATE":
            return self._update(pairs)
        if command == "REMOVE":
            return self._remove(pairs)
        return self._rollback(pairs)

    def _register(self, pairs):
        error = _unknown(pairs, REG_KEYS)
        if error is not None:
            return None, error
        if len(pairs) < 5:
            return None, "MISSING_ARG"
        if len(pairs) > 5:
            return None, "EXTRA_ARG"
        args = dict(pairs)
        track_id, error = decode_id(args["id"])
        if error is not None:
            return None, error
        lang, error = decode_lang(args["lang"])
        if error is not None:
            return None, error
        cues, error = decode_int(args["cues"], MIN_CUES, MAX_CUES)
        if error is not None:
            return None, error
        offset, error = decode_int(args["offset"], MIN_OFFSET, MAX_OFFSET)
        if error is not None:
            return None, error
        confidence, error = decode_int(args["confidence"], MIN_CONFIDENCE, MAX_CONFIDENCE)
        if error is not None:
            return None, error
        if self.registry.exists(track_id):
            return None, "EXISTS"
        track = build_track(track_id, lang, cues, offset, confidence)
        self.journal.record(self.registry)
        self.registry.add(track)
        line = f"OK REGISTER id={track_id} score={track.score()} status={track.status()}"
        return [line], None

    def _update(self, pairs):
        error = _unknown(pairs, UPD_KEYS)
        if error is not None:
            return None, error
        args = dict(pairs)
        if "id" not in args or len(pairs) == 1:
            return None, "MISSING_ARG"
        track_id, error = decode_id(args["id"])
        if error is not None:
            return None, error
        current = self.registry.get(track_id)
        if current is None:
            return None, "NOT_FOUND"
        updated = current.copy()
        for key in FIELD_ORDER:
            if key in args:
                error = _decode_field(updated, key, args[key], self.registry)
                if error is not None:
                    return None, error
        self.journal.record(self.registry)
        self.registry.put(updated)
        line = f"OK UPDATE id={track_id} score={updated.score()} status={updated.status()}"
        return [line], None

    def _remove(self, pairs):
        error = _unknown(pairs, REM_KEYS)
        if error is not None:
            return None, error
        if len(pairs) < 1:
            return None, "MISSING_ARG"
        if len(pairs) > 1:
            return None, "EXTRA_ARG"
        track_id, error = decode_id(pairs[0][1])
        if error is not None:
            return None, error
        if not self.registry.exists(track_id):
            return None, "NOT_FOUND"
        self.journal.record(self.registry)
        self.registry.remove(track_id)
        return [f"OK REMOVE id={track_id} remaining={self.registry.count()}"], None

    def _rollback(self, pairs):
        error = _unknown(pairs, ROLL_KEYS)
        if error is not None:
            return None, error
        if len(pairs) < 1:
            return None, "MISSING_ARG"
        if len(pairs) > 1:
            return None, "EXTRA_ARG"
        steps, error = decode_int(pairs[0][1], 1, 50)
        if error is not None:
            return None, error
        if not self.journal.can_rollback(steps):
            return None, "ROLLBACK_DEPTH"
        count = self.journal.rollback(self.registry, steps)
        return [f"OK ROLLBACK steps={steps} tracks={count}"], None
