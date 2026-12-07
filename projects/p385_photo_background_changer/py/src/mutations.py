import history
import store


def cmd_subject(state, cid, x, y, rw, rh):
    canvas = store.find_canvas(state, cid)
    if canvas is None:
        return "NOT_FOUND"
    right = x + rw
    bottom = y + rh
    if right > canvas["w"] or bottom > canvas["h"]:
        return "RANGE"
    history.record(state, cid)
    row = y
    while row < bottom:
        col = x
        while col < right:
            store.put_pixel(canvas, col, row, 1)
            col += 1
        row += 1
    canvas["version"] += 1
    return None


def neighbour_total(canvas, x, y):
    total = store.get_pixel(canvas, x, y)
    total += store.get_pixel(canvas, x - 1, y)
    total += store.get_pixel(canvas, x + 1, y)
    total += store.get_pixel(canvas, x, y - 1)
    total += store.get_pixel(canvas, x, y + 1)
    return total


def morph_once(canvas, grow):
    w = canvas["w"]
    h = canvas["h"]
    fresh = [0] * (w * h)
    subject = 0
    for y in range(h):
        for x in range(w):
            if grow:
                keep = 1 if neighbour_total(canvas, x, y) >= 1 else 0
            else:
                keep = 1 if neighbour_total(canvas, x, y) == 5 else 0
            if keep:
                fresh[y * w + x] = 1
                subject += 1
    canvas["mask"] = fresh
    canvas["subject"] = subject
    return subject


def cmd_refine(state, cid, mode, steps):
    canvas = store.find_canvas(state, cid)
    if canvas is None:
        return "NOT_FOUND"
    if canvas["subject"] == 0:
        return "NO_SUBJECT"
    history.record(state, cid)
    grow = mode == "grow"
    done = 0
    while done < steps:
        morph_once(canvas, grow)
        if canvas["subject"] == 0:
            break
        if store.is_full(canvas):
            break
        done += 1
    canvas["version"] += 1
    return None


def cmd_apply(state, cid, color):
    canvas = store.find_canvas(state, cid)
    if canvas is None:
        return "NOT_FOUND"
    if canvas["subject"] == 0:
        return "NO_SUBJECT"
    history.record(state, cid)
    canvas["newbg"] = color
    canvas["applied"] = 1
    canvas["version"] += 1
    return None


def cmd_drop(state, cid):
    canvas = store.find_canvas(state, cid)
    if canvas is None:
        return "NOT_FOUND"
    history.record(state, cid)
    store.drop_canvas(state, cid)
    return None
