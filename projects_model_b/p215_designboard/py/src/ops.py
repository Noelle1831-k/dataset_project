"""Stateful command engine implementing DesignBoard policy and mutation rules."""

from lexer import (LexError, decode_enum, decode_id, decode_int, decode_note,
                   reject_extra, require_key)
from domain import (KINDS, LABELS, STYLES, element_fields, make_element,
                    move_element, rescale_element)
from registry import Registry
from journal import JournalLog
from search import run_filter
from metrics import render_report

DEFINE_KEYS = {"id", "kind", "x", "y", "w", "h", "style", "note"}
UPDATE_KEYS = {"id", "dx", "dy", "scale", "style", "note"}


class OperationEngine:
    """Routes protocol commands onto a registry plus a rollback journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.routes = {
            "DEFINE": (self.handle_define, True),
            "UPDATE": (self.handle_update, True),
            "LINK": (self.handle_link, True),
            "FILTER": (self.handle_filter, False),
            "INSPECT": (self.handle_inspect, False),
            "ROLLBACK": (self.handle_rollback, False),
            "REPORT": (self.handle_report, False),
        }

    def execute(self, cmd, pairs):
        """Run one command, recording a snapshot only for mutating routes."""
        route = self.routes.get(cmd)
        if route is None:
            raise LexError("UNKNOWN_CMD")
        handler, mutates = route
        snapshot = None
        if mutates:
            snapshot = self.registry.snapshot()
            self.registry.rev += 1
        try:
            lines = handler(pairs)
        except LexError:
            if mutates:
                self.registry.rev -= 1
            raise
        if mutates:
            self.journal.record(snapshot)
        return lines

    def handle_define(self, pairs):
        reject_extra(pairs, DEFINE_KEYS)
        eid = decode_id(require_key(pairs, "id"))
        kind = decode_enum(require_key(pairs, "kind"), KINDS)
        x = decode_int(pairs.get("x", "0"), 0, 1000)
        y = decode_int(pairs.get("y", "0"), 0, 1000)
        w = decode_int(pairs.get("w", "100"), 1, 1000)
        h = decode_int(pairs.get("h", "100"), 1, 1000)
        style = decode_enum(pairs.get("style", "solid"), STYLES)
        note = decode_note(pairs["note"]) if "note" in pairs else ""
        element = make_element(eid, kind, x, y, w, h, style, note)
        self.registry.add(element)
        return ["OK DEFINE %s total=%d" % (element_fields(element),
                                           self.registry.count())]

    def handle_update(self, pairs):
        reject_extra(pairs, UPDATE_KEYS)
        eid = decode_id(require_key(pairs, "id"))
        touched = [key for key in pairs
                   if key in ("dx", "dy", "scale", "style", "note")]
        if not touched:
            raise LexError("BAD_ARG")
        element = self.registry.get(eid)
        dx = decode_int(pairs.get("dx", "0"), -2000, 2000)
        dy = decode_int(pairs.get("dy", "0"), -2000, 2000)
        if "scale" in pairs:
            rescale_element(element, decode_int(pairs["scale"], 100, 40000))
        if "dx" in pairs or "dy" in pairs:
            move_element(element, dx, dy)
        if "style" in pairs:
            element.style = decode_enum(pairs["style"], STYLES)
        if "note" in pairs:
            element.note = decode_note(pairs["note"])
        return ["OK UPDATE id=%s x=%d y=%d w=%d h=%d style=%s rev=%d" % (
            element.eid, element.x, element.y, element.w, element.h,
            element.style, self.registry.rev)]

    def handle_link(self, pairs):
        reject_extra(pairs, {"from", "to", "label"})
        source = decode_id(require_key(pairs, "from"))
        target = decode_id(require_key(pairs, "to"))
        label = decode_enum(pairs.get("label", "flow"), LABELS)
        self.registry.link(source, target, label)
        return ["OK LINK from=%s to=%s label=%s edges=%d" % (
            source, target, label, self.registry.edge_count())]

    def handle_inspect(self, pairs):
        reject_extra(pairs, {"id"})
        eid = decode_id(require_key(pairs, "id"))
        element = self.registry.get(eid)
        lines = ["OK INSPECT %s area=%d rev=%d" % (
            element_fields(element), element.area(), self.registry.rev)]
        if element.note:
            lines.append("NOTE text=%s" % element.note)
        outgoing = sorted(self.registry.outgoing(eid),
                          key=lambda pair: (pair[0], pair[1]))
        for to_id, label in outgoing:
            lines.append("EDGE to=%s label=%s" % (to_id, label))
        return lines

    def handle_filter(self, pairs):
        return run_filter(self.registry, pairs)

    def handle_rollback(self, pairs):
        reject_extra(pairs, {"n"})
        count = decode_int(require_key(pairs, "n"), 1, 1000)
        base, undone = self.journal.rollback(count)
        self.registry.restore(base)
        return ["OK ROLLBACK undone=%d rev=%d elements=%d" % (
            undone, self.registry.rev, self.registry.count())]

    def handle_report(self, pairs):
        reject_extra(pairs, set())
        return render_report(self.registry)
