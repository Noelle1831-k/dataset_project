"""Stateful paint operations, validation gates, and opacity policy thresholds."""

from domain import (BLENDS, BRUSHES, LOW_OPACITY, HIGH_OPACITY,
                    OVERSIZE_LIMIT, build_stroke, is_low, is_high, is_oversize)
from lexer import decode_bounded, decode_choice, split_key_value, is_identifier


class OperationEngine:
    """Applies validated mutations and exposes policy alert counters."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _prepare(self):
        self.journal.capture(self.registry)

    def add(self, args):
        if len(args) != 5:
            return "ERR BAD_SYNTAX"
        ident, brush, size_tok, opacity_tok, blend_tok = args
        if not is_identifier(ident):
            return "ERR BAD_VALUE"
        brush, err = decode_choice(brush, BRUSHES)
        if err:
            return err
        size, err = decode_bounded(size_tok, 1, 512)
        if err:
            return err
        opacity, err = decode_bounded(opacity_tok, 0, 10000)
        if err:
            return err
        blend, err = decode_choice(blend_tok, BLENDS)
        if err:
            return err
        if self.registry.contains(ident):
            return "ERR DUPLICATE"
        stroke, err = build_stroke(ident, brush, size, opacity, blend, 0)
        if err:
            return err
        self._prepare()
        self.registry.add(stroke)
        return "OK ADD id=%s total=%d" % (ident, self.registry.count())

    def update(self, args):
        if len(args) < 2 or len(args) > 4:
            return "ERR BAD_SYNTAX"
        ident = args[0]
        current = self.registry.get(ident)
        if current is None:
            return "ERR NOT_FOUND"
        changes = {}
        for token in args[1:]:
            key, raw = split_key_value(token)
            if key is None:
                return "ERR BAD_SYNTAX"
            if key not in ("size", "opacity", "blend") or key in changes:
                return "ERR BAD_KEY"
            if key == "blend":
                value, err = decode_choice(raw, BLENDS)
            elif key == "size":
                value, err = decode_bounded(raw, 1, 512)
            else:
                value, err = decode_bounded(raw, 0, 10000)
            if err:
                return err
            changes[key] = value
        self._prepare()
        current.size = changes.get("size", current.size)
        current.opacity = changes.get("opacity", current.opacity)
        current.blend = changes.get("blend", current.blend)
        return "OK UPDATE id=%s changed=%d" % (ident, len(changes))

    def remove(self, args):
        if len(args) != 1:
            return "ERR BAD_SYNTAX"
        ident = args[0]
        if not self.registry.contains(ident):
            return "ERR NOT_FOUND"
        self._prepare()
        self.registry.remove(ident)
        return "OK REMOVE id=%s total=%d" % (ident, self.registry.count())

    def rollback(self, args):
        if len(args) != 1:
            return "ERR BAD_SYNTAX"
        from lexer import decode_int
        steps = decode_int(args[0])
        if steps is None or steps < 0 or steps > 100000:
            return "ERR BAD_VALUE"
        effective = self.journal.rollback(self.registry, steps)
        return "OK ROLLBACK steps=%d total=%d" % (effective, self.registry.count())

    def alert_counts(self):
        low = high = oversize = 0
        for row in self.registry.values():
            if is_low(row.opacity):
                low += 1
            if is_high(row.opacity):
                high += 1
            if is_oversize(row.size):
                oversize += 1
        return {"low": low, "high": high, "oversize": oversize}

    @staticmethod
    def policy():
        return (LOW_OPACITY, HIGH_OPACITY, OVERSIZE_LIMIT)
