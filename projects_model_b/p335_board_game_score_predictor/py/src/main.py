"""Command router and stdin-to-stdout engine loop."""

import sys

from journal import Journal, replay_depth
from lexer import checked_identifier, checked_number, command_shape, is_game_code, is_strategy, tokenize
from metrics import format_inspect, format_rollback, format_stats
from ops import op_predict, op_record, op_register
from registry import Registry
from search import build_leaderboard, range_scores


def dispatch(tokens, registry, journal):
    """Return (output_lines, should_stop) for one non-blank command."""
    if not command_shape(tokens):
        return ["ERR SYNTAX"], False
    name = tokens[0]
    if name in ("EXIT", "QUIT"):
        return [], True
    if name == "REGISTER":
        player_id, game_code = tokens[1], tokens[2]
        if checked_identifier(player_id) is None or not is_game_code(game_code):
            return ["ERR ARG"], False
        skill, error = checked_number(tokens[3], 0, 10000)
        if error is not None:
            return ["ERR " + error], False
        if not is_strategy(tokens[4]):
            return ["ERR ARG"], False
        return [op_register(registry, journal, player_id, game_code,
                            skill, tokens[4])], False
    if name == "RECORD":
        player_id = tokens[1]
        if checked_identifier(player_id) is None:
            return ["ERR ARG"], False
        score, error = checked_number(tokens[2], 0, 1000)
        if error is not None:
            return ["ERR " + error], False
        table, error = checked_number(tokens[3], 2, 8)
        if error is not None:
            return ["ERR " + error], False
        return [op_record(registry, journal, player_id, score, table)], False
    if name == "PREDICT":
        player_id = tokens[1]
        if checked_identifier(player_id) is None:
            return ["ERR ARG"], False
        table, error = checked_number(tokens[2], 2, 8)
        if error is not None:
            return ["ERR " + error], False
        return [op_predict(registry, player_id, table)], False
    if name == "LEADERBOARD":
        game_code = tokens[1]
        if not is_game_code(game_code):
            return ["ERR ARG"], False
        limit = 5
        if len(tokens) == 3:
            limit, error = checked_number(tokens[2], 1, 10)
            if error is not None:
                return ["ERR " + error], False
        return build_leaderboard(registry, game_code, limit), False
    if name == "INSPECT":
        player_id = tokens[1]
        player = registry.find(player_id) if checked_identifier(player_id) else None
        if player is None:
            return ["ERR NOTFOUND"], False
        return [format_inspect(player)], False
    if name == "ROLLBACK":
        steps, error = checked_number(tokens[1], 1, 1000)
        if error is not None:
            return ["ERR " + error], False
        if not replay_depth(journal, steps):
            return ["ERR EMPTY"], False
        remaining = journal.rollback(registry, steps)
        if remaining is None:
            return ["ERR EMPTY"], False
        return [format_rollback(steps, remaining)], False
    if name == "STATS":
        game_code = tokens[1]
        if not is_game_code(game_code):
            return ["ERR ARG"], False
        players = registry.players_for_game(game_code)
        values = range_scores(registry, game_code, 0, 1000)
        return [format_stats(game_code, len(players), values)], False
    return ["ERR SYNTAX"], False


def run(stdin):
    """Consume protocol lines, printing each response immediately."""
    registry = Registry()
    journal = Journal()
    for raw in stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        try:
            lines, stop = dispatch(tokens, registry, journal)
        except Exception:
            lines, stop = ["ERR SYNTAX"], False
        for line in lines:
            print(line)
        if stop:
            break
    return 0


def main():
    """CLI entry point."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
