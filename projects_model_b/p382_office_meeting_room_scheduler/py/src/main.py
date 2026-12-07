"""CLI table router for the meeting-room scheduling protocol."""

import sys

from domain import (DomainError, MAX_FLOOR, MIN_FLOOR, WEEK_MINUTES,
                    ensure_window)
from lexer import LexError, decode_id, decode_int, parse_line, require_keys
from metrics import (render_error, render_find_row, render_rank,
                     render_room, room_metrics)
from ops import OperationEngine
from search import available_rooms, leaderboard_rows


def handle_find(engine, parsed):
    """Validate and render an availability query."""
    require_keys(parsed, {"start", "duration", "seats"}, {"floor"})
    start = decode_int(parsed.args["start"])
    duration = decode_int(parsed.args["duration"])
    seats = decode_int(parsed.args["seats"])
    ensure_window(start, duration, seats)
    floor = None
    if "floor" in parsed.args:
        floor = decode_int(parsed.args["floor"])
        if floor < MIN_FLOOR or floor > MAX_FLOOR:
            raise DomainError("RANGE")
    rooms = available_rooms(engine.registry, start, duration, seats, floor)
    lines = [f"OK FIND count={len(rooms)}"]
    lines.extend(render_find_row(room) for room in rooms)
    return lines


def handle_inspect(engine, parsed):
    """Validate a room ID and emit its utilization report."""
    require_keys(parsed, {"room"})
    room_id = decode_id(parsed.args["room"], 12)
    return [render_room(room_metrics(engine.registry, room_id))]


def handle_leaderboard(engine, parsed):
    """Validate ranking bounds and emit top-K room rows."""
    require_keys(parsed, {"k"}, {"from", "to"})
    limit = decode_int(parsed.args["k"])
    from_min = decode_int(parsed.args.get("from", "0"))
    to_min = decode_int(parsed.args.get("to", str(WEEK_MINUTES)))
    rows = leaderboard_rows(engine.registry, limit, from_min, to_min)
    lines = [f"OK LEADERBOARD n={len(rows)}"]
    for position, (room_id, minutes, util_bp) in enumerate(rows, start=1):
        lines.append(render_rank(position, room_id, minutes, util_bp))
    return lines


def dispatch(engine, line):
    """Route one line; return output rows and an optional stop flag."""
    parsed = parse_line(line)
    if parsed is None:
        return [], False
    command = parsed.command
    if command in ("EXIT", "QUIT"):
        if parsed.args:
            raise LexError("SYNTAX")
        return [], True
    if command == "ADD_ROOM":
        return engine.add_room(parsed), False
    if command == "BOOK":
        return engine.book(parsed), False
    if command == "CANCEL":
        return engine.cancel(parsed), False
    if command == "ROLLBACK":
        return engine.rollback(parsed), False
    if command == "FIND":
        return handle_find(engine, parsed), False
    if command == "INSPECT":
        return handle_inspect(engine, parsed), False
    if command == "LEADERBOARD":
        return handle_leaderboard(engine, parsed), False
    raise DomainError("UNKNOWN")


def run():
    """Read stdin until EOF or a stop command, never exiting on ERR."""
    engine = OperationEngine()
    for raw in sys.stdin:
        try:
            lines, stop = dispatch(engine, raw)
        except (LexError, DomainError) as exc:
            print(render_error(exc.code))
            continue
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
