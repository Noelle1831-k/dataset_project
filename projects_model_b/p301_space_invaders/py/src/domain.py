"""Domain entities, constants and invariant helpers."""
from dataclasses import dataclass

KIND_SPEED = {"SCOUT": 1, "DRONE": 2, "TANK": 3}
KIND_POINTS = {"SCOUT": 10, "DRONE": 20, "TANK": 30}
KINDS = frozenset(KIND_SPEED)
STATUS_ACTIVE = "ACTIVE"
STATUS_OVER = "OVER"


@dataclass
class GameState:
    """Mutable simulation state independent of the alien repository."""

    width: int = 9
    wave: int = 1
    tick: int = 0
    score: int = 0
    ship_x: int = 4
    shields: int = 3
    initialized: bool = False
    game_over: bool = False


@dataclass
class Alien:
    """A registered invader with integer-only combat attributes."""

    aid: int
    kind: str
    x: int
    hp: int
    max_hp: int
    points: int
    alive: bool = True

    def damage(self, amount=1):
        """Apply non-negative damage and report whether it was destroyed."""
        if amount <= 0:
            return False
        self.hp = max(0, self.hp - amount)
        if self.hp == 0:
            self.alive = False
            return True
        return False


def build_alien(aid, kind, x, hp):
    """Build a validated alien and derive its score value."""
    if kind not in KINDS or hp < 1 or hp > 5 or aid < 1:
        raise ValueError("DOMAIN")
    return Alien(aid, kind, x, hp, hp, KIND_POINTS[kind] * hp)


def fresh_state(width, shields):
    """Return a newly initialized state with a centered ship."""
    return GameState(width=width, wave=1, tick=0, score=0,
                     ship_x=width // 2, shields=shields, initialized=True)


def state_header(state, alive, total):
    """Canonical game status line."""
    game = STATUS_OVER if state.game_over else STATUS_ACTIVE
    return ("STATE width=%d wave=%d tick=%d score=%d ship=%d shields=%d "
            "alive=%d total=%d game=%s" %
            (state.width, state.wave, state.tick, state.score, state.ship_x,
             state.shields, alive, total, game))


def alien_line(alien):
    """Canonical roster line for one alien."""
    status = "ALIVE" if alien.alive else "DEAD"
    return ("ALIEN id=%d kind=%s x=%d hp=%d/%d status=%s points=%d" %
            (alien.aid, alien.kind, alien.x, alien.hp, alien.max_hp,
             status, alien.points))
