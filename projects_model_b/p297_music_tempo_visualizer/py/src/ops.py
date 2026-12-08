"""Stateful track creation, mutation and rollback operations."""

from domain import make_track, bar_in_range, tempo_in_range
from lexer import LexError, parse_int, is_track_id


class OperationEngine:
    """Applies validated domain operations to registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def load(self, args):
        """Create a track from a decoded LOAD argument map."""
        track_id = args["id"]
        if not is_track_id(track_id):
            raise LexError("BAD_ARG", "bad id")
        base = parse_int(args["bpm"], 40, 240)
        bars = parse_int(args["bars"], 4, 32)
        style = args["style"]
        if style not in ("wave", "bars", "heat"):
            raise LexError("BAD_ARG", "bad style")
        track = make_track(track_id, base, bars, style)
        if not self.registry.add(track):
            raise LexError("DUPLICATE", "track exists")
        return "LOAD id=%s bars=%d base=%d style=%s" % (track_id, bars, base, style)

    def set_tempo(self, args):
        """Change one bar and journal its previous value."""
        track_id = args["id"]
        track = self.registry.get(track_id)
        if track is None:
            raise LexError("NOT_FOUND", "missing track")
        bar = parse_int(args["bar"], 0, 31)
        value = parse_int(args["bpm"], 20, 300)
        if not bar_in_range(track, bar) or not tempo_in_range(value):
            raise LexError("BAD_ARG", "bar range")
        old_value = track.set_value(bar, value)
        self.journal.record(track_id, bar, old_value)
        return "SET id=%s bar=%d old=%d new=%d" % (track_id, bar, old_value, value)

    def rollback(self, args):
        """Undo the newest SET operation for a track."""
        track_id = args["id"]
        track = self.registry.get(track_id)
        if track is None:
            raise LexError("NOT_FOUND", "missing track")
        entry = self.journal.pop(track_id)
        if entry is None:
            raise LexError("EMPTY", "no undo")
        bar, value = entry
        track.values[bar] = value
        return "ROLLBACK id=%s bar=%d bpm=%d" % (track_id, bar, value)
