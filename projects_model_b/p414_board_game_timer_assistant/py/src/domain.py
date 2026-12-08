"""Timer entity model, lifecycle constants, and exact tick invariants."""

ACTIVE = "ACTIVE"
PAUSED = "PAUSED"
FINISHED = "FINISHED"
STATES = (ACTIVE, PAUSED, FINISHED)


class Timer:
    """A phase timer with per-turn budgets and accumulated play time."""

    __slots__ = (
        "ident", "phase", "turns", "budget", "alert", "used", "elapsed",
        "alerts", "flagged", "status", "total_turns",
    )

    def __init__(self, ident, phase, turns, budget, alert):
        self.ident = ident
        self.phase = phase
        self.turns = turns
        self.budget = budget
        self.alert = alert
        self.used = 0
        self.elapsed = 0
        self.alerts = 0
        self.flagged = False
        self.status = ACTIVE
        self.total_turns = turns


def remaining(timer):
    """Seconds left in the current turn, floored at zero."""
    left = timer.budget - timer.used
    return left if left > 0 else 0


def snapshot(timer):
    """Return a plain-field copy for journal storage, or None."""
    if timer is None:
        return None
    return {name: getattr(timer, name) for name in Timer.__slots__}


def restore(data):
    """Rebuild a detached timer from a journal snapshot."""
    if data is None:
        return None
    timer = Timer(data["ident"], data["phase"], data["turns"],
                  data["budget"], data["alert"])
    timer.used = data["used"]
    timer.elapsed = data["elapsed"]
    timer.alerts = data["alerts"]
    timer.flagged = data["flagged"]
    timer.status = data["status"]
    timer.total_turns = data["total_turns"]
    return timer


def hold(timer):
    """Pause an active timer; return False when the transition is illegal."""
    if timer.status != ACTIVE:
        return False
    timer.status = PAUSED
    return True


def resume(timer):
    """Restart a paused timer; return False when it is not paused."""
    if timer.status != PAUSED:
        return False
    timer.status = ACTIVE
    return True


def end_turn(timer):
    """Manually close one turn, finishing the phase when turns run out."""
    if timer.status == FINISHED or timer.turns <= 0:
        return False
    timer.turns -= 1
    timer.used = 0
    timer.flagged = False
    if timer.turns == 0:
        timer.status = FINISHED
    return True


def consume(timer, seconds):
    """Apply exact seconds; returns (turns_ended, alert_fired) or None."""
    if timer.status != ACTIVE:
        return None
    timer.used += seconds
    timer.elapsed += seconds
    ended = 0
    while timer.used >= timer.budget and timer.turns > 0:
        timer.used -= timer.budget
        timer.turns -= 1
        timer.flagged = False
        ended += 1
        if timer.turns == 0:
            timer.status = FINISHED
            timer.used = 0
            break
    alerted = False
    if (timer.status == ACTIVE and not timer.flagged
            and remaining(timer) <= timer.alert):
        timer.flagged = True
        timer.alerts += 1
        alerted = True
    return ended, alerted
