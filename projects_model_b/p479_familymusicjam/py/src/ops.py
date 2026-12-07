"""Stateful jam operations: register, update, remove and journaled rollback."""
import domain
from lexer import to_int

FIELD_RANGES = {
    "tempo": (domain.TEMPO_MIN, domain.TEMPO_MAX),
    "bars": (domain.BARS_MIN, domain.BARS_MAX),
    "level": (domain.LEVEL_MIN, domain.LEVEL_MAX),
}


class OperationEngine:
    """Applies track mutations while journaling every successful step."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        """Create a track; returns (output lines, error code)."""
        tempo, err = to_int(args["tempo"], domain.TEMPO_MIN, domain.TEMPO_MAX)
        if err:
            return [], err
        bars, err = to_int(args["bars"], domain.BARS_MIN, domain.BARS_MAX)
        if err:
            return [], err
        level, err = to_int(args["level"], domain.LEVEL_MIN, domain.LEVEL_MAX)
        if err:
            return [], err
        track, err = domain.build_track(
            args["id"], args["member"], args["instrument"], tempo, bars, level
        )
        if err:
            return [], err
        if self.registry.has(track.tid):
            return [], "DUPLICATE"
        self.journal.record(self.registry.snapshot())
        self.registry.insert(track)
        return ["OK REGISTER %s score=%d" % (track.tid, track.score())], None

    def update(self, args):
        """Patch one mutable field after validating the field and range."""
        field = args["field"].lower()
        if field not in domain.MUTABLE_FIELDS:
            return [], "BAD_ARG"
        low, high = FIELD_RANGES[field]
        value, err = to_int(args["value"], low, high)
        if err:
            return [], err
        track = self.registry.get(args["id"])
        if track is None:
            return [], "NOT_FOUND"
        self.journal.record(self.registry.snapshot())
        if field == "tempo":
            track.tempo = value
        elif field == "bars":
            track.bars = value
        else:
            track.level = value
        return ["OK UPDATE %s score=%d" % (track.tid, track.score())], None

    def remove(self, args):
        """Delete a track, keeping the prior state rewindable."""
        track = self.registry.get(args["id"])
        if track is None:
            return [], "NOT_FOUND"
        self.journal.record(self.registry.snapshot())
        self.registry.remove(track.tid)
        return ["OK REMOVE %s" % track.tid], None

    def rollback(self, args):
        """Revert the last n journaled mutations in one step."""
        steps, err = to_int(args["n"], 1, 1000000000)
        if err:
            return [], err
        if steps > self.journal.depth():
            return [], "NO_HISTORY"
        state = self.journal.rewind(steps)
        self.registry.restore(state)
        return ["OK ROLLBACK n=%d depth=%d" % (steps, self.journal.depth())], None
