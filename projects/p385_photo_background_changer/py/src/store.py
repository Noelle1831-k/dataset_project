MAX_CANVASES = 32


def new_store():
    return {"ids": [], "canvases": {}, "history": []}


def canvas_count(state):
    return len(state["ids"])


def find_canvas(state, cid):
    return state["canvases"].get(cid)


def make_canvas(cid, w, h, bg):
    return {
        "id": cid,
        "w": w,
        "h": h,
        "bg": bg,
        "newbg": "",
        "mask": [0] * (w * h),
        "subject": 0,
        "applied": 0,
        "version": 0,
    }


def add_canvas(state, cid, w, h, bg):
    canvas = make_canvas(cid, w, h, bg)
    state["canvases"][cid] = canvas
    state["ids"].append(cid)
    return canvas


def drop_canvas(state, cid):
    if cid in state["canvases"]:
        del state["canvases"][cid]
    if cid in state["ids"]:
        state["ids"].remove(cid)
        return True
    return False


def restore_ids(state):
    ordered = sorted(state["canvases"].keys())
    state["ids"] = ordered


def canvas_area(canvas):
    return canvas["w"] * canvas["h"]


def get_pixel(canvas, x, y):
    if x < 0 or y < 0 or x >= canvas["w"] or y >= canvas["h"]:
        return 0
    return canvas["mask"][y * canvas["w"] + x]


def put_pixel(canvas, x, y, value):
    """Write one pixel, returning +1/-1 when the count actually changed."""
    index = y * canvas["w"] + x
    old = canvas["mask"][index]
    if old == value:
        return 0
    canvas["mask"][index] = value
    if value:
        canvas["subject"] += 1
        return 1
    canvas["subject"] -= 1
    return -1


def coverage_bp(canvas):
    area = canvas_area(canvas)
    if area <= 0:
        return 0
    return canvas["subject"] * 10000 // area


def is_full(canvas):
    return canvas["subject"] >= canvas_area(canvas)
