"""stdin-to-stdout command router for the symbolic harmonizer."""

import sys

import domain
import lexer
import metrics
import search
from ops import OperationEngine


def get_number(args, name, low, high, required=False):
    """Decode an optional/required bounded unsigned field."""
    if name not in args:
        return (None, "SYNTAX") if required else (None, None)
    return lexer.parse_uint(args[name], low, high)


def get_style(args, required=False):
    """Normalize an optional style field."""
    if "style" not in args:
        return (None, "SYNTAX") if required else (None, None)
    style = domain.normalize_style(args["style"])
    return (None, "VALUE") if style is None else (style, None)


def get_notes(args, required=False):
    if "notes" not in args:
        return (None, "SYNTAX") if required else (None, None)
    return lexer.parse_notes(args["notes"])


def has_any(args, names):
    return any(name in args for name in names)


def dispatch(engine, command, args):
    """Validate one command and return (ok, output lines, should_exit)."""
    if command in ("EXIT", "QUIT"):
        return (True, [], True) if not args else (False, ["ERR SYNTAX"], True)
    if command == "LOAD":
        err = lexer.check_args(args, {"id", "key", "style", "level", "notes"})
        if err is not None:
            return False, [f"ERR {err}"], False
        if not has_any(args, ("id", "key", "style", "level", "notes")):
            return False, ["ERR SYNTAX"], False
        for name in ("id", "key", "style", "level", "notes"):
            if name not in args:
                return False, ["ERR SYNTAX"], False
        track_id, err = lexer.parse_id(args["id"])
        key, err = get_number(args, "key", 0, 11, True) if err is None else (None, err)
        style, err = get_style(args, True) if err is None else (None, err)
        level, err = get_number(args, "level", 0, 100, True) if err is None else (None, err)
        notes, err = get_notes(args, True) if err is None else (None, err)
        if err is not None or None in (track_id, key, style, level, notes):
            return False, [f"ERR {err or 'VALUE'}"], False
        return (*engine.load(track_id, key, style, level, notes), False)
    if command == "HARMONIZE":
        err = lexer.check_args(args, {"id", "style", "level"})
        if err is not None or "id" not in args:
            return False, [f"ERR {err or 'SYNTAX'}"], False
        track_id, err = lexer.parse_id(args["id"])
        level, err2 = get_number(args, "level", 0, 100)
        style, err3 = get_style(args)
        final = err or err2 or err3
        if final is not None or track_id is None:
            return False, [f"ERR {final or 'VALUE'}"], False
        return (*engine.harmonize(track_id, level, style), False)
    if command == "UPDATE":
        err = lexer.check_args(args, {"id", "key", "style", "level", "notes"})
        if err is not None or "id" not in args:
            return False, [f"ERR {err or 'SYNTAX'}"], False
        if not has_any(args, ("key", "style", "level", "notes")):
            return False, ["ERR SYNTAX"], False
        track_id, err = lexer.parse_id(args["id"])
        edits = {}
        key, err2 = get_number(args, "key", 0, 11)
        style, err3 = get_style(args)
        level, err4 = get_number(args, "level", 0, 100)
        notes, err5 = get_notes(args)
        final = err or err2 or err3 or err4 or err5
        if final is not None or track_id is None:
            return False, [f"ERR {final or 'VALUE'}"], False
        if key is not None:
            edits["key"] = key
        if style is not None:
            edits["style"] = style
        if level is not None:
            edits["level"] = level
        if notes is not None:
            edits["notes"] = notes
        return (*engine.update(track_id, edits), False)
    if command == "REMOVE":
        err = lexer.check_args(args, {"id"})
        if err is not None or "id" not in args:
            return False, [f"ERR {err or 'SYNTAX'}"], False
        track_id, err = lexer.parse_id(args["id"])
        if err is not None or track_id is None:
            return False, [f"ERR {err or 'VALUE'}"], False
        return (*engine.remove(track_id), False)
    if command == "ROLLBACK":
        err = lexer.check_args(args, {"version"})
        if err is not None or "version" not in args:
            return False, [f"ERR {err or 'SYNTAX'}"], False
        version, err = lexer.parse_uint(args["version"], 0, 100000)
        if err is not None or version is None:
            return False, [f"ERR {err or 'VALUE'}"], False
        return (*engine.rollback(version), False)
    if command == "FILTER":
        return dispatch_filter(engine, args)
    if command == "REPORT":
        return dispatch_report(engine, args)
    return False, ["ERR UNKNOWN"], False


def dispatch_filter(engine, args):
    """Decode filter options and delegate ordering to the search module."""
    err = lexer.check_args(args, {"key", "style", "level_min", "level_max", "sort", "top"})
    if err is not None:
        return False, [f"ERR {err}"], False
    filters = {}
    key, err = get_number(args, "key", 0, 11)
    style, err2 = get_style(args)
    low, err3 = get_number(args, "level_min", 0, 100)
    high, err4 = get_number(args, "level_max", 0, 100)
    top, err5 = get_number(args, "top", 0, 100)
    final = err or err2 or err3 or err4 or err5
    mode = args.get("sort", "id")
    if mode not in ("id", "score", "level", "key"):
        final = "VALUE"
    if final is not None:
        return False, [f"ERR {final}"], False
    if key is not None:
        filters["key"] = key
    if style is not None:
        filters["style"] = style
    if low is not None:
        filters["level_min"] = low
    if high is not None:
        filters["level_max"] = high
    rows, err = search.filter_tracks(engine.registry, filters, mode, top)
    if err is not None:
        return False, [f"ERR {err}"], False
    lines = [f"FILTER count={len(rows)}"] + [metrics.track_line(row) for row in rows]
    return True, lines, False


def dispatch_report(engine, args):
    """Render a single-track inspection or an all-track aggregate."""
    err = lexer.check_args(args, {"id"})
    if err is not None:
        return False, [f"ERR {err}"], False
    version = engine.journal.version
    if "id" in args:
        track_id, err = lexer.parse_id(args["id"])
        if err is not None or track_id is None:
            return False, [f"ERR {err or 'VALUE'}"], False
        track = engine.registry.get(track_id)
        if track is None:
            return False, ["ERR EMPTY"], False
        return True, [metrics.report_track(track, version)], False
    return True, [metrics.report_global(engine.registry, version)], False


def run(stream):
    """Consume protocol lines until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw in stream:
        parsed = lexer.parse_line(raw.rstrip("\n"))
        if not parsed.command:
            continue
        if parsed.error is not None:
            print(f"ERR {parsed.error}")
            continue
        ok, lines, stop = dispatch(engine, parsed.command, parsed.args)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(run(sys.stdin))
