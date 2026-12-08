"""Table-driven command router and stdin -> stdout protocol loop."""
import sys
from lexer import split_line, command_of, arity_ok, decode_args, parse_int, in_bounds
from ops import OperationEngine
from search import select_window, top_ranked
from metrics import summarize, render_rows
from domain import ST_RANGE, ST_BAD_ARG, ST_EMPTY


class Cli:
    """Dispatch tokens to the operation engine and format responses."""

    def __init__(self):
        self.engine = OperationEngine()

    def handle(self, tokens):
        """Return (lines, stop) for one tokenized command."""
        word = command_of(tokens)
        if word in ("EXIT", "QUIT"):
            return ([], True)
        handler = self.table().get(word)
        if handler is None:
            return ([ST_BAD_ARG], False)
        result = handler(tokens)
        if isinstance(result, str):
            return ([result], False)
        return (result, False)

    def table(self):
        """Command word -> bound method map."""
        return {
            "INIT": self.cmd_init,
            "ADD": self.cmd_add,
            "LINK": self.cmd_link,
            "UNDO": self.cmd_undo,
            "FILTER": self.cmd_filter,
            "RANK": self.cmd_rank,
            "STATS": self.cmd_stats,
            "INSPECT": self.cmd_inspect,
        }

    def cmd_init(self, tokens):
        """INIT <cap>"""
        if not arity_ok(tokens, 2):
            return [ST_BAD_ARG]
        cap = parse_int(tokens[1])
        if not in_bounds(cap, "cap"):
            return [ST_RANGE]
        return self.engine.do_init(cap)

    def cmd_add(self, tokens):
        """ADD <id> <num> <x> <y>"""
        if not arity_ok(tokens, 5):
            return [ST_BAD_ARG]
        args = decode_args(tokens, ["id", "num", "pos", "pos"])
        if args is None:
            return [ST_RANGE]
        return self.engine.do_add(args[0], args[1], args[2], args[3])

    def cmd_link(self, tokens):
        """LINK <id> <next_id>"""
        if not arity_ok(tokens, 3):
            return [ST_BAD_ARG]
        args = decode_args(tokens, ["id", "id"])
        if args is None:
            return [ST_RANGE]
        return self.engine.do_link(args[0], args[1])

    def cmd_undo(self, tokens):
        """UNDO <n>"""
        if not arity_ok(tokens, 2):
            return [ST_BAD_ARG]
        n = parse_int(tokens[1])
        if not in_bounds(n, "undo"):
            return [ST_RANGE]
        return self.engine.do_undo(n)

    def cmd_filter(self, tokens):
        """FILTER <min_num> <max_num> <min_len>"""
        if not arity_ok(tokens, 4):
            return [ST_BAD_ARG]
        args = decode_args(tokens, ["num", "num", "minlen"])
        if args is None:
            return [ST_RANGE]
        if args[0] > args[1]:
            return [ST_RANGE]
        paths = self.engine.registry.paths
        hits = select_window(paths, args[0], args[1], args[2])
        lines = ["OK FILTER " + str(len(hits))]
        lines.extend(render_rows(hits))
        return lines

    def cmd_rank(self, tokens):
        """RANK <k>"""
        if not arity_ok(tokens, 2):
            return [ST_BAD_ARG]
        k = parse_int(tokens[1])
        if not in_bounds(k, "k"):
            return [ST_RANGE]
        paths = self.engine.registry.paths
        if not paths:
            return [ST_EMPTY]
        top = top_ranked(paths, k)
        lines = ["OK RANK " + str(len(top))]
        lines.extend(render_rows(top))
        return lines

    def cmd_stats(self, tokens):
        """STATS"""
        if not arity_ok(tokens, 1):
            return [ST_BAD_ARG]
        reg = self.engine.registry
        roll = summarize(reg.paths)
        head = "OK STATS tiles={} paths={} links={}".format(len(reg.tiles), roll["paths"], reg.links)
        tail = "mean={} median={} p90={} best={}".format(roll["mean"], roll["median"], roll["p90"], roll["best"])
        return [head, tail]

    def cmd_inspect(self, tokens):
        """INSPECT <id>"""
        if not arity_ok(tokens, 2):
            return [ST_BAD_ARG]
        tid = parse_int(tokens[1])
        if not in_bounds(tid, "id"):
            return [ST_RANGE]
        return self.engine.do_inspect(tid)


def run():
    """Main loop: read stdin lines, print protocol responses."""
    cli = Cli()
    for raw in sys.stdin:
        tokens = split_line(raw)
        if not tokens:
            continue
        lines, stop = cli.handle(tokens)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
