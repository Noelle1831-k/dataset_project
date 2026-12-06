"""Undo snapshots: capture a full store copy, pop it back on demand."""

UNDO_DEPTH = 40


def clone_state(st):
    rest = []
    for row in st["rest"]:
        rest.append({"id": row["id"], "name": row["name"], "eta": row["eta"]})
    dish = []
    for row in st["dish"]:
        dish.append({"id": row["id"], "rid": row["rid"], "name": row["name"],
                     "price": row["price"], "prep": row["prep"],
                     "cal": row["cal"], "tag": row["tag"]})
    menu = []
    for row in st["menu"]:
        lines = []
        for line in row["lines"]:
            lines.append({"did": line["did"], "qty": line["qty"]})
        sched = None
        if row["sched"] is not None:
            sched = {}
            for key in row["sched"]:
                sched[key] = row["sched"][key]
        menu.append({"id": row["id"], "rid": row["rid"], "lines": lines,
                     "sched": sched})
    return {"rest": rest, "dish": dish, "menu": menu}


def push(st, hist):
    while len(hist) >= UNDO_DEPTH:
        hist.pop(0)
    hist.append(clone_state(st))


def undo(st, hist):
    if len(hist) == 0:
        return -1
    snap = hist.pop()
    st["rest"] = snap["rest"]
    st["dish"] = snap["dish"]
    st["menu"] = snap["menu"]
    return len(hist)


def cmd_undo(st, hist, args):
    if len(args) != 0:
        return "ERR ARGS"
    left = undo(st, hist)
    if left < 0:
        return "ERR NO_UNDO"
    return "OK UNDO %d" % left
