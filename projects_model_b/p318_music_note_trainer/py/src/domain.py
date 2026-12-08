"""Domain entities, mode constants and drill-item invariants."""

from dataclasses import dataclass

MODE_NOTE = 1
MODE_INTERVAL = 2
MODE_NAMES = {MODE_NOTE: "NOTE", MODE_INTERVAL: "INTERVAL"}
MODE_CODES = {"NOTE": MODE_NOTE, "INTERVAL": MODE_INTERVAL}
STATUS_ACTIVE = "ACTIVE"

MIN_LEVEL = 1
MAX_LEVEL = 5
MIN_SEED = 0
MAX_SEED = 9999
MIN_ITEM_VALUE = 1
MAX_ITEM_VALUE = 12
MAX_LATENCY = 60000
LEVEL_UP_STREAK = 3
BASE_ITEMS = 4
MAX_STREAK_LEVEL = 5


@dataclass
class Exercise:
    """A single trainer drill plus its running scoreboard counters."""

    eid: str
    mode: int
    level: int
    seed: int
    signature: int
    attempts: int = 0
    correct: int = 0
    streak: int = 0
    best_streak: int = 0
    latency_total: int = 0
    level_ups: int = 0

    def clone(self):
        return Exercise(**self.__dict__)


def mode_code(text):
    """Map an uppercase mode word to its numeric constant."""
    if text in MODE_CODES:
        return MODE_CODES[text]
    raise ValueError(text)


def mode_label(code):
    return MODE_NAMES[code]


def signature_of(eid):
    """Deterministic id signature: weighted sum of ASCII bytes."""
    total = 0
    for index, ch in enumerate(eid):
        total += (index + 1) * ord(ch)
    return total


def item_cap(ex):
    """Number of distinct drill items the current level exposes."""
    return BASE_ITEMS + ex.level


def expected_answer(ex, q):
    """Integer expected answer in 1..12 for the q-th attempt of an exercise."""
    base = ex.signature + ex.seed
    if ex.mode == MODE_NOTE:
        return ((base + (q + 1) * 7 + ex.level * 5) % 12) + 1
    return ((base + (q + 1) * 5 + ex.level * 3) % 12) + 1


def build_exercise(eid, mode, level, seed):
    """Validate invariants and construct a fresh exercise."""
    if mode not in MODE_NAMES:
        raise ValueError("mode")
    if level < MIN_LEVEL or level > MAX_LEVEL:
        raise ValueError("level")
    if seed < MIN_SEED or seed > MAX_SEED:
        raise ValueError("seed")
    return Exercise(eid=eid, mode=mode, level=level, seed=seed,
                    signature=signature_of(eid))


def accuracy_bp(correct, attempts):
    """Integer basis-point accuracy, floored, zero-safe."""
    if attempts <= 0:
        return 0
    return (10000 * correct) // attempts
