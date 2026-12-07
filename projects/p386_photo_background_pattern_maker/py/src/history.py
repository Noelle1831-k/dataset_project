"""Undo journal: action recording and inverse state replay."""
import store


def push(app, entry):
    """Append an inverse action, dropping the oldest past the cap."""
    if len(app.history) >= store.MAX_HISTORY:
        del app.history[0]
    app.history.append(entry)


def record_layer_add(app, layer):
    push(app, {"kind": "layer", "id": layer.id})


def record_elem_add(app, elem):
    push(app, {"kind": "elem", "id": elem.id})


def record_move(app, elem, ox, oy):
    push(app, {"kind": "move", "id": elem.id, "x": ox, "y": oy})


def record_elem_del(app, elem, pos):
    push(app, {"kind": "del_elem", "elem": elem, "pos": pos})


def record_layer_del(app, layer, pos, elems, positions):
    push(app, {"kind": "del_layer", "layer": layer, "pos": pos,
               "elems": elems, "positions": positions})


def undo(app):
    """Pop one action, replay its inverse and return the label."""
    if not app.history:
        return None
    entry = app.history.pop()
    kind = entry["kind"]
    if kind == "layer":
        app.remove_layer(entry["id"])
        return "LAYER {}".format(entry["id"])
    if kind == "elem":
        app.remove_elem(entry["id"])
        return "ELEM {}".format(entry["id"])
    if kind == "move":
        idx = app.find_elem(entry["id"])
        if idx >= 0:
            app.elems[idx].x = entry["x"]
            app.elems[idx].y = entry["y"]
        return "MOVE {}".format(entry["id"])
    if kind == "del_elem":
        app.insert_elem(entry["pos"], entry["elem"])
        return "DEL ELEM {}".format(entry["elem"].id)
    if kind == "del_layer":
        elems = entry["elems"]
        positions = entry["positions"]
        for k in range(len(elems)):
            app.insert_elem(positions[k], elems[k])
        layer = entry["layer"]
        app.insert_layer(entry["pos"], layer)
        return "DEL LAYER {}".format(layer.id)
    return None


def handle_undo(app, toks):
    if len(toks) != 1:
        return ["ERR SYNTAX"]
    label = undo(app)
    if label is None:
        return ["ERR EMPTY"]
    return ["OK UNDO " + label]
