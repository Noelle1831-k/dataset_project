"""Stateful command operations and simulation policy."""
from dataclasses import asdict

from domain import GameState, KINDS, KIND_SPEED, build_alien, state_header, alien_line
from journal import JournalLog
from metrics import describe_stats
from registry import Registry
from search import filter_roster, top_aliens


class OperationEngine:
    """Coordinates game state, registry policy and transactional history."""

    def __init__(self):
        self.state = GameState()
        self.registry = Registry()
        self.journal = JournalLog()

    def _frame(self):
        return {"state": asdict(self.state),
                "registry": self.registry.export()}

    def _commit(self):
        self.journal.capture(self._frame())

    def _restore(self, frame):
        self.state = GameState(**frame["state"])
        self.registry.restore(frame["registry"])

    def initialize(self, width, shields):
        """Reset all modules and establish the baseline frame."""
        self.state = GameState(width=width, ship_x=width // 2,
                               shields=shields, initialized=True)
        self.registry.reset()
        self.journal.reset(self._frame())
        return ["OK INIT width=%d shields=%d wave=1 tick=0" % (width, shields)]

    def spawn(self, kind, x, hp):
        """Register one alien when capacity and coordinates allow it."""
        if not self.state.initialized:
            return ["ERR STATE"]
        if self.registry.count() >= Registry.MAX_ALIENS:
            return ["ERR LIMIT"]
        alien = build_alien(self.registry.next_id, kind, x, hp)
        self.registry.add(alien)
        self._commit()
        return ["OK SPAWN id=%d kind=%s x=%d hp=%d points=%d" %
                (alien.aid, alien.kind, alien.x, alien.hp, alien.points)]

    def move(self, delta):
        """Translate the ship while enforcing sector boundaries."""
        if not self.state.initialized:
            return ["ERR STATE"]
        target = self.state.ship_x + delta
        if target < 0 or target >= self.state.width:
            return ["ERR BOUNDS"]
        self.state.ship_x = target
        self._commit()
        return ["OK MOVE x=%d" % target]

    def fire(self, aid):
        """Damage a living alien and award points on destruction."""
        if not self.state.initialized:
            return ["ERR STATE"]
        alien = self.registry.get(aid)
        if alien is None:
            return ["ERR NOT_FOUND"]
        if not alien.alive:
            return ["ERR DEAD"]
        destroyed = alien.damage(1)
        if destroyed:
            self.state.score += alien.points
        self._commit()
        flag = 1 if destroyed else 0
        return ["OK FIRE id=%d hp=%d destroyed=%d score=%d" %
                (aid, alien.hp, flag, self.state.score)]

    def step(self, count):
        """Advance deterministic patrol ticks for every living alien."""
        if not self.state.initialized:
            return ["ERR STATE"]
        for _ in range(count):
            self.state.tick += 1
            for alien in self.registry.alive_sorted():
                speed = KIND_SPEED[alien.kind]
                if self.state.tick % speed != 0:
                    continue
                direction = 1 if (alien.aid + self.state.tick) % 2 == 0 else -1
                target = alien.x + direction
                if target < 0 or target >= self.state.width:
                    target = alien.x - direction
                alien.x = target
        self._commit()
        return ["OK STEP n=%d tick=%d alive=%d" %
                (count, self.state.tick, self.registry.alive_count())]

    def rollback(self, steps):
        """Restore an earlier successful mutation frame."""
        if not self.state.initialized:
            return ["ERR STATE"]
        frame = self.journal.rollback(steps)
        if frame is None:
            return ["ERR EMPTY"]
        self._restore(frame)
        return ["OK ROLLBACK steps=%d tick=%d score=%d" %
                (steps, self.state.tick, self.state.score)]

    def report(self, view, kind, limit):
        """Render state, roster, aggregate metrics or a top-K table."""
        if not self.state.initialized:
            return ["ERR STATE"]
        rows = self.registry.all_sorted()
        if view == "state":
            return [state_header(self.state, self.registry.alive_count(),
                                 self.registry.count())]
        if view == "roster":
            chosen = filter_roster(rows, kind)
            lines = [alien_line(alien) for alien in chosen]
            lines.append("END ROSTER count=%d" % len(chosen))
            return lines
        if view == "stats":
            return [describe_stats(rows, self.registry)]
        if view == "top":
            lines = []
            for rank, alien in enumerate(top_aliens(rows, limit), 1):
                lines.append("TOP rank=%d id=%d points=%d kind=%s" %
                             (rank, alien.aid, alien.points, alien.kind))
            lines.append("END TOP count=%d" % len(lines))
            return lines
        return ["ERR ARG"]
