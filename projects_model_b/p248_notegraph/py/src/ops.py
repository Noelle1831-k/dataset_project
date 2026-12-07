"""Stateful mutation operations and command policy for NoteGraph."""

from domain import COLORS, DEFAULT_COLOR, DEFAULT_LINK_WEIGHT
from domain import DEFAULT_NODE_WEIGHT, make_edge, make_node, update_node
from journal import JournalLog
from lexer import CliError, read_enum, read_id, read_int, read_label, require_args
from registry import Registry


class OperationEngine:
    """Applies validated graph mutations and coordinates undo history."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def _commit(self, before, lines):
        """Remember a successful mutation's prior state and return output."""
        self.journal.remember(before)
        return lines

    def add(self, args):
        """Handle ADD with its optional styling defaults."""
        require_args(args, {"id", "label", "color", "weight"}, ("id", "label"))
        ident = read_id(args, "id")
        label = read_label(args, "label")
        color = read_enum(args, "color", COLORS, DEFAULT_COLOR)
        weight = read_int(args, "weight", DEFAULT_NODE_WEIGHT, 0, 100)
        before = self.registry.clone()
        self.registry.add_node(make_node(ident, label, color, weight))
        return self._commit(before, ["OK ADD id=" + ident])

    def link(self, args):
        """Handle LINK, enforcing endpoint existence and uniqueness."""
        require_args(args, {"src", "dst", "label", "weight"}, ("src", "dst", "label"))
        src = read_id(args, "src")
        dst = read_id(args, "dst")
        label = read_label(args, "label")
        weight = read_int(args, "weight", DEFAULT_LINK_WEIGHT, 0, 100)
        before = self.registry.clone()
        edge = make_edge(src, dst, label, weight)
        self.registry.add_edge(edge)
        return self._commit(before, ["OK LINK src=%s dst=%s weight=%d" % (src, dst, weight)])

    def update(self, args):
        """Handle UPDATE, requiring at least one mutable field."""
        require_args(args, {"id", "label", "color", "weight"}, ("id",))
        if not ({"label", "color", "weight"} & set(args)):
            raise CliError("BAD_ARG")
        ident = read_id(args, "id")
        node = self.registry.nodes.get(ident)
        if node is None:
            raise CliError("NOT_FOUND")
        label = read_label(args, "label", required=False)
        color = read_enum(args, "color", COLORS, None) if "color" in args else None
        weight = read_int(args, "weight", None, 0, 100) if "weight" in args else None
        before = self.registry.clone()
        update_node(node, label, color, weight)
        return self._commit(before, ["OK UPDATE id=" + ident])

    def remove(self, args):
        """Handle REMOVE and its incident-edge cascade."""
        require_args(args, {"id"}, ("id",))
        ident = read_id(args, "id")
        before = self.registry.clone()
        removed = self.registry.remove_node(ident)
        return self._commit(before, ["OK REMOVE id=%s edges=%d" % (ident, removed)])

    def rollback(self, args):
        """Handle ROLLBACK without journaling the rollback itself."""
        require_args(args, {"steps"}, ("steps",))
        steps = read_int(args, "steps", None, 1, 1000)
        if self.journal.available() == 0:
            raise CliError("EMPTY")
        self.journal.rollback(self.registry, steps)
        return ["OK ROLLBACK steps=%d" % steps]
