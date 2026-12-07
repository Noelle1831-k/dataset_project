"""Domain entities, canonical key table and the integer mood model."""
from lexer import validate_id

KEYS = {"C": 0, "D": 2, "E": 4, "F": 5, "G": 7, "A": 9, "B": 11}
DESCRIPTORS = ("ENERGETIC", "CALM", "HAPPY", "SAD", "BALANCED")
TEMPO_MIN, TEMPO_MAX = 200, 3000
BP_MIN, BP_MAX = 0, 10000
CAPACITY = 256


class Track:
    """A registered symbolic track with its six immutable-per-update features."""

    __slots__ = ("ident", "tempo", "key", "instr", "harm", "loud")

    def __init__(self, ident, tempo, key, instr, harm, loud):
        self.ident = ident
        self.tempo = tempo
        self.key = key
        self.instr = instr
        self.harm = harm
        self.loud = loud

    def copy(self):
        """Return an independent snapshot used by the journal."""
        return Track(self.ident, self.tempo, self.key, self.instr, self.harm, self.loud)


class DomainError(ValueError):
    """Raised when a domain invariant fails; carries a canonical error code."""

    def __init__(self, code):
        ValueError.__init__(self, code)
        self.code = code


def build_track(ident, tempo, key, instr, harm, loud):
    """Construct a validated track or raise `DomainError`."""
    if not validate_id(ident):
        raise DomainError("ERR ARG")
    if key not in KEYS:
        raise DomainError("ERR ARG")
    for value in (tempo, instr, harm, loud):
        if value < 0:
            raise DomainError("ERR ARG")
    if tempo < TEMPO_MIN or tempo > TEMPO_MAX:
        raise DomainError("ERR ARG")
    for value in (instr, harm, loud):
        if value < BP_MIN or value > BP_MAX:
            raise DomainError("ERR ARG")
    return Track(ident, tempo, key, instr, harm, loud)


def compute_profile(track):
    """Derive energy, calmness, happiness, valence and the mood score."""
    energy = track.tempo * 100 // 300
    warmth = BP_MAX - track.harm
    valence = (energy * 6 + warmth * 4) // 10
    calmness = (BP_MAX - track.instr) // 2 + (BP_MAX - track.loud) // 2
    happiness = (valence + warmth) // 2
    descriptor = classify(energy, calmness, happiness, valence, track.instr)
    score = (energy + calmness + happiness) // 3
    return {
        "energy": energy,
        "warmth": warmth,
        "valence": valence,
        "calmness": calmness,
        "happiness": happiness,
        "descriptor": descriptor,
        "score": score,
    }


def classify(energy, calmness, happiness, valence, instr):
    """Map the integer features onto one canonical mood descriptor."""
    if energy >= 700 and instr >= 5000:
        return "ENERGETIC"
    if calmness >= 7000:
        return "CALM"
    if happiness >= 5500:
        return "HAPPY"
    if valence < 3500:
        return "SAD"
    return "BALANCED"
