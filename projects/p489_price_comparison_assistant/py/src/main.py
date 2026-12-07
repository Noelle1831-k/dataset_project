"""Command dispatcher and stdin->stdout execution loop."""

import sys

from analytics import report, savings
from history import History
from mutations import create_offer, delete_offer, replace_fields, set_field
from parser import is_ident, parse_int, parse_range, tokenize
from query import collect, parse_filters
from ranking import cheapest, listing_lines, rank_lines, top_k
from store import Store


class Engine:
    """Wires the store, undo log and command handlers together."""

    def __init__(self):
        self.store = Store()
        self.history = History()

    def apply(self, record):
        """Record a successful transition for later rollback."""
        if record is not None:
            self.history.record(record)

    def cmd_add(self, args):
        rec, err = create_offer(self.store, args)
        if err is not None:
            return "ERR " + err
        self.apply(rec)
        return "OK ADD " + args[0]

    def cmd_offer(self, args):
        rec, err = set_field(self.store, args)
        if err is not None:
            return "ERR " + err
        self.apply(rec)
        return "OK OFFER " + args[0]

    def cmd_update(self, args):
        rec, err = replace_fields(self.store, args)
        if err is not None:
            return "ERR " + err
        self.apply(rec)
        return "OK UPDATE " + args[0]

    def cmd_delete(self, args):
        rec, err = delete_offer(self.store, args)
        if err is not None:
            return "ERR " + err
        self.apply(rec)
        return "OK DELETE " + args[0]

    def cmd_query(self, args):
        criteria = parse_filters(args)
        if criteria is None:
            return "ERR BAD_ARG"
        rows = collect(self.store, criteria)
        lines = listing_lines(rows)
        lines.append("COUNT %d" % len(rows))
        return "\n".join(lines)

    def cmd_top(self, args):
        if len(args) != 2:
            return "ERR BAD_ARG"
        product = args[0]
        if not is_ident(product):
            return "ERR BAD_ARG"
        k = parse_range(args[1], 1, 100)
        if k is None:
            return "ERR BAD_ARG"
        rows = self.store.buyable_by_product(product)
        picked = top_k(rows, k)
        lines = rank_lines(picked)
        lines.append("COUNT %d" % len(picked))
        return "\n".join(lines)

    def cmd_stats(self, args):
        if len(args) != 1 or not is_ident(args[0]):
            return "ERR BAD_ARG"
        product = args[0]
        all_rows = self.store.by_product(product)
        buyable = self.store.buyable_by_product(product)
        return "\n".join(report(product, all_rows, buyable))

    def cmd_undo(self, args):
        if len(args) == 0:
            count = 1
        elif len(args) == 1:
            count = parse_range(args[0], 1, 1000)
            if count is None:
                return "ERR BAD_ARG"
        else:
            return "ERR BAD_ARG"
        applied = self.history.undo(self.store, count)
        return "UNDONE %d\nSIZE %d" % (applied, self.store.size())

    def dispatch(self, line):
        """Route one raw input line to its handler."""
        tokens = tokenize(line)
        if len(tokens) == 0:
            return None
        verb = tokens[0].upper()
        args = tokens[1:]
        if verb == "QUIT":
            return "QUIT"
        if verb == "ADD":
            return self.cmd_add(args)
        if verb == "OFFER":
            return self.cmd_offer(args)
        if verb == "UPDATE":
            return self.cmd_update(args)
        if verb == "DELETE":
            return self.cmd_delete(args)
        if verb == "QUERY":
            return self.cmd_query(args)
        if verb == "TOP":
            return self.cmd_top(args)
        if verb == "STATS":
            return self.cmd_stats(args)
        if verb == "UNDO":
            return self.cmd_undo(args)
        if verb == "SAVINGS":
            if len(args) != 2:
                return "ERR BAD_ARG"
            ref = parse_int(args[0])
            best = parse_int(args[1])
            if ref is None or best is None or ref < 0 or best < 0:
                return "ERR BAD_ARG"
            return "SAVINGS %d" % savings(ref, best)
        if verb == "SIZE":
            if len(args) != 0:
                return "ERR BAD_ARG"
            return "SIZE %d" % self.store.size()
        if verb == "DEPTH":
            if len(args) != 0:
                return "ERR BAD_ARG"
            return "DEPTH %d" % self.history.depth()
        return "ERR BAD_CMD"


def run(stream):
    """Read lines until EOF or QUIT and flush each response."""
    engine = Engine()
    out = []
    for raw in stream:
        result = engine.dispatch(raw)
        if result is None:
            continue
        if result == "QUIT":
            break
        out.append(result)
    if len(out) > 0:
        sys.stdout.write("\n".join(out) + "\n")
    sys.stdout.flush()


def main():
    run(sys.stdin)


if __name__ == "__main__":
    main()
