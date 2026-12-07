"""Stateful budget operations, policy gates and alert triggers."""

from domain import MAX_LIMIT, MIN_LIMIT, Envelope
from lexer import LexError, decode_int, is_identifier
from metrics import err_bad_arg, err_dup_id, err_no_id


class OperationEngine:
    """Mutating command handlers bound to a registry and a journal."""

    def __init__(self, registry, journal):
        """Wire the engine to its repository, journal and alert counter."""
        self.registry = registry
        self.journal = journal
        self.alerts = 0

    def register(self, ident, limit_tok):
        """Create a new envelope after identifier and limit validation."""
        if not is_identifier(ident):
            return [err_bad_arg("id")]
        try:
            limit = decode_int(limit_tok, MIN_LIMIT, MAX_LIMIT)
        except LexError:
            return [err_bad_arg("limit")]
        if self.registry.has(ident):
            return [err_dup_id(ident)]
        self.journal.record(self.registry.items(), self.alerts)
        self.registry.add(Envelope(ident, limit))
        return ["OK REGISTER id=%s limit=%d spent=0" % (ident, limit)]

    def spend(self, ident, amount_tok):
        """Charge an amount and emit an alert on the first over-limit crossing."""
        if not is_identifier(ident):
            return [err_bad_arg("id")]
        try:
            amount = decode_int(amount_tok, MIN_LIMIT, MAX_LIMIT)
        except LexError:
            return [err_bad_arg("amount")]
        env = self.registry.get(ident)
        if env is None:
            return [err_no_id(ident)]
        was_over = env.spent > env.limit
        self.journal.record(self.registry.items(), self.alerts)
        env.spent += amount
        line = "OK SPEND id=%s amount=%d spent=%d remaining=%d util=%d status=%s" % (
            ident, amount, env.spent, env.remaining(), env.util_bps(), env.status())
        lines = [line]
        if not was_over and env.spent > env.limit:
            self.alerts += 1
            lines.append("ALERT over id=%s over_by=%d" % (ident, env.spent - env.limit))
        return lines

    def adjust(self, ident, delta_tok):
        """Shift the limit while keeping it above spending and inside bounds."""
        if not is_identifier(ident):
            return [err_bad_arg("id")]
        try:
            delta = decode_int(delta_tok, -MAX_LIMIT, MAX_LIMIT)
        except LexError:
            return [err_bad_arg("delta")]
        env = self.registry.get(ident)
        if env is None:
            return [err_no_id(ident)]
        new_limit = env.limit + delta
        if new_limit < MIN_LIMIT or new_limit > MAX_LIMIT:
            return [err_bad_arg("limit")]
        if new_limit < env.spent:
            return ["ERR BUDGET_BELOW_SPEND %s" % ident]
        self.journal.record(self.registry.items(), self.alerts)
        env.limit = new_limit
        return ["OK ADJUST id=%s limit=%d delta=%d util=%d status=%s" % (
            ident, new_limit, delta, env.util_bps(), env.status())]

    def remove(self, ident):
        """Archive an envelope, keeping an undo frame for restoration."""
        if not is_identifier(ident):
            return [err_bad_arg("id")]
        env = self.registry.get(ident)
        if env is None:
            return [err_no_id(ident)]
        self.journal.record(self.registry.items(), self.alerts)
        self.registry.drop(ident)
        return ["OK REMOVE id=%s limit=%d spent=%d" % (ident, env.limit, env.spent)]
