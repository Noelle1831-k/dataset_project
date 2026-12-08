"""Stateful create, update, remove and render operations."""

from domain import (DIM_MAX, DIM_MIN, FILTERS, STYLES, apply_render,
                    build_entity)
from lexer import in_range, parse_int, parse_key_value, valid_identifier, valid_title


def fail(code):
    """Build a failed operation result."""
    return False, code, []


def ok(line):
    """Build a successful one-line operation result."""
    return True, "", [line]


class OperationEngine:
    """Policy layer coordinating validated commands against a registry."""

    def __init__(self, registry):
        self.registry = registry

    def create(self, tokens):
        """Create a project from four positional fields and optional metadata."""
        if len(tokens) < 4 or len(tokens) > 6:
            return fail("SYNTAX")
        ident, width_text, height_text, title = tokens[:4]
        if not valid_identifier(ident) or not valid_title(title):
            return fail("ARG")
        width = parse_int(width_text)
        height = parse_int(height_text)
        if not in_range(width, DIM_MIN, DIM_MAX) or not in_range(height, DIM_MIN, DIM_MAX):
            return fail("ARG")
        style, filter_name, seen = "CLEAN", "NONE", set()
        for token in tokens[4:]:
            pair = parse_key_value(token)
            if pair is None or pair[0] in seen:
                return fail("ARG")
            key, value = pair
            seen.add(key)
            if key == "style" and value in STYLES:
                style = value
            elif key == "filter" and value in FILTERS:
                filter_name = value
            else:
                return fail("ARG")
        if self.registry.has(ident):
            return fail("EXISTS")
        if self.registry.count() >= 256:
            return fail("LIMIT")
        if not self.registry.add(build_entity(ident, width, height, title, style, filter_name)):
            return fail("LIMIT")
        return ok(f"OK CREATE id={ident} revision=1")

    def update(self, tokens):
        """Apply one or more validated field assignments to a project."""
        if len(tokens) < 2:
            return fail("SYNTAX")
        ident = tokens[0]
        if not valid_identifier(ident):
            return fail("ARG")
        current = self.registry.get(ident)
        if current is None:
            return fail("NOT_FOUND")
        changes, seen = {}, set()
        for token in tokens[1:]:
            pair = parse_key_value(token)
            if pair is None or pair[0] in seen:
                return fail("ARG")
            key, value = pair
            seen.add(key)
            if key in ("width", "height"):
                number = parse_int(value)
                if not in_range(number, DIM_MIN, DIM_MAX):
                    return fail("ARG")
                changes[key] = number
            elif key == "title" and valid_title(value):
                changes[key] = value
            elif key == "style" and value in STYLES:
                changes[key] = value
            elif key == "filter" and value in FILTERS:
                changes[key] = value
            else:
                return fail("ARG")
        if not changes:
            return fail("ARG")
        for key, value in changes.items():
            if key == "filter":
                current.filter_name = value
            else:
                setattr(current, key, value)
        current.state, current.score, current.checksum = "DRAFT", 0, 0
        current.revision += 1
        return ok(f"OK UPDATE id={ident} revision={current.revision}")

    def remove(self, tokens):
        """Remove an existing project by identifier."""
        if len(tokens) != 1:
            return fail("SYNTAX")
        ident = tokens[0]
        if not valid_identifier(ident):
            return fail("ARG")
        if not self.registry.has(ident):
            return fail("NOT_FOUND")
        self.registry.remove(ident)
        return ok(f"OK REMOVE id={ident}")

    def render(self, tokens):
        """Compute and store deterministic render statistics."""
        if len(tokens) != 1:
            return fail("SYNTAX")
        ident = tokens[0]
        if not valid_identifier(ident):
            return fail("ARG")
        current = self.registry.get(ident)
        if current is None:
            return fail("NOT_FOUND")
        apply_render(current)
        line = (f"OK RENDER id={ident} score={current.score} "
                f"checksum={current.checksum} state=READY")
        return ok(line)
