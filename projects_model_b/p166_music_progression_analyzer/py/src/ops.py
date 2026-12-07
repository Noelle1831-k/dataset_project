"""Stateful mutation operations and rollback policy."""
from lexer import EngineError, parse_int, reject_unknown, require_args

from domain import build_track, parse_chords


class OperationEngine:
    """Apply journaled mutations to one registry."""

    DEFINE_KEYS = {"id", "key", "mode", "chords"}
    UPDATE_KEYS = {"id", "key", "mode", "chords"}

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def define(self, args):
        """Create and index a fully specified progression."""
        reject_unknown(args, self.DEFINE_KEYS)
        require_args(args, ("id", "key", "mode", "chords"))
        chords = parse_chords(args["chords"])
        track = build_track(args["id"], args["key"], args["mode"], chords)
        if self.registry.find(track.ident) is not None:
            raise EngineError("DUPLICATE_ID")
        self.journal.record(self.registry.snapshot())
        self.registry.insert(track)
        self.registry.version += 1
        return ["DEFINE ok=1 id=%s version=%d" % (track.ident, self.registry.version)]

    def update(self, args):
        """Change selected fields atomically, journaling only real changes."""
        reject_unknown(args, self.UPDATE_KEYS)
        require_args(args, ("id",))
        if not any(key in args for key in ("key", "mode", "chords")):
            raise EngineError("BAD_ARG")
        old = self.registry.find(args["id"])
        if old is None:
            raise EngineError("NOT_FOUND")
        key = args.get("key", old.key)
        mode = args.get("mode", old.mode)
        chords = parse_chords(args["chords"]) if "chords" in args else old.chords
        changed = key != old.key or mode != old.mode or chords != old.chords
        if not changed:
            return ["UPDATE ok=1 id=%s changed=0 version=%d" %
                    (old.ident, self.registry.version)]
        fresh = build_track(old.ident, key, mode, chords)
        self.journal.record(self.registry.snapshot())
        self.registry.replace(fresh)
        self.registry.version += 1
        return ["UPDATE ok=1 id=%s changed=1 version=%d" %
                (fresh.ident, self.registry.version)]

    def remove(self, args):
        """Delete one track after validating its identifier argument."""
        reject_unknown(args, {"id"})
        require_args(args, ("id",))
        ident = args["id"]
        if self.registry.find(ident) is None:
            raise EngineError("NOT_FOUND")
        self.journal.record(self.registry.snapshot())
        self.registry.remove(ident)
        self.registry.version += 1
        return ["REMOVE ok=1 id=%s version=%d" % (ident, self.registry.version)]

    def rollback(self, args):
        """Restore the snapshot before the last N committed mutations."""
        reject_unknown(args, {"n"})
        steps = parse_int(args.get("n", "1"), 1, 1000)
        if not self.journal.can_rollback(steps):
            raise EngineError("NO_HISTORY")
        state = self.journal.rollback(self.registry, steps)
        return ["ROLLBACK ok=1 reverted=%d version=%d tracks=%d" %
                (steps, state[0], self.registry.count())]
