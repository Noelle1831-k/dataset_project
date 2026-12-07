"""Stateful domain operations, policy validation and metric triggers."""

from domain import (DEFAULT_STRENGTH, FILTER_KEYS, MAX_BASE, MAX_DIM, MAX_SAMPLE,
                    MAX_SAMPLES, MAX_STRENGTH, MIN_DIM, ORDERS, clamp, idiv)
from lexer import decode_id, parse_int
from metrics import analyze, render_asset, render_metrics
from search import collect, order_rows, render_rows, top_k

MAX_FILTER_BOUND = 2000
MAX_LIMIT = 1000


def reject(code):
    """Uniform error reply tuple."""
    return ("ERR %s" % code, False)


class OperationEngine:
    """Executes domain commands against the registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _number(self, args, key, fallback=None):
        raw = args.get(key)
        if raw is None:
            return fallback, None
        value = parse_int(raw)
        if value is None:
            return None, "BAD_ARG"
        return value, None

    def _target(self, args):
        """Resolve the id argument to an existing asset."""
        raw = args.get("id")
        if raw is None:
            return None, reject("SYNTAX")
        ident = decode_id(raw)
        if ident is None:
            return None, reject("BAD_ARG")
        asset = self.registry.find(ident)
        if asset is None:
            return None, reject("NOT_FOUND")
        return asset, None

    def op_register(self, args):
        if not args or not set(args) <= {"id", "w", "h", "base", "intensity"}:
            return reject("SYNTAX")
        ident = decode_id(args.get("id", ""))
        if ident is None:
            return reject("BAD_ARG")
        dims = {}
        for key in ("w", "h", "base"):
            if key not in args:
                return reject("SYNTAX")
            dims[key], error = self._number(args, key)
            if error is not None:
                return reject(error)
        intensity, error = self._number(args, "intensity", DEFAULT_STRENGTH)
        if error is not None:
            return reject(error)
        if not (MIN_DIM <= dims["w"] <= MAX_DIM and MIN_DIM <= dims["h"] <= MAX_DIM):
            return reject("OUT_OF_RANGE")
        if not (0 <= dims["base"] <= MAX_BASE):
            return reject("OUT_OF_RANGE")
        if not (0 <= intensity <= MAX_STRENGTH):
            return reject("OUT_OF_RANGE")
        asset = self.registry.create(ident, dims["w"], dims["h"], dims["base"], intensity)
        if asset is None:
            return reject("DUP_ID")
        return ("OK REGISTER id=%s" % ident, False)

    def op_feed(self, args):
        if not args or not set(args) <= {"id", "v"}:
            return reject("SYNTAX")
        asset, failure = self._target(args)
        if failure is not None:
            return failure
        raw = args.get("v")
        if raw is None:
            return reject("SYNTAX")
        pieces = raw.split(",")
        if len(pieces) < 1 or len(pieces) > MAX_SAMPLES:
            return reject("OUT_OF_RANGE")
        values = []
        for piece in pieces:
            value = parse_int(piece)
            if value is None:
                return reject("BAD_ARG")
            if value < -MAX_SAMPLE or value > MAX_SAMPLE:
                return reject("OUT_OF_RANGE")
            values.append(value)
        asset.samples = values
        return ("OK FEED id=%s n=%d" % (asset.ident, len(values)), False)

    def sharpen(self, samples, strength):
        """One unsharp-mask pass over an integer sample track."""
        result = []
        count = len(samples)
        for position in range(count):
            left = samples[position - 1] if position > 0 else samples[position]
            right = samples[position + 1] if position + 1 < count else samples[position]
            diff = 2 * samples[position] - left - right
            result.append(clamp(samples[position] + idiv(diff * strength, 100),
                                -MAX_SAMPLE, MAX_SAMPLE))
        return result

    def op_enhance(self, args):
        if not args or not set(args) <= {"id", "strength"}:
            return reject("SYNTAX")
        asset, failure = self._target(args)
        if failure is not None:
            return failure
        if not asset.has_samples():
            return reject("NO_SAMPLES")
        strength, error = self._number(args, "strength", asset.intensity)
        if error is not None:
            return reject(error)
        if not (0 <= strength <= MAX_STRENGTH):
            return reject("OUT_OF_RANGE")
        self.journal.record(asset.ident, asset.samples)
        asset.samples = self.sharpen(asset.samples, strength)
        asset.intensity = strength
        stats = analyze(asset.samples, asset.base, asset.intensity)
        template = "OK ENHANCE id=%s strength=%d score=%d mean=%d"
        return (template % (asset.ident, strength, stats["score"], stats["mean"]), False)

    def op_metrics(self, args):
        if not args or not set(args) <= {"id"}:
            return reject("SYNTAX")
        asset, failure = self._target(args)
        if failure is not None:
            return failure
        if not asset.has_samples():
            return reject("NO_SAMPLES")
        stats = analyze(asset.samples, asset.base, asset.intensity)
        return (render_metrics(asset.ident, stats), False)

    def op_filter(self, args):
        if not args or not set(args) <= {"key", "min", "max", "order", "limit"}:
            return reject("SYNTAX")
        key = args.get("key")
        if key not in FILTER_KEYS:
            return reject("BAD_ARG")
        if "min" not in args:
            return reject("SYNTAX")
        low, error = self._number(args, "min")
        if error is not None:
            return reject(error)
        high, error = self._number(args, "max", MAX_FILTER_BOUND)
        if error is not None:
            return reject(error)
        if high < low:
            return reject("OUT_OF_RANGE")
        order = args.get("order", "asc")
        if order not in ORDERS:
            return reject("BAD_ARG")
        limit, error = self._number(args, "limit", 0)
        if error is not None:
            return reject(error)
        if limit < 0 or limit > MAX_LIMIT:
            return reject("OUT_OF_RANGE")
        rows = collect(self.registry, key, low, high)
        ordered = top_k(order_rows(rows, order), limit)
        lines = ["OK FILTER count=%d" % len(ordered)]
        lines.extend(render_rows(self.registry, ordered))
        return ("\n".join(lines), False)

    def op_rollback(self, args):
        if not args or not set(args) <= {"id", "steps"}:
            return reject("SYNTAX")
        asset, failure = self._target(args)
        if failure is not None:
            return failure
        steps, error = self._number(args, "steps", 1)
        if error is not None:
            return reject(error)
        if steps < 1 or steps > 16:
            return reject("OUT_OF_RANGE")
        snapshot = self.journal.undo(asset.ident, steps)
        if snapshot is None:
            return reject("NO_HISTORY")
        asset.samples = snapshot
        stats = analyze(asset.samples, asset.base, asset.intensity)
        template = "OK ROLLBACK id=%s steps=%d score=%d"
        return (template % (asset.ident, steps, stats["score"]), False)

    def op_inspect(self, args):
        if not args or not set(args) <= {"id"}:
            return reject("SYNTAX")
        asset, failure = self._target(args)
        if failure is not None:
            return failure
        history = self.journal.depth(asset.ident)
        if not asset.has_samples():
            return (render_asset(asset, 0, "NONE", history), False)
        stats = analyze(asset.samples, asset.base, asset.intensity)
        line = render_asset(asset, stats["score"], stats["verdict"], history)
        return (line, False)
