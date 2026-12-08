"""Command router and stdin/stdout protocol loop."""

import sys

from domain import STYLES
from journal import JournalLog
from lexer import LexError, is_track_id, parse_int, parse_key_values, tokenize
from metrics import compute_stats, format_report, render_spark
from ops import OperationEngine
from registry import Registry
from search import filter_tracks, leaderboard


def dispatch(command, argv, engine, registry):
    """Route one command and return its response text or None to stop."""
    if command in ("EXIT", "QUIT"):
        if argv:
            raise LexError("SYNTAX", "exit takes no args")
        return None
    if command == "LOAD":
        args = parse_key_values(argv, {"id", "bpm", "bars", "style"}, {"id", "bpm", "bars", "style"})
        return engine.load(args)
    if command == "SET":
        args = parse_key_values(argv, {"id", "bar", "bpm"}, {"id", "bar", "bpm"})
        return engine.set_tempo(args)
    if command == "ROLLBACK":
        args = parse_key_values(argv, {"id"}, {"id"})
        return engine.rollback(args)
    if command == "REPORT":
        args = parse_key_values(argv, {"id"}, {"id"})
        if not is_track_id(args["id"]):
            raise LexError("BAD_ARG", "bad id")
        track = registry.get(args["id"])
        if track is None:
            raise LexError("NOT_FOUND", "missing track")
        return format_report(track, compute_stats(track))
    if command == "VISUALIZE":
        args = parse_key_values(argv, {"id", "mode", "width"}, {"id", "mode", "width"})
        if not is_track_id(args["id"]):
            raise LexError("BAD_ARG", "bad id")
        track = registry.get(args["id"])
        if track is None:
            raise LexError("NOT_FOUND", "missing track")
        if args["mode"] not in STYLES:
            raise LexError("BAD_ARG", "bad mode")
        width = parse_int(args["width"], 8, 64)
        peak = compute_stats(track)["peak"]
        header = "VISUAL id=%s mode=%s width=%d peak=%d" % (
            track.track_id, args["mode"], width, peak,
        )
        return header + "\nSPARK " + render_spark(track, args["mode"], width)
    if command == "FILTER":
        args = parse_key_values(
            argv, {"min_bpm", "max_bpm", "style"}, {"min_bpm", "max_bpm"}
        )
        minimum = parse_int(args["min_bpm"], 20, 300)
        maximum = parse_int(args["max_bpm"], 20, 300)
        if minimum > maximum:
            raise LexError("BAD_ARG", "inverted range")
        style = args.get("style")
        if style is not None and style not in STYLES:
            raise LexError("BAD_ARG", "bad style")
        return filter_tracks(registry, minimum, maximum, style)
    if command == "LEADERBOARD":
        args = parse_key_values(argv, {"metric", "k"}, {"metric", "k"})
        metric = args["metric"]
        if metric not in ("mean", "peak", "variance"):
            raise LexError("BAD_ARG", "bad metric")
        return leaderboard(registry, metric, parse_int(args["k"], 1, 10))
    raise LexError("SYNTAX", "unknown command")


def main():
    """Read commands until EOF and print one deterministic response per line."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw_line in sys.stdin:
        line = raw_line.strip()
        if not line:
            continue
        tokens = tokenize(line)
        if not tokens:
            continue
        command, argv = tokens[0], tokens[1:]
        try:
            response = dispatch(command, argv, engine, registry)
            if response is None:
                return 0
            print(response)
        except LexError as error:
            print("ERR", error.code)
        except (ValueError, IndexError, KeyError, ZeroDivisionError):
            print("ERR BAD_ARG")
    return 0


if __name__ == "__main__":
    sys.exit(main())
