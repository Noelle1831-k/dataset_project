"""Stateful collage mutations, policy checks, and rollback orchestration."""

from domain import apply_adjustment, apply_style, build_photo, create_template
from journal import JournalLog
from lexer import ParseError, parse_int, require_exact
from registry import Registry


class OperationEngine:
    """Applies committed layout mutations around a snapshotting journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def apply(self, command, fields):
        """Dispatch one state-changing command and return canonical output."""
        if command == "CREATE":
            return self.create_template(fields)
        if command == "PLACE":
            return self.place_photo(fields)
        if command == "ADJUST":
            return self.adjust_photo(fields)
        if command == "STYLE":
            return self.style_photo(fields)
        if command == "ROLLBACK":
            return self.rollback(fields)
        raise ParseError("SYNTAX")

    def create_template(self, fields):
        """Create a validated template and record its pre-state."""
        template = create_template(fields)
        if template.id in self.registry.templates:
            raise ParseError("EXISTS")
        self.journal.record(self.registry)
        self.registry.add_template(template)
        return [f"OK CREATE id={template.id} slots={template.capacity}"]

    def place_photo(self, fields):
        """Place a photo layer in a free slot of an existing template."""
        if "template" not in fields:
            raise ParseError("SYNTAX")
        template = self.registry.get_template(fields["template"])
        photo = build_photo(fields, template)
        if photo.id in self.registry.photos:
            raise ParseError("EXISTS")
        if self.registry.slot_used(photo.template_id, photo.slot):
            raise ParseError("FULL")
        self.journal.record(self.registry)
        self.registry.add_photo(photo)
        return [f"OK PLACE id={photo.id} template={photo.template_id} "
                f"slot={photo.slot} area={photo.area()}"]

    def adjust_photo(self, fields):
        """Validate a copy, snapshot, then commit a frame adjustment."""
        require_exact(fields, ("id",), ("x", "y", "w", "h"))
        photo = self.registry.get_photo(fields["id"])
        template = self.registry.get_template(photo.template_id)
        candidate = photo.clone()
        apply_adjustment(candidate, fields)
        if (candidate.x + candidate.w > template.canvas_w or
                candidate.y + candidate.h > template.canvas_h):
            raise ParseError("BAD_ARG")
        self.journal.record(self.registry)
        self.registry.replace_photo(candidate)
        return [f"OK ADJUST id={candidate.id} "
                f"frame={candidate.x},{candidate.y},{candidate.w},{candidate.h} "
                f"area={candidate.area()}"]

    def style_photo(self, fields):
        """Validate style values on a copy, then atomically commit them."""
        require_exact(fields, ("id", "border", "effect"))
        photo = self.registry.get_photo(fields["id"])
        candidate = photo.clone()
        apply_style(candidate, fields)
        self.journal.record(self.registry)
        self.registry.replace_photo(candidate)
        return [f"OK STYLE id={candidate.id} border={candidate.border} "
                f"effect={candidate.effect}"]

    def rollback(self, fields):
        """Restore a pre-mutation state without journaling the rollback itself."""
        require_exact(fields, (), ("steps",))
        steps = parse_int(fields.get("steps", "1"), 1, 100)
        self.registry, actual = self.journal.rollback(self.registry, steps)
        return [f"OK ROLLBACK steps={actual} "
                f"remaining={self.journal.remaining()}"]
