"""Stateful match operations: seeded resolution and policy application."""

from domain import SIDE_ORD, TYPE_ORD, opposing

WEATHER_SHOT = {"CLEAR": 60, "RAIN": -40, "WIND": -20}
WEATHER_PASS = {"CLEAR": 40, "RAIN": -90, "WIND": -60}


def seeded_roll(seed, tick, side_ord, type_ord):
    """Deterministic non-negative LCG-style roll in [0, 1000)."""
    base = abs(seed) * 1103515245
    return (base + tick * 12345 + side_ord * 7 + type_ord * 13) % 1000


def shot_chance(match, side):
    """Weather plus home-venue modifier folded into an integer percentage."""
    venue_bonus = 0
    if match.venue == "HOME" and side == "home":
        venue_bonus = 30
    if match.venue == "AWAY" and side == "away":
        venue_bonus = 30
    return 180 + WEATHER_SHOT[match.weather] + venue_bonus


class OperationEngine:
    """Applies typed actions and keeps the journal in lockstep."""

    __slots__ = ("journal",)

    def __init__(self, journal):
        self.journal = journal

    def resolve(self, match, side, kind):
        """Advance one tick, checkpoint first, then mutate accumulators."""
        self.journal.push(match.mid, match.snapshot())
        match.tick += 1
        roll = seeded_roll(match.seed, match.tick, SIDE_ORD[side], TYPE_ORD[kind])
        if kind == "shot":
            result = self._shot(match, side, roll)
        elif kind == "pass":
            result = self._pass(match, side, roll)
        elif kind == "press":
            result = self._press(match, side, roll)
        else:
            result = self._foul(match, side, roll)
        match.events.append("%d:%s:%s:%s" % (match.tick, side, kind, result))
        return result

    def _shot(self, match, side, roll):
        stats = match.stats[side]
        chance = shot_chance(match, side)
        stats["shots"] += 1
        if roll < chance:
            stats["goals"] += 1
            stats["ontarget"] += 1
            match.score[side] += 1
            return "GOAL"
        if roll < chance + 250:
            stats["ontarget"] += 1
            return "SAVED"
        return "OFF"

    def _pass(self, match, side, roll):
        stats = match.stats[side]
        stats["passes"] += 1
        threshold = 700 + WEATHER_PASS[match.weather]
        if roll < threshold:
            stats["completed"] += 1
            return "COMPLETE"
        return "INTERCEPTED"

    def _press(self, match, side, roll):
        stats = match.stats[side]
        stats["presses"] += 1
        if roll < 421:
            stats["turnovers"] += 1
            return "TAKEN"
        return "BEATEN"

    def _foul(self, match, side, roll):
        stats = match.stats[side]
        stats["fouls"] += 1
        if roll < 81:
            stats["red"] += 1
            return "RED"
        if roll < 301:
            stats["yellow"] += 1
            return "YELLOW"
        return "PLAYON"

    def undo(self, match, count):
        """Delegate rewinding while keeping one journal authority."""
        return self.journal.rollback(match, count)


def pressure_index(match, side):
    """Simple derived discipline index used by reports (0..10000)."""
    fouls = match.stats[side]["fouls"]
    cards = match.stats[side]["yellow"] + 2 * match.stats[side]["red"]
    if fouls == 0:
        return 0
    return min(10000, cards * 10000 // fouls)


def contest_balance(match):
    """Non-negative swing metric between the two sides' shot counts."""
    home = match.stats["home"]["shots"]
    away = match.stats["away"]["shots"]
    return abs(home - away) * 100 // (home + away + 1)


def mirror(match, side):
    """Expose the opposing token for tactical follow-up actions."""
    return opposing(side)
