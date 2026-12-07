"""Create, update and delete state transitions with invariant checks."""
import analytics
import history
import parser
import query
import store


def _check_range(value, low, high):
    if value is None:
        return "ERR ARG"
    if value < low or value > high:
        return "ERR RANGE"
    return None


def cmd_init(app, toks):
    if len(toks) != 3:
        return ["ERR SYNTAX"]
    w = parser.parse_int(toks[1])
    h = parser.parse_int(toks[2])
    bad = _check_range(w, 1, 4096)
    if bad is not None:
        return [bad]
    bad = _check_range(h, 1, 4096)
    if bad is not None:
        return [bad]
    app.reset(w, h)
    return ["OK INIT {} {}".format(w, h)]


def cmd_layer(app, toks):
    if len(toks) != 7:
        return ["ERR SYNTAX"]
    if not app.active:
        return ["ERR STATE"]
    lid = parser.parse_int(toks[1])
    style = parser.parse_style(toks[2])
    color = parser.parse_color(toks[3])
    size = parser.parse_int(toks[4])
    opacity = parser.parse_int(toks[5])
    repeat = parser.parse_int(toks[6])
    checks = (_check_range(lid, 1, 9999), _check_range(size, 1, 64),
              _check_range(opacity, 0, 10000), _check_range(repeat, 1, 16))
    for bad in checks:
        if bad is not None:
            return [bad]
    if style < 0 or color is None:
        return ["ERR ARG"]
    if app.find_layer(lid) >= 0:
        return ["ERR DUP"]
    if len(app.layers) >= store.MAX_LAYERS:
        return ["ERR FULL"]
    layer = store.Layer(lid, style, color, size, opacity, repeat)
    app.add_layer(layer)
    history.record_layer_add(app, layer)
    return ["OK LAYER {} {}".format(lid, analytics.net_area(app, layer))]


def cmd_elem(app, toks):
    if len(toks) != 7:
        return ["ERR SYNTAX"]
    if not app.active:
        return ["ERR STATE"]
    eid = parser.parse_int(toks[1])
    lid = parser.parse_int(toks[2])
    x = parser.parse_int(toks[3])
    y = parser.parse_int(toks[4])
    w = parser.parse_int(toks[5])
    h = parser.parse_int(toks[6])
    bad = _check_range(eid, 1, 99999)
    if bad is not None:
        return [bad]
    if lid is None:
        return ["ERR ARG"]
    if app.find_layer(lid) < 0:
        return ["ERR NOENT"]
    if app.find_elem(eid) >= 0:
        return ["ERR DUP"]
    checks = (_check_range(x, 0, 4095), _check_range(y, 0, 4095),
              _check_range(w, 1, 4096), _check_range(h, 1, 4096))
    for value in checks:
        if value is not None:
            return [value]
    if not query.fits_canvas(app, x, y, w, h):
        return ["ERR RANGE"]
    if len(app.elems) >= store.MAX_ELEMS:
        return ["ERR FULL"]
    elem = store.Elem(eid, lid, x, y, w, h)
    app.add_elem(elem)
    history.record_elem_add(app, elem)
    return ["OK ELEM {}".format(eid)]


def cmd_move(app, toks):
    if len(toks) != 4:
        return ["ERR SYNTAX"]
    if not app.active:
        return ["ERR STATE"]
    eid = parser.parse_int(toks[1])
    x = parser.parse_int(toks[2])
    y = parser.parse_int(toks[3])
    bad = _check_range(eid, 1, 99999)
    if bad is not None:
        return [bad]
    idx = app.find_elem(eid)
    if idx < 0:
        return ["ERR NOENT"]
    checks = (_check_range(x, 0, 4095), _check_range(y, 0, 4095))
    for value in checks:
        if value is not None:
            return [value]
    elem = app.elems[idx]
    if not query.fits_canvas(app, x, y, elem.w, elem.h):
        return ["ERR RANGE"]
    history.record_move(app, elem, elem.x, elem.y)
    elem.x = x
    elem.y = y
    return ["OK MOVE {}".format(eid)]


def cmd_del(app, toks):
    if len(toks) != 3:
        return ["ERR SYNTAX"]
    if not app.active:
        return ["ERR STATE"]
    kind = toks[1]
    eid = parser.parse_int(toks[2])
    if kind != "layer" and kind != "elem":
        return ["ERR ARG"]
    bad = _check_range(eid, 1, 99999)
    if bad is not None:
        return [bad]
    if kind == "elem":
        idx = app.find_elem(eid)
        if idx < 0:
            return ["ERR NOENT"]
        elem = app.elems[idx]
        history.record_elem_del(app, elem, idx)
        app.remove_elem(eid)
        return ["OK DEL elem {} 1".format(eid)]
    idx = app.find_layer(eid)
    if idx < 0:
        return ["ERR NOENT"]
    layer = app.layers[idx]
    elems = query.elems_for_layer(app, eid)
    positions = []
    for elem in elems:
        positions.append(app.find_elem(elem.id))
    history.record_layer_del(app, layer, idx, elems, positions)
    removed = app.remove_layer(eid)
    return ["OK DEL layer {} {}".format(eid, removed)]
