"""Block Slide Escape command router and stdin/stdout loop."""

import sys

from domain import MAX_RADIUS, MAX_TOP, MAX_UNDO
from lexer import decode_int_map, parse_int, parse_kv, parse_pair, tokenize_line
from metrics import render_report, render_state_header
from ops import OperationEngine
from search import cell_type, near_blocks, sorted_blocks, top_blocks

INIT_KEYS = {"w", "h", "start", "exit"}
PLACE_KEYS = {"r", "c"}
CELL_KEYS = {"r", "c"}
NEAR_KEYS = {"r", "c", "radius", "k"}
TOP_KEYS = {"k", "by"}


def error(code):
    """Create the canonical one-line failure response."""
    return ["ERR " + code]


def handle_tokens(tokens, engine):
    """Route one tokenized command; return (output lines, should_stop)."""
    if not tokens:
        return ([], False)
    command = tokens[0].upper()
    tail = tokens[1:]
    if command in ("EXIT", "QUIT"):
        return (["BYE"], True)
    if command == "INIT":
        params = parse_kv(tail, INIT_KEYS, INIT_KEYS)
        if params is None:
            return (error("INIT_ARGS"), False)
        dims = decode_int_map(params, ("w", "h"), 0, 2147483647)
        start = parse_pair(params["start"])
        exit_pos = parse_pair(params["exit"])
        if dims is None or start is None or exit_pos is None:
            return (error("INIT_ARGS"), False)
        reason = engine.initialize(dims["w"], dims["h"], start, exit_pos)
        if reason is not None:
            return (error(reason), False)
        return ([
            "OK INIT w={0} h={1} start={2},{3} exit={4},{5}".format(
                dims["w"], dims["h"], start[0], start[1], exit_pos[0], exit_pos[1]
            )
        ], False)
    if command == "PLACE":
        params = parse_kv(tail, PLACE_KEYS, PLACE_KEYS)
        if params is None:
            return (error("PLACE_ARGS"), False)
        values = decode_int_map(params, ("r", "c"), -2147483647, 2147483647)
        if values is None:
            return (error("PLACE_ARGS"), False)
        reason, block_id = engine.place(values["r"], values["c"])
        if reason is not None:
            return (error(reason), False)
        return ([
            "OK PLACE id={0} r={1} c={2} blocks={3}".format(
                block_id, values["r"], values["c"], engine.registry.count()
            )
        ], False)
    if command == "MOVE":
        params = parse_kv(tail, {"dir"}, {"dir"})
        if params is None:
            return (error("MOVE_ARGS"), False)
        reason, move = engine.move(params["dir"])
        if reason is not None:
            return (error(reason), False)
        return ([
            "OK MOVE r={0} c={1} shifted={2} moves={3} status={4}".format(
                move["row"], move["col"], move["shifted"], engine.board.moves,
                engine.board.status,
            )
        ], False)
    if command == "UNDO":
        params = parse_kv(tail, {"n"}) if tail else {}
        if params is None:
            return (error("UNDO_ARGS"), False)
        count = 1
        if "n" in params:
            count = parse_int(params["n"], 1, MAX_UNDO)
            if count is None:
                return (error("UNDO_ARGS"), False)
        reason, actual = engine.undo(count)
        if reason is not None:
            return (error(reason), False)
        return ([
            "OK UNDO reverted={0} moves={1} status={2}".format(
                actual, engine.board.moves, engine.board.status
            )
        ], False)
    if command == "STATE":
        if tail:
            return (error("SYNTAX"), False)
        if engine.board is None:
            return (error("NO_INIT"), False)
        blocks = sorted_blocks(engine.registry)
        lines = [render_state_header(engine.board, len(blocks))]
        for block_id, row, col in blocks:
            lines.append("BLOCK id={0} r={1} c={2}".format(block_id, row, col))
        lines.append("END blocks={0}".format(len(blocks)))
        return (lines, False)
    if command == "QUERY":
        return handle_query(tail, engine)
    if command == "REPORT":
        if tail:
            return (error("SYNTAX"), False)
        if engine.board is None:
            return (error("NO_INIT"), False)
        return (render_report(
            engine.board, engine.journal, engine.registry.count()
        ), False)
    return (error("UNKNOWN_CMD"), False)


def handle_query(tail, engine):
    """Handle QUERY cell, QUERY near and QUERY top subcommands."""
    if not tail or engine.board is None:
        return (error("QUERY_ARGS" if not tail else "NO_INIT"), False)
    mode = tail[0].lower()
    rest = tail[1:]
    if mode == "cell":
        params = parse_kv(rest, CELL_KEYS, CELL_KEYS)
        if params is None:
            return (error("QUERY_ARGS"), False)
        values = decode_int_map(params, ("r", "c"), -2147483647, 2147483647)
        if values is None:
            return (error("QUERY_ARGS"), False)
        row, col = values["r"], values["c"]
        kind = cell_type(engine.board, engine.registry, row, col)
        return ([
            "CELL r={0} c={1} type={2}".format(row, col, kind)
        ], False)
    if mode == "near":
        params = parse_kv(rest, NEAR_KEYS, NEAR_KEYS)
        if params is None:
            return (error("QUERY_ARGS"), False)
        values = decode_int_map(params, ("r", "c"), -2147483647, 2147483647)
        radius = parse_int(params["radius"], 0, MAX_RADIUS)
        limit = parse_int(params["k"], 1, MAX_TOP)
        if values is None or radius is None or limit is None:
            return (error("QUERY_ARGS"), False)
        row, col = values["r"], values["c"]
        board = engine.board
        if row < 0 or row >= board.height or col < 0 or col >= board.width:
            return (error("QUERY_BOUNDS"), False)
        found = near_blocks(engine.registry, row, col, radius, limit)
        lines = [
            "NEAR center={0},{1} radius={2} count={3}".format(
                row, col, radius, len(found)
            )
        ]
        for distance, block_id, r, c in found:
            lines.append(
                "BLOCK id={0} r={1} c={2} d={3}".format(block_id, r, c, distance)
            )
        lines.append("END count={0}".format(len(found)))
        return (lines, False)
    if mode == "top":
        params = parse_kv(rest, TOP_KEYS, TOP_KEYS)
        if params is None:
            return (error("QUERY_ARGS"), False)
        limit = parse_int(params["k"], 1, MAX_TOP)
        key = params["by"].lower()
        if limit is None or key not in ("row", "col"):
            return (error("QUERY_ARGS"), False)
        found = top_blocks(engine.registry, key, limit)
        lines = ["TOP k={0} by={1} count={2}".format(limit, key, len(found))]
        for block_id, row, col in found:
            lines.append("BLOCK id={0} r={1} c={2}".format(block_id, row, col))
        lines.append("END count={0}".format(len(found)))
        return (lines, False)
    return (error("QUERY_MODE"), False)


def main():
    """Consume commands until EOF or an explicit quit command."""
    engine = OperationEngine()
    for raw in sys.stdin:
        tokens = tokenize_line(raw)
        if not tokens:
            continue
        lines, stop = handle_tokens(tokens, engine)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
