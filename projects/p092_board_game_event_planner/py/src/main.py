"""Command router and stdin -> stdout execution loop."""
import sys

import history
import store
import parser
from mutations import cmd_event, cmd_player, cmd_game, cmd_join, cmd_leave, cmd_assign
from query import cmd_query
from ranking import cmd_recommend
from analytics import cmd_stats

MUTATING = {
    "EVENT": cmd_event,
    "PLAYER": cmd_player,
    "GAME": cmd_game,
    "JOIN": cmd_join,
    "LEAVE": cmd_leave,
    "ASSIGN": cmd_assign,
}
READ_ONLY = {
    "QUERY": cmd_query,
    "RECOMMEND": cmd_recommend,
}


def execute(state, hist, line):
    """Dispatch one raw line; returns output lines or None to quit."""
    tokens = parser.tokenize(line)
    if not tokens:
        return []
    word = tokens[0].upper()
    if word == "QUIT":
        return None
    if word == "STATS":
        if not parser.arity(tokens, 1):
            return ["ERR BAD_ARGS"]
        ok, lines = cmd_stats(state, hist)
        return lines
    if word == "UNDO":
        if not parser.arity(tokens, 1):
            return ["ERR BAD_ARGS"]
        ok, lines, restored = history.undo(hist, state)
        if ok:
            state.events = restored.events
            state.players = restored.players
            state.games = restored.games
            state.sessions = restored.sessions
            state.attendees = restored.attendees
        return lines
    handler = READ_ONLY.get(word) or MUTATING.get(word)
    if handler is None:
        return ["ERR UNKNOWN_CMD"]
    if word in MUTATING:
        snap = store.snapshot(state)
        ok, lines = handler(state, tokens)
        if ok:
            history.record(hist, word, snap)
        return lines
    ok, lines = handler(state, tokens)
    return lines


def main():
    state = store.init_state()
    hist = history.make_history()
    for raw in sys.stdin:
        lines = execute(state, hist, raw)
        if lines is None:
            break
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
