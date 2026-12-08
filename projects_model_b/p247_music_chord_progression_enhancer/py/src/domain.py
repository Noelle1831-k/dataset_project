"""Chord entities, musical constants, and harmonic invariants."""

ROOTS = ("C", "D", "E", "F", "G", "A", "B")
QUALITIES = ("maj", "min", "sus4", "min7", "dom7", "dim7")
TENSION = {"maj": 100, "min": 120, "sus4": 140, "min7": 160, "dom7": 180, "dim7": 220}
BONUS = (30, 10, 50, 20, 40, 25, 15)
EXTENSION = {"maj": "dom7", "min": "min7", "sus4": "maj", "min7": "dim7", "dom7": "sus4", "dim7": "min7"}


def root_index(root):
    """Map a natural note to its diatonic index."""
    return ROOTS.index(root)


def interval_bonus(previous_root, root):
    """Return the deterministic root-motion reward."""
    if previous_root is None:
        return 0
    distance = abs(root_index(previous_root) - root_index(root))
    folded = min(distance, 7 - distance)
    return BONUS[folded]


def complexity(root, quality, beats, previous_root=None):
    """Compute an exact integer tension-and-motion score."""
    return TENSION[quality] + interval_bonus(previous_root, root) + beats * 5


class Chord:
    """A registry entry with a stable sequence position."""

    __slots__ = ("cid", "root", "quality", "beats", "seq")

    def __init__(self, cid, root, quality, beats, seq):
        if root not in ROOTS or quality not in QUALITIES:
            raise ValueError("domain invariant")
        if beats < 1 or beats > 16 or seq < 0:
            raise ValueError("domain invariant")
        self.cid = cid
        self.root = root
        self.quality = quality
        self.beats = beats
        self.seq = seq

    def clone(self):
        return Chord(self.cid, self.root, self.quality, self.beats, self.seq)

    def score(self, previous_root=None):
        return complexity(self.root, self.quality, self.beats, previous_root)

    def row(self, previous_root=None):
        """Render the canonical FILTER row."""
        return "CHORD {} {} {} {} {}".format(
            self.cid, self.root, self.quality, self.beats, self.score(previous_root)
        )


def clone_chords(chords):
    """Deep-copy a progression list for journal snapshots."""
    return [chord.clone() for chord in chords]
