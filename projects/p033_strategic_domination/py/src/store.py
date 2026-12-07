"""Core province containers and deterministic world initialization."""
from dataclasses import dataclass, field

MAX_PROV = 200
MAX_HISTORY = 100
TERRAINS = ("PLAIN", "HILL", "FOREST")
ATK = (100, 110, 80)
DEF = (100, 130, 120)


@dataclass
class Province:
    pid: int
    owner: str
    terrain: int
    garrison: int
    fort: int
    value: int

    def score(self):
        bonus = 30 if self.owner == "P" else 0
        return 20 * self.value + 3 * self.garrison + 4 * self.fort + bonus


@dataclass
class GameState:
    n: int = 0
    gold: int = 0
    manpower: int = 0
    turns: int = 0
    provinces: list = field(default_factory=list)


def owner_name(token):
    """Normalize an owner token to P or E, else None."""
    upper = token.upper()
    if upper in ("P", "PLAYER"):
        return "P"
    if upper in ("E", "ENEMY"):
        return "E"
    return None


def terrain_index(token):
    """Map a terrain token to its zero-based index."""
    upper = token.upper()
    if upper in TERRAINS:
        return TERRAINS.index(upper)
    return None


def make_province(pid):
    """Build one deterministic province from its numeric id."""
    owner = "P" if pid == 1 else "E"
    garrison = 10 if pid == 1 else 4 + (pid * 7) % 9
    return Province(pid, owner, (pid - 1) % 3, garrison, 0, 3 + (pid * 5) % 7)


def new_game(n):
    """Create a fresh initialized game with n provinces."""
    provinces = [make_province(pid) for pid in range(1, n + 1)]
    return GameState(n=n, gold=800, manpower=400, turns=0, provinces=provinces)


def valid_id(state, pid):
    """Tell whether an id refers to a live province."""
    return 1 <= pid <= state.n


def get_province(state, pid):
    """Look up a province with a simple guarded index."""
    if not valid_id(state, pid):
        return None
    return state.provinces[pid - 1]
