import random
import sys

import analytics
import mutations
import parser
import query
import ranking
import store


def dispatch(st, tokens):
    command = tokens[0]
    if command == "QUIT":
        return None
    result = mutations.dispatch_mutation(st, tokens)
    if result is not None:
        return result
    if command == "LIST":
        return query.handle_list(st, tokens)
    if command == "RANK":
        return ranking.handle_rank(st, tokens)
    if command == "STATS":
        return analytics.handle_stats(st, tokens)
    return "ERR CMD"


def run_stream(st, lines, emit):
    for raw in lines:
        line = raw.rstrip("\n")
        if line.strip() == "":
            continue
        tokens = parser.tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        result = dispatch(st, tokens)
        if result:
            emit(result)


def main():
    st = store.Store()
    out = []
    run_stream(st, sys.stdin.read().splitlines(), out.append)
    if len(out) > 0:
        sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
