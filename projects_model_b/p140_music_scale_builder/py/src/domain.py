"""Music-domain values, immutable invariants and scale snapshots."""

NOTE_NAMES = ("C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B")
ID_LIMIT = 16
NAME_LIMIT = 24
LABEL_LIMIT = 8
PITCH_MIN = 0
PITCH_MAX = 127
OCTAVE_MIN = 1
OCTAVE_MAX = 8
PITCH_CAPACITY = 64
CODE_OK = "OK"
CODE_BAD_COMMAND = "BAD_COMMAND"
CODE_BAD_ARGS = "BAD_ARGS"
CODE_BAD_VALUE = "BAD_VALUE"
CODE_NOT_FOUND = "NOT_FOUND"
CODE_DUPLICATE = "DUPLICATE"
CODE_EMPTY = "EMPTY"


class Scale:
    """Mutable scale aggregate with a deterministic pitch map."""

    __slots__ = ("sid", "name", "root", "octaves", "pitches", "version")

    def __init__(self, sid, name, root, octaves):
        self.sid = sid
        self.name = name
        self.root = root
        self.octaves = octaves
        self.pitches = {}
        self.version = 1

    def snapshot(self):
        """Capture a sorted, detached pitch state for journal replay."""
        return [(pitch, self.pitches[pitch]) for pitch in sorted(self.pitches)]

    def restore(self, snapshot):
        """Replace live pitches with a snapshot and advance the revision."""
        self.pitches = dict(snapshot)
        self.version += 1


def note_label(pitch):
    """Map a MIDI pitch to its canonical pitch-class label."""
    return NOTE_NAMES[pitch % 12]


def make_scale(sid, name, root, octaves):
    """Build a validated scale or return None for an invariant breach."""
    if not sid or len(sid) > ID_LIMIT or not name or len(name) > NAME_LIMIT:
        return None
    if root < PITCH_MIN or root > PITCH_MAX:
        return None
    if octaves < OCTAVE_MIN or octaves > OCTAVE_MAX:
        return None
    return Scale(sid, name, root, octaves)


def scale_span(scale):
    """Return the inclusive semitone span, or zero for an empty scale."""
    if scale.pitches:
        return max(scale.pitches) - min(scale.pitches)
    return 0


def can_add(scale, pitch):
    """Check pitch uniqueness and bounded collection capacity."""
    return pitch not in scale.pitches and len(scale.pitches) < PITCH_CAPACITY
