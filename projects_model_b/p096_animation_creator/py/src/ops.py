"""State-changing animation operations and their policy checks."""

from domain import MAX_KEYS, MAX_TRACKS, build_keyframe, build_track
from lexer import LexError, decode_int, decode_name, require_keys


class OperationEngine:
    """Applies mutations while preserving journal and registry invariants."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal
        self.handlers = {
            "REGISTER": self.register,
            "KEYFRAME": self.keyframe,
            "REMOVE": self.remove,
            "ROLLBACK": self.rollback,
        }

    def execute(self, command, args):
        """Run one mutating command and return protocol lines."""
        handler = self.handlers.get(command)
        if handler is None:
            raise LexError("UNKNOWN")
        return handler(args)

    def register(self, args):
        """Create a new animation track."""
        track = build_track(args)
        if self.repository.find(track.name) is not None:
            raise LexError("DUPLICATE")
        if self.repository.count() >= MAX_TRACKS:
            raise LexError("LIMIT")
        self.journal.record(self.repository)
        self.repository.add(track)
        return ["OK REGISTERED track=%s fps=%d duration=%d" %
                (track.name, track.fps, track.duration)]

    def keyframe(self, args):
        """Create or validate a keyframe on an existing track."""
        require_keys(args, {"track", "frame", "value", "easing"},
                     {"track", "frame", "value", "easing"})
        track = self.repository.find(decode_name(args["track"]))
        if track is None:
            raise LexError("NOT_FOUND")
        key = build_keyframe(args, track)
        if len(track.keys) >= MAX_KEYS:
            raise LexError("LIMIT")
        self.journal.record(self.repository)
        self.repository.add_key(track, key)
        return ["OK KEYFRAME track=%s frame=%d value=%d easing=%s count=%d" %
                (track.name, key.frame, key.value, key.easing, len(track.keys))]

    def remove(self, args):
        """Remove one keyframe from a timeline."""
        require_keys(args, {"track", "frame"}, {"track", "frame"})
        track = self.repository.find(decode_name(args["track"]))
        if track is None:
            raise LexError("NOT_FOUND")
        frame = decode_int(args["frame"], 0, track.duration)
        if track.find(frame) is None:
            raise LexError("NOT_FOUND")
        self.journal.record(self.repository)
        self.repository.remove_key(track, frame)
        return ["OK REMOVED track=%s frame=%d count=%d" %
                (track.name, frame, len(track.keys))]

    def rollback(self, args):
        """Undo the most recent n successful mutations."""
        require_keys(args, {"n"}, {"n"})
        n = decode_int(args["n"], 1, self.journal.capacity)
        if not self.journal.rollback(n, self.repository):
            raise LexError("ROLLBACK")
        return ["OK ROLLBACK n=%d tracks=%d" % (n, self.repository.count())]
