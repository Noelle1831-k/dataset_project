"""Command router and stdin -> stdout line-protocol loop."""
import sys

import lexer
from domain import ERR_ARGS, ERR_NOENT, ERR_UNKNOWN, ERR_EMPTY
from registry import Registry
from ops import OperationEngine
from journal import JournalLog
import search
import metrics

MAX_K = 10000
MAX_STEPS = 100000


class App:
    """Wires the registry, operation engine, journal and formatters."""

    def __init__(self):
        self.registry = Registry()
        self.engine = OperationEngine(self.registry)
        self.journal = JournalLog()

    def dispatch(self, tokens):
        """Route one token list, returning (lines, stop) or (None, stop)."""
        if not tokens:
            return ([], False)
        try:
            cmd = lexer.canonical_command(tokens[0])
        except lexer.TokenError:
            return (["ERR %s -" % ERR_UNKNOWN], False)
        handler = self.routes().get(cmd)
        if handler is None:
            return (["ERR %s %s" % (ERR_UNKNOWN, cmd)], False)
        try:
            return (self.emit(handler(tokens)), False)
        except lexer.TokenError:
            return (["ERR %s %s" % (ERR_ARGS, cmd)], False)

    def routes(self):
        """Command table mapping verb -> bound handler."""
        if not hasattr(self, "_routes"):
            self._routes = {
                "REGISTER": self.cmd_register,
                "DEPEND": self.cmd_depend,
                "UNDEPEND": self.cmd_undepend,
                "REMOVE": self.cmd_remove,
                "ANALYZE": self.cmd_analyze,
                "IMPACT": self.cmd_impact,
                "INSPECT": self.cmd_inspect,
                "LEADERBOARD": self.cmd_leaderboard,
                "METRICS": self.cmd_metrics,
                "ROLLBACK": self.cmd_rollback,
            }
        return self._routes

    def emit(self, result):
        """Convert a typed result tuple into printable protocol lines."""
        if result is None:
            return []
        if result[0] == "ERR":
            return [metrics.render_err(result)]
        if result[0] == "OK" and len(result) == 2 and isinstance(result[1], list):
            return ["OK " + result[1][0]] + result[1][1:]
        return [metrics.render_ok(result)]

    def mutate(self, label, call):
        """Capture a snapshot, run a mutation, and push only on success."""
        snap = self.journal.capture(self.registry, label)
        result = call()
        if result[0] == "OK":
            self.journal.push(snap)
        return result

    def cmd_register(self, tokens):
        lexer.expect_arity(tokens, 3)
        name = lexer.decode_module(tokens[1])
        loc = lexer.decode_count(tokens[2], 0, 1000000)
        return self.mutate("REGISTER", lambda: self.engine.register(name, loc))

    def cmd_depend(self, tokens):
        lexer.expect_arity(tokens, 3)
        src = lexer.decode_module(tokens[1])
        dst = lexer.decode_module(tokens[2])
        return self.mutate("DEPEND", lambda: self.engine.depend(src, dst))

    def cmd_undepend(self, tokens):
        lexer.expect_arity(tokens, 3)
        src = lexer.decode_module(tokens[1])
        dst = lexer.decode_module(tokens[2])
        return self.mutate("UNDEPEND", lambda: self.engine.undepend(src, dst))

    def cmd_remove(self, tokens):
        lexer.expect_arity(tokens, 2)
        name = lexer.decode_module(tokens[1])
        return self.mutate("REMOVE", lambda: self.engine.remove(name))

    def cmd_analyze(self, tokens):
        lexer.expect_arity(tokens, 1)
        return self.engine.analyze()

    def cmd_impact(self, tokens):
        lexer.expect_arity(tokens, 2)
        return search.impact_lines(self.registry, lexer.decode_module(tokens[1]))

    def cmd_inspect(self, tokens):
        lexer.expect_arity(tokens, 2)
        name = lexer.decode_module(tokens[1])
        node = self.registry.get(name)
        if node is None:
            return ("ERR", ERR_NOENT, "INSPECT", name)
        deps = ",".join(sorted(node.out_edges)) or "-"
        return ("OK", "INSPECT %s loc=%d out=%d in=%d deps=%s" % (
            name, node.loc, len(node.out_edges), len(node.in_edges), deps))

    def cmd_leaderboard(self, tokens):
        lexer.expect_range_arity(tokens, 1, 2)
        k = lexer.decode_optional_count(tokens, 1, 5, 1, MAX_K)
        return search.leaderboard_lines(self.registry, k)

    def cmd_metrics(self, tokens):
        lexer.expect_arity(tokens, 1)
        return metrics.metrics_lines(self.registry)

    def cmd_rollback(self, tokens):
        lexer.expect_range_arity(tokens, 1, 2)
        steps = lexer.decode_optional_count(tokens, 1, 1, 1, MAX_STEPS)
        if self.journal.depth() == 0:
            return ("ERR", ERR_EMPTY, "ROLLBACK")
        done = self.journal.rollback(self.registry, steps)
        return ("OK", "ROLLBACK %d %d %d" % (
            done, self.registry.node_count(), self.registry.edge_count()))


def main():
    """Read stdin lines, route commands, print deterministic output."""
    app = App()
    out = []
    for raw in sys.stdin:
        tokens = lexer.split_line(raw)
        if not tokens:
            continue
        if tokens[0].upper() in ("EXIT", "QUIT"):
            break
        lines, stop = app.dispatch(tokens)
        for line in lines:
            out.append(line)
        if stop:
            break
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
