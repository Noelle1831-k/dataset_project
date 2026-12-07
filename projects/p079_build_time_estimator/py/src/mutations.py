"""State transitions for project creation, field updates, and deletion."""

import parser
import store as store_mod
import history as history_mod


def cmd_add(store, hist, args):
    """Validate and apply ADD; return exactly one output line."""
    if len(args) != 5:
        return "ERR ARG"
    ident = args[0]
    modules = parser.parse_nonneg(args[1])
    loc = parser.parse_nonneg(args[2])
    complexity = parser.parse_positive(args[3])
    team = parser.parse_positive(args[4])
    if not parser.valid_id(ident):
        return "ERR ARG"
    if not parser.in_range(modules, 0, 10000):
        return "ERR ARG"
    if not parser.in_range(loc, 0, 100000000):
        return "ERR ARG"
    if not parser.in_range(complexity, 1, 100):
        return "ERR ARG"
    if not parser.in_range(team, 1, 256):
        return "ERR ARG"
    item = store_mod.add_item(store, ident, modules, loc, complexity, team)
    if item is None:
        return "ERR EXISTS"
    history_mod.record(hist, "ADD", ident)
    return "OK ADD " + ident


def cmd_set(store, hist, args):
    """Apply a single-field update while preserving the old value for undo."""
    if len(args) != 3:
        return "ERR ARG"
    ident, field_name, raw_value = args
    index = parser.field_index(field_name)
    value = parser.parse_nonneg(raw_value)
    if not parser.valid_id(ident) or index < 0:
        return "ERR ARG"
    low, high = parser.field_bounds(index)
    if not parser.in_range(value, low, high):
        return "ERR ARG"
    item = store_mod.find_item(store, ident)
    if item is None:
        return "ERR NOT_FOUND"
    old_value = store_mod.field_value(item, index)
    store_mod.set_field(item, index, value)
    history_mod.record(hist, "SET", ident, field=index, old=old_value)
    return "OK SET " + ident


def cmd_del(store, hist, args):
    """Remove a project, recording a complete snapshot for inverse replay."""
    if len(args) != 1:
        return "ERR ARG"
    ident = args[0]
    if not parser.valid_id(ident):
        return "ERR ARG"
    item = store_mod.remove_item(store, ident)
    if item is None:
        return "ERR NOT_FOUND"
    history_mod.record(hist, "DEL", ident, snapshot=item.snapshot())
    return "OK DEL " + ident
