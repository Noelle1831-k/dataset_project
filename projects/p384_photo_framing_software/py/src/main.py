"""Command router and stdin -> stdout execution loop."""
import sys
import parser as P
import store as S
import mutations as M
import history as H
import query as Q
import analytics as A


def dispatch(st, tokens):
    """Run one tokenized command and return the lines to print."""
    name = tokens[0]
    if name == "CREATE":
        line, ok = M.cmd_create(st, tokens)
        return [line]
    if name == "FRAME":
        line, ok = M.cmd_frame(st, tokens)
        return [line]
    if name == "MOVE":
        line, ok = M.cmd_move(st, tokens)
        return [line]
    if name == "RESIZE":
        line, ok = M.cmd_resize(st, tokens)
        return [line]
    if name == "EFFECT":
        line, ok = M.cmd_effect(st, tokens)
        return [line]
    if name == "DELETE":
        line, ok = M.cmd_delete(st, tokens)
        return [line]
    if name == "UNDO":
        if not P.arity(tokens, 1):
            return ["ERR ARG"]
        line, ok = H.cmd_undo(st)
        return [line]
    if name == "LIST":
        lines, ok = Q.cmd_list(st, tokens)
        return lines
    if name == "STATS":
        if not P.arity(tokens, 1):
            return ["ERR ARG"]
        line, ok = A.cmd_stats(st)
        return [line]
    return ["ERR CMD"]


def run(stream):
    st = S.Store()
    for raw in stream:
        tokens = P.tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            if P.arity(tokens, 1):
                break
            print("ERR ARG")
            continue
        for line in dispatch(st, tokens):
            print(line)
    return 0


def main():
    rc = run(sys.stdin)
    return rc


if __name__ == "__main__":
    sys.exit(main())
