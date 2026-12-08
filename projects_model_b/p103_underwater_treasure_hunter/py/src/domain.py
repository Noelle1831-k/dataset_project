"""Domain entities, site profiles and deterministic artifact generation."""
from dataclasses import dataclass, field

SITE_ORDER = ("reef", "cave", "wreck")
SITE_PROFILES = {
    "reef": {"depth": 10, "oxygen": 8, "base_weight": 2},
    "cave": {"depth": 30, "oxygen": 15, "base_weight": 4},
    "wreck": {"depth": 50, "oxygen": 22, "base_weight": 7},
}
ARTIFACT_TYPES = ("coin", "pearl", "amphora", "idol", "chart", "gem")
STATUS_READY = "ready"
STATUS_DIVING = "diving"
STATUS_SURFACED = "surfaced"


@dataclass
class Artifact:
    ident: int
    kind: str
    site: str
    weight: int
    value: int
    turn: int
    collected: bool = False
    hazard: bool = False


@dataclass
class RunRecord:
    run: int
    score: int
    cargo: int
    weight: int
    turns: int


@dataclass
class Expedition:
    capacity: int = 60
    oxygen: int = 100
    status: str = STATUS_READY
    site: str = "none"
    depth: int = 0
    turn: int = 0
    dives: int = 0
    cargo_count: int = 0
    cargo_weight: int = 0
    cargo_value: int = 0
    finds: list = field(default_factory=list)
    runs: list = field(default_factory=list)
    next_run: int = 1
    initialized: bool = False


def valid_site(site):
    """Return a profile for a site name, else None."""
    return SITE_PROFILES.get(site)


def make_artifact(state, site):
    """Build the next deterministic find for the current expedition."""
    idx = SITE_ORDER.index(site)
    variant = (state.turn * 7 + state.dives * 11 + idx * 13) % 6
    profile = SITE_PROFILES[site]
    weight = profile["base_weight"] + (variant % 3)
    value = profile["depth"] * 2 + variant * 13 + state.turn * 7 + idx * 5
    hazard = (state.turn + state.dives + idx) % 5 == 0
    return Artifact(len(state.finds) + 1, ARTIFACT_TYPES[variant], site,
                    weight, value, state.turn, False, hazard)


def profile_summary(site):
    """Return (depth, oxygen cost) for a known site."""
    item = SITE_PROFILES[site]
    return item["depth"], item["oxygen"]
