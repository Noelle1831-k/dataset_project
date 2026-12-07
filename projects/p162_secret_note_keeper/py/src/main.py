"""Protocol entry point: read stdin lines, dispatch commands, print replies."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store

EXIT_WORDS = ("QUIT", "EOF")


def normalize(result):
    """Command handlers return either one line or a list of lines."""
    if isinstance(result, list):
        return result
    return [result]


def dispatch(vault, line):
    tokens = parser.split_tokens(line)
    if tokens is None:
        return ["ERR ARG"]
    if len(tokens) == 0:
        return []
    head = tokens[0].upper()
    if head == "BOOK":
        return normalize(mutations.op_book(vault, tokens))
    if head == "ADD":
        return normalize(mutations.op_add(vault, tokens))
    if head == "EDIT":
        return normalize(mutations.op_edit(vault, tokens))
    if head == "DEL":
        return normalize(mutations.op_del(vault, tokens))
    if head == "FIND":
        return query.op_find(vault, tokens)
    if head == "RANK":
        return ranking.op_rank(vault, tokens)
    if head == "STATS":
        return analytics.op_stats(vault, tokens)
    if head == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG"]
        return [history.undo_last(vault)]
    return ["ERR CMD"]


def run(lines):
    vault = store.Vault()
    out = []
    for raw in lines:
        stripped = raw.strip()
        if len(stripped) == 0:
            continue
        tokens = parser.split_tokens(stripped)
        if tokens is not None and len(tokens) > 0:
            if tokens[0].upper() in EXIT_WORDS:
                break
        out.extend(dispatch(vault, stripped))
    return out


def main():
    text = sys.stdin.read()
    lines = text.split("\n")
    for line in run(lines):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
