"""Bounded undo stack storing inverse actions for caption mutations."""

import store


def push(st, entry):
    stack = st["history"]
    stack.append(entry)
    while len(stack) > store.MAX_HISTORY:
        del stack[0]


def push_video(st, vid):
    push(st, {"kind": "VIDEO", "vid": vid})


def push_cap(st, sid):
    push(st, {"kind": "CAP", "sid": sid})


def push_drop(st, seg):
    push(st, {"kind": "DROP", "seg": seg})


def push_style(st, vid, font, size, color):
    push(st, {"kind": "STYLE", "vid": vid, "font": font, "size": size,
              "color": color})


def handle_undo(st):
    stack = st["history"]
    if not stack:
        return ["ERR UNDO"]
    entry = stack.pop()
    kind = entry["kind"]
    if kind == "VIDEO":
        store.drop_video(st, entry["vid"])
        return ["OK UNDO VIDEO %s" % entry["vid"]]
    if kind == "CAP":
        store.remove_segment(st, entry["sid"])
        return ["OK UNDO CAP"]
    if kind == "DROP":
        store.insert_segment(st, entry["seg"])
        return ["OK UNDO DROP"]
    video = store.get_video(st, entry["vid"])
    if video is None:
        return ["ERR NOVID"]
    video.font = entry["font"]
    video.size = entry["size"]
    video.color = entry["color"]
    return ["OK UNDO STYLE"]
