"""State transitions for tempo tracks; every success returns an inverse record."""

import parser


def error(code):
    return (code, None, None)


def success(code, text, inverse):
    return (None, text, inverse)


def do_load(store, args):
    if len(args) != 2:
        return error("E_ARG")
    tid = args[0]
    if not parser.valid_track_id(tid):
        return error("E_ARG")
    base = parser.parse_bpm(args[1], 40, 240)
    if base is None:
        return error("E_ARG")
    if store.exists(tid):
        return error("E_EXISTS")
    store.create(tid, base)
    text = "OK LOAD %s %d" % (tid, base)
    return success("LOAD", text, {"op": "DROP", "id": tid})


def do_sample(store, args):
    if len(args) != 3:
        return error("E_ARG")
    tid = args[0]
    track = store.get(tid)
    if track is None:
        return error("E_NOENT")
    ms = parser.parse_ms(args[1])
    bpm = parser.parse_bpm(args[2], 20, 300)
    if ms is None or bpm is None:
        return error("E_ARG")
    if ms <= track.last_ms():
        return error("E_ORDER")
    track.add_sample(ms, bpm)
    text = "OK SAMPLE %s %d %d" % (tid, ms, bpm)
    return success("SAMPLE", text, {"op": "REMSAMPLE", "id": tid, "ms": ms})


def do_set(store, args):
    if len(args) != 3:
        return error("E_ARG")
    tid = args[0]
    track = store.get(tid)
    if track is None:
        return error("E_NOENT")
    ms = parser.parse_ms(args[1])
    bpm = parser.parse_bpm(args[2], 20, 300)
    if ms is None or bpm is None:
        return error("E_ARG")
    pos = track.index_of(ms)
    if pos < 0:
        return error("E_MISS")
    old = track.samples[pos][1]
    track.set_sample(ms, bpm)
    text = "OK SET %s %d %d" % (tid, ms, bpm)
    return success("SET", text, {"op": "SET", "id": tid, "ms": ms, "bpm": old})


def do_del(store, args):
    if len(args) != 2:
        return error("E_ARG")
    tid = args[0]
    track = store.get(tid)
    if track is None:
        return error("E_NOENT")
    ms = parser.parse_ms(args[1])
    if ms is None:
        return error("E_ARG")
    pos = track.index_of(ms)
    if pos < 0:
        return error("E_MISS")
    old = track.samples[pos][1]
    track.del_sample(ms)
    text = "OK DEL %s %d" % (tid, ms)
    return success("DEL", text, {"op": "ADD", "id": tid, "ms": ms, "bpm": old})
