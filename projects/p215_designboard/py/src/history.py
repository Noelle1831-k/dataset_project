"""Bounded undo stack that snapshots state before each mutation."""

import store

MAX_DEPTH = 64

MUTATING = ("CANVAS", "ADD", "MOVE", "STYLE", "LINK", "DEL")


def snapshot(canvas, cmd):
    """Capture a compact state frame tagged with the originating command."""
    frame = {
        "cmd": cmd,
        "width": canvas.width,
        "height": canvas.height,
        "next_layer": canvas.next_layer,
        "elements": canvas.snapshot_elements(),
        "links": store.clone_links(canvas.links),
        "link_count": canvas.link_count,
        "order": list(canvas.order),
    }
    return frame


def push(stack, frame):
    """Append a frame and evict the oldest entry past the depth cap."""
    stack.append(frame)
    while len(stack) > MAX_DEPTH:
        stack.pop(0)
    return len(stack)


def should_record(cmd):
    """Whether the verb participates in undo history."""
    return cmd in MUTATING


def replay(canvas, frame):
    """Restore the canvas to the captured frame."""
    canvas.width = frame["width"]
    canvas.height = frame["height"]
    canvas.next_layer = frame["next_layer"]
    canvas.restore_elements(frame["elements"])
    canvas.links = store.clone_links(frame["links"])
    canvas.link_count = store.count_link_pairs(canvas.links)
    canvas.order = list(frame["order"])
    return frame["cmd"]


def cmd_undo(canvas, args, stack):
    """Pop the newest frame and roll the canvas back to it."""
    if len(args) != 0:
        return "ERR BAD_ARG"
    if len(stack) == 0:
        return "ERR EMPTY_HISTORY"
    frame = stack.pop()
    name = replay(canvas, frame)
    return "OK UNDO %s" % name


def depth(stack):
    """Current number of replayable frames."""
    return len(stack)
