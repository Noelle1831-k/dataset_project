"""Mutation journal entries, append recording, and deterministic rewind."""

from dataclasses import dataclass


@dataclass(frozen=True)
class Entry:
    """One successful state change; rectangles are half-open."""

    kind: str
    x: int = 0
    y: int = 0
    w: int = 0
    h: int = 0
    bg: int = 0

    @property
    def area(self):
        """Rectangle area, or zero for colour-only mutations."""
        return self.w * self.h


def record(image, entry):
    """Append a successfully applied mutation."""
    image.journal.append(entry)
    return len(image.journal)


def rewind(image, steps, repaint):
    """Drop the last steps entries, reset the mask, and replay the prefix."""
    old_revision = len(image.journal)
    target = old_revision - steps
    kept = image.journal[:target]
    image.mask = [0] * image.area
    image.bg = image.base_bg
    for entry in kept:
        repaint(image, entry)
    image.journal = kept
    return old_revision, target


def geometric_count(image):
    """Count rectangle mutations retained by the journal."""
    return sum(1 for entry in image.journal if entry.kind in ("ERASE", "RESTORE"))


def last_kind(image):
    """Name the most recent mutation, or none."""
    return image.journal[-1].kind.lower() if image.journal else "none"
