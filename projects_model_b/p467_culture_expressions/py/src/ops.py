"""Transactional domain operations with deterministic policy checks."""

import domain
import lexer
from registry import LIMIT


class OperationEngine:
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        if lexer.has_unknown(args, {"id", "kind", "region", "duration", "score", "title"}):
            return ["ERR ARG"]
        expr, err = domain.make_expression(args)
        if err:
            return ["ERR " + err]
        if self.registry.contains(expr.ident):
            return ["ERR DUP"]
        if self.registry.size() >= LIMIT:
            return ["ERR STATE"]
        self.journal.record(self.registry)
        self.registry.add(expr)
        return ["OK id=%s total=%d" % (expr.ident, self.registry.size())]

    def update(self, args):
        if lexer.has_unknown(args, {"id", "score", "duration", "status"}):
            return ["ERR ARG"]
        ident, err = lexer.read_text(args, "id", 24)
        if err:
            return ["ERR " + err]
        old = self.registry.get(ident)
        if old is None:
            return ["ERR NOTFOUND"]
        work = old.copy()
        err = domain.mutate_expression(work, args)
        if err:
            return ["ERR " + err]
        self.journal.record(self.registry)
        self.registry.replace(work)
        return ["OK id=%s score=%d status=%s" % (ident, work.score, work.status)]

    def remove(self, args):
        if lexer.has_unknown(args, {"id"}):
            return ["ERR ARG"]
        ident, err = lexer.read_text(args, "id", 24)
        if err:
            return ["ERR " + err]
        if not self.registry.contains(ident):
            return ["ERR NOTFOUND"]
        self.journal.record(self.registry)
        self.registry.remove(ident)
        return ["OK id=%s total=%d" % (ident, self.registry.size())]

    def rollback(self, args):
        if any(key != "n" for key in args):
            return ["ERR ARG"]
        n, err = lexer.to_int(args.get("n"), 1, 256)
        if err:
            return ["ERR " + err]
        if self.journal.empty():
            return ["ERR EMPTY"]
        if n > self.journal.checkpoint():
            return ["ERR ARG"]
        undone = self.journal.rollback(self.registry, n)
        return ["OK undone=%d total=%d" % (undone, self.registry.size())]
