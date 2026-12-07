"""Stateful vault operations and policy validation."""

from domain import analyze_secret, make_entry
from lexer import (LexError, parse_int, valid_id, valid_secret,
                   valid_service, valid_vault)
from registry import Registry
from journal import Journal

REGISTER_KEYS = {"id", "vault", "service", "secret"}


def ensure_keys(args, required, optional=()):
    """Reject unknown, duplicate-at-policy, and missing argument keys."""
    allowed = set(required) | set(optional)
    extra = set(args) - allowed
    if extra:
        raise LexError("ARG")
    for key in required:
        if key not in args:
            raise LexError("ARG")


class OperationEngine:
    """Applies validated commands and emits canonical response lines."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        ensure_keys(args, ("id", "vault", "service", "secret"))
        ident, vault = args["id"], args["vault"]
        service, secret = args["service"], args["secret"]
        if not valid_id(ident) or not valid_vault(vault):
            raise LexError("ARG")
        if not valid_service(service) or not valid_secret(secret):
            raise LexError("ARG")
        if self.registry.contains(ident):
            raise LexError("EXISTS")
        entry = make_entry(ident, vault, service, secret, 1)
        self.registry.add(entry)
        self.journal.note_register(entry)
        self.registry.bump()
        return ["OK REGISTERED id=%s strength=%d grade=%s version=1"
                % (ident, entry.strength, entry.grade)]

    def update(self, args):
        ensure_keys(args, ("id", "secret"), ("service",))
        ident, secret = args["id"], args["secret"]
        if not valid_id(ident) or not valid_secret(secret):
            raise LexError("ARG")
        before = self.registry.get(ident)
        if before is None:
            raise LexError("NOT_FOUND")
        service = args.get("service", before.service)
        if not valid_service(service):
            raise LexError("ARG")
        fresh = make_entry(ident, before.vault, service, secret,
                           before.version + 1)
        self.journal.note_update(before)
        self.registry.replace(fresh)
        self.registry.bump()
        return ["OK UPDATED id=%s strength=%d grade=%s version=%d"
                % (ident, fresh.strength, fresh.grade, fresh.version)]

    def remove(self, args):
        ensure_keys(args, ("id",))
        ident = args["id"]
        if not valid_id(ident):
            raise LexError("ARG")
        before = self.registry.get(ident)
        if before is None:
            raise LexError("NOT_FOUND")
        self.journal.note_remove(before)
        self.registry.drop(ident)
        self.registry.bump()
        return ["OK REMOVED id=%s" % ident]

    def analyze(self, args):
        ensure_keys(args, ("id",))
        ident = args["id"]
        if not valid_id(ident):
            raise LexError("ARG")
        entry = self.registry.get(ident)
        if entry is None:
            raise LexError("NOT_FOUND")
        facts = analyze_secret(entry.secret)
        return ["OK ANALYZE id=%s length=%d classes=%d unique=%d repeats=%d "
                "common=%d strength=%d grade=%s version=%d"
                % (ident, facts["length"], facts["classes"], facts["unique"],
                   facts["repeats"], facts["common"], facts["strength"],
                   facts["grade"], entry.version)]

    def rollback(self, args):
        ensure_keys(args, ("steps",))
        steps = parse_int(args["steps"], 1, 1000)
        if self.journal.size() == 0:
            raise LexError("EMPTY")
        applied = self.journal.rollback(self.registry, steps)
        self.registry.bump()
        return ["OK ROLLBACK reverted=%d revision=%d"
                % (applied, self.registry.revision)]
