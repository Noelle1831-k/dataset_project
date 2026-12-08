"""Stateful image operations, geometry policy, and rollback replay."""

from lexer import LexError
from domain import (
    REPLACE_MIN_BP,
    coverage_bp,
    make_image,
    state_of,
    valid_rect,
)
from journal import Entry, record, rewind


def _lookup(registry, image_id):
    image = registry.find(image_id)
    if image is None:
        raise LexError("NOT_FOUND")
    return image


def _check_rect(image, x, y, w, h):
    if not valid_rect(image, x, y, w, h):
        raise LexError("OUT_OF_BOUNDS")


def create(registry, image_id, width, height, bg):
    """Register a fresh image and report its total area."""
    try:
        image = make_image(image_id, width, height, bg)
    except ValueError as exc:
        raise LexError(str(exc)) from exc
    if not registry.add(image):
        raise LexError("DUPLICATE_ID")
    return image


def erase(registry, image_id, x, y, w, h):
    """Mark a rectangle transparent and journal the mutation."""
    image = _lookup(registry, image_id)
    _check_rect(image, x, y, w, h)
    added = 0
    for row in range(y, y + h):
        for col in range(x, x + w):
            index = row * image.width + col
            if image.mask[index] == 0:
                image.mask[index] = 1
                added += 1
    record(image, Entry("ERASE", x, y, w, h))
    return image, added


def restore(registry, image_id, x, y, w, h):
    """Mark a rectangle kept and journal the mutation."""
    image = _lookup(registry, image_id)
    _check_rect(image, x, y, w, h)
    removed = 0
    for row in range(y, y + h):
        for col in range(x, x + w):
            index = row * image.width + col
            if image.mask[index] == 1:
                image.mask[index] = 0
                removed += 1
    record(image, Entry("RESTORE", x, y, w, h))
    return image, removed


def replace(registry, image_id, bg):
    """Change background only after enough of the mask has been erased."""
    image = _lookup(registry, image_id)
    if coverage_bp(image) < REPLACE_MIN_BP:
        raise LexError("LOW_COVERAGE")
    image.bg = bg
    record(image, Entry("REPLACE", bg=bg))
    return image


def _repaint(image, entry):
    if entry.kind == "REPLACE":
        image.bg = entry.bg
        return
    value = 1 if entry.kind == "ERASE" else 0
    for row in range(entry.y, entry.y + entry.h):
        for col in range(entry.x, entry.x + entry.w):
            image.mask[row * image.width + col] = value


def rollback(registry, image_id, steps):
    """Undo a suffix of the journal and rebuild the image deterministically."""
    image = _lookup(registry, image_id)
    if steps < 1 or steps > len(image.journal):
        raise LexError("ROLLBACK_RANGE")
    return image, rewind(image, steps, _repaint)


def view(image):
    """Small derived view shared by the command layer."""
    return {
        "state": state_of(image),
        "coverage": coverage_bp(image),
        "revision": len(image.journal),
    }
