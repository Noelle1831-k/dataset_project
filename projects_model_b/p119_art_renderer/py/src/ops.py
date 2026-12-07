"""Stateful command engine: create, stroke, filter, remove and rollback."""
import domain
import lexer
import metrics


class OperationEngine:
    """Applies validated commands to a registry and records undo entries."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def create(self, args):
        if len(args) != 4:
            return "E_ARGS", []
        key = lexer.valid_id(args[0])
        cols = lexer.parse_int(args[1], 1, domain.DIM_MAX)
        rows = lexer.parse_int(args[2], 1, domain.DIM_MAX)
        palette = lexer.parse_int(args[3], 0, domain.PALETTE_MOD - 1)
        if key is None:
            return "E_ID", []
        if cols is None or rows is None:
            return "E_RANGE", []
        if palette is None:
            return "E_RANGE", []
        if self.registry.find(key) is not None:
            return "E_DUP", []
        seq = self.registry.next_seq()
        layer = domain.Layer(key, cols, rows, palette, seq=seq)
        self.registry.add(layer)
        self.journal.record("CREATE", key, ())
        return None, ["OK CREATE id=%s seq=%d" % (key, seq)]

    def stroke(self, args):
        if len(args) != 3:
            return "E_ARGS", []
        key = lexer.valid_id(args[0])
        count = lexer.parse_int(args[1], 1, domain.STROKE_MAX)
        energy = lexer.parse_int(args[2], 0, domain.INTENSITY_MAX)
        if key is None:
            return "E_ID", []
        if count is None or energy is None:
            return "E_RANGE", []
        layer = self.registry.find(key)
        if layer is None:
            return "E_NOT_FOUND", []
        if not layer.is_live():
            return "E_STATE", []
        saved = layer.snapshot()
        layer.strokes += count
        gain = (count * energy) // 1000
        layer.intensity = min(domain.INTENSITY_MAX, layer.intensity + gain)
        self.journal.record("STROKE", key, saved)
        line = "OK STROKE id=%s strokes=%d intensity=%d" % (key, layer.strokes, layer.intensity)
        return None, [line]

    def filter(self, args):
        if len(args) != 3:
            return "E_ARGS", []
        key = lexer.valid_id(args[0])
        kind = lexer.parse_kind(args[1])
        amount = lexer.parse_int(args[2], 0, domain.INTENSITY_MAX)
        if key is None:
            return "E_ID", []
        if kind is None:
            return "E_SYNTAX", []
        if amount is None:
            return "E_RANGE", []
        layer = self.registry.find(key)
        if layer is None:
            return "E_NOT_FOUND", []
        if not layer.is_live():
            return "E_STATE", []
        saved = layer.snapshot()
        layer.intensity, layer.palette, layer.filter_total = domain.apply_filter(layer, kind, amount)
        layer.filter_count += 1
        self.journal.record("FILTER", key, saved)
        line = "OK FILTER id=%s kind=%s intensity=%d filters=%d score=%d" % (
            key, kind, layer.intensity, layer.filter_count, metrics.score(layer))
        return None, [line]

    def remove(self, args):
        if len(args) != 1:
            return "E_ARGS", []
        key = lexer.valid_id(args[0])
        if key is None:
            return "E_ID", []
        layer = self.registry.find(key)
        if layer is None:
            return "E_NOT_FOUND", []
        if not layer.is_live():
            return "E_STATE", []
        layer.status = domain.STATUS_ARCHIVED
        self.journal.record("REMOVE", key, ())
        return None, ["OK REMOVE id=%s archived=%d" % (key, self.registry.live_count())]

    def rollback(self, args):
        if len(args) != 1:
            return "E_ARGS", []
        steps = lexer.parse_int(args[0], 1, domain.STROKE_MAX)
        if steps is None:
            return "E_RANGE", []
        if self.journal.depth() == 0:
            return "E_EMPTY", []
        undone = self.journal.rollback(self.registry, steps)
        if undone is None:
            return "E_RANGE", []
        return None, ["OK ROLLBACK undone=%d live=%d" % (undone, self.registry.live_count())]
