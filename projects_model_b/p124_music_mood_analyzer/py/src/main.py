"""Command router and stdin -> stdout loop for the mood analyzer."""
import sys

from domain import compute_profile
from journal import JournalLog
from metrics import bucket_report, render_profile
from lexer import reject_unknown, to_pairs, validate_id
from ops import OperationEngine
from registry import Registry
from search import filter_tracks, leaderboard

VERBS = ("REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER",
         "LEADERBOARD", "INSPECT", "REPORT", "EXIT", "QUIT")


def inspect_track(registry, tokens):
    """Dump features and the computed profile for a single track."""
    if len(tokens) == 1 and "=" not in tokens[0]:
        ident = tokens[0]
    else:
        pairs = to_pairs(tokens)
        if pairs is None or not reject_unknown(pairs, {"id"}):
            return ["ERR SYNTAX"]
        if "id" not in pairs:
            return ["ERR ARG"]
        ident = pairs["id"]
    if not validate_id(ident):
        return ["ERR ARG"]
    track = registry.get(ident)
    if track is None:
        return ["ERR NOT_FOUND"]
    profile = compute_profile(track)
    head = "TRACK %s key=%s tempo=%d instr=%d harm=%d loud=%d"
    lines = [head % (track.ident, track.key, track.tempo, track.instr, track.harm, track.loud)]
    lines.append(render_profile(track.ident, profile))
    lines.append("OK INSPECT %s" % track.ident)
    return lines


def dispatch(engine, registry, verb, tokens):
    """Route one parsed command to its handler, returning output lines."""
    if verb == "REGISTER":
        return engine.register(tokens)
    if verb == "UPDATE":
        return engine.update(tokens)
    if verb == "REMOVE":
        return engine.remove(tokens)
    if verb == "ROLLBACK":
        return engine.rollback(tokens)
    if verb == "FILTER":
        return filter_tracks(registry, tokens)
    if verb == "LEADERBOARD":
        return leaderboard(registry, tokens)
    if verb == "INSPECT":
        return inspect_track(registry, tokens)
    if verb == "REPORT":
        return bucket_report(registry, tokens)
    return ["ERR SYNTAX"]


def run(stream):
    """Consume lines until EOF or an explicit exit command."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in stream:
        line = raw.strip()
        if len(line) == 0:
            continue
        head = line.split()
        verb = head[0].upper() if len(head) else ""
        rest = head[1:]
        if verb in ("EXIT", "QUIT"):
            if len(rest) != 0:
                print("ERR SYNTAX")
                continue
            print("BYE")
            return 0
        for output in dispatch(engine, registry, verb, rest):
            print(output)
    return 0


def main():
    """Entry point wired to stdin."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
