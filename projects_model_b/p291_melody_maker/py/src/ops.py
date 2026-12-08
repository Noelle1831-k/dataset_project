"""Stateful melody operations, policy checks, and canonical responses."""
from domain import build_note, build_track, track_beats
from journal import Journal
from lexer import LexError, parse_id, parse_int
from registry import Registry


class OpError(Exception):
    """Domain-level failure carrying a stable error code."""


def require_track(registry, ident):
    track = registry.get(ident)
    if track is None:
        raise OpError("NOT_FOUND")
    return track


class OperationEngine:
    """Coordinator for all mutating and reporting commands."""

    def __init__(self):
        self.registry = Registry()
        self.journal = Journal()

    def register(self, args):
        ident = parse_id(args)
        if "style" not in args or "instrument" not in args:
            raise LexError("SYNTAX")
        try:
            track = build_track(ident, args["style"], args["instrument"],
                                parse_int(args, "tempo", False, 120, 40, 240))
        except ValueError as error:
            raise LexError(str(error))
        if self.registry.exists(ident):
            raise OpError("EXISTS")
        self.registry.create(track)
        return ["OK REGISTERED id={} style={} instrument={} tempo={}".format(
            ident, track.style, track.instrument, track.tempo)]

    def append(self, args):
        ident = parse_id(args)
        track = require_track(self.registry, ident)
        if "note" not in args:
            raise LexError("SYNTAX")
        note = build_note(args["note"], parse_int(args, "dur", True, 0, 1, 8),
                          parse_int(args, "vel", True, 0, 1, 127))
        if len(track.notes) >= 64:
            raise OpError("LIMIT")
        self.journal.capture(track)
        track.notes.append(note)
        return ["OK APPENDED id={} index={} note={} midi={} dur={} vel={} beats={}".format(
            ident, len(track.notes), note.name, note.midi, note.dur,
            note.vel, track_beats(track))]

    def update(self, args):
        ident = parse_id(args)
        track = require_track(self.registry, ident)
        index = parse_int(args, "index", True, 0, 1, len(track.notes))
        if "dur" not in args and "vel" not in args:
            raise LexError("SYNTAX")
        dur = parse_int(args, "dur", False, 0, 1, 8) if "dur" in args else None
        vel = parse_int(args, "vel", False, 0, 1, 127) if "vel" in args else None
        note = track.notes[index - 1]
        self.journal.capture(track)
        if dur is not None:
            note.dur = dur
        if vel is not None:
            note.vel = vel
        return ["OK UPDATED id={} index={} dur={} vel={} beats={}".format(
            ident, index, note.dur, note.vel, track_beats(track))]

    def remove(self, args):
        ident = parse_id(args)
        track = require_track(self.registry, ident)
        use_all = "all" in args
        if use_all == ("index" in args):
            raise LexError("SYNTAX")
        if use_all:
            if args["all"] != "1":
                raise LexError("ARG")
        else:
            index = parse_int(args, "index", True, 0, 1, len(track.notes))
        self.journal.capture(track)
        if use_all:
            track.notes.clear()
            return ["OK REMOVED id={} all notes={}".format(ident, len(track.notes))]
        del track.notes[index - 1]
        return ["OK REMOVED id={} index={} notes={}".format(
            ident, index, len(track.notes))]

    def rollback(self, args):
        ident = parse_id(args)
        track = require_track(self.registry, ident)
        restored = self.journal.rollback(ident)
        if restored is None:
            raise OpError("EMPTY")
        self.registry.replace(restored)
        return ["OK ROLLBACK id={} notes={} beats={}".format(
            ident, len(restored.notes), track_beats(restored))]
