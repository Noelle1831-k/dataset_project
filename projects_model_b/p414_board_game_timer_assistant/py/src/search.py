"""Predicate filtering, range scans, and multi-key leaderboard sorting."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import domain


def matches(timer, phase, state, alert):
    """True when a timer satisfies every supplied predicate."""
    if phase is not None and timer.phase != phase:
        return False
    if state is not None and timer.status != state:
        return False
    if alert == "yes" and not timer.flagged:
        return False
    if alert == "no" and timer.flagged:
        return False
    return True


def select(items, phase, state, alert):
    """Predicate scan over the identifier-sorted repository view."""
    return [timer for timer in items
            if matches(timer, phase, state, alert)]


def in_range(timer, low, high):
    """Inclusive range scan on remaining seconds."""
    left = domain.remaining(timer)
    return low <= left <= high


def top_k(items, limit, phase):
    """Remaining-time leaderboard with deterministic tie-breaking."""
    pool = [timer for timer in items
            if phase is None or timer.phase == phase]
    pool.sort(key=lambda timer: (-domain.remaining(timer), -timer.turns,
                                 timer.ident))
    return pool[:limit]
