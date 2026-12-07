"""Stateful studio operations, capacity policy and threshold alerts."""
from domain import bounds_for, field_ok, make_class, style_ok
from journal import JournalLog
from lexer import parse_int, valid_id
from registry import Registry
import metrics
import search

MAX_CLASSES = 200


class OperationEngine:
    """Command handlers mutating the registry and appending journal snapshots."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.version = 0

    def _commit(self, item):
        """Record a mutation and build its canonical response lines."""
        self.version += 1
        self.journal.push(self.registry.snapshot())
        head = " score=%d status=%s" % (item.score(), item.status())
        lines = [head]
        if item.status() == "HOT":
            lines.append("ALERT id=%s status=HOT" % item.cid)
        return lines

    def register(self, args):
        cid, style, level, fee = args[0], args[1].upper(), args[2], args[3]
        if not valid_id(cid):
            return ["ERR ARG_TYPE"]
        if self.registry.contains(cid):
            return ["ERR DUP_ID"]
        if not style_ok(style):
            return ["ERR ARG_RANGE"]
        ok, code, lv = parse_int(level, 1, 5)
        if not ok:
            return ["ERR " + code]
        ok, code, fc = parse_int(fee, 0, 1000000)
        if not ok:
            return ["ERR " + code]
        if self.registry.count() >= MAX_CLASSES:
            return ["ERR CAPACITY"]
        item = make_class(cid, style, lv, fc)
        self.registry.insert(item)
        tail = self._commit(item)
        return ["OK REGISTER id=%s%s" % (cid, tail[0])] + tail[1:]

    def update(self, args):
        cid, field, raw = args[0], args[1].upper(), args[2]
        item = self.registry.get(cid)
        if item is None:
            return ["ERR NOT_FOUND"]
        if not field_ok(field):
            return ["ERR BAD_FIELD"]
        low, high = bounds_for(field)
        ok, code, value = parse_int(raw, low, high)
        if not ok:
            return ["ERR " + code]
        if field == "LEVEL":
            item.level = value
        elif field == "FEE":
            item.fee = value
        elif field == "ENROLLED":
            item.enrolled = value
        else:
            item.rating = value
        tail = self._commit(item)
        head = "OK UPDATE id=%s field=%s value=%d%s" % (cid, field, value, tail[0])
        return [head] + tail[1:]

    def remove(self, args):
        cid = args[0]
        item = self.registry.remove(cid)
        if item is None:
            return ["ERR NOT_FOUND"]
        self.version += 1
        self.journal.push(self.registry.snapshot())
        return ["OK REMOVE id=%s remaining=%d" % (cid, self.registry.count())]

    def rollback(self, args):
        ok, code, steps = parse_int(args[0], 1, 1000000)
        if not ok:
            return ["ERR " + code]
        done, snap = self.journal.rewind(steps)
        if not done:
            return ["ERR NO_HISTORY"]
        self.registry.restore(snap)
        return ["OK ROLLBACK steps=%d remaining=%d" % (steps, self.registry.count())]

    def filter_cmd(self, args):
        style = args[0].upper()
        if style != "*" and not style_ok(style):
            return ["ERR ARG_RANGE"]
        ok, code, min_level = parse_int(args[1], 0, 5)
        if not ok:
            return ["ERR " + code]
        ok, code, max_fee = parse_int(args[2], 0, 1000000)
        if not ok:
            return ["ERR " + code]
        hits = search.filter_classes(self.registry.ordered(), style, min_level, max_fee)
        lines = ["OK FILTER count=%d" % len(hits)]
        for item in hits:
            lines.append(metrics.format_class(item))
        return lines

    def leaderboard(self, args):
        ok, code, top = parse_int(args[0], 1, 100)
        if not ok:
            return ["ERR " + code]
        ranked = search.leaderboard(self.registry.ordered(), top)
        lines = ["OK LEADERBOARD count=%d" % len(ranked)]
        pos = 1
        for item in ranked:
            lines.append(metrics.format_rank(pos, item))
            pos += 1
        return lines

    def report(self, args):
        return [metrics.format_report(metrics.analyze(self.registry.ordered()))]
