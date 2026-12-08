"""Stateful palette operations and their policy validation."""

from domain import DomainError, adjust_color, checked_id, make_color
from journal import JournalLog
from lexer import parse_range, require, validate_args
from registry import Registry

REGISTER_KEYS = {"id", "hue", "sat", "light", "contrast"}
ADJUST_KEYS = {"id", "hue_delta", "sat_delta", "light_delta", "contrast_delta"}
REMOVE_KEYS = {"id"}
ROLLBACK_KEYS = {"steps"}


def _render(op, color):
    """Canonical single-swatch result line shared by create and adjust."""
    return (
        f"OK {op} id={color.ident} hue={color.hue} sat={color.sat} "
        f"light={color.light} contrast={color.contrast}"
    )


class OperationEngine:
    """Coordinates repository mutations with pre-image journaling."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, raw):
        """Create a palette entry from strict command fields."""
        args = validate_args(raw, REGISTER_KEYS)
        require(args, "id", "hue", "sat", "light")
        ident = checked_id(args["id"])
        hue = parse_range(args["hue"], 0, 359)
        sat = parse_range(args["sat"], 0, 100)
        light = parse_range(args["light"], 0, 100)
        contrast = parse_range(args.get("contrast", "50"), 0, 100)
        if self.registry.has(ident):
            raise DomainError("DUPLICATE")
        color = make_color(ident, hue, sat, light, contrast)
        self.journal.record(self.registry.snapshot())
        self.registry.add(color)
        return _render("REGISTER", color)

    def adjust(self, raw):
        """Apply signed channel deltas while preserving all domain bounds."""
        args = validate_args(raw, ADJUST_KEYS)
        require(args, "id")
        delta_keys = ["hue_delta", "sat_delta", "light_delta", "contrast_delta"]
        if not any(key in args for key in delta_keys):
            raise DomainError("SYNTAX")
        ident = checked_id(args["id"])
        current = self.registry.get(ident)
        hue_delta = parse_range(args.get("hue_delta", "0"), -359, 359)
        sat_delta = parse_range(args.get("sat_delta", "0"), -100, 100)
        light_delta = parse_range(args.get("light_delta", "0"), -100, 100)
        contrast_delta = parse_range(args.get("contrast_delta", "0"), -100, 100)
        updated = adjust_color(current, hue_delta, sat_delta, light_delta, contrast_delta)
        self.journal.record(self.registry.snapshot())
        self.registry.update(updated)
        return _render("ADJUST", updated)

    def remove(self, raw):
        """Delete an entry and report how many remain in the index."""
        args = validate_args(raw, REMOVE_KEYS)
        require(args, "id")
        ident = checked_id(args["id"])
        self.registry.get(ident)
        self.journal.record(self.registry.snapshot())
        self.registry.remove(ident)
        return f"OK REMOVE id={ident} remaining={self.registry.count()}"

    def rollback(self, raw):
        """Replay a requested number of journal checkpoints."""
        args = validate_args(raw, ROLLBACK_KEYS)
        steps = parse_range(args.get("steps", "1"), 1, 1000)
        remaining = self.journal.rollback(self.registry, steps)
        return f"OK ROLLBACK steps={steps} history={remaining} count={self.registry.count()}"
