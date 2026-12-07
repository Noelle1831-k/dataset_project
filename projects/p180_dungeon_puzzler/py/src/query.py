"""Predicate filtering and room/kind listing scans."""

import parser


def _select(store, room_filter, kind_filter, min_diff):
    """Collect puzzles matching every active filter, ascending by id."""
    picked = []
    for puzzle in store.puzzles:
        if puzzle.difficulty < min_diff:
            continue
        if room_filter != 0 and puzzle.room != room_filter:
            continue
        if kind_filter != "ALL" and puzzle.kind != kind_filter:
            continue
        picked.append(puzzle)
    return picked


def do_query(store, tok):
    """List matching puzzles with a COUNT header and END footer."""
    if not store.ready:
        return ["ERR INIT"]
    if len(tok) < 3 or len(tok) > 4:
        return ["ERR ARG"]
    room_filter = 0
    if tok[1] != "ALL":
        ok, room_filter = parser.parse_room(tok[1], store.rooms)
        if not ok:
            return ["ERR RANGE"]
    kind_filter = "ALL"
    if tok[2] != "ALL":
        if not parser.is_kind(tok[2]):
            return ["ERR KIND"]
        kind_filter = tok[2]
    min_diff = 0
    if len(tok) == 4:
        ok, min_diff = parser.to_int_range(tok[3], 0, 100)
        if not ok:
            return ["ERR RANGE"]
    picked = _select(store, room_filter, kind_filter, min_diff)
    lines = ["COUNT " + str(len(picked))]
    for puzzle in picked:
        lines.append("PUZZLE " + str(puzzle.pid) + " " + str(puzzle.room) + " " +
                     puzzle.kind + " " + str(puzzle.difficulty) + " " +
                     str(puzzle.reward) + " " + str(puzzle.hints) + " " +
                     str(puzzle.solved))
    lines.append("END " + str(len(picked)))
    return lines
