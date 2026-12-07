"""Chord entities, constants, and invariant validation."""
from dataclasses import dataclass, replace

from lexer import parse_int

ROOTS = ("C", "D", "E", "F", "G", "A", "B")
QUALITIES = ("maj", "min", "dom7", "dim", "aug", "sus2", "sus4")
ID_MIN, ID_MAX = 1, 9999
BEATS_MIN, BEATS_MAX = 1, 16
VELOCITY_MIN, VELOCITY_MAX = 40, 120
FIELDS = ("chord", "quality", "beats", "velocity")


@dataclass(frozen=True)
class Event:
    """One immutable chord event in the symbolic track."""
    id: int
    chord: str
    quality: str
    beats: int
    velocity: int


def validate_token(field, value):
    """Validate a textual chord/quality token."""
    if field == "chord":
        return value if value in ROOTS else None
    if field == "quality":
        return value if value in QUALITIES else None
    return None


def validate_number(field, text):
    """Validate and decode a bounded integer event field."""
    bounds = {
        "id": (ID_MIN, ID_MAX),
        "beats": (BEATS_MIN, BEATS_MAX),
        "velocity": (VELOCITY_MIN, VELOCITY_MAX),
    }
    if field not in bounds:
        return None
    return parse_int(text, *bounds[field])


def build_event(args):
    """Build an Event from ADD arguments or return (None, ERR ARG)."""
    required = {"id", "chord", "quality", "beats", "velocity"}
    if set(args) != required:
        return None, "ERR ARG"
    event_id = validate_number("id", args["id"])
    beats = validate_number("beats", args["beats"])
    velocity = validate_number("velocity", args["velocity"])
    chord = validate_token("chord", args["chord"])
    quality = validate_token("quality", args["quality"])
    if None in (event_id, beats, velocity, chord, quality):
        return None, "ERR ARG"
    return Event(event_id, chord, quality, beats, velocity), None


def apply_patch(event, patch):
    """Return a validated copy of event with the requested fields changed."""
    if not patch or any(key not in FIELDS for key in patch):
        return None, "ERR ARG"
    changes = {}
    for key, text in patch.items():
        if key in ("chord", "quality"):
            value = validate_token(key, text)
        else:
            value = validate_number(key, text)
        if value is None:
            return None, "ERR ARG"
        changes[key] = value
    return replace(event, **changes), None


def render_event(event):
    """Canonical one-line event representation."""
    return (f"EVENT id={event.id} chord={event.chord} quality={event.quality} "
            f"beats={event.beats} velocity={event.velocity}")
