"""Per-image undo stacks: recording snapshots and inverse state replay."""

MAX_HISTORY = 64


def stack_for(store, image):
    if image is None:
        return None
    return store.stack(image.ident)


def can_undo(store, image):
    stack = stack_for(store, image)
    return stack is not None and len(stack) > 0


def depth(store, image):
    stack = stack_for(store, image)
    if stack is None:
        return 0
    return len(stack)


def push(store, image):
    stack = stack_for(store, image)
    if stack is None:
        return False
    if len(stack) >= MAX_HISTORY:
        return False
    stack.append(image.snapshot())
    return True


def undo(store, image):
    if not can_undo(store, image):
        return None
    stack = stack_for(store, image)
    snap = stack.pop()
    image.restore(snap)
    return len(stack)
