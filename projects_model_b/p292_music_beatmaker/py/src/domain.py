"""Beat-grid entities, sound constants and invariant checks."""

from dataclasses import dataclass, field

from lexer import InputError

SOUNDS = ("kick", "snare", "hat", "clap", "tom")
ORDERS = ("id", "hits", "density", "velocity", "energy")
REPORT_MODES = ("summary", "leaderboard")


@dataclass
class Config:
    """Global groove settings shared by every pattern."""

    bpm: int = 120
    swing: int = 50
    quantize: int = 4

    def render(self):
        return "bpm={} swing={} quantize={}".format(self.bpm, self.swing, self.quantize)


@dataclass
class Pattern:
    """One drum lane with a sparse grid of per-step velocities."""

    ident: str
    sound: str
    steps: int
    default_velocity: int = 100
    cells: dict = field(default_factory=dict)

    def place(self, step, velocity):
        """Set a cell and report whether this was the first placement."""
        self.cells[step] = velocity

    def clear(self, step):
        """Remove a cell, raising EMPTY_STEP when nothing is present."""
        if step not in self.cells:
            raise InputError("EMPTY_STEP", "step is empty")
        del self.cells[step]

    def hits(self):
        return len(self.cells)

    def velocity_sum(self):
        return sum(self.cells.values())

    def avg_velocity(self):
        count = self.hits()
        return self.velocity_sum() // count if count else 0

    def density(self):
        return self.hits() * 10000 // self.steps

    def energy(self, config):
        return self.density() + self.avg_velocity() * 10 + config.swing * 2 + config.bpm // 10

    def inspect(self):
        ordered = sorted(self.cells)
        first = ordered[0] if ordered else -1
        last = ordered[-1] if ordered else -1
        return "PATTERN id={} sound={} steps={} hits={} density={} velocity={} min_step={} max_step={}".format(
            self.ident, self.sound, self.steps, self.hits(), self.density(),
            self.avg_velocity(), first, last,
        )


def build_pattern(ident, sound, steps, velocity):
    """Build a pattern after checking its domain invariants."""
    if sound not in SOUNDS:
        raise InputError("BAD_CHOICE", "invalid sound")
    if steps < 8 or steps > 64:
        raise InputError("RANGE", "steps must be 8..64")
    if velocity < 1 or velocity > 127:
        raise InputError("RANGE", "velocity must be 1..127")
    return Pattern(ident, sound, steps, velocity)


def validated_step(pattern, step):
    """Return step when it lies inside the pattern grid."""
    if step < 0 or step >= pattern.steps:
        raise InputError("RANGE", "step outside grid")
    return step
