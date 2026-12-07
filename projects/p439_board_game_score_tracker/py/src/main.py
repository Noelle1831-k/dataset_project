"""Stdin-to-stdout command dispatcher for the score tracker."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import parser
import query
import store


ERRORS = {
    "ARG": "ERR ARG",
    "UNKNOWN_COMMAND": "ERR UNKNOWN_COMMAND",
    "NOT_INITIALIZED": "ERR NOT_INITIALIZED",
    "UNKNOWN_PLAYER": "ERR UNKNOWN_PLAYER",
    "DUPLICATE_PLAYER": "ERR DUPLICATE_PLAYER",
    "NO_HISTORY": "ERR NO_HISTORY",
    "TOO_MANY_PLAYERS": "ERR TOO_MANY_PLAYERS",
}


def emit_error(code):
    """Print a stable protocol error without terminating the process."""
    print(ERRORS.get(code, "ERR ARG"))


def run(stream):
    """Consume protocol lines until QUIT or EOF."""
    state = store.State()
    for raw_line in stream:
        tokens = parser.tokenize(raw_line)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command == "QUIT":
            if len(tokens) != 1:
                emit_error("ARG")
                continue
            print("OK BYE")
            return
        if command == "INIT":
            if len(tokens) < 3:
                emit_error("ARG")
                continue
            code = mutations.init_game(state, tokens[1], tokens[2:])
            if code is not None:
                emit_error(code)
            else:
                print(f"OK INIT {state.game} players={len(state.players)}")
            continue
        if command == "SCORE":
            if len(tokens) != 3:
                emit_error("ARG")
                continue
            raw = parser.parse_int(tokens[2], -1000, 1000)
            if raw is None:
                emit_error("ARG")
                continue
            code = mutations.score_player(state, tokens[1], raw)
            if code is not None:
                emit_error(code)
                continue
            index = store.find_player(state, tokens[1])
            player = state.players[index]
            print(
                f"OK SCORE {player.name} raw={raw} applied={player.last} "
                f"total={player.total} turn={state.turn}"
            )
        elif command == "RULE":
            if len(tokens) == 2 and tokens[1].upper() == "OFF":
                code = mutations.clear_rule(state)
                if code is not None:
                    emit_error(code)
                else:
                    print("OK RULE OFF threshold=0 bonus=0")
                continue
            if len(tokens) != 3:
                emit_error("ARG")
                continue
            threshold = parser.parse_int(tokens[1], -500, 500)
            bonus = parser.parse_int(tokens[2], -500, 500)
            if threshold is None or bonus is None:
                emit_error("ARG")
                continue
            code = mutations.set_rule(state, threshold, bonus)
            if code is not None:
                emit_error(code)
            else:
                print(f"OK RULE ON threshold={threshold} bonus={bonus}")
        elif command == "UNDO":
            if len(tokens) < 1 or len(tokens) > 2:
                emit_error("ARG")
                continue
            count = 1
            if len(tokens) == 2:
                parsed = parser.parse_int(tokens[1], 1, 100)
                if parsed is None:
                    emit_error("ARG")
                    continue
                count = parsed
            if not state.history:
                emit_error("NO_HISTORY")
                continue
            done = history.undo_actions(state, count)
            print(f"OK UNDO {done} turn={state.turn}")
        elif command == "RANK":
            if not state.initialized:
                emit_error("NOT_INITIALIZED")
                continue
            if len(tokens) > 2:
                emit_error("ARG")
                continue
            limit = len(state.players)
            if len(tokens) == 2:
                parsed = parser.parse_int(tokens[1], 1, 8)
                if parsed is None:
                    emit_error("ARG")
                    continue
                limit = parsed
            for line in query.leaderboard_lines(state, limit):
                print(line)
        elif command == "QUERY":
            if not state.initialized:
                emit_error("NOT_INITIALIZED")
                continue
            if len(tokens) != 2:
                emit_error("ARG")
                continue
            report = query.query_player(state, tokens[1])
            if report is None:
                emit_error("UNKNOWN_PLAYER")
            else:
                print(report)
        elif command == "STATS":
            if not state.initialized:
                emit_error("NOT_INITIALIZED")
            elif len(tokens) != 1:
                emit_error("ARG")
            else:
                print(analytics.stats_line(state))
        else:
            emit_error("UNKNOWN_COMMAND")


if __name__ == "__main__":
    run(sys.stdin)
