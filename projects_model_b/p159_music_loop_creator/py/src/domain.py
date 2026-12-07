"""Loop entities, instrument vocabulary, and invariant-preserving builders."""
from dataclasses import dataclass

from lexer import RuleError

INSTRUMENTS = ("drum", "bass", "synth", "pad")
TEMPO_MIN = 40
TEMPO_MAX = 240
STEPS_MIN = 4
STEPS_MAX = 64
NOTE_MIN = 0
NOTE_MAX = 127
VEL_MIN = 1
VEL_MAX = 127


@dataclass
class Loop:
    """A symbolic pattern grid; notes[step] < 0 denotes an empty cell."""

    id: str
    instrument: str
    tempo: int
    steps: int
    notes: list
    vels: list

    def hits(self):
        """Count occupied grid cells."""
        return sum(1 for note in self.notes if note >= 0)

    def density_bp(self):
        """Return occupied-cell density in basis points."""
        return self.hits() * 10000 // self.steps

    def energy(self):
        """Return the sum of placed-cell velocities."""
        return sum(self.vels)

    def clone(self):
        """Copy the entity deeply so snapshots are independent."""
        return Loop(self.id, self.instrument, self.tempo, self.steps,
                    list(self.notes), list(self.vels))


def valid_id(identifier):
    """Accept compact ASCII ids used by the symbolic grid protocol."""
    if not 1 <= len(identifier) <= 31:
        return False
    return all(ch.isalnum() or ch in "_-" for ch in identifier)


def build_loop(identifier, instrument, tempo, steps):
    """Construct and validate a fresh empty loop."""
    if not valid_id(identifier):
        raise RuleError("ARG")
    if instrument not in INSTRUMENTS:
        raise RuleError("ARG")
    if not TEMPO_MIN <= tempo <= TEMPO_MAX:
        raise RuleError("RANGE")
    if not STEPS_MIN <= steps <= STEPS_MAX or steps % 4 != 0:
        raise RuleError("RANGE")
    return Loop(identifier, instrument, tempo, steps,
                [-1] * steps, [0] * steps)


def resize(loop, tempo, steps):
    """Apply validated tempo/length changes while preserving live cells."""
    notes = [-1] * steps
    vels = [0] * steps
    keep = min(loop.steps, steps)
    notes[:keep] = loop.notes[:keep]
    vels[:keep] = loop.vels[:keep]
    loop.tempo = tempo
    loop.steps = steps
    loop.notes = notes
    loop.vels = vels
