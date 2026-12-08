"""Kingdom entities, asset tables and the shared integer domain arithmetic."""
from dataclasses import dataclass, field

ASSETS = ("farm", "barracks", "market", "wall")
MAX_LEVEL = 12
MAX_TROOPS = 50000
MIN_MARCH = 100
MAX_TERRITORY = 99


@dataclass
class Kingdom:
    """A single ruled realm with resources, buildings and conquered land."""

    kid: str
    house: str
    gold: int
    grain: int
    troops: int = 0
    assets: dict = field(default_factory=lambda: {name: 0 for name in ASSETS})
    held: set = field(default_factory=set)
    status: str = "active"

    def score(self):
        """Integer power score shared by every ranking and report path."""
        build = sum(self.assets.values())
        return self.gold + self.grain + self.troops * 3 + build * 50 + len(self.held) * 120

    def holdings(self):
        """Number of distinct conquered territories."""
        return len(self.held)

    def clone(self):
        """Deep copy captured by the journal before a mutation."""
        return Kingdom(self.kid, self.house, self.gold, self.grain, self.troops,
                       dict(self.assets), set(self.held), self.status)

    def audit(self):
        """Invariant check: no negative resources, bounded troops and levels."""
        if self.gold < 0 or self.grain < 0 or self.troops < 0:
            return False
        if self.troops > MAX_TROOPS or len(self.assets) != len(ASSETS):
            return False
        for level in self.assets.values():
            if level < 0 or level > MAX_LEVEL:
                return False
        return True


def build_kingdom(kid, house, gold, grain):
    """Construct an audited kingdom; raises ValueError on broken invariants."""
    kingdom = Kingdom(kid, house, gold, grain)
    if not kingdom.audit():
        raise ValueError("invariant")
    return kingdom


def develop_cost(level):
    """Gold price to raise one asset from `level` to `level + 1`."""
    return (level + 1) * 40


def recruit_cost(troops):
    """Return the (gold, grain) price of a recruitment batch."""
    return troops * 3, troops * 2


def march_power(sent, barracks, wall):
    """Composite army strength for a territorial march."""
    return sent * 4 + barracks * 30 + wall * 20


def garrison_for(index):
    """Deterministic defender strength derived from the territory index."""
    return 300 + 25 * index


def parse_territory(text):
    """Decode a `T<k>` token into `(index, canonical_name)`."""
    if len(text) < 2 or text[0] not in ("T", "t"):
        raise ValueError("territory")
    body = text[1:]
    if not body.isdigit() or (len(body) > 1 and body[0] == "0"):
        raise ValueError("territory")
    index = int(body)
    if index < 1 or index > MAX_TERRITORY:
        raise ValueError("territory")
    return index, "T%d" % index


def asset_index(name):
    """Map an asset keyword to its canonical slot."""
    if name in ASSETS:
        return ASSETS.index(name)
    raise ValueError("asset")
