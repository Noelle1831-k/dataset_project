"""Indexed in-memory repository for collage templates and photo layers."""

from lexer import ParseError


class Registry:
    """Repository with id indexes and slot-occupancy lookup helpers."""

    def __init__(self):
        self.templates = {}
        self.photos = {}

    def add_template(self, template):
        """Insert a template, rejecting duplicate identifiers."""
        if template.id in self.templates:
            raise ParseError("EXISTS")
        self.templates[template.id] = template

    def get_template(self, template_id):
        """Return a template or raise NOT_FOUND."""
        template = self.templates.get(template_id)
        if template is None:
            raise ParseError("NOT_FOUND")
        return template

    def slot_used(self, template_id, slot):
        """Check whether a slot is already occupied in a template."""
        for photo in self.photos.values():
            if photo.template_id == template_id and photo.slot == slot:
                return True
        return False

    def add_photo(self, photo):
        """Insert a layer after duplicate-id and slot availability checks."""
        if photo.id in self.photos:
            raise ParseError("EXISTS")
        if self.slot_used(photo.template_id, photo.slot):
            raise ParseError("FULL")
        self.photos[photo.id] = photo

    def replace_photo(self, photo):
        """Commit a validated replacement layer under the same identifier."""
        self.photos[photo.id] = photo

    def get_photo(self, photo_id):
        """Return a layer or raise NOT_FOUND."""
        photo = self.photos.get(photo_id)
        if photo is None:
            raise ParseError("NOT_FOUND")
        return photo

    def photos_for(self, template_id):
        """Return a deterministic snapshot list of layers for one template."""
        return sorted(
            (photo for photo in self.photos.values()
             if photo.template_id == template_id),
            key=lambda photo: (photo.slot, photo.id),
        )

    def all_photos(self):
        """Return all layers ordered by template, slot, then identifier."""
        return sorted(
            self.photos.values(),
            key=lambda photo: (photo.template_id, photo.slot, photo.id),
        )

    def clone(self):
        """Deep-copy repository state for journal snapshots and rollback."""
        copy = Registry()
        for template in self.templates.values():
            copy.templates[template.id] = template.clone()
        for photo in self.photos.values():
            copy.photos[photo.id] = photo.clone()
        return copy
