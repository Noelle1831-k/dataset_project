"""Stdin-to-stdout command router for the quest difficulty analyzer."""

import sys

from parser import (ERR_ARGS, ERR_GRADE, ERR_ID, ERR_K, ERR_NUM,
                    ERR_RANGE, ERR_UNKNOWN, in_param_range, parse_int,
                    parse_params, positive_k, valid_grade, valid_id)
from store import Roster, quest_grade, quest_score
from history import UndoStack
from mutations import add_quest, delete_quest, update_quest
from query import rate_quest
from ranking import top_lines
from analytics import stats_line


def run_command(line, roster, undo):
    tokens = line.split()
    if not tokens:
        return []
    command = tokens[0]
    if command == "ADD":
        if len(tokens) != 5:
            return [ERR_ARGS]
        if not valid_id(tokens[1]):
            return [ERR_ID]
        params = parse_params(tokens[2:5])
        if params is None:
            return [ERR_NUM]
        if not in_param_range(*params):
            return [ERR_RANGE]
        code, quest = add_quest(roster, undo, tokens[1], *params)
        if code != "OK":
            return [code]
        score = quest_score(quest)
        return ["OK ADD %s %d %s" % (quest.qid, score, quest_grade(score))]
    if command == "UPDATE":
        if len(tokens) != 5:
            return [ERR_ARGS]
        if not valid_id(tokens[1]):
            return [ERR_ID]
        params = parse_params(tokens[2:5])
        if params is None:
            return [ERR_NUM]
        if not in_param_range(*params):
            return [ERR_RANGE]
        code, quest = update_quest(roster, undo, tokens[1], *params)
        if code != "OK":
            return [code]
        score = quest_score(quest)
        return ["OK UPDATE %s %d %s" % (quest.qid, score, quest_grade(score))]
    if command == "DEL":
        if len(tokens) != 2:
            return [ERR_ARGS]
        if not valid_id(tokens[1]):
            return [ERR_ID]
        code, quest = delete_quest(roster, undo, tokens[1])
        if code != "OK":
            return [code]
        return ["OK DEL %s" % quest.qid]
    if command == "UNDO":
        if len(tokens) != 1:
            return [ERR_ARGS]
        reverted = undo.revert(roster)
        if reverted is None:
            return ["EMPTY_HISTORY"]
        return ["OK UNDO %s %s" % reverted]
    if command == "RATE":
        if len(tokens) != 2:
            return [ERR_ARGS]
        if not valid_id(tokens[1]):
            return [ERR_ID]
        return [rate_quest(roster, tokens[1])]
    if command == "TOP":
        if len(tokens) not in (2, 3):
            return [ERR_ARGS]
        width = positive_k(tokens[1])
        if width is None:
            return [ERR_K]
        grade = "ALL"
        if len(tokens) == 3:
            if not valid_grade(tokens[2]):
                return [ERR_GRADE]
            grade = tokens[2]
        return top_lines(roster, width, grade)
    if command == "STATS":
        if len(tokens) != 1:
            return [ERR_ARGS]
        return [stats_line(roster)]
    return [ERR_UNKNOWN]


def main():
    roster = Roster()
    undo = UndoStack()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = line.split()
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            print(ERR_ARGS)
            continue
        for output in run_command(line, roster, undo):
            print(output)


if __name__ == "__main__":
    main()
