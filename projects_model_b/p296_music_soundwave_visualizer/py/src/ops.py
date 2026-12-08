"""Stateful register, update, remove, and rollback operations."""
from dataclasses import replace

import domain
import lexer


def _fields(tokens):
    assigned = lexer.parse_assignments(tokens)
    allowed = {"bpm", "duration", "style", "color", "zoom"}
    if not assigned or any(key not in allowed for key in assigned):
        raise lexer.DecodeError("ARG")
    return assigned


def _numeric_track_fields(args):
    values = _fields(args[1:])
    needed = {"bpm", "duration", "style", "color"}
    if not needed.issubset(values):
        raise lexer.DecodeError("ARG")
    bpm = lexer.parse_int(values["bpm"], 40, 240)
    duration = lexer.parse_int(values["duration"], 1000, 600000)
    zoom = lexer.parse_int(values.get("zoom", "100"), 50, 200)
    style, color = values["style"], values["color"]
    if style not in domain.STYLES or color not in domain.COLORS:
        raise lexer.DecodeError("ARG")
    return bpm, duration, zoom, style, color


class OperationEngine:
    """Apply validated mutations and capture rollback snapshots."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def register(self, args):
        """Create a track after complete validation."""
        if len(args) < 1 or not lexer.valid_id(args[0]):
            return "ERR ARG"
        if self.repository.get(args[0]) is not None:
            return "ERR DUPLICATE"
        try:
            bpm, duration, zoom, style, color = _numeric_track_fields(args)
            track = domain.make_track(args[0], bpm, duration, style, color, zoom)
        except (lexer.DecodeError, ValueError) as error:
            return "ERR " + str(error)
        self.journal.capture(self.repository)
        self.repository.add(track)
        return "OK REGISTER id=" + track.track_id

    def update(self, args):
        """Atomically change one or more fields of an existing track."""
        if len(args) < 2 or not lexer.valid_id(args[0]):
            return "ERR ARG"
        current = self.repository.get(args[0])
        if current is None:
            return "ERR NOT_FOUND"
        try:
            assigned = _fields(args[1:])
            bpm = current.bpm
            duration = current.duration
            zoom = current.zoom
            style = current.style
            color = current.color
            if "bpm" in assigned:
                bpm = lexer.parse_int(assigned["bpm"], 40, 240)
            if "duration" in assigned:
                duration = lexer.parse_int(assigned["duration"], 1000, 600000)
            if "zoom" in assigned:
                zoom = lexer.parse_int(assigned["zoom"], 50, 200)
            if "style" in assigned:
                style = assigned["style"]
            if "color" in assigned:
                color = assigned["color"]
            if style not in domain.STYLES or color not in domain.COLORS:
                raise lexer.DecodeError("ARG")
            updated = domain.Track(current.track_id, bpm, duration,
                                   style, color, zoom)
        except (lexer.DecodeError, ValueError) as error:
            return "ERR " + str(error)
        self.journal.capture(self.repository)
        self.repository.put(updated)
        return "OK UPDATE id=%s changes=%d" % (args[0], len(assigned))

    def remove(self, args):
        """Remove an existing track and make the deletion reversible."""
        if len(args) != 1 or not lexer.valid_id(args[0]):
            return "ERR ARG"
        if self.repository.get(args[0]) is None:
            return "ERR NOT_FOUND"
        self.journal.capture(self.repository)
        self.repository.remove(args[0])
        return "OK REMOVE id=" + args[0]

    def rollback(self, args):
        """Replay snapshots for the requested number of recent mutations."""
        if len(args) != 1:
            return "ERR ARG"
        try:
            steps = lexer.parse_int(args[0], 1, 100000)
        except lexer.DecodeError as error:
            return "ERR " + str(error)
        remaining = self.journal.rollback(steps, self.repository)
        if remaining is None:
            return "ERR ROLLBACK_DEPTH"
        return "OK ROLLBACK steps=%d remaining=%d" % (steps, remaining)
