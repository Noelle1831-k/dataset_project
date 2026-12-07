"""Stateful domain operations, policy rules and mutation orchestration."""
from domain import (MAX_DIFFICULTY, MAX_ID, MAX_PLAN, MIN_PLAN, SKILLS,
                    apply_log, build_session, is_overrun, pace_bps)
from journal import JournalLog
from lexer import decode_ident, decode_int, decode_skill, require_arity
from registry import Registry


class OperationEngine:
    """Applies validated commands to the registry and journal."""

    def __init__(self, registry=None, journal=None):
        self.registry = registry if registry is not None else Registry()
        self.journal = journal if journal is not None else JournalLog()

    def register(self, tokens):
        """REGISTER <id> <lang> <skill> <minutes> <difficulty>."""
        require_arity(tokens, 6)
        sid = decode_int(tokens[1], 1, MAX_ID)
        lang = decode_ident(tokens[2])
        skill = decode_skill(tokens[3], SKILLS)
        minutes = decode_int(tokens[4], MIN_PLAN, MAX_PLAN)
        difficulty = decode_int(tokens[5], 1, MAX_DIFFICULTY)
        session = build_session(sid, lang, skill, minutes, difficulty)
        self.registry.add(session)
        self.journal.record_register(sid)
        return ["OK id={} status={}".format(session.sid, session.status)]

    def log(self, tokens):
        """LOG <id> <actualMinutes> <scoreBps>."""
        require_arity(tokens, 4)
        sid = decode_int(tokens[1], 1, MAX_ID)
        minutes = decode_int(tokens[2], 1, MAX_PLAN)
        score = decode_int(tokens[3], 0, 10000)
        session = self.registry.require(sid)
        snapshot = session.copy()
        self.journal.record_log(snapshot)
        apply_log(session, minutes, score)
        return ["OK id={} logs={} total={} score={} pace={} overrun={}".format(
            session.sid, session.logs, session.actual, session.score,
            pace_bps(session), is_overrun(session))]

    def remove(self, tokens):
        """REMOVE <id>."""
        require_arity(tokens, 2)
        sid = decode_int(tokens[1], 1, MAX_ID)
        session = self.registry.require(sid)
        self.journal.record_remove(session.copy())
        self.registry.remove(sid)
        return ["OK removed={} remaining={}".format(sid, self.registry.count())]
