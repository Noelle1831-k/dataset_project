"""Stateful scouting transactions, policy checks and journal triggers."""
from domain import (
    MAX_AGE,
    MIN_AGE,
    MAX_BUDGET,
    MAX_FEE,
    MAX_RATING,
    MIN_RATING,
    MAX_SLOTS,
    MAX_JOURNAL_STEPS,
    normalise_role,
    overall_score,
)
from lexer import decode_int, has_only_keys, identifier_ok, reject_unknown


class OperationEngine:
    """Owns mutable club policy while delegating storage and history."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.budget = 0
        self.slots = 0
        self.initialized = False

    def snapshot(self):
        """Capture the complete mutable club state for the journal."""
        return {"budget": self.budget, "players": self.registry.snapshot_players()}

    def _record(self):
        """Append a post-transaction snapshot."""
        self.journal.record(self.snapshot())

    def init(self, pairs):
        """Reset the club and establish a fresh, replayable journal."""
        error = has_only_keys(pairs, ("budget", "slots"))
        if error is not None:
            return [error]
        budget, error = decode_int(pairs["budget"], 0, MAX_BUDGET, "budget", pairs)
        if error is not None:
            return [error]
        slots, error = decode_int(pairs["slots"], 1, MAX_SLOTS, "slots", pairs)
        if error is not None:
            return [error]
        self.budget = budget
        self.slots = slots
        self.initialized = True
        self.registry.clear()
        self.journal.reset(self.snapshot())
        return ["OK INIT budget=%d slots=%d" % (budget, slots)]

    def sign(self, pairs):
        """Validate and recruit one athlete under budget and capacity rules."""
        if not self.initialized:
            return ["ERR NO_INIT"]
        error = reject_unknown(pairs, ("id", "name", "role", "age", "skill", "potential", "fee"))
        if error is not None:
            return [error]
        required = ("id", "name", "role", "age", "skill", "potential", "fee")
        if any(key not in pairs for key in required):
            return ["ERR MISSING_ARG"]
        player_id = pairs["id"]
        name = pairs["name"]
        if not identifier_ok(player_id) or not identifier_ok(name):
            return ["ERR SYNTAX"]
        role = normalise_role(pairs["role"])
        if role is None:
            return ["ERR ROLE"]
        age, error = decode_int(pairs["age"], MIN_AGE, MAX_AGE, "age", pairs)
        if error is not None:
            return [error]
        skill, error = decode_int(pairs["skill"], MIN_RATING, MAX_RATING, "skill", pairs)
        if error is not None:
            return [error]
        potential, error = decode_int(pairs["potential"], MIN_RATING, MAX_RATING, "potential", pairs)
        if error is not None:
            return [error]
        fee, error = decode_int(pairs["fee"], 0, MAX_FEE, "fee", pairs)
        if error is not None:
            return [error]
        if self.registry.get(player_id) is not None:
            return ["ERR DUP_ID"]
        if self.registry.count() >= self.slots:
            return ["ERR ROSTER_FULL"]
        if fee > self.budget:
            return ["ERR BUDGET"]
        player = {
            "id": player_id,
            "name": name,
            "role": role,
            "age": age,
            "skill": skill,
            "potential": potential,
            "fee": fee,
            "score": 0,
        }
        player["score"] = overall_score(player)
        self.registry.add(player)
        self.budget -= fee
        self._record()
        return ["OK SIGN id=%s overall=%d budget=%d roster=%d" % (
            player_id, player["score"], self.budget, self.registry.count()
        )]

    def train(self, pairs):
        """Spend budget on capped skill growth and record the transaction."""
        if not self.initialized:
            return ["ERR NO_INIT"]
        error = has_only_keys(pairs, ("id", "gain"))
        if error is not None:
            return [error]
        player = self.registry.get(pairs["id"])
        if player is None:
            return ["ERR NOT_FOUND"]
        gain, error = decode_int(pairs["gain"], 1, 10, "gain", pairs)
        if error is not None:
            return [error]
        if player["skill"] >= MAX_RATING:
            return ["ERR MAXED"]
        effective = min(gain, MAX_RATING - player["skill"])
        cost = effective * 250
        if cost > self.budget:
            return ["ERR BUDGET"]
        player["skill"] += effective
        player["score"] = overall_score(player)
        self.budget -= cost
        self._record()
        return ["OK TRAIN id=%s skill=%d cost=%d budget=%d" % (
            player["id"], player["skill"], cost, self.budget
        )]

    def release(self, pairs):
        """Remove an athlete and refund one quarter of the signing fee."""
        if not self.initialized:
            return ["ERR NO_INIT"]
        error = has_only_keys(pairs, ("id",))
        if error is not None:
            return [error]
        player = self.registry.remove(pairs["id"])
        if player is None:
            return ["ERR NOT_FOUND"]
        refund = player["fee"] // 4
        self.budget += refund
        self._record()
        return ["OK RELEASE id=%s refund=%d budget=%d roster=%d" % (
            player["id"], refund, self.budget, self.registry.count()
        )]

    def rollback(self, pairs):
        """Restore an earlier snapshot and truncate the superseded history."""
        if not self.initialized:
            return ["ERR NO_INIT"]
        error = has_only_keys(pairs, ("steps",))
        if error is not None:
            return [error]
        steps, error = decode_int(pairs["steps"], 1, MAX_JOURNAL_STEPS, "steps", pairs)
        if error is not None:
            return [error]
        restored = self.journal.rollback(steps)
        if restored is None:
            return ["ERR ROLLBACK_RANGE"]
        self.budget = restored["budget"]
        self.registry.restore(restored["players"])
        return ["OK ROLLBACK steps=%d roster=%d budget=%d" % (
            steps, self.registry.count(), self.budget
        )]
