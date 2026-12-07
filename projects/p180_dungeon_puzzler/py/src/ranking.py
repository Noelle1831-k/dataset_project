"""Deterministic multi-key ranking with explicit tie-breaking."""

import parser


def metric(puzzle):
    """Integer value density of an unsolved puzzle."""
    return (puzzle.reward * 1000) // (puzzle.difficulty + puzzle.hints * 10 + 1)


def rank_key(puzzle):
    """Sort key: metric descending, difficulty ascending, id ascending."""
    return (-metric(puzzle), puzzle.difficulty, puzzle.pid)


def ordering(puzzles):
    """Return a stable best-first ordering of the unsolved puzzles."""
    ordered = sorted(puzzles, key=rank_key)
    return ordered


def do_rank(store, tok):
    """Emit the top-k unsolved puzzles ranked by value density."""
    if not store.ready:
        return ["ERR INIT"]
    if not parser.arity(tok, 2):
        return ["ERR ARG"]
    ok, limit = parser.to_int_range(tok[1], 1, 20)
    if not ok:
        return ["ERR ARG"]
    pool = store.unsolved()
    ordered = ordering(pool)
    lines = []
    shown = 0
    for puzzle in ordered:
        if shown >= limit:
            break
        shown += 1
        lines.append("RANK " + str(shown) + " " + str(puzzle.pid) + " " + str(metric(puzzle)))
    lines.append("END " + str(shown))
    return lines
