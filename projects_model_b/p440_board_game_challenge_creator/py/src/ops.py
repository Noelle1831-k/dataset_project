"""Stateful challenge operations: creation, configuration and replay."""
from domain import (BOARDS, MAX_DIFFICULTY, MAX_PLAYERS, MAX_RESOURCES,
                    MISSION_KINDS, MIN_DIFFICULTY, MIN_PLAYERS,
                    attach, build, set_config)
import metrics
from journal import JournalLog
from lexer import int_field, no_extra_keys, pattern_id, word_field
from registry import Repository


def failure(code):
    """Render the single canonical error line."""
    return ["ERR " + code]


class OperationEngine:
    """Applies validated commands against repository and journal."""

    def __init__(self):
        self.registry = Repository()
        self.journal = JournalLog()

    def create(self, pairs):
        allowed = ("id", "board", "players", "difficulty", "resources")
        if not no_extra_keys(pairs, allowed):
            return failure("ARG")
        cid = pairs.get("id")
        if cid is None or not pattern_id(cid, 16):
            return failure("ARG")
        board, code = word_field(pairs, "board", BOARDS)
        if code:
            return failure(code)
        players, code = int_field(pairs, "players", MIN_PLAYERS, MAX_PLAYERS)
        if code:
            return failure(code)
        difficulty, code = int_field(pairs, "difficulty", MIN_DIFFICULTY, MAX_DIFFICULTY)
        if code:
            return failure(code)
        resources, code = int_field(pairs, "resources", 0, MAX_RESOURCES)
        if code:
            return failure(code)
        if self.registry.has(cid):
            return failure("DUPLICATE")
        self.journal.record(self.registry.snapshot())
        challenge = build(cid, board, players, difficulty, resources)
        self.registry.add(challenge)
        score = metrics.score_of(challenge)
        return ["OK CREATE id=%s score=%d tier=%s" %
                (cid, score, metrics.tier_of(score))]

    def config(self, pairs):
        allowed = ("id", "key", "value")
        if not no_extra_keys(pairs, allowed) or "id" not in pairs:
            return failure("ARG")
        cid = pairs["id"]
        if not pattern_id(cid, 16):
            return failure("ARG")
        key, code = word_field(pairs, "key", ("board", "players", "difficulty", "resources"))
        if code:
            return failure(code)
        if key == "board":
            value, code = word_field(pairs, "value", BOARDS)
        else:
            bounds = {"players": (MIN_PLAYERS, MAX_PLAYERS),
                      "difficulty": (MIN_DIFFICULTY, MAX_DIFFICULTY),
                      "resources": (0, MAX_RESOURCES)}[key]
            value, code = int_field(pairs, "value", bounds[0], bounds[1])
        if code:
            return failure(code)
        challenge = self.registry.get(cid)
        if challenge is None:
            return failure("NOT_FOUND")
        self.journal.record(self.registry.snapshot())
        set_config(challenge, key, value)
        rev = self.registry.bump()
        return ["OK CONFIG id=%s rev=%d" % (cid, rev)]

    def mission(self, pairs):
        allowed = ("id", "name", "target", "type")
        if not no_extra_keys(pairs, allowed) or "id" not in pairs:
            return failure("ARG")
        cid = pairs["id"]
        if not pattern_id(cid, 16):
            return failure("ARG")
        name = pairs.get("name")
        if name is None or not pattern_id(name, 12):
            return failure("ARG")
        target, code = int_field(pairs, "target", 1, 99)
        if code:
            return failure(code)
        kind, code = word_field(pairs, "type", MISSION_KINDS, required=False)
        if code:
            return failure(code)
        challenge = self.registry.get(cid)
        if challenge is None:
            return failure("NOT_FOUND")
        if len(challenge.missions) >= 8:
            return failure("LIMIT")
        for existing in challenge.missions:
            if existing.name == name:
                return failure("DUPLICATE")
        self.journal.record(self.registry.snapshot())
        attach(challenge, name, kind or "CONQUER", target)
        self.registry.bump()
        return ["OK MISSION id=%s missions=%d targets=%d" %
                (cid, challenge.mission_count(), challenge.targets())]

    def score(self, pairs):
        if not no_extra_keys(pairs, ("id",)) or "id" not in pairs:
            return failure("ARG")
        cid = pairs["id"]
        if not pattern_id(cid, 16):
            return failure("ARG")
        challenge = self.registry.get(cid)
        if challenge is None:
            return failure("NOT_FOUND")
        value = metrics.score_of(challenge)
        return ["OK SCORE id=%s score=%d tier=%s alerts=%s" %
                (cid, value, metrics.tier_of(value), metrics.alerts_of(challenge))]

    def rollback(self, pairs):
        if not no_extra_keys(pairs, ("n",)) or "n" not in pairs:
            return failure("ARG")
        steps, code = int_field(pairs, "n", 1, 200)
        if code:
            return failure(code)
        snapshot, code = self.journal.undo(steps)
        if code:
            return failure(code)
        self.registry.restore(snapshot)
        return ["OK ROLLBACK restored=%d rev=%d" % (steps, self.registry.rev)]
