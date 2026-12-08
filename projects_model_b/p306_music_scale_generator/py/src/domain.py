"""Immutable musical-scale entities and their exact symbolic invariants."""
from dataclasses import dataclass
from typing import Dict, List, Tuple

from lexer import CommandError

NOTE_NAMES: Tuple[str, ...] = ("C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B")
SCALES: Dict[str, Tuple[int, ...]] = {
    "major": (0, 2, 4, 5, 7, 9, 11),
    "minor": (0, 2, 3, 5, 7, 8, 10),
    "dorian": (0, 2, 3, 5, 7, 9, 10),
    "pentatonic": (0, 2, 4, 7, 9),
    "blues": (0, 3, 5, 6, 7, 10),
    "chromatic": tuple(range(12)),
}


@dataclass(frozen=True)
class ScaleEntity:
    """A registered scale rooted at one pitch class."""
    id: str
    root: int
    scale: str
    tempo: int
    shift: int = 0


def parse_root(token: str) -> int:
    """Decode a note spelling or numeric pitch class."""
    if token.isdigit():
        value = int(token)
        if 0 <= value <= 11:
            return value
        raise CommandError("RANGE")
    if token in NOTE_NAMES:
        return NOTE_NAMES.index(token)
    raise CommandError("ARG")


def root_name(pitch: int) -> str:
    """Return the canonical sharp spelling of a pitch class."""
    if pitch < 0 or pitch > 11:
        raise CommandError("RANGE")
    return NOTE_NAMES[pitch]


def intervals(scale: str) -> Tuple[int, ...]:
    """Look up a supported scale recipe."""
    if scale not in SCALES:
        raise CommandError("ARG")
    return SCALES[scale]


def notes_for(root: int, scale: str) -> List[int]:
    """Generate ascending pitch classes for the requested scale."""
    return [(root + step) % 12 for step in intervals(scale)]


def build_entity(entity_id: str, root: int, scale: str, tempo: int) -> ScaleEntity:
    """Construct a validated scale entity."""
    recipe = intervals(scale)
    if root < 0 or root > 11 or tempo < 40 or tempo > 240:
        raise CommandError("RANGE")
    entity = ScaleEntity(entity_id, root, scale, tempo, 0)
    assert len(recipe) > 0 and recipe[0] == 0
    return entity


def transpose(entity: ScaleEntity, semitones: int) -> ScaleEntity:
    """Shift the root and accumulate an exact signed transposition."""
    if semitones < -24 or semitones > 24:
        raise CommandError("RANGE")
    return ScaleEntity(entity.id, (entity.root + semitones) % 12, entity.scale,
                       entity.tempo, entity.shift + semitones)


def entity_notes(entity: ScaleEntity) -> List[int]:
    """Expose an entity's generated note sequence."""
    return notes_for(entity.root, entity.scale)


def entity_span(entity: ScaleEntity) -> int:
    """Return the semitone distance from the first to the last recipe degree."""
    recipe = intervals(entity.scale)
    return recipe[-1] - recipe[0]


def entity_score(entity: ScaleEntity) -> int:
    """Compute the stable integer leaderboard score."""
    return entity_span(entity) * 100 + len(intervals(entity.scale)) * 10 + entity.tempo


def validate_entity(entity: ScaleEntity) -> bool:
    """Check all fields before a registry write."""
    if not entity.id or entity.root < 0 or entity.root > 11:
        return False
    if entity.scale not in SCALES or entity.tempo < 40 or entity.tempo > 240:
        return False
    return len(entity_notes(entity)) == len(intervals(entity.scale))
