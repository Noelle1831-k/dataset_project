"""Undo stack: capped snapshots plus inverse replay of the last mutation."""

import store

STACK_LIMIT = 200


def push(stack, state, label):
    """Capture the pre-mutation state; drop the oldest entry past the cap."""
    stack.append({"label": label, "saved": store.snapshot(state)})
    while len(stack) > STACK_LIMIT:
        stack.pop(0)


def depth(stack):
    return len(stack)


def undo(state, stack):
    """Restore the newest snapshot and report which command was rolled back."""
    if len(stack) == 0:
        return ["ERR UNDO_EMPTY"]
    entry = stack.pop()
    store.restore(state, entry["saved"])
    return ["OK UNDO " + entry["label"]]


def clear(stack):
    """INIT is a full reset, so the replay log must be emptied too."""
    while len(stack) > 0:
        stack.pop()


def peek_label(stack):
    if len(stack) == 0:
        return "-"
    return stack[-1]["label"]
