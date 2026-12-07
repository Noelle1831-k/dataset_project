"""Stateful palette mutation engine and policy enforcement."""
from domain import (CATEGORIES, LAYOUTS, ROLES, Color, make_color,
                    new_palette)
from lexer import LexError, check_keys, parse_enum, parse_hex, parse_uint, parse_word


class OperationEngine:
    """Applies validated mutations to a Registry and JournalLog."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def create(self, opts):
        try:
            check_keys(opts, ("id", "name", "category", "layout"))
            pid = parse_word(opts["id"], 12, True)
            name = parse_word(opts["name"], 16, True)
            category = parse_enum(opts["category"], CATEGORIES)
            layout = parse_enum(opts["layout"], LAYOUTS)
        except LexError:
            return False, "BAD_ARG"
        if self.registry.has(pid):
            return False, "DUP_ID"
        self.registry.add(new_palette(pid, name, category, layout))
        self.journal.attach(pid)
        return True, "OK CREATE " + pid

    def add(self, opts):
        try:
            check_keys(opts, ("id", "hex", "role"), ("note",))
            pid = parse_word(opts["id"], 12, True)
            token = parse_hex(opts["hex"])
            role = parse_enum(opts["role"], ROLES)
            note = parse_word(opts.get("note", "-"), 20, True)
        except LexError:
            return False, "BAD_ARG"
        palette = self.registry.get(pid)
        if palette is None:
            return False, "NOT_FOUND"
        if len(palette.colors) >= 32:
            return False, "LIMIT"
        palette.colors.append(make_color(token, role, note))
        self.journal.record(pid, palette.colors)
        return True, "OK ADD %s %d %s" % (pid, len(palette.colors), token)

    def update(self, opts):
        try:
            check_keys(opts, ("id", "idx", "field", "value"))
            pid = parse_word(opts["id"], 12, True)
            idx = parse_uint(opts["idx"], 1, 32)
            field = parse_enum(opts["field"], ("hex", "role", "note"))
            value = opts["value"]
        except LexError:
            return False, "BAD_ARG"
        palette = self.registry.get(pid)
        if palette is None:
            return False, "NOT_FOUND"
        if idx > len(palette.colors):
            return False, "RANGE"
        old = palette.colors[idx - 1]
        try:
            if field == "hex":
                old = make_color(parse_hex(value), old.role, old.note)
            elif field == "role":
                role = parse_enum(value, ROLES)
                old = Color(old.hex, role, old.note, old.hue, old.sat,
                            old.val, old.lum)
            else:
                note = parse_word(value, 20, True)
                old = Color(old.hex, old.role, note, old.hue, old.sat,
                            old.val, old.lum)
        except LexError:
            return False, "BAD_ARG"
        palette.colors[idx - 1] = old
        self.journal.record(pid, palette.colors)
        return True, "OK UPDATE %s %d %s" % (pid, idx, field)

    def remove(self, opts):
        try:
            check_keys(opts, ("id", "idx"))
            pid = parse_word(opts["id"], 12, True)
            idx = parse_uint(opts["idx"], 1, 32)
        except LexError:
            return False, "BAD_ARG"
        palette = self.registry.get(pid)
        if palette is None:
            return False, "NOT_FOUND"
        if idx > len(palette.colors):
            return False, "RANGE"
        removed = palette.colors.pop(idx - 1)
        self.journal.record(pid, palette.colors)
        return True, "OK REMOVE %s %d %s" % (pid, idx, removed.hex)

    def reorder(self, opts):
        try:
            check_keys(opts, ("id", "from", "to"))
            pid = parse_word(opts["id"], 12, True)
            source = parse_uint(opts["from"], 1, 32)
            target = parse_uint(opts["to"], 1, 32)
        except LexError:
            return False, "BAD_ARG"
        palette = self.registry.get(pid)
        if palette is None:
            return False, "NOT_FOUND"
        if source > len(palette.colors) or target > len(palette.colors):
            return False, "RANGE"
        swatch = palette.colors.pop(source - 1)
        palette.colors.insert(target - 1, swatch)
        self.journal.record(pid, palette.colors)
        return True, "OK REORDER %s %d %d" % (pid, source, target)

    def rollback(self, opts):
        try:
            check_keys(opts, ("id", "steps"))
            pid = parse_word(opts["id"], 12, True)
            steps = parse_uint(opts["steps"], 1, 1000)
        except LexError:
            return False, "BAD_ARG"
        palette = self.registry.get(pid)
        if palette is None:
            return False, "NOT_FOUND"
        state = self.journal.rollback(pid, steps)
        if state is None:
            return False, "RANGE"
        palette.colors = state
        return True, "OK ROLLBACK %s %d %d" % (pid, steps, len(state))
