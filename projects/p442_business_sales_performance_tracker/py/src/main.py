"""Command router and stdin-to-stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(ledger, tokens):
    """Route one non-empty token line to its handler."""
    cmd = tokens[0]
    if cmd == "ADD":
        return mutations.do_add(ledger, tokens)
    if cmd == "UPDATE":
        return mutations.do_update(ledger, tokens)
    if cmd == "DEL":
        return mutations.do_del(ledger, tokens)
    if cmd == "GOAL":
        return mutations.do_goal(ledger, tokens)
    if cmd == "QUERY":
        return query.run_query(ledger, tokens)
    if cmd == "RANK":
        return ranking.run_rank(ledger, tokens)
    if cmd == "STATS":
        return analytics.run_stats(ledger, tokens)
    if cmd == "HISTORY":
        return run_history(ledger, tokens)
    if cmd == "UNDO":
        return run_undo(ledger, tokens)
    return "ERR UNKNOWN"


def run_history(ledger, tokens):
    """HISTORY <n> prints newest-first pending undo entries."""
    if parser.arity(tokens) != 1:
        return "ERR SYNTAX"
    code, limit = parser.check_amount(tokens[1], 50)
    if code != "OK":
        return code
    if limit < 1:
        return "ERR RANGE"
    rows = history.recent(ledger, limit)
    if len(rows) == 0:
        return "NONE"
    lines = []
    for seq, kind, key in rows:
        lines.append("H %d %s %s" % (seq, kind, key))
    return "\n".join(lines)


def run_undo(ledger, tokens):
    """UNDO reverts the most recently recorded mutation."""
    if parser.arity(tokens) != 0:
        return "ERR SYNTAX"
    reverted = history.undo_last(ledger)
    if reverted is None:
        return "ERR EMPTY"
    kind, key = reverted
    return "UNDO %s %s" % (kind, key)


def execute(text, ledger):
    """Run a full input document and return the printable transcript."""
    lines = []
    for raw in text.splitlines():
        tokens = parser.split_tokens(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        lines.append(dispatch(ledger, tokens))
    return "\n".join(lines)


def main():
    """Read stdin, execute, and print one line per handled command."""
    data = sys.stdin.read()
    ledger = store.create_store()
    out = execute(data, ledger)
    if len(out) > 0:
        print(out)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
