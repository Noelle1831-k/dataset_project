"""Stateful document operations, policy checks and alert triggers."""

from domain import KINDS, STYLES, build_document, needs_alert, score, touch
from lexer import LexError, parse_id, parse_int, parse_pairs, require

CREATE_KEYS = {"id", "kind", "style", "words", "tables", "images"}
UPDATE_KEYS = {"id", "field", "value"}
FIELD_BOUNDS = {"words": (0, 100000), "tables": (0, 1000), "images": (0, 1000)}


class OpError(Exception):
    """Operational failure carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class OperationEngine:
    """Applies validated mutations and emits canonical response lines."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _record(self):
        self.journal.record(self.registry.snapshot())

    def create(self, pairs):
        if set(pairs) != CREATE_KEYS:
            raise LexError("syntax")
        doc_id = parse_id(require(pairs, "id"))
        kind = pairs["kind"]
        style = pairs["style"]
        if kind not in KINDS or style not in STYLES:
            raise LexError("bad")
        words = parse_int(pairs["words"], *FIELD_BOUNDS["words"])
        tables = parse_int(pairs["tables"], *FIELD_BOUNDS["tables"])
        images = parse_int(pairs["images"], *FIELD_BOUNDS["images"])
        if self.registry.exists(doc_id):
            raise OpError("exists")
        self._record()
        version = self.registry.bump()
        doc = build_document(doc_id, kind, style, words, tables, images, version)
        self.registry.add(doc)
        lines = ["OK created id=%s score=%d" % (doc_id, score(doc))]
        if needs_alert(doc):
            lines.append("ALERT high_complexity")
        return lines

    def update(self, pairs):
        if set(pairs) != UPDATE_KEYS:
            raise LexError("syntax")
        doc_id = parse_id(require(pairs, "id"))
        field = pairs["field"]
        if field not in ("words", "tables", "images", "style"):
            raise LexError("bad")
        doc = self.registry.get(doc_id)
        if doc is None:
            raise OpError("not_found")
        if field == "style":
            value = pairs["value"]
            if value not in STYLES:
                raise LexError("bad")
            new_value, rendered = value, value
        else:
            new_value = parse_int(pairs["value"], *FIELD_BOUNDS[field])
            rendered = str(new_value)
        self._record()
        version = self.registry.bump()
        setattr(doc, field, new_value)
        updated = touch(doc, version)
        self.registry.add(updated)
        lines = ["OK updated id=%s %s=%s score=%d" % (doc_id, field, rendered, score(updated))]
        if needs_alert(updated):
            lines.append("ALERT high_complexity")
        return lines

    def remove(self, pairs):
        if set(pairs) != {"id"}:
            raise LexError("syntax")
        doc_id = parse_id(require(pairs, "id"))
        if not self.registry.exists(doc_id):
            raise OpError("not_found")
        self._record()
        self.registry.bump()
        self.registry.remove(doc_id)
        return ["OK removed id=%s" % doc_id]

    def rollback(self, pairs):
        if set(pairs) != {"steps"}:
            raise LexError("syntax")
        steps = parse_int(require(pairs, "steps"), 1, 100)
        result = self.journal.replay(steps)
        if result is None:
            raise OpError("empty")
        applied, (version, docs) = result
        self.registry.restore(version, docs)
        return ["OK rollback applied=%d version=%d" % (applied, version)]

    def dispatch(self, command, args):
        """Route a mutating command, translating decode failures."""
        try:
            if command == "CREATE":
                return self.create(parse_pairs(args, CREATE_KEYS))
            if command == "UPDATE":
                return self.update(parse_pairs(args, UPDATE_KEYS))
            if command == "REMOVE":
                return self.remove(parse_pairs(args, {"id"}))
            return self.rollback(parse_pairs(args, {"steps"}))
        except LexError as exc:
            raise OpError("syntax" if str(exc) == "syntax" else "bad")
