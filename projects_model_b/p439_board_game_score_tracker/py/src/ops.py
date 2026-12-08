"""Stateful mutations: registration, scored turns, removal and rollback."""

from domain import MAX_DELTA, MAX_ID, apply_delta, make_player
from lexer import (LexError, decode_delta, decode_game, decode_id,
                   decode_limit, decode_name, expect_arity)


class OperationEngine:
    """Applies commands that change registry state."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, tokens):
        """Create a zero-score player after validating id, name and game."""
        expect_arity(tokens, 4, 4)
        pid = decode_id(tokens[1], 1, MAX_ID)
        name = decode_name(tokens[2])
        game = decode_game(tokens[3])
        if self.registry.get(pid) is not None:
            raise LexError("DUP", "id", str(pid))
        player = make_player(pid, name, game)
        self.registry.add(player)
        self.journal.record_register(pid)
        return ["OK REGISTER id=%d name=%s game=%s score=0 plays=0" % (pid, name, game)]

    def update(self, tokens):
        """Apply one delta turn and surface clamping plus threshold alerts."""
        expect_arity(tokens, 3, 3)
        pid = decode_id(tokens[1], 1, MAX_ID)
        delta = decode_delta(tokens[2], -MAX_DELTA, MAX_DELTA)
        player = self.registry.get(pid)
        if player is None:
            raise LexError("NOTFOUND", "id", str(pid))
        before = player.state()
        clamped, alert = apply_delta(player, delta)
        self.journal.record_update(pid, before)
        self.registry.counters["updates"] += 1
        line = "OK UPDATE id=%d score=%d delta=%d plays=%d clamped=%d alert=%d" % (
            pid, player.score, delta, player.plays, clamped, alert)
        return [line]

    def remove(self, tokens):
        """Drop a player, keeping a full image for later rollback."""
        expect_arity(tokens, 2, 2)
        pid = decode_id(tokens[1], 1, MAX_ID)
        player = self.registry.get(pid)
        if player is None:
            raise LexError("NOTFOUND", "id", str(pid))
        state = player.state()
        game = player.game
        score = player.score
        self.journal.record_remove(player, state)
        self.registry.remove(pid)
        return ["OK REMOVE id=%d game=%s score=%d removed=1" % (pid, game, score)]

    def rollback(self, tokens):
        """Revert the newest `count` mutations in strict reverse order."""
        expect_arity(tokens, 2, 2)
        count = decode_limit(tokens[1], 1, 100, "count")
        reverted = self.journal.revert(count, self.registry)
        return ["OK ROLLBACK requested=%d reverted=%d players=%d" % (
            count, reverted, self.registry.total())]
