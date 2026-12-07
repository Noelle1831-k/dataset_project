"""stdin-to-stdout command router for the Quest Companion engine."""
import sys
from parser import (MAX_ID, MAX_TITLE, MAX_CATEGORY, MAX_DESC, command_of,
                    count_is, error_line, parse_int, read_lines, tokenize,
                    valid_text)
from store import new_state, reset_state, find_quest
from mutations import attach_objective, complete_objective, create_quest, mutation_result
from history import undo
from query import query_list, detail_lines
from ranking import rank_lines
from analytics import stats_line


def emit(lines):
    for line in lines:
        print(line)


def run_command(state, tokens):
    command = command_of(tokens)
    if command == "INIT":
        if not count_is(tokens, 1):
            return ["ERR SYNTAX"]
        reset_state(state)
        return ["OK INIT"]
    if command == "QUEST":
        if not count_is(tokens, 6):
            return ["ERR SYNTAX"]
        quest_id = parse_int(tokens[1], 1, MAX_ID)
        difficulty = parse_int(tokens[4], 1, 5)
        reward = parse_int(tokens[5], 0, 10000)
        if quest_id is None or difficulty is None or reward is None:
            return ["ERR ARG"]
        if not valid_text(tokens[2], MAX_TITLE) or not valid_text(tokens[3], MAX_CATEGORY):
            return ["ERR ARG"]
        code = create_quest(state, quest_id, tokens[2], tokens[3], difficulty, reward)
        if code is not None:
            return [error_line(code)]
        return ["OK QUEST %d" % quest_id]
    if command == "OBJ":
        if not count_is(tokens, 4):
            return ["ERR SYNTAX"]
        quest_id = parse_int(tokens[1], 1, MAX_ID)
        weight = parse_int(tokens[2], 1, 100)
        if quest_id is None or weight is None:
            return ["ERR ARG"]
        if not valid_text(tokens[3], MAX_DESC):
            return ["ERR ARG"]
        code = attach_objective(state, quest_id, weight, tokens[3])
        if code is not None:
            return [error_line(code)]
        quest = find_quest(state, quest_id)
        return ["OK OBJ %d %d" % (quest_id, len(quest["objectives"]))]
    if command == "DO":
        if not count_is(tokens, 3):
            return ["ERR SYNTAX"]
        quest_id = parse_int(tokens[1], 1, MAX_ID)
        index = parse_int(tokens[2], 1, 1000)
        if quest_id is None or index is None:
            return ["ERR ARG"]
        code = complete_objective(state, quest_id, index)
        if code is not None:
            return [error_line(code)]
        progress, status = mutation_result(state, quest_id)
        return ["OK DO %d %d %d %s" % (quest_id, index, progress, status)]
    if command == "UNDO":
        if not count_is(tokens, 1):
            return ["ERR SYNTAX"]
        entry = undo(state)
        if entry is None:
            return ["ERR EMPTY"]
        return ["OK UNDO %s %d" % (entry["kind"], entry["id"])]
    if command == "QUERY":
        return route_query(state, tokens)
    if command == "RANK":
        if not count_is(tokens, 2):
            return ["ERR SYNTAX"]
        limit = parse_int(tokens[1], 1, 500)
        if limit is None:
            return ["ERR ARG"]
        return rank_lines(state, limit)
    if command == "STATS":
        if not count_is(tokens, 1):
            return ["ERR SYNTAX"]
        return [stats_line(state)]
    return ["ERR SYNTAX"]


def route_query(state, tokens):
    if len(tokens) < 2:
        return ["ERR SYNTAX"]
    mode = tokens[1]
    if mode in ("ALL", "OPEN", "DONE"):
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        return query_list(state, mode)
    if mode == "CAT":
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        if not valid_text(tokens[2], MAX_CATEGORY):
            return ["ERR ARG"]
        return query_list(state, "CAT", tokens[2])
    if mode == "ID":
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        quest_id = parse_int(tokens[2], 1, MAX_ID)
        if quest_id is None:
            return ["ERR ARG"]
        lines = detail_lines(state, quest_id)
        if lines is None:
            return ["ERR NO_QUEST"]
        return lines
    return ["ERR MODE"]


def main():
    state = new_state()
    for line in read_lines(sys.stdin):
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            emit(["ERR SYNTAX"])
            continue
        emit(run_command(state, tokens))
    return 0


if __name__ == "__main__":
    sys.exit(main())
