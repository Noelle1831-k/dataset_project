"""Stateful photo operations, policy checks and alert generation."""

from domain import DomainError, build_photo, decode_filter, edit_photo, validate_apply, validate_update
from lexer import ParseError, decode_id, decode_int


def require_keys(fields, required, optional=()):
    """Reject missing keys and keys outside the command's schema."""
    for key in required:
        if key not in fields:
            raise ParseError("ARG", "missing " + key)
    allowed = set(required) | set(optional)
    for key in fields:
        if key not in allowed:
            raise ParseError("ARG", "unexpected " + key)
    return True


class OperationEngine:
    """Coordinates the registry, domain rules and journal snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def load(self, fields):
        """Register a new untouched photo."""
        require_keys(fields, ("id", "pixels"))
        photo_id = decode_id(fields["id"])
        pixels = decode_int(fields["pixels"], 1, 1000000)
        photo = build_photo(photo_id, pixels)
        if not self.registry.add(photo):
            raise DomainError("DUPLICATE", "photo already loaded")
        return "OK LOAD id=%s pixels=%d filter=none intensity=0" % (photo_id, pixels)

    def apply(self, fields):
        """Apply a filter after checking its pixel policy."""
        require_keys(fields, ("id", "filter", "intensity"))
        photo = self.registry.require(decode_id(fields["id"]))
        filter_name = decode_filter(fields["filter"])
        intensity = decode_int(fields["intensity"], 0, 100)
        validate_apply(photo, filter_name, intensity)
        self.journal.push(photo.photo_id, photo.snapshot())
        alert = edit_photo(photo, filter_name, intensity)
        self.registry.mark_edit()
        suffix = " alert=high" if alert else ""
        return "OK APPLY id=%s filter=%s intensity=%d revision=%d%s" % (
            photo.photo_id,
            filter_name,
            intensity,
            photo.revisions,
            suffix,
        )

    def update(self, fields):
        """Adjust intensity on an already filtered photo."""
        require_keys(fields, ("id", "intensity"))
        photo = self.registry.require(decode_id(fields["id"]))
        intensity = decode_int(fields["intensity"], 0, 100)
        validate_update(photo, intensity)
        self.journal.push(photo.photo_id, photo.snapshot())
        alert = edit_photo(photo, photo.filter_name, intensity)
        self.registry.mark_edit()
        suffix = " alert=high" if alert else ""
        return "OK UPDATE id=%s filter=%s intensity=%d revision=%d%s" % (
            photo.photo_id,
            photo.filter_name,
            intensity,
            photo.revisions,
            suffix,
        )

    def rollback(self, fields):
        """Restore the snapshot preceding the photo's latest edit."""
        require_keys(fields, ("id",))
        photo = self.registry.require(decode_id(fields["id"]))
        snapshot = self.journal.pop(photo.photo_id)
        if snapshot is None:
            raise DomainError("NO_HISTORY", "nothing to roll back")
        photo.restore(snapshot)
        self.registry.mark_rollback()
        return "OK ROLLBACK id=%s filter=%s intensity=%d revision=%d" % (
            photo.photo_id,
            photo.filter_name,
            photo.intensity,
            photo.revisions,
        )

    def inspect(self, fields):
        """Expose the complete factual state of one photo."""
        require_keys(fields, ("id",))
        photo = self.registry.require(decode_id(fields["id"]))
        return "INSPECT id=%s pixels=%d filter=%s intensity=%d revisions=%d score=%d" % (
            photo.photo_id,
            photo.pixels,
            photo.filter_name,
            photo.intensity,
            photo.revisions,
            photo.score(),
        )
