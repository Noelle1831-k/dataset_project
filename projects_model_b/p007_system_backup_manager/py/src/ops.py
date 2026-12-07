"""Stateful backup operations: registration, mutation, restore planning."""

from domain import (build_archive, check_mode, default_ratio, restore_cost,
                    restore_status, SIZE_MAX)
from lexer import LexError, check_keys, decode_bounded, require, valid_target

REGISTER_KEYS = ("id", "target", "mode", "size", "ratio")
UPDATE_KEYS = ("id", "target", "mode", "size", "ratio")
REMOVE_KEYS = ("id",)
RESTORE_KEYS = ("id", "budget")
BUDGET_MAX = 999999999


class OperationEngine:
    """Applies validated commands against a registry and its journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        check_keys(args, REGISTER_KEYS)
        ident = require(args, "id")
        target = require(args, "target")
        mode = require(args, "mode")
        size = decode_bounded(require(args, "size"), 0, SIZE_MAX)
        ratio = None
        if "ratio" in args:
            ratio = decode_bounded(args["ratio"], 0, 10000)
        archive = build_archive(ident, target, mode, size, ratio)
        if self.registry.has(archive.ident):
            raise LexError("DUP_ID")
        self.journal.push("REGISTER", self.registry.snapshot())
        self.registry.add(archive)
        return "OK REGISTER %s %d %d" % (archive.ident, archive.size, archive.ratio)

    def update(self, args):
        check_keys(args, UPDATE_KEYS)
        ident = require(args, "id")
        fields = [key for key in UPDATE_KEYS if key != "id" and key in args]
        if not fields:
            raise LexError("NO_FIELDS")
        current = self.registry.get(ident)
        if current is None:
            raise LexError("NOT_FOUND")
        target = args.get("target", current.target)
        mode = check_mode(args.get("mode", current.mode))
        size = decode_bounded(args["size"], 0, SIZE_MAX) if "size" in args else current.size
        if "ratio" in args:
            ratio = decode_bounded(args["ratio"], 0, 10000)
        elif "mode" in args and mode != current.mode:
            ratio = default_ratio(mode)
        else:
            ratio = current.ratio
        updated = build_archive(ident, target, mode, size, ratio)
        self.journal.push("UPDATE", self.registry.snapshot())
        self.registry.add(updated)
        return "OK UPDATE %s %d %d" % (ident, updated.size, updated.ratio)

    def remove(self, args):
        check_keys(args, REMOVE_KEYS)
        ident = require(args, "id")
        archive = self.registry.get(ident)
        if archive is None:
            raise LexError("NOT_FOUND")
        self.journal.push("REMOVE", self.registry.snapshot())
        self.registry.remove(ident)
        return "OK REMOVE %s %d" % (ident, archive.size)

    def restore(self, args):
        check_keys(args, RESTORE_KEYS)
        ident = require(args, "id")
        archive = self.registry.get(ident)
        if archive is None:
            raise LexError("NOT_FOUND")
        budget = None
        if "budget" in args:
            budget = decode_bounded(args["budget"], 0, BUDGET_MAX)
        cost = restore_cost(archive)
        status, remaining = restore_status(cost, budget)
        return "OK RESTORE %s %s %d %d" % (ident, status, cost, remaining)

    def rollback(self, args):
        check_keys(args, ("steps",))
        steps = decode_bounded(require(args, "steps"), 1, 1000)
        depth = self.journal.rollback(self.registry, steps)
        return "OK ROLLBACK %d %d" % (steps, depth)
