"""Stateful shot-tracking operations, policy rules and alert thresholds."""

from lexer import LexError, check_keys, decode_choice, decode_id, decode_int, optional
from domain import OUTCOMES, SHOT_TYPES, SPORTS, build_athlete, build_shot, is_made

ALERT_MIN_ATTEMPTS = 5
HOT_ACC_BPS = 4000
COLD_ACC_BPS = 3500
STREAK_LENGTH = 3


def need(args, key):
    """Return a mandatory token value or raise BAD_ARG."""
    if key not in args:
        raise LexError("BAD_ARG")
    return args[key]


class OperationEngine:
    """Applies validated mutations and derives athlete alert codes."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        """Add a new athlete after uniqueness and vocabulary checks."""
        check_keys(args, ("id", "name", "sport"))
        athlete_id = decode_id(need(args, "id"))
        name = decode_id(need(args, "name"))
        sport = decode_choice(need(args, "sport"), SPORTS)
        if self.registry.has_athlete(athlete_id):
            raise LexError("DUP_ID")
        self.journal.record("REGISTER", self.registry.snapshot())
        self.registry.add_athlete(build_athlete(athlete_id, name, sport))
        return {"id": athlete_id, "name": name, "sport": sport}

    def log(self, args):
        """Append a validated shot to the athlete's log."""
        check_keys(args, ("shot", "athlete", "type", "dist", "outcome"))
        shot_id = decode_int(need(args, "shot"), 1, 1000000)
        athlete_id = decode_id(need(args, "athlete"))
        shot_type = decode_choice(need(args, "type"), SHOT_TYPES)
        dist = decode_int(need(args, "dist"), 0, 9999)
        outcome = decode_choice(need(args, "outcome"), OUTCOMES)
        if self.registry.get_shot(shot_id) is not None:
            raise LexError("DUP_SHOT")
        if not self.registry.has_athlete(athlete_id):
            raise LexError("NO_ATHLETE")
        self.journal.record("LOG", self.registry.snapshot())
        shot = build_shot(shot_id, athlete_id, shot_type, dist, outcome)
        self.registry.add_shot(shot)
        return {"shot": shot_id, "athlete": athlete_id, "dist": dist, "outcome": outcome}

    def update(self, args):
        """Mutate an existing shot's distance and/or outcome."""
        check_keys(args, ("shot", "dist", "outcome"))
        shot_id = decode_int(need(args, "shot"), 1, 1000000)
        shot = self.registry.get_shot(shot_id)
        if shot is None:
            raise LexError("NO_SHOT")
        raw_dist = optional(args, "dist")
        raw_outcome = optional(args, "outcome")
        if raw_dist is None and raw_outcome is None:
            raise LexError("BAD_ARG")
        dist = shot.dist if raw_dist is None else decode_int(raw_dist, 0, 9999)
        outcome = shot.outcome if raw_outcome is None else decode_choice(raw_outcome, OUTCOMES)
        self.journal.record("UPDATE", self.registry.snapshot())
        self.registry.replace_shot(build_shot(shot_id, shot.athlete_id, shot.shot_type, dist, outcome))
        return {"shot": shot_id, "dist": dist, "outcome": outcome}

    def remove(self, args):
        """Delete a shot and report the owning athlete."""
        check_keys(args, ("shot",))
        shot_id = decode_int(need(args, "shot"), 1, 1000000)
        shot = self.registry.get_shot(shot_id)
        if shot is None:
            raise LexError("NO_SHOT")
        self.journal.record("REMOVE", self.registry.snapshot())
        self.registry.remove_shot(shot_id)
        return {"shot": shot_id, "athlete": shot.athlete_id}

    def rollback(self, args):
        """Replay the recorded snapshot n mutations back."""
        check_keys(args, ("steps",))
        steps = decode_int(need(args, "steps"), 1, 64)
        try:
            counts = self.journal.rollback(steps, self.registry)
        except ValueError as err:
            raise LexError(str(err))
        return counts

    def alert_for(self, athlete_id):
        """Derive the HOT_STREAK / COLD / none policy code."""
        shots = self.registry.shots_for(athlete_id)
        attempts = len(shots)
        if attempts < ALERT_MIN_ATTEMPTS:
            return "none"
        made = sum(1 for shot in shots if is_made(shot))
        acc_bps = made * 10000 // attempts
        streak = 0
        for shot in reversed(shots):
            if not is_made(shot):
                break
            streak += 1
        if streak >= STREAK_LENGTH and acc_bps >= HOT_ACC_BPS:
            return "HOT_STREAK"
        if acc_bps < COLD_ACC_BPS:
            return "COLD"
        return "none"
