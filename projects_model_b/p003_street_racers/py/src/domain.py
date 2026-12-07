"""Domain entities, vocabularies, and invariant checks."""

from dataclasses import dataclass

CLASSES = ("stock", "muscle", "tuner")
ROUTES = ("city", "highway", "alley")
STATS = ("speed", "handling", "nitro")
ACTIVE = 1
BUSTED = 1


@dataclass
class Racer:
    """A garage entry with immutable identity and mutable performance stats."""

    rid: str
    crew: str
    klass: str
    speed: int
    handling: int
    nitro: int
    runs: int = 0
    total: int = 0
    best: int = 0
    busts: int = 0
    last_score: int = 0
    version: int = 0

    def snapshot(self):
        """Return a plain dict safe for journal storage."""
        return {
            "rid": self.rid, "crew": self.crew, "klass": self.klass,
            "speed": self.speed, "handling": self.handling, "nitro": self.nitro,
            "runs": self.runs, "total": self.total, "best": self.best,
            "busts": self.busts, "last_score": self.last_score, "version": self.version,
        }


def create_racer(rid, crew, klass, speed, handling, nitro):
    """Build a validated racer; callers pass already-decoded fields."""
    return Racer(rid, crew, klass, speed, handling, nitro)


def racer_from_snapshot(data):
    """Rebuild a racer from a journal snapshot dictionary."""
    return Racer(
        data["rid"], data["crew"], data["klass"], data["speed"],
        data["handling"], data["nitro"], data["runs"], data["total"],
        data["best"], data["busts"], data["last_score"], data["version"],
    )


def clamp_stat(value):
    """Clamp a tuned performance value into the inclusive 0..100 band."""
    if value < 0:
        return 0
    if value > 100:
        return 100
    return value


def get_stat(racer, stat):
    """Read one named performance stat."""
    if stat == "speed":
        return racer.speed
    if stat == "handling":
        return racer.handling
    return racer.nitro


def set_stat(racer, stat, value):
    """Write one named performance stat and bump its version."""
    if stat == "speed":
        racer.speed = value
    elif stat == "handling":
        racer.handling = value
    else:
        racer.nitro = value
    racer.version += 1


def invariants_hold(racer):
    """Check the entity bounds that every mutation must preserve."""
    if racer.klass not in CLASSES:
        return False
    if racer.runs < 0 or racer.total < 0 or racer.busts < 0:
        return False
    return all(0 <= value <= 100 for value in (racer.speed, racer.handling, racer.nitro))
