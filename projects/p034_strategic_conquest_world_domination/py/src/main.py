"""stdin-to-stdout dispatcher for the Strategic Conquest engine."""

import sys

from parser import tokenize, parse_int, arg_count, owner_exists, valid_limit, OWNERS
import store
import mutations
import history
import query
import ranking
import analytics


def emit_mutation(game, hist, command, tokens):
    history.history_push(hist, game)
    if command == "MARCH":
        if not arg_count(tokens, 4):
            history.history_undo(hist)
            return ["ERR ARG_COUNT"]
        source = parse_int(tokens[1])
        target = parse_int(tokens[2])
        sent = parse_int(tokens[3])
        if source is None or target is None or sent is None:
            history.history_undo(hist)
            return ["ERR ARG_TYPE"]
        error, payload = mutations.do_march(game, source, target, sent)
        if error is not None:
            history.history_undo(hist)
            return [error]
        return [mutations.march_text("OK MARCH", payload)]
    if command == "RECRUIT":
        if not arg_count(tokens, 3):
            history.history_undo(hist)
            return ["ERR ARG_COUNT"]
        territory_id = parse_int(tokens[1])
        amount = parse_int(tokens[2])
        if territory_id is None or amount is None:
            history.history_undo(hist)
            return ["ERR ARG_TYPE"]
        error, payload = mutations.do_recruit(game, territory_id, amount)
        if error is not None:
            history.history_undo(hist)
            return [error]
        return ["OK RECRUIT territory=" + str(payload["id"]) + " troops=" + str(payload["troops"]) +
                " gold=" + str(payload["gold"])]
    if command == "FORTIFY":
        if not arg_count(tokens, 3):
            history.history_undo(hist)
            return ["ERR ARG_COUNT"]
        territory_id = parse_int(tokens[1])
        points = parse_int(tokens[2])
        if territory_id is None or points is None:
            history.history_undo(hist)
            return ["ERR ARG_TYPE"]
        error, payload = mutations.do_fortify(game, territory_id, points)
        if error is not None:
            history.history_undo(hist)
            return [error]
        return ["OK FORTIFY territory=" + str(payload["id"]) + " defense=" + str(payload["defense"]) +
                " gold=" + str(payload["gold"])]
    return ["ERR UNKNOWN_REPORT"]


def report_command(game, tokens):
    if len(tokens) < 2:
        return ["ERR ARG_COUNT"]
    kind = tokens[1]
    if kind == "STATE":
        if len(tokens) > 3:
            return ["ERR ARG_COUNT"]
        owner = tokens[2] if len(tokens) == 3 else None
        if owner is not None and not owner_exists(owner):
            return ["ERR UNKNOWN_OWNER"]
        return query.report_state(game, owner)
    if kind == "EVAL":
        if len(tokens) > 3:
            return ["ERR ARG_COUNT"]
        owner = tokens[2] if len(tokens) == 3 else "P1"
        if not owner_exists(owner):
            return ["ERR UNKNOWN_OWNER"]
        return [analytics.evaluation_line(game, owner)]
    if kind == "STATS":
        return [analytics.global_stats(game)] if arg_count(tokens, 2) else ["ERR ARG_COUNT"]
    if kind in ("TERRITORY", "ADJACENT"):
        if not arg_count(tokens, 3):
            return ["ERR ARG_COUNT"]
        region_id = parse_int(tokens[2])
        if region_id is None:
            return ["ERR ARG_TYPE"]
        lines = query.report_territory(game, region_id) if kind == "TERRITORY" else query.report_adjacent(game, region_id)
        return lines if lines is not None else ["ERR UNKNOWN_TERRITORY"]
    if kind == "OWNER":
        if not arg_count(tokens, 3):
            return ["ERR ARG_COUNT"]
        if not owner_exists(tokens[2]):
            return ["ERR UNKNOWN_OWNER"]
        lines = query.report_owner(game, tokens[2])
        return lines if lines is not None else ["ERR UNKNOWN_OWNER"]
    if kind == "PATH":
        if not arg_count(tokens, 4):
            return ["ERR ARG_COUNT"]
        start = parse_int(tokens[2])
        end = parse_int(tokens[3])
        if start is None or end is None:
            return ["ERR ARG_TYPE"]
        line = query.report_path(game, start, end)
        return [line] if line is not None else ["ERR UNKNOWN_TERRITORY"]
    if kind == "RANK":
        if len(tokens) > 3:
            return ["ERR ARG_COUNT"]
        limit = 3 if len(tokens) == 2 else valid_limit(tokens[2], 1, 3)
        if limit is None:
            return ["ERR RANGE"]
        return ranking.ranking_lines(game, limit)
    return ["ERR UNKNOWN_REPORT"]


def process(tokens, game, hist):
    if not tokens:
        return [], game, False
    command = tokens[0]
    if command == "QUIT":
        if not arg_count(tokens, 1):
            return ["ERR ARG_COUNT"], game, False
        return ["OK QUIT"], game, True
    if command == "INIT":
        if not arg_count(tokens, 2):
            return ["ERR ARG_COUNT"], game, False
        scenario = parse_int(tokens[1])
        if scenario is None:
            return ["ERR ARG_TYPE"], game, False
        if scenario < 1 or scenario > 3:
            return ["ERR RANGE"], game, False
        fresh = store.new_game(scenario)
        history.history_clear(hist)
        return ["OK INIT scenario=" + str(scenario) + " turn=1 max_turns=20 territories=7"], fresh, False
    if game is None:
        return ["ERR NO_INIT"], game, False
    if command in ("MARCH", "RECRUIT", "FORTIFY"):
        return emit_mutation(game, hist, command, tokens), game, False
    if command == "STEP":
        if not arg_count(tokens, 1):
            return ["ERR ARG_COUNT"], game, False
        history.history_push(hist, game)
        error, gained, action_count, ai_lines = mutations.do_step(game)
        if error is not None:
            history.history_discard(hist)
            return [error], game, False
        lines = ["OK STEP turn=" + str(game["turn"]) + " income=" + str(gained) + " ai_actions=" + str(action_count)]
        return lines + ai_lines, game, False
    if command == "UNDO":
        if not arg_count(tokens, 1):
            return ["ERR ARG_COUNT"], game, False
        restored = history.history_undo(hist)
        if restored is None:
            return ["ERR HISTORY_EMPTY"], game, False
        return ["OK UNDO turn=" + str(restored["turn"]) + " gold=" + str(store.get_faction(restored, "P1")["gold"])], restored, False
    if command == "REPORT":
        return report_command(game, tokens), game, False
    return ["ERR UNKNOWN_COMMAND"], game, False


def run():
    game = None
    hist = history.new_history()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        lines, game, done = process(tokens, game, hist)
        for line in lines:
            print(line)
        if done:
            break


if __name__ == "__main__":
    run()
