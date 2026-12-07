"""Stateful roster operations and policy enforcement."""

from domain import build_athlete
from journal import JournalLog
from lexer import InputError, parse_int, parse_word, require_sport
from metrics import render_report
from registry import Registry
from search import filter_sport, top_ids


class OperationEngine:
    """Coordinates registry mutations, budget policy, and journal entries."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def _commit(self, mutate):
        """Record a pre-state and apply one already validated mutation."""
        self.journal.record(self.registry)
        return mutate()

    def sign(self, tokens):
        """Recruit a player when the id is unique and salary is affordable."""
        player = build_athlete(tokens)
        if self.registry.has(player.ident):
            raise InputError("DUPLICATE")
        if player.salary > self.registry.budget:
            raise InputError("FUNDS")

        def apply():
            self.registry.budget -= player.salary
            self.registry.add(player)
            return "OK SIGN id={} sport={} rating={} budget={}".format(
                player.ident, player.sport, player.rating, self.registry.budget
            )

        return self._commit(apply)

    def train(self, tokens):
        """Pay a training fee, then grow rating and session count."""
        if len(tokens) != 2:
            raise InputError("BAD_SYNTAX")
        ident = parse_word(tokens[0], 1, 12)
        delta = parse_int(tokens[1], 1, 10)
        player = self.registry.get(ident)
        if player is None:
            raise InputError("NOT_FOUND")
        cost = delta * 500
        if cost > self.registry.budget:
            raise InputError("FUNDS")

        def apply():
            self.registry.budget -= cost
            rating = player.train(delta)
            return "OK TRAIN id={} rating={} sessions={} budget={}".format(
                ident, rating, player.sessions, self.registry.budget
            )

        return self._commit(apply)

    def trade(self, tokens):
        """Remove an athlete and credit the negotiated transfer price."""
        if len(tokens) != 2:
            raise InputError("BAD_SYNTAX")
        ident = parse_word(tokens[0], 1, 12)
        price = parse_int(tokens[1], 0, 100000)
        if not self.registry.has(ident):
            raise InputError("NOT_FOUND")

        def apply():
            self.registry.remove(ident)
            self.registry.budget += price
            return "OK TRADE id={} price={} roster={} budget={}".format(
                ident, price, self.registry.size(), self.registry.budget
            )

        return self._commit(apply)

    def match(self, tokens):
        """Resolve a deterministic fixture using rating, depth, and training."""
        if len(tokens) != 2:
            raise InputError("BAD_SYNTAX")
        sport = require_sport(tokens[0])
        opponent = parse_int(tokens[1], 0, 150)
        roster = filter_sport(self.registry.all(), sport)
        if not roster:
            raise InputError("NO_ROSTER")
        total_rating = sum(player.rating for player in roster)
        sessions = sum(player.sessions for player in roster)
        power = total_rating // len(roster) + min(12, sessions) + min(8, len(roster) * 2)
        if power > opponent:
            outcome, change = "WIN", 5000
        elif power == opponent:
            outcome, change = "DRAW", 1000
        else:
            outcome, change = "LOSS", -2000
        before = self.registry.budget

        def apply():
            self.registry.budget = max(0, before + change)
            return "MATCH {} power={} opp={} budget={}".format(
                outcome, power, opponent, self.registry.budget
            )

        return self._commit(apply)

    def rollback(self, tokens):
        """Revert a validated number of successful mutations."""
        if len(tokens) != 1:
            raise InputError("BAD_SYNTAX")
        count = parse_int(tokens[0], 1, 99)
        self.journal.rollback(self.registry, count)
        return "OK ROLLBACK n={} roster={} budget={}".format(
            count, self.registry.size(), self.registry.budget
        )

    def report(self, tokens):
        """Render aggregate and top-K roster metrics with optional filtering."""
        if len(tokens) > 2:
            raise InputError("BAD_SYNTAX")
        sport = None
        top = 3
        if tokens:
            sport = require_sport(tokens[0])
        if len(tokens) == 2:
            top = parse_int(tokens[1], 1, 10)
        players = self.registry.all()
        if sport is not None:
            players = filter_sport(players, sport)
        ranked = top_ids(players, top)
        return render_report(players, ranked, self.registry.budget, sport or "all")

    def dispatch(self, command, tokens):
        """Route a parsed command name to its operation."""
        return {
            "SIGN": self.sign,
            "TRAIN": self.train,
            "TRADE": self.trade,
            "MATCH": self.match,
            "ROLLBACK": self.rollback,
            "REPORT": self.report,
        }[command](tokens)
