"""Create, update, delete, reorder and transpose state transitions."""

import parser
import history


def add(store, args):
    if len(args) < 4 or len(args) > 5:
        return ["ERR ARGS"]
    step_id = args[0]
    if not parser.valid_id(step_id):
        return ["ERR ARGS"]
    root = parser.parse_root(args[1])
    if root is None:
        return ["ERR ROOT"]
    quality = parser.parse_quality(args[2])
    if quality is None:
        return ["ERR QUALITY"]
    beats = parser.parse_int(args[3], 1, 16)
    if beats is None:
        return ["ERR RANGE"]
    velocity = 100
    if len(args) == 5:
        velocity = parser.parse_int(args[4], 1, 127)
        if velocity is None:
            return ["ERR RANGE"]
    if store.has_id(step_id):
        return ["ERR DUP"]
    if store.is_full():
        return ["ERR CAP"]
    history.push(store)
    store.steps.append({"id": step_id, "root": root, "quality": quality,
                        "beats": beats, "velocity": velocity})
    return ["OK ADD %s %d" % (step_id, store.index_of(step_id))]


def set_step(store, args):
    if len(args) != 3:
        return ["ERR ARGS"]
    step = store.get(args[0])
    if step is None:
        return ["ERR NOID"]
    beats = parser.parse_int(args[1], 1, 16)
    velocity = parser.parse_int(args[2], 1, 127)
    if beats is None or velocity is None:
        return ["ERR RANGE"]
    history.push(store)
    step["beats"] = beats
    step["velocity"] = velocity
    return ["OK SET %s" % args[0]]


def delete(store, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    index = store.index_of(args[0])
    if index < 0:
        return ["ERR NOID"]
    history.push(store)
    del store.steps[index]
    return ["OK DEL %s %d" % (args[0], store.count())]


def move(store, args):
    if len(args) != 2:
        return ["ERR ARGS"]
    index = store.index_of(args[0])
    if index < 0:
        return ["ERR NOID"]
    target = parser.parse_int(args[1], 0, 63)
    if target is None:
        return ["ERR RANGE"]
    if target >= store.count():
        return ["ERR RANGE"]
    history.push(store)
    step = store.steps.pop(index)
    store.steps.insert(target, step)
    return ["OK MOVE %s %d" % (args[0], target)]


def tempo(store, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    bpm = parser.parse_int(args[0], 40, 300)
    if bpm is None:
        return ["ERR RANGE"]
    history.push(store)
    store.bpm = bpm
    return ["OK TEMPO %d" % bpm]


def transpose(store, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    delta = parser.parse_int(args[0], -24, 24)
    if delta is None:
        return ["ERR RANGE"]
    history.push(store)
    store.shift = (store.shift + delta) % 12
    return ["OK TRANSPOSE %d" % store.shift]
