"""Bounded per-image snapshot stack, capacity checks and revision bumps."""

MAX_HISTORY = 16

def can_push(img):
    return len(img.history) < MAX_HISTORY

def push_snapshot(img):
    """Copy the current pixel buffer; refuse when the stack is full."""
    if not can_push(img):
        return False
    img.history.append(list(img.px))
    return True

def undo(img):
    """Restore the newest snapshot; False when the stack is empty."""
    if not img.history:
        return False
    img.px = img.history.pop()
    bump(img)
    return True

def bump(img):
    img.rev += 1
    return img.rev

def revision(img):
    return img.rev

def depth(img):
    return len(img.history)

def summary(img):
    return "rev=%d hist=%d" % (revision(img), depth(img))
