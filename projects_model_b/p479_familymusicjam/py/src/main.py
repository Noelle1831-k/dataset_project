"""stdin -> stdout command router for the FamilyMusicJam jam engine."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import domain
import journal as journal_mod
import lexer
import metrics
import ops
import registry
import search

STOP_WORDS = ("EXIT", "QUIT")


def handle_filter(args, reg):
    """Validate FILTER options, scan the registry and render the response."""
    instrument = domain.valid_instrument(args["instrument"])
    if instrument is None:
        return [], "BAD_ARG"
    min_level = None
    if "minlevel" in args:
        min_level, err = lexer.to_int(args["minlevel"], domain.LEVEL_MIN, domain.LEVEL_MAX)
        if err is not None:
            return [], err
    max_tempo = None
    if "maxtempo" in args:
        max_tempo, err = lexer.to_int(args["maxtempo"], domain.TEMPO_MIN, domain.TEMPO_MAX)
        if err is not None:
            return [], err
    mode = args.get("sort", "score").lower()
    if mode not in domain.SORT_KEYS:
        return [], "BAD_ARG"
    rows = search.filter_tracks(reg.all_tracks(), instrument, min_level, max_tempo, mode)
    return metrics.render_filter(rows), None


def handle_leaderboard(args, reg):
    """Rank at most k tracks by the composite harmony score."""
    k, err = lexer.to_int(args["k"], 1, 1000000000)
    if err is not None:
        return [], err
    rows = search.top_k(reg.all_tracks(), k)
    if not rows:
        return [], "EMPTY"
    return metrics.render_leaderboard(rows), None


def handle_inspect(args, reg):
    """Render one track in full, or NOT_FOUND."""
    track = reg.get(args["id"])
    if track is None:
        return [], "NOT_FOUND"
    return [metrics.render_track(track)], None


def dispatch(cmd, args, engine, reg, log):
    """Route a decoded command to its handler, returning (lines, error)."""
    if cmd == "REGISTER":
        return engine.register(args)
    if cmd == "UPDATE":
        return engine.update(args)
    if cmd == "REMOVE":
        return engine.remove(args)
    if cmd == "ROLLBACK":
        return engine.rollback(args)
    if cmd == "FILTER":
        return handle_filter(args, reg)
    if cmd == "LEADERBOARD":
        return handle_leaderboard(args, reg)
    if cmd == "INSPECT":
        return handle_inspect(args, reg)
    if cmd == "REPORT":
        return metrics.render_report(reg, log)
    return [], "UNKNOWN_CMD"


def run(stream):
    """Consume lines, print responses, and return the process exit status."""
    reg = registry.Registry()
    log = journal_mod.JournalLog()
    engine = ops.OperationEngine(reg, log)
    for raw in stream:
        cmd, tokens, err = lexer.split_line(raw)
        if err is not None:
            print("ERR %s" % err)
            continue
        if cmd is None:
            continue
        if cmd in STOP_WORDS:
            if tokens:
                print("ERR SYNTAX")
                continue
            return 0
        if cmd not in lexer.ALLOWED:
            print("ERR UNKNOWN_CMD")
            continue
        args, err = lexer.decode_args(tokens, lexer.ALLOWED[cmd], lexer.REQUIRED[cmd])
        if err is not None:
            print("ERR %s" % err)
            continue
        lines, err = dispatch(cmd, args, engine, reg, log)
        if err is not None:
            print("ERR %s" % err)
            continue
        for line in lines:
            print(line)
    return 0


def main():
    """CLI entry point."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
