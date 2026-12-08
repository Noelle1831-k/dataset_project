"""Party member entity, class vocabulary and domain invariant checks."""

from dataclasses import dataclass

from lexer import valid_id

MAX_MEMBERS = 32
STAT_MIN = 0
STAT_MAX = 100

CLASS_ROLES = {
    "WARRIOR": "tank",
    "PALADIN": "tank",
    "PRIEST": "heal",
    "MAGE": "dps",
    "ROGUE": "dps",
    "RANGER": "dps",
}

CLASSES = tuple(CLASS_ROLES.keys())
ROLES = ("tank", "heal", "dps")
FIELDS = ("class", "atk", "def", "sup")


@dataclass(frozen=True)
class Member:
    """One roster entry with validated stats."""

    ident: str
    klass: str
    atk: int
    guard: int
    sup: int

    @property
    def role(self):
        """Role tag derived from the class table."""
        return CLASS_ROLES[self.klass]

    @property
    def total(self):
        """Sum of the three stat columns."""
        return self.atk + self.guard + self.sup


def normalize_class(text):
    """Upper-case a class token or return None when it is unknown."""
    if text is None:
        return None
    upper = text.upper()
    if upper not in CLASS_ROLES:
        return None
    return upper


def build_member(ident, klass, atk, guard, sup):
    """Validate decoded fields and return (member, error_code)."""
    if not valid_id(ident):
        return None, "BAD_ARG"
    name = normalize_class(klass)
    if name is None:
        return None, "BAD_VALUE"
    if atk is None or guard is None or sup is None:
        return None, "BAD_ARG"
    if atk < STAT_MIN or guard < STAT_MIN or sup < STAT_MIN:
        return None, "BAD_VALUE"
    if atk > STAT_MAX or guard > STAT_MAX or sup > STAT_MAX:
        return None, "BAD_VALUE"
    return Member(ident, name, atk, guard, sup), None


def with_stat(member, field, value):
    """Return a copy of `member` with one stat replaced."""
    if field == "class":
        return Member(member.ident, value, member.atk, member.guard, member.sup)
    if field == "atk":
        return Member(member.ident, member.klass, value, member.guard, member.sup)
    if field == "def":
        return Member(member.ident, member.klass, member.atk, value, member.sup)
    return Member(member.ident, member.klass, member.atk, member.guard, value)


def read_field(member, field):
    """Read one textual field value used by UPDATE change detection."""
    if field == "class":
        return member.klass
    if field == "atk":
        return member.atk
    if field == "def":
        return member.guard
    return member.sup


def member_line(member):
    """Canonical one-line rendering used by FILTER."""
    return (
        "MEMBER id={} class={} role={} atk={} def={} sup={} total={}".format(
            member.ident,
            member.klass,
            member.role,
            member.atk,
            member.guard,
            member.sup,
            member.total,
        )
    )
