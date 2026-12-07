"""Command router and stdin -> stdout execution loop for the error logger."""

import sys

from parser import split_tokens
from store import Store
from history import History, cmd_undo, cmd_history, cmd_depth
from mutations import mut_add, mut_update, mut_tag, mut_untag
from mutations import mut_resolve, mut_reopen, mut_del
from query import cmd_get, cmd_query
from ranking import cmd_rank
from analytics import cmd_stats

MUTATORS = {
    "ADD": mut_add,
    "UPDATE": mut_update,
    "TAG": mut_tag,
    "UNTAG": mut_untag,
    "RESOLVE": mut_resolve,
    "REOPEN": mut_reopen,
    "DEL": mut_del,
}

READERS = {
    "GET": cmd_get,
    "QUERY": cmd_query,
    "RANK": cmd_rank,
    "STATS": cmd_stats,
}


def dispatch(store, hist, tokens):
    verb = tokens[0]
    if verb == "QUIT":
        return None
    handler = MUTATORS.get(verb)
    if handler is not None:
        err, res = handler(store, tokens)
        if err != "":
            return ["ERR " + err]
        hist.push(res["action"], res["id"], res["inverse"])
        return [res["reply"]]
    reader = READERS.get(verb)
    if reader is not None:
        return reader(store, tokens)
    if verb == "UNDO":
        return cmd_undo(store, hist, tokens)
    if verb == "HISTORY":
        return cmd_history(store, hist, tokens)
    if verb == "DEPTH":
        return cmd_depth(hist)
    return ["ERR CMD"]


def run_stream(text):
    store = Store()
    hist = History()
    out = []
    for raw in text.splitlines():
        if raw.strip() == "":
            continue
        tokens = split_tokens(raw)
        if len(tokens) == 0:
            continue
        result = dispatch(store, hist, tokens)
        if result is None:
            break
        for line in result:
            out.append(line)
    return out


def main():
    text = sys.stdin.read()
    for line in run_stream(text):
        print(line)


if __name__ == "__main__":
    main()
