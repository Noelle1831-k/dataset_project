"""Command dispatcher and stdin -> stdout execution loop."""
import sys

from analytics import show_lines, stats_line
from history import init_history, undo
from mutations import op_def, op_drop, op_push, op_view
from parser import in_range, parse_int, tokenize
from ranking import top_k, track_summary
from store import init_store


def dispatch(store, hist, tokens):
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "DEF":
        return [op_def(store, hist, args)]
    if command == "PUSH":
        return [op_push(store, hist, args)]
    if command == "VIEW":
        return [op_view(store, hist, args)]
    if command == "DROP":
        return [op_drop(store, hist, args)]
    if command == "SHOW":
        if len(args) != 1:
            return ["ERR SYNTAX"]
        track = store["tracks"].get(args[0])
        if track is None:
            return ["ERR NOT_FOUND"]
        return show_lines(track)
    if command == "TOP":
        if len(args) != 1:
            return ["ERR SYNTAX"]
        k = parse_int(args[0])
        if not in_range(k, 1, 1000):
            return ["ERR RANGE"]
        rows = top_k(store, k)
        lines = ["TOP %d" % len(rows)]
        for rank, track in rows:
            energy, peak, rms = track_summary(track)
            lines.append(
                "%d %s %s energy=%d peak=%d rms=%d"
                % (rank, track["id"], track["title"], energy, peak, rms)
            )
        return lines
    if command == "STATS":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return [stats_line(store)]
    if command == "UNDO":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return [undo(store, hist)]
    return ["ERR UNKNOWN_CMD"]


def main():
    store = init_store()
    hist = init_history()
    for line in sys.stdin:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        for output in dispatch(store, hist, tokens):
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
