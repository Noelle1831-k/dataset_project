"""Table-style command router and stdin/stdout game loop."""

import sys

import domain
import lexer
from ops import OperationEngine


def guarded_args(pairs, allowed, required):
    if pairs is None:
        return False
    for key in pairs:
        if key not in allowed:
            return False
    for key in required:
        if key not in pairs:
            return False
    return True


def dispatch_init(engine, pairs):
    if not guarded_args(pairs, {"rows", "cols", "mask"},
                        {"rows", "cols", "mask"}):
        return "ERR ARG"
    rows = lexer.parse_int(pairs["rows"], 1, 12)
    cols = lexer.parse_int(pairs["cols"], 1, 12)
    if rows is None or cols is None:
        return "ERR ARG"
    mask = domain.parse_mask(pairs["mask"], rows, cols)
    if mask is None:
        return "ERR MASK"
    return engine.initialize(rows, cols, mask)


def dispatch_place(engine, pairs):
    if not guarded_args(pairs, {"id", "kind", "rot", "flip", "x", "y"},
                        {"id", "kind", "x", "y"}):
        return ["ERR ARG"]
    piece_id = lexer.parse_id(pairs["id"])
    if piece_id is None:
        return ["ERR ID"]
    kind = pairs["kind"]
    x = lexer.parse_int(pairs["x"], 0, engine.cols - 1)
    y = lexer.parse_int(pairs["y"], 0, engine.rows - 1)
    rot = lexer.parse_int(pairs.get("rot", "0"), 0, 3)
    flip = lexer.parse_int(pairs.get("flip", "0"), 0, 1)
    if x is None or y is None or rot is None or flip is None:
        return ["ERR ARG"]
    return [engine.place(piece_id, kind, rot, flip, x, y)]


def dispatch_twist(engine, pairs):
    if not guarded_args(pairs, {"id", "rot", "flip"}, {"id"}):
        return ["ERR ARG"]
    if "rot" not in pairs and "flip" not in pairs:
        return ["ERR ARG"]
    piece_id = lexer.parse_id(pairs["id"])
    if piece_id is None:
        return ["ERR ID"]
    rot = lexer.parse_int(pairs["rot"], 0, 3) if "rot" in pairs else None
    flip = lexer.parse_int(pairs["flip"], 0, 1) if "flip" in pairs else None
    if ("rot" in pairs and rot is None) or ("flip" in pairs and flip is None):
        return ["ERR ARG"]
    return [engine.twist(piece_id, rot, flip)]


def dispatch_remove(engine, pairs):
    if not guarded_args(pairs, {"id"}, {"id"}):
        return ["ERR ARG"]
    piece_id = lexer.parse_id(pairs["id"])
    if piece_id is None:
        return ["ERR ID"]
    return [engine.remove(piece_id)]


def dispatch_undo(engine, pairs):
    if not guarded_args(pairs, {"steps"}, set()):
        return ["ERR ARG"]
    steps = lexer.parse_int(pairs.get("steps", "1"), 1, 1000)
    if steps is None:
        return ["ERR ARG"]
    return [engine.undo(steps)]


def dispatch_simple(engine, pairs):
    if pairs:
        return "ERR ARG"
    return "OK"


def handle_line(engine, line):
    tokens = lexer.tokenize(line)
    if not tokens:
        return [], False
    command = tokens[0]
    if "=" in command:
        return ["ERR UNKNOWN_CMD"], False
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            return ["ERR ARG"], False
        return [], True
    if command not in ("INIT", "PLACE", "TWIST", "REMOVE", "EVAL", "UNDO", "STATE"):
        return ["ERR UNKNOWN_CMD"], False
    pairs = lexer.decode_pairs(tokens[1:])
    if command == "INIT":
        return [dispatch_init(engine, pairs)], False
    if not engine.initialized:
        return ["ERR NO_INIT"], False
    if command == "PLACE":
        return dispatch_place(engine, pairs), False
    if command == "TWIST":
        return dispatch_twist(engine, pairs), False
    if command == "REMOVE":
        return dispatch_remove(engine, pairs), False
    if command == "UNDO":
        return dispatch_undo(engine, pairs), False
    if command == "EVAL":
        if pairs is None or pairs:
            return ["ERR ARG"], False
        return [engine.evaluate()], False
    if command == "STATE":
        if pairs is None or pairs:
            return ["ERR ARG"], False
        return engine.state_lines(), False
    return ["ERR UNKNOWN_CMD"], False


def main():
    engine = OperationEngine()
    for raw in sys.stdin:
        lines, stop = handle_line(engine, raw)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
