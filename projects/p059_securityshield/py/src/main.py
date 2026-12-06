"""SecurityShield command dispatcher and stdin -> stdout engine loop."""

import sys

import analytics
import history
import mutations
import query
import ranking
import store
from parser import arg_count, is_class, is_ident, parse_int, tokenize


def cmd_scan(state, toks):
    if not arg_count(toks, 1):
        return ["ERR ARGS"]
    dev_id = toks[0]
    if not is_ident(dev_id):
        return ["ERR ARGS"]
    dev = store.find_device(state, dev_id)
    if dev is None:
        return ["ERR NO_DEVICE"]
    score = ranking.score_device(state, dev)
    opens = store.open_count(state, dev_id)
    patched = store.patched_count(state, dev_id)
    blocked = store.verdict_count(state, dev_id, "BLOCK")
    return [
        "SCAN "
        + dev_id
        + " "
        + str(score)
        + " "
        + str(opens)
        + " "
        + str(patched)
        + " "
        + str(blocked)
    ]


def cmd_rank(state, toks):
    if not arg_count(toks, 1):
        return ["ERR ARGS"]
    k = parse_int(toks[0], 0, 1000)
    if k is None:
        return ["ERR RANGE"]
    pairs = ranking.rank_devices(state, k)
    lines = ["RANK " + str(len(pairs))]
    for pair in pairs:
        lines.append(pair[0] + " " + str(pair[1]))
    return lines


def cmd_list(state, toks):
    if not arg_count(toks, 1):
        return ["ERR ARGS"]
    cls = toks[0]
    if cls != "ALL" and not is_class(cls):
        return ["ERR CLASS"]
    return query.render_list(state, cls)


def cmd_open(state, toks):
    if not arg_count(toks, 1):
        return ["ERR ARGS"]
    dev_id = toks[0]
    if not is_ident(dev_id):
        return ["ERR ARGS"]
    if store.find_device(state, dev_id) is None:
        return ["ERR NO_DEVICE"]
    return query.render_open(state, dev_id)


def cmd_undo(state, toks):
    if not arg_count(toks, 0):
        return ["ERR ARGS"]
    kind = history.undo(state)
    if kind is None:
        return ["ERR EMPTY_UNDO"]
    return ["OK UNDO " + kind]


def dispatch(state, tokens):
    """Route one tokenized line to its handler, returning output lines."""
    if not tokens:
        return []
    head = tokens[0]
    rest = tokens[1:]
    if head == "DEV":
        return mutations.cmd_dev(state, rest)
    if head == "VULN":
        return mutations.cmd_vuln(state, rest)
    if head == "PATCH":
        return mutations.cmd_patch(state, rest)
    if head == "ACCESS":
        return mutations.cmd_access(state, rest)
    if head == "SCAN":
        return cmd_scan(state, rest)
    if head == "RANK":
        return cmd_rank(state, rest)
    if head == "LIST":
        return cmd_list(state, rest)
    if head == "OPEN":
        return cmd_open(state, rest)
    if head == "STATS":
        if not arg_count(rest, 0):
            return ["ERR ARGS"]
        return analytics.render_stats(state)
    if head == "UNDO":
        return cmd_undo(state, rest)
    return ["ERR CMD"]


def run(lines):
    state = store.new_state()
    out = []
    for raw in lines:
        text = raw.strip()
        if not text:
            continue
        tokens = tokenize(text)
        if tokens[0] == "QUIT":
            break
        out.extend(dispatch(state, tokens))
    return out


def main():
    state = store.new_state()
    for raw in sys.stdin:
        text = raw.strip()
        if not text:
            continue
        tokens = tokenize(text)
        if tokens[0] == "QUIT":
            break
        for line in dispatch(state, tokens):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
