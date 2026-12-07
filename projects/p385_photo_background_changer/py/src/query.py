import store


def background_label(canvas):
    if canvas["newbg"] == "":
        return "-"
    return canvas["newbg"]


def show_line(canvas):
    parts = [
        "OK",
        canvas["id"],
        str(canvas["w"]),
        str(canvas["h"]),
        canvas["bg"],
        background_label(canvas),
        str(canvas["subject"]),
        str(store.coverage_bp(canvas)),
        str(canvas["applied"]),
    ]
    return " ".join(parts)


def cmd_show(state, cid):
    canvas = store.find_canvas(state, cid)
    if canvas is None:
        return ["ERR NOT_FOUND"]
    return [show_line(canvas)]


def select_by_coverage(state, floor):
    picked = []
    for cid in sorted(state["ids"]):
        canvas = state["canvases"][cid]
        score = store.coverage_bp(canvas)
        if score < floor:
            continue
        picked.append(canvas)
    return picked
