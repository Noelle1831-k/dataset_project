"""Core entities, presets, and invariant-preserving builders."""
from dataclasses import dataclass

from lexer import INSTRUMENTS, STYLES, note_midi


@dataclass
class Note:
    name: str
    midi: int
    dur: int
    vel: int


@dataclass
class Track:
    ident: str
    style: str
    instrument: str
    tempo: int
    notes: list


def style_value(text):
    """Validate and normalize a preset style."""
    value = text.lower()
    if value not in STYLES:
        raise ValueError("ARG")
    return value


def instrument_value(text):
    """Validate and normalize a preset instrument."""
    value = text.lower()
    if value not in INSTRUMENTS:
        raise ValueError("ARG")
    return value


def build_track(ident, style, instrument, tempo):
    """Create an empty track after checking domain invariants."""
    return Track(ident, style_value(style), instrument_value(instrument),
                 int(tempo), [])


def build_note(name, dur, vel):
    """Create a note with canonical pitch spelling and strict bounds."""
    midi, canonical = note_midi(name)
    return Note(canonical, midi, int(dur), int(vel))


def track_beats(track):
    """Return the exact total duration in beats."""
    total = 0
    for note in track.notes:
        total += note.dur
    return total


def track_velocity(track):
    """Return the exact velocity sum."""
    total = 0
    for note in track.notes:
        total += note.vel
    return total


def pitch_bounds(track):
    """Return lowest and highest MIDI pitch, or (-1, -1) when empty."""
    if not track.notes:
        return -1, -1
    low = track.notes[0].midi
    high = low
    for note in track.notes[1:]:
        if note.midi < low:
            low = note.midi
        if note.midi > high:
            high = note.midi
    return low, high


def signature(track):
    """Return a deterministic structural snapshot signature."""
    return (track.ident, track.style, track.instrument, track.tempo,
            tuple((n.name, n.midi, n.dur, n.vel) for n in track.notes))
