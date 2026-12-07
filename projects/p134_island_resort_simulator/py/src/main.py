import sys
from parser import tokenize, parse_int, command_of, arity
from store import reset_state
import history
import mutations
import query
import ranking


def cmd_init(state, tokens):
    if not arity(tokens, 2):
        print("ERR SYNTAX")
        return state
    capital = parse_int(tokens[1], 0, 1000000000)
    if capital is None:
        print("ERR ARG")
        return state
    history.reset_history()
    print(f"OK INIT {capital}")
    return reset_state(capital)


def dispatch(state, tokens):
    cmd = command_of(tokens[0])
    if cmd is None:
        print("ERR CMD")
        return state
    if cmd == "INIT":
        return cmd_init(state, tokens)
    if not state.initialized:
        print("ERR NOINIT")
        return state
    if cmd == "BUILD":
        mutations.cmd_build(state, tokens)
    elif cmd == "GUEST":
        mutations.cmd_guest(state, tokens)
    elif cmd == "STEP":
        mutations.cmd_step(state, tokens)
    elif cmd == "UNDO":
        history.cmd_undo(state, tokens)
    elif cmd == "REPORT":
        query.cmd_report(state, tokens)
    elif cmd == "RANK":
        ranking.cmd_rank(state, tokens)
    return state


def main():
    state = reset_state(0)
    state.initialized = False
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        try:
            state = dispatch(state, tokens)
        except Exception:
            print("ERR ARG")


if __name__ == "__main__":
    main()
