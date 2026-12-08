"""Puzzle Blast command router and deterministic stdin-to-stdout loop."""

import sys

import lexer
import domain
import ops
import search
import metrics
from journal import JournalLog


def _init_command(tokens):
    """Decode and bound-check the four INIT arguments."""
    if len(tokens) != 5:
        raise lexer.ParseError("ERR ARGS")
    values = [lexer.decode_int(item) for item in tokens[1:]]
    width, height, colors, seed = values
    lexer.require_range(width, 4, 10)
    lexer.require_range(height, 4, 10)
    lexer.require_range(colors, 3, 5)
    lexer.require_range(seed, 0, 2147483647)
    return values


def route(tokens, state, journal):
    """Handle one tokenized command and return lines, stop flag, and new state."""
    command = tokens[0]
    if command in ("EXIT", "QUIT"):
        return [], True, state
    if command == "INIT":
        try:
            width, height, colors, seed = _init_command(tokens)
        except lexer.ParseError as exc:
            return [exc.code], False, state
        fresh = ops.initial_state(width, height, colors, seed)
        journal.clear()
        return [
            "OK INIT w={} h={} colors={} seed={} score=0 level=1".format(
                width, height, colors, seed
            )
        ], False, fresh
    if state is None:
        return ["ERR STATE"], False, state
    if command == "SWAP":
        return _swap(tokens, state, journal), False, state
    if command == "UNDO":
        lines, restored = _undo(tokens, state, journal)
        return lines, False, restored
    if command == "STATE":
        return _state(tokens, state), False, state
    if command == "QUERY":
        return _query(tokens, state), False, state
    if command == "REPORT":
        if len(tokens) != 1:
            return ["ERR ARGS"], False, state
        return [metrics.build_report(state)], False, state
    return ["ERR CMD"], False, state


def _swap(tokens, state, journal):
    """Dispatch SWAP after exact integer decoding and bounds checks."""
    try:
        coords = lexer.parse_exact(tokens, 4, -2147483648, 2147483647)
    except lexer.ParseError as exc:
        return [exc.code]
    try:
        result = ops.attempt_swap(state, coords, journal)
    except lexer.ParseError as exc:
        return [exc.code]
    if not result["ok"]:
        return [result["code"]]
    return [
        "OK SWAP cleared={} cascades={} gain={} score={} level={}".format(
            result["cleared"], result["cascades"], result["gain"],
            result["score"], result["level"],
        )
    ]


def _undo(tokens, state, journal):
    """Pop history and expose a stable acknowledgement."""
    if len(tokens) != 1:
        return ["ERR ARGS"]
    restored = ops.undo(state, journal)
    if restored is None:
        return ["ERR NO_HISTORY"], state
    return [
        "OK UNDO score={} moves={} level={}".format(
            restored.score, restored.moves, domain.level_for(restored.score)
        )
    ], restored


def _state(tokens, state):
    """Render counters followed by every board row."""
    if len(tokens) != 1:
        return ["ERR ARGS"]
    lines = [
        "STATE score={} moves={} level={} cells={} colors={} rng={}".format(
            state.score, state.moves, domain.level_for(state.score),
            state.width * state.height, state.colors, state.rng,
        )
    ]
    for index, row in enumerate(state.board):
        lines.append("R{} {}".format(index, ",".join(str(v) for v in row)))
    return lines


def _query(tokens, state):
    """Route FILTER, CELL, and RANK subcommands through the search layer."""
    try:
        parsed = lexer.parse_query_args(tokens)
        mode = parsed[0]
        if mode == "FILTER":
            return [search.filter_color(state, parsed[1])]
        if mode == "CELL":
            return [search.lookup_cell(state, parsed[1], parsed[2])]
        return search.rank_colors(state, parsed[1])
    except lexer.ParseError as exc:
        return [exc.code]


def run():
    """Consume stdin until EOF/EXIT and return process code zero."""
    state = None
    journal = JournalLog()
    for raw in sys.stdin:
        tokens = lexer.tokenize(raw)
        if not tokens:
            continue
        lines, stop, state = route(tokens, state, journal)
        if lines:
            print("\n".join(lines))
        if stop:
            break
    return 0

if __name__ == "__main__":
    sys.exit(run())
