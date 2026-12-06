import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def emit_error(code):
    print("ERR %s" % code)


def handle_ex(state, tokens):
    if len(tokens) < 2:
        return "SYNTAX", []
    action = tokens[1]
    if action == "ADD":
        values, err = parser.parse_exercise(tokens[2:])
        if err is not None:
            return err, []
        err = mutations.add_exercise(state, values)
        return err, ([] if err else ["OK EX ADD " + values["id"]])
    if action == "UPD":
        if len(tokens) != 6 or not parser.valid_id(tokens[2]):
            return "SYNTAX", []
        nums = [parser.parse_int(value) for value in tokens[3:6]]
        if any(value is None for value in nums):
            return "BAD_RANGE", []
        minutes, intensity, calories = nums
        if not (1 <= minutes <= 240 and 1 <= intensity <= 5 and 0 <= calories <= 5000):
            return "BAD_RANGE", []
        err = mutations.update_exercise(state, tokens[2], minutes, intensity, calories)
        return err, ([] if err else ["OK EX UPD " + tokens[2]])
    if action == "DEL":
        if len(tokens) != 3 or not parser.valid_id(tokens[2]):
            return "SYNTAX", []
        err = mutations.delete_exercise(state, tokens[2])
        return err, ([] if err else ["OK EX DEL " + tokens[2]])
    if action == "LIST":
        if len(tokens) > 3:
            return "SYNTAX", []
        if len(tokens) == 3 and tokens[2] not in parser.CATEGORIES:
            return "BAD_CATEGORY", []
        return None, query.exercise_lines(state, tokens[2] if len(tokens) == 3 else None)
    return "SYNTAX", []


def handle_user(state, tokens):
    if len(tokens) < 2:
        return "SYNTAX", []
    if tokens[1] == "SET":
        values, err = parser.parse_profile(tokens[2:])
        if err is not None:
            return err, []
        err = mutations.set_profile(state, values)
        return err, ([] if err else ["OK USER SET " + values["id"]])
    if tokens[1] == "SHOW":
        if len(tokens) != 3 or not parser.valid_id(tokens[2]):
            return "SYNTAX", []
        user = store.get_user(state, tokens[2])
        if user is None:
            return "USER_NOT_FOUND", []
        return None, [query.profile_line(user)]
    return "SYNTAX", []


def handle_gen(state, tokens):
    if len(tokens) != 3 or not parser.valid_id(tokens[1]) or not parser.valid_id(tokens[2]):
        return "SYNTAX", []
    err, plan = mutations.generate_plan(state, tokens[1], tokens[2])
    if err is not None:
        return err, []
    return None, query.plan_lines(plan)


def handle_log(state, tokens):
    if len(tokens) != 4 or not parser.valid_id(tokens[1]) or not parser.valid_id(tokens[2]):
        return "SYNTAX", []
    minutes = parser.parse_int(tokens[3])
    if minutes is None or not (1 <= minutes <= 600):
        return "BAD_RANGE", []
    err, data = mutations.log_plan(state, tokens[1], tokens[2], minutes)
    if err is not None:
        return err, []
    return None, ["LOG %s %d %d" % (tokens[2], minutes, data["earned"])]


def handle_top(state, tokens):
    if len(tokens) < 2 or len(tokens) > 3:
        return "SYNTAX", []
    count = parser.parse_int(tokens[1])
    if count is None or not (1 <= count <= 50):
        return "BAD_RANGE", []
    category = None
    if len(tokens) == 3:
        if tokens[2] not in parser.CATEGORIES:
            return "BAD_CATEGORY", []
        category = tokens[2]
    return None, analytics.top_lines(ranking.top_exercises(state, count, category))


def handle_stats(state, tokens):
    if len(tokens) == 1:
        return None, [analytics.global_stats(state)]
    if len(tokens) == 2 and parser.valid_id(tokens[1]):
        line = analytics.user_stats(state, tokens[1])
        return ("USER_NOT_FOUND", []) if line is None else (None, [line])
    return "SYNTAX", []


def dispatch(state, tokens):
    command = tokens[0]
    if command == "EX":
        return handle_ex(state, tokens)
    if command == "USER":
        return handle_user(state, tokens)
    if command == "GEN":
        return handle_gen(state, tokens)
    if command == "LOG":
        return handle_log(state, tokens)
    if command == "TOP":
        return handle_top(state, tokens)
    if command == "STATS":
        return handle_stats(state, tokens)
    if command == "UNDO":
        if len(tokens) != 1:
            return "SYNTAX", []
        kind, target = history.undo(state)
        if kind is None:
            return target, []
        return None, ["OK UNDO %s %s" % (kind, target)]
    return "SYNTAX", []


def main():
    state = store.make_store()
    while True:
        line = sys.stdin.readline()
        if not line:
            break
        tokens = parser.split_line(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        err, lines = dispatch(state, tokens)
        if err is not None:
            emit_error(err)
        else:
            for line in lines:
                print(line)


if __name__ == "__main__":
    main()
