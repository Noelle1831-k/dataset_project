"""Stateful coaching operations, policy guards and recommendation dispatch."""

from domain import advise, changed, make_player, score_player, status_of
from lexer import decode_int, keys_are, valid_identifier
from registry import Registry
from journal import Journal
from search import top_k
from metrics import render_header, render_rows, summarize


class OperationEngine:
    """Owns the active session, player registry and rollback journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = Journal()
        self.budget = None
        self.target = None

    def _active(self):
        return self.budget is not None

    def init(self, fields):
        """Start a fresh deterministic scenario."""
        if not keys_are(fields, ("budget", "target")):
            return "ERR BAD_ARG"
        budget = decode_int(fields["budget"], 100, 100000)
        target = decode_int(fields["target"], 1, 500)
        if budget is None or target is None:
            return "ERR BAD_ARG"
        self.registry.clear()
        self.journal.clear()
        self.budget, self.target = budget, target
        return "OK INIT budget={} target={}".format(budget, target)

    def register(self, fields):
        """Admit a validated player if capacity and budget permit it."""
        if not self._active():
            return "ERR NO_SESSION"
        if not keys_are(fields, ("id", "role", "pos", "res"), ("goal",)):
            return "ERR BAD_ARG"
        ident = fields["id"]
        role = decode_int(fields["role"], 1, 4)
        pos = decode_int(fields["pos"], 0, 23)
        res = decode_int(fields["res"], 0, 1000)
        goal = decode_int(fields.get("goal", "0"), 0, 100)
        if not valid_identifier(ident) or None in (role, pos, res, goal):
            return "ERR BAD_ARG"
        player = make_player(ident, role, pos, res, goal)
        if player is None:
            return "ERR BAD_ARG"
        if self.registry.get(ident) is not None:
            return "ERR EXISTS"
        if self.registry.count() >= 12:
            return "ERR CAPACITY"
        if self.registry.total_resources() + res > self.budget:
            return "ERR BUDGET"
        self.registry.add(player)
        self.journal.log("REGISTER", None, player)
        return "OK REGISTER id={} score={} status={}".format(
            ident, score_player(player, self.target), status_of(player, self.target))

    def update(self, fields):
        """Apply selected attribute changes with the same budget policy."""
        if not self._active():
            return "ERR NO_SESSION"
        if not keys_are(fields, ("id",), ("pos", "res", "goal")):
            return "ERR BAD_ARG"
        player = self.registry.get(fields.get("id"))
        if player is None:
            return "ERR NOT_FOUND"
        if len(fields) == 1:
            return "ERR BAD_ARG"
        pos = player.pos if "pos" not in fields else decode_int(fields["pos"], 0, 23)
        res = player.res if "res" not in fields else decode_int(fields["res"], 0, 1000)
        goal = player.goal if "goal" not in fields else decode_int(fields["goal"], 0, 100)
        if None in (pos, res, goal):
            return "ERR BAD_ARG"
        candidate = make_player(player.ident, player.role, pos, res, goal)
        if candidate is None:
            return "ERR BAD_ARG"
        delta = candidate.res - player.res
        if self.registry.total_resources() + delta > self.budget:
            return "ERR BUDGET"
        self.registry.put(candidate)
        self.journal.log("UPDATE", player, candidate)
        return "OK UPDATE id={} score={} status={}".format(
            player.ident, score_player(candidate, self.target), status_of(candidate, self.target))

    def remove(self, fields):
        """Remove a player and journal the inverse insertion."""
        if not self._active():
            return "ERR NO_SESSION"
        if not keys_are(fields, ("id",)):
            return "ERR BAD_ARG"
        ident = fields["id"]
        player = self.registry.get(ident)
        if player is None:
            return "ERR NOT_FOUND"
        self.registry.remove(ident)
        self.journal.log("REMOVE", player, None)
        return "OK REMOVE id={} remaining={}".format(ident, self.registry.count())

    def evaluate(self, fields):
        """Emit the coach's recommendation for one player."""
        if not self._active():
            return "ERR NO_SESSION"
        if not keys_are(fields, ("id",)):
            return "ERR BAD_ARG"
        player = self.registry.get(fields["id"])
        if player is None:
            return "ERR NOT_FOUND"
        action, reason = advise(player, self.target)
        return "EVAL id={} score={} status={} action={} reason={}".format(
            player.ident, score_player(player, self.target),
            status_of(player, self.target), action, reason)

    def rollback(self, fields):
        """Replay inverse mutations in last-in-first-out order."""
        if not self._active():
            return "ERR NO_SESSION"
        if not keys_are(fields, ("steps",)):
            return "ERR BAD_ARG"
        steps = decode_int(fields["steps"], 1, 100)
        if steps is None:
            return "ERR BAD_ARG"
        restored = self.journal.rollback(self.registry, steps)
        if restored == 0:
            return "ERR JOURNAL_EMPTY"
        return "OK ROLLBACK steps={} restored={} count={}".format(
            steps, restored, self.registry.count())

    def leaderboard(self, fields):
        """Format a filtered, ranked and statistically summarized board."""
        if not self._active():
            return ["ERR NO_SESSION"]
        if not keys_are(fields, ("k",), ("role", "min_score")):
            return ["ERR BAD_ARG"]
        limit = decode_int(fields["k"], 1, 20)
        role = None if "role" not in fields else decode_int(fields["role"], 1, 4)
        minimum = 0 if "min_score" not in fields else decode_int(fields["min_score"], 0, 9999)
        if limit is None or (("role" in fields) and role is None):
            return ["ERR BAD_ARG"]
        if "min_score" in fields and minimum is None:
            return ["ERR BAD_ARG"]
        ranked, total = top_k(self.registry.values(), self.target, limit, role, minimum)
        summary = summarize(ranked, self.registry.total_resources(), self.budget)
        lines = [render_header(total, len(ranked), summary)]
        lines.extend(render_rows(ranked, self.target))
        return lines
