"""Stateful mutation operations, validation policy, and rollback control."""

from domain import COLORS, MAX_WORDS, MAX_PRIORITY, MIN_PRIORITY, FlowError, make_note
from journal import JournalLog
from lexer import parse_id, parse_int, parse_text, split_pair
from registry import Registry


def parse_options(tokens, allowed, required=()):
    """Decode unique key=value options and enforce required keys."""
    values = {}
    for token in tokens:
        key, value = split_pair(token)
        if key not in allowed:
            raise FlowError("BAD_FIELD")
        if key in values:
            raise FlowError("BAD_FIELD")
        values[key] = value
    for key in required:
        if key not in values:
            raise FlowError("MISSING_ARGS")
    return values


class OperationEngine:
    """Owns the live registry and transaction journal for all mutations."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.sequence = 0

    def _commit(self):
        self.journal.record(self.registry)
        self.sequence += 1

    def create(self, args):
        if len(args) < 5:
            raise FlowError("MISSING_ARGS")
        ident = parse_id(args[0])
        fields = parse_options(args[1:], ("title", "color", "priority", "words"),
                               ("title", "color", "priority", "words"))
        title = parse_text(fields["title"])
        color = fields["color"]
        if color not in COLORS:
            raise FlowError("BAD_VALUE")
        priority = parse_int(fields["priority"], MIN_PRIORITY, MAX_PRIORITY)
        words = parse_int(fields["words"], 0, MAX_WORDS)
        if self.registry.get_any(ident) is not None:
            raise FlowError("EXISTS")
        note = make_note(ident, title, color, priority, words, self.sequence)
        self._commit()
        self.registry.add(note)
        return "OK CREATE " + ident

    def update(self, args):
        if len(args) < 2:
            raise FlowError("MISSING_ARGS")
        ident = parse_id(args[0])
        fields = parse_options(args[1:], ("title", "color", "priority", "words"))
        note = self.registry.get_active(ident)
        if note is None:
            raise FlowError("NOT_FOUND")
        if not fields:
            raise FlowError("MISSING_ARGS")
        title = note.title
        color = note.color
        priority = note.priority
        words = note.words
        if "title" in fields:
            title = parse_text(fields["title"])
        if "color" in fields:
            color = fields["color"]
            if color not in COLORS:
                raise FlowError("BAD_VALUE")
        if "priority" in fields:
            priority = parse_int(fields["priority"], MIN_PRIORITY, MAX_PRIORITY)
        if "words" in fields:
            words = parse_int(fields["words"], 0, MAX_WORDS)
        self._commit()
        note.title = title
        note.color = color
        note.priority = priority
        note.words = words
        return "OK UPDATE " + ident

    def remove(self, args):
        if len(args) != 1:
            raise FlowError("MISSING_ARGS")
        ident = parse_id(args[0])
        note = self.registry.get_active(ident)
        if note is None:
            raise FlowError("NOT_FOUND")
        self._commit()
        note.active = False
        return "OK REMOVE " + ident

    def link(self, args):
        if len(args) != 2:
            raise FlowError("MISSING_ARGS")
        source = parse_id(args[0])
        target = parse_id(args[1])
        if source == target:
            raise FlowError("SELF_LINK")
        if self.registry.get_active(source) is None or self.registry.get_active(target) is None:
            raise FlowError("NOT_FOUND")
        if self.registry.has_link(source, target):
            raise FlowError("LINK_EXISTS")
        self._commit()
        self.registry.add_link(source, target)
        return "OK LINK " + source + " " + target

    def rollback(self, args):
        if len(args) != 1:
            raise FlowError("MISSING_ARGS")
        count = parse_int(args[0], 0, 1000000)
        restored = self.journal.rollback(count)
        if restored is not None:
            self.registry = restored
        return "OK ROLLBACK " + str(count)
