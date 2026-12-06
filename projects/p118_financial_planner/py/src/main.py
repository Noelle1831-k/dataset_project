"""stdin/stdout dispatcher for the financial planner."""
import sys
import analytics
import history
import mutations
import parser
import query
import store


def dispatch(state, undo_stack, tokens):
    command = tokens[0]
    args = tokens[1:]
    if command == "ADD":
        return mutations.add(state, undo_stack, args)
    if command == "UPDATE":
        return mutations.update(state, undo_stack, args)
    if command == "DEL":
        return mutations.delete(state, undo_stack, args)
    if command == "BUDGET":
        return mutations.budget(state, undo_stack, args)
    if command == "UNDO":
        if len(args) != 0:
            return "ERR SYNTAX"
        left = undo_stack.undo(state)
        if left is None:
            return "ERR NO_UNDO"
        return "OK UNDO %d" % left
    if command == "QUERY":
        return query.query(state, args)
    if command == "REPORT":
        if len(args) != 0:
            return "ERR SYNTAX"
        return analytics.report(state)
    return "ERR CMD"


def run():
    state = store.Store()
    undo_stack = history.History()
    for raw in sys.stdin:
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        answer = dispatch(state, undo_stack, tokens)
        if answer is not None:
            print(answer)
    return 0


if __name__ == "__main__":
    sys.exit(run())
