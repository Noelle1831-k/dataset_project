"""Stateful management operations and contract policy rules."""

from domain import (DomainIssue, GameState, ROLES, TACTICS, make_player,
                    match_outcome, require_choice, require_range)
from journal import Journal
from lexer import SyntaxIssue, decode_int, valid_identity
from registry import Registry


class OperationEngine:
    """Applies validated commands and records reversible mutations."""

    def __init__(self):
        self.state = GameState()
        self.registry = Registry(self.state.players)
        self.journal = Journal()

    def _init_guard(self):
        if not self.state.initialized:
            raise DomainIssue("NO_INIT")

    def _integer(self, cmd, key):
        value = decode_int(cmd.get(key, ""))
        if value is None:
            raise DomainIssue("BAD_ARG")
        return value

    def init(self, cmd):
        cmd.only(("budget", "wage_cap"))
        cmd.require(("budget", "wage_cap"))
        budget = require_range(self._integer(cmd, "budget"), 0, 1000000)
        cap = require_range(self._integer(cmd, "wage_cap"), 1, 100000)
        self.state = GameState()
        self.state.reset(budget, cap)
        self.registry = Registry(self.state.players)
        self.journal.clear()
        return ["OK INIT budget=%d wage_cap=%d" % (budget, cap)]

    def sign(self, cmd):
        self._init_guard()
        cmd.only(("id", "role", "rating", "wage", "form"))
        cmd.require(("id", "role", "rating", "wage"))
        player_id = cmd.get("id")
        if not valid_identity(player_id):
            raise DomainIssue("BAD_ARG")
        role = require_choice(cmd.get("role"), ROLES)
        rating = require_range(self._integer(cmd, "rating"), 0, 100)
        wage = require_range(self._integer(cmd, "wage"), 1, 10000)
        form_text = cmd.get("form", "50")
        form = require_range(decode_int(form_text), 0, 100)
        if self.registry.has(player_id):
            raise DomainIssue("DUP_ID")
        if self.registry.total_wage() + wage > self.state.wage_cap:
            raise DomainIssue("WAGE_CAP")
        fee = wage * 2 + rating * 10
        if fee > self.state.budget:
            raise DomainIssue("BUDGET")
        self.journal.record("SIGN", self.state)
        self.state.budget -= fee
        player = make_player(player_id, role, rating, wage, form)
        self.registry.add(player)
        return ["OK SIGN id=%s role=%s rating=%d form=%d wage=%d fee=%d budget=%d"
                % (player_id, role, rating, form, wage, fee, self.state.budget)]

    def train(self, cmd):
        self._init_guard()
        cmd.only(("id", "points"))
        cmd.require(("id", "points"))
        player_id = cmd.get("id")
        player = self.registry.get(player_id)
        if player is None:
            raise DomainIssue("NOT_FOUND")
        points = require_range(self._integer(cmd, "points"), 1, 10)
        cost = points * 75
        if cost > self.state.budget:
            raise DomainIssue("BUDGET")
        self.journal.record("TRAIN", self.state)
        self.state.budget -= cost
        player.rating = min(100, player.rating + points)
        player.form = min(100, player.form + points * 2)
        player.trainings += 1
        return ["OK TRAIN id=%s points=%d rating=%d form=%d cost=%d budget=%d"
                % (player_id, points, player.rating, player.form,
                   cost, self.state.budget)]

    def match(self, cmd):
        self._init_guard()
        cmd.only(("opponent", "tactic"))
        cmd.require(("opponent", "tactic"))
        opponent = require_range(self._integer(cmd, "opponent"), 0, 100)
        tactic = require_choice(cmd.get("tactic"), TACTICS)
        if self.registry.size() < 3:
            raise DomainIssue("EMPTY")
        total_rating = 0
        total_form = 0
        for player in self.registry.all():
            total_rating += player.rating
            total_form += player.form
        count = self.registry.size()
        power = (2 * total_rating + total_form) // (3 * count)
        adjustment = {"ATTACK": 6, "BALANCED": 0, "DEFEND": -5}[tactic]
        effective = max(0, power + adjustment)
        margin = effective - opponent
        result, reward, points = match_outcome(margin)
        self.journal.record("MATCH", self.state)
        self.state.tick += 1
        self.state.budget += reward
        self.state.points += points
        if result == "WIN":
            self.state.wins += 1
        elif result == "DRAW":
            self.state.draws += 1
        else:
            self.state.losses += 1
        return ["OK MATCH tick=%d result=%s power=%d effective=%d margin=%d tactic=%s reward=%d points=%d budget=%d"
                % (self.state.tick, result, power, effective, margin, tactic,
                   reward, self.state.points, self.state.budget)]

    def rollback(self, cmd):
        self._init_guard()
        cmd.only(("steps",))
        cmd.require(("steps",))
        steps = require_range(self._integer(cmd, "steps"), 1, 1000)
        restored = self.journal.rewind(steps)
        self.state = restored
        self.registry = Registry(self.state.players)
        return ["OK ROLLBACK steps=%d tick=%d budget=%d players=%d points=%d"
                % (steps, self.state.tick, self.state.budget,
                   self.registry.size(), self.state.points)]
