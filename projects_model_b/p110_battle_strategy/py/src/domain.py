"""Battle domain entities, constants and invariant checks."""

from lexer import LexError, decode_enum, decode_int

SIDES = ("BLUE", "RED")
CLASSES = ("INF", "CAV", "ART")
MAX_ZONES = 8
MAX_UNITS = 32
STR_MIN = 1
STR_MAX = 999
MORALE_MAX = 100
MOVE_MORALE_FLOOR = 20
ADVANCE_LOW_STR = 25

MATCHUP = {
    ("INF", "ART"): 130,
    ("ART", "CAV"): 130,
    ("CAV", "INF"): 130,
}
NEUTRAL_MULT = 100
COUNTERED_MULT = 80
COUNTER_DIVISOR = 4


class Unit:
    """A single troop formation on the battlefield."""

    __slots__ = ("uid", "seq", "side", "cls", "str", "morale", "zone", "active")

    def __init__(self, uid, seq, side, cls, strength, morale, zone):
        self.uid = uid
        self.seq = seq
        self.side = side
        self.cls = cls
        self.str = strength
        self.morale = morale
        self.zone = zone
        self.active = True

    def clone(self):
        """Detached copy used by journal snapshots."""
        copy = Unit(self.uid, self.seq, self.side, self.cls,
                    self.str, self.morale, self.zone)
        copy.active = self.active
        return copy

    def render(self):
        """Canonical single-line projection."""
        return "UNIT id=%s side=%s cls=%s str=%d morale=%d zone=%d" % (
            self.uid, self.side, self.cls, self.str, self.morale, self.zone)


def matchup_multiplier(attacker_cls, defender_cls):
    """Percent damage multiplier for an attacker/defender class pairing."""
    if attacker_cls == defender_cls:
        return NEUTRAL_MULT
    return MATCHUP.get((attacker_cls, defender_cls), COUNTERED_MULT)


def unit_uid(seq):
    """Identifier for the seq-th deployed formation."""
    return "U%d" % seq


def clamp(value, low, high):
    """Clamp an integer into an inclusive range."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def build_unit(seq, fields):
    """Validate deployment fields and build a fresh unit."""
    missing = [k for k in ("side", "cls", "str", "morale", "zone") if k not in fields]
    if missing:
        raise LexError("SYNTAX", missing[0])
    side = decode_enum(fields["side"], SIDES)
    cls = decode_enum(fields["cls"], CLASSES)
    strength = decode_int(fields["str"], STR_MIN, STR_MAX)
    morale = decode_int(fields["morale"], 0, MORALE_MAX)
    zone = decode_int(fields["zone"], 1, MAX_ZONES)
    return Unit(unit_uid(seq), seq, side, cls, strength, morale, zone)
