"""Bounded undo stack storing inverse snapshots of every transition."""

import store

MAX_HISTORY = 64


def push(stack, record):
    stack.append(record)
    while len(stack) > MAX_HISTORY:
        stack.pop(0)


def pop_for(stack, vid):
    pos = len(stack) - 1
    while pos >= 0:
        if stack[pos]["vid"] == vid:
            record = stack[pos]
            del stack[pos]
            return record
        pos -= 1
    return None


def affected_count(record):
    if record["before"]:
        return len(record["before"])
    return len(record["after"])


def undo(state, vid):
    record = pop_for(state["history"], vid)
    if record is None:
        return None
    video = store.lookup(state["store"], vid)
    if video is None:
        return None
    for snap in record["after"]:
        if snap[0] in video.cues:
            del video.cues[snap[0]]
    for snap in record["before"]:
        store.restore(video, snap)
    return record["op"], affected_count(record)
