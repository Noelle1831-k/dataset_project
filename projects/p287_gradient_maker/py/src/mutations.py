"""Create / update / delete state transitions with guard-first validation."""

import parser
import store as store_mod


def handle_def(store, hist, args):
    if len(args) != 4:
        return ["ERR ARG"]
    gid, type_tok, angle_tok, op_tok = args
    if not parser.valid_id(gid):
        return ["ERR ID"]
    gtype = parser.pick(type_tok, parser.TYPES)
    if gtype is None:
        return ["ERR TYPE"]
    angle = parser.as_int(angle_tok)
    if not parser.in_range(angle, 0, 360):
        return ["ERR RANGE"]
    opacity = parser.as_int(op_tok)
    if not parser.in_range(opacity, 0, 100):
        return ["ERR RANGE"]
    if store.has(gid):
        return ["ERR EXISTS"]
    if store.size() >= store_mod.MAX_GRADIENTS:
        return ["ERR CAP"]
    hist.push(store.snapshot())
    store.create(gid, gtype, angle, opacity)
    return ["OK DEF " + gid]


def handle_stop(store, hist, args):
    if len(args) != 3:
        return ["ERR ARG"]
    gid, pos_tok, hex_tok = args
    if not parser.valid_id(gid):
        return ["ERR ID"]
    g = store.get(gid)
    if g is None:
        return ["ERR NOID"]
    pos = parser.as_int(pos_tok)
    if not parser.in_range(pos, 0, 100):
        return ["ERR RANGE"]
    hx = parser.norm_hex(hex_tok)
    if hx is None:
        return ["ERR HEX"]
    if g.find(pos) < 0 and g.count() >= store_mod.MAX_STOPS:
        return ["ERR FULL"]
    hist.push(store.snapshot())
    g.put_stop(pos, hx)
    return ["OK STOP %s %d %d" % (gid, pos, g.count())]


def handle_set(store, hist, args):
    if len(args) != 3:
        return ["ERR ARG"]
    gid, field_tok, value_tok = args
    if not parser.valid_id(gid):
        return ["ERR ID"]
    g = store.get(gid)
    if g is None:
        return ["ERR NOID"]
    field = parser.pick(field_tok, parser.FIELDS)
    if field is None:
        return ["ERR FIELD"]
    if field == "type":
        gtype = parser.pick(value_tok, parser.TYPES)
        if gtype is None:
            return ["ERR TYPE"]
        hist.push(store.snapshot())
        g.gtype = gtype
        return ["OK SET %s type %s" % (gid, gtype)]
    if field == "angle":
        angle = parser.as_int(value_tok)
        if not parser.in_range(angle, 0, 360):
            return ["ERR RANGE"]
        hist.push(store.snapshot())
        g.angle = angle
        return ["OK SET %s angle %d" % (gid, angle)]
    opacity = parser.as_int(value_tok)
    if not parser.in_range(opacity, 0, 100):
        return ["ERR RANGE"]
    hist.push(store.snapshot())
    g.opacity = opacity
    return ["OK SET %s opacity %d" % (gid, opacity)]


def handle_del(store, hist, args):
    if len(args) != 1:
        return ["ERR ARG"]
    gid = args[0]
    if not parser.valid_id(gid):
        return ["ERR ID"]
    if not store.has(gid):
        return ["ERR NOID"]
    hist.push(store.snapshot())
    store.remove(gid)
    return ["OK DEL " + gid]
