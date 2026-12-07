"""Standard-input command router for the medical exercise assistant."""

import sys

if __package__ in (None, ""):
    sys.path.insert(0, __file__.rsplit("/", 1)[0])
    from parser import parse_exercise, parse_int, tokenize, valid_condition, valid_word
    from store import Store
    import mutations
    import history
    import query
    import ranking
    import analytics
else:
    from .parser import parse_exercise, parse_int, tokenize, valid_condition, valid_word
    from .store import Store
    from . import mutations
    from . import history
    from . import query
    from . import ranking
    from . import analytics


def route(store, tokens):
    """Dispatch one tokenized command and return its printable lines."""
    command = tokens[0]
    if command == "ADD":
        record = parse_exercise(tokens)
        if record is None:
            return ["ERR INVALID"]
        return [mutations.add_exercise(store, record)]
    if command == "UPDATE":
        if len(tokens) != 5:
            return ["ERR INVALID"]
        exercise_id = parse_int(tokens[1], 1, 1000000)
        difficulty = parse_int(tokens[2], 1, 5)
        reps = parse_int(tokens[3], 1, 500)
        minutes = parse_int(tokens[4], 1, 120)
        if None in (exercise_id, difficulty, reps, minutes):
            return ["ERR INVALID"]
        return [mutations.update_exercise(store, exercise_id, difficulty, reps, minutes)]
    if command == "DELETE":
        if len(tokens) != 2:
            return ["ERR INVALID"]
        exercise_id = parse_int(tokens[1], 1, 1000000)
        if exercise_id is None:
            return ["ERR INVALID"]
        return [mutations.delete_exercise(store, exercise_id)]
    if command == "PRESCRIBE":
        if len(tokens) != 4 or not valid_word(tokens[1]):
            return ["ERR INVALID"]
        exercise_id = parse_int(tokens[2], 1, 1000000)
        weekly = parse_int(tokens[3], 1, 21)
        if exercise_id is None or weekly is None:
            return ["ERR INVALID"]
        return [mutations.prescribe(store, tokens[1], exercise_id, weekly)]
    if command == "LOG":
        if len(tokens) != 5 or not valid_word(tokens[1]):
            return ["ERR INVALID"]
        exercise_id = parse_int(tokens[2], 1, 1000000)
        reps = parse_int(tokens[3], 0, 1000)
        minutes = parse_int(tokens[4], 0, 600)
        if exercise_id is None or reps is None or minutes is None:
            return ["ERR INVALID"]
        return [mutations.log_session(store, tokens[1], exercise_id, reps, minutes)]
    if command == "LIST":
        if len(tokens) == 1:
            return query.list_exercises(store)
        if len(tokens) == 2 and valid_condition(tokens[1]):
            return query.list_exercises(store, tokens[1])
        return ["ERR INVALID"]
    if command == "RANK":
        if len(tokens) != 2 or not valid_word(tokens[1]):
            return ["ERR INVALID"]
        error, lines = ranking.rank_patient(store, tokens[1])
        return lines if error is None else [error]
    if command == "STATS":
        if len(tokens) != 1:
            return ["ERR INVALID"]
        return [analytics.stats_line(store)]
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR INVALID"]
        action = history.undo(store)
        return ["ERR NO_HISTORY"] if action is None else ["OK UNDO " + action]
    return ["ERR INVALID"]


def execute(text):
    """Process a whole stdin document and collect response lines."""
    store = Store()
    output = []
    for raw_line in text.splitlines():
        tokens = tokenize(raw_line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        output.extend(route(store, tokens))
    return output


def main():
    """Entry point reading all commands from standard input."""
    document = sys.stdin.read()
    lines = execute(document)
    if len(lines) > 0:
        print("\n".join(lines))


if __name__ == "__main__":
    main()
