"""Scale entities, immutable field invariants, and pitch-class analysis."""

PITCH_CLASSES = 12
MAX_STEPS = 12
MIN_STEPS = 3
MAX_SPAN = 48
DEFAULT_RATING = 500
MIN_RATING = 0
MAX_RATING = 1000


class Scale:
    """One catalogued scale with validated scalar fields."""

    __slots__ = ("scale_id", "name", "root", "rating", "steps")

    def __init__(self, scale_id, name, root, rating, steps):
        self.scale_id = scale_id
        self.name = name
        self.root = root
        self.rating = rating
        self.steps = tuple(steps)

    def pitch_classes(self):
        """Return the degree onsets as absolute pitch classes."""
        pitches = []
        cursor = self.root
        for step in self.steps:
            pitches.append(cursor % PITCH_CLASSES)
            cursor += step
        return pitches

    def unique_count(self):
        """Count distinct pitch classes reached by the interval walk."""
        return len(set(self.pitch_classes()))

    def span(self):
        """Total semitone distance represented by the pattern."""
        return sum(self.steps)

    def degrees(self):
        """Number of interval steps in the scale."""
        return len(self.steps)

    def pattern_text(self):
        """Render the interval vector in canonical comma form."""
        return ",".join(str(step) for step in self.steps)

    def pitches_text(self):
        """Render onsets in canonical comma form."""
        return ",".join(str(pitch) for pitch in self.pitch_classes())

    def copy_with(self, name=None, root=None, rating=None, steps=None):
        """Build an updated value object without mutating the original."""
        return Scale(
            self.scale_id,
            self.name if name is None else name,
            self.root if root is None else root,
            self.rating if rating is None else rating,
            self.steps if steps is None else steps,
        )

    def to_state(self):
        """Export a plain, clone-safe journal representation."""
        return {
            "id": self.scale_id,
            "name": self.name,
            "root": self.root,
            "rating": self.rating,
            "steps": list(self.steps),
        }

    @classmethod
    def from_state(cls, state):
        """Rebuild an entity from a trusted journal snapshot."""
        return cls(
            state["id"],
            state["name"],
            state["root"],
            state["rating"],
            state["steps"],
        )


def make_scale(fields):
    """Build a scale from already decoded definition fields."""
    return Scale(
        fields["id"],
        fields["name"],
        fields["root"],
        fields.get("rating", DEFAULT_RATING),
        fields["pattern"],
    )


def changed_scale(scale, updates):
    """Apply decoded optional updates to a fresh scale value."""
    return scale.copy_with(
        name=updates.get("name"),
        root=updates.get("root"),
        rating=updates.get("rating"),
        steps=updates.get("pattern"),
    )
