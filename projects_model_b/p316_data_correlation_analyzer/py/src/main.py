"""Command router and stdin -> stdout line-protocol loop."""
import sys

import domain
import journal
import lexer
import metrics
import ops
import registry
import search
from lexer import LexError


def build_engine():
    """Compose the three collaborating services into one routed engine."""
    repo = registry.Repository()
    log = journal.JournalLog()
    return repo, log, ops.OperationEngine(repo, log)


def dispatch(verb, args, repo, engine):
    """Map one decoded verb to output lines; raises LexError on bad input."""
    if verb == "REGISTER":
        kv = lexer.decode_kv(args)
        return engine.register(kv)
    if verb == "UPDATE":
        kv = lexer.decode_kv(args)
        return engine.update(kv)
    if verb == "REMOVE":
        kv = lexer.decode_kv(args)
        return engine.remove(kv)
    if verb == "ROLLBACK":
        kv = lexer.decode_kv(args)
        return engine.rollback(kv)
    if verb == "CORRELATE":
        if len(args) != 2:
            raise LexError("SYNTAX", "correlate")
        left = lexer.parse_var(args[0])
        right = lexer.parse_var(args[1])
        if left == right:
            raise LexError("ARG", "same_var")
        entry = search.correlate(repo, left, right)
        entry["dir"] = ops.summarize(entry["r_bp"])[0]
        return [metrics.format_correlate(entry)]
    if verb == "RANK":
        kv = lexer.decode_kv(args)
        depth = 3
        if "k" in kv:
            depth = lexer.parse_positive(kv["k"], 1, domain.MAX_K, "K_RANGE")
            if len(kv) != 1:
                raise LexError("ARG", "rank")
        elif kv:
            raise LexError("ARG", "rank")
        ranked = search.rank_pairs(repo, depth)
        lines = ["OK RANK pairs={0}".format(len(ranked))]
        for position, entry in enumerate(ranked, start=1):
            lines.append(metrics.format_pair(position, entry))
        return lines
    if verb == "REPORT":
        kv = lexer.decode_kv(args)
        if len(kv) != 1 or "var" not in kv:
            raise LexError("ARG", "report")
        var = lexer.parse_var(kv["var"])
        series = [row.value(var) for row in repo.rows() if row.has(var)]
        if not series:
            raise LexError("NO_VAR", var)
        return [metrics.format_report(var, metrics.describe(series))]
    raise LexError("UNKNOWN", verb)


def run(stream_in, stream_out):
    """Read lines until EXIT/QUIT/EOF, never letting a bad line abort the loop."""
    repo, _journal, engine = build_engine()
    for raw in stream_in:
        tokens = lexer.split_line(raw)
        if not tokens:
            continue
        verb, args = lexer.split_command(tokens)
        if verb in ("EXIT", "QUIT"):
            break
        if len(tokens) > lexer.MAX_TOKENS:
            stream_out.write(metrics.format_error("SYNTAX") + "\n")
            continue
        try:
            lines = dispatch(verb, args, repo, engine)
            stop = False
        except LexError as exc:
            lines = [metrics.format_error(exc.code)]
            stop = False
        for line in lines:
            stream_out.write(line + "\n")
        if stop:
            break
    return 0


def main(argv=None):
    """Process entry point; argv is accepted but unused."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
