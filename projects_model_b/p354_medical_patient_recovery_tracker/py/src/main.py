"""Table-driven command router and the stdin -> stdout engine loop."""

import sys

import domain
import lexer
import metrics
import search
from journal import JournalLog
from ops import OperationEngine
from registry import Registry


def text_field(pairs, key):
    """Fetch a required free-form text field."""
    if key not in pairs:
        raise lexer.LexError("ARG")
    return pairs[key]


def handle_register(engine, pairs):
    lexer.reject_extra(pairs, ("id", "name", "plan", "baseline"))
    pid = text_field(pairs, "id")
    name = text_field(pairs, "name")
    plan = lexer.decode_word(pairs, "plan", domain.PLANS)
    baseline = lexer.decode_int(pairs, "baseline", domain.BASELINE_MIN, domain.BASELINE_MAX)
    return [engine.register(pid, name, plan, baseline)]


def handle_milestone(engine, pairs):
    lexer.reject_extra(pairs, ("id", "kind", "points"))
    pid = text_field(pairs, "id")
    kind = lexer.decode_word(pairs, "kind", domain.KINDS)
    points = lexer.decode_int(pairs, "points", domain.POINTS_MIN, domain.POINTS_MAX)
    return [engine.milestone(pid, kind, points)]


def handle_update(engine, pairs):
    lexer.reject_extra(pairs, ("id", "status"))
    pid = text_field(pairs, "id")
    status = lexer.decode_word(pairs, "status", domain.STATUSES)
    return [engine.update(pid, status)]


def handle_report(engine, pairs):
    lexer.reject_extra(pairs, ("id",))
    return [engine.report(text_field(pairs, "id"))]


def handle_filter(engine, pairs):
    lexer.reject_extra(pairs, ("status", "plan", "min_score", "kind", "sort", "k"))
    status = lexer.decode_word(pairs, "status", domain.STATUSES, None)
    plan = lexer.decode_word(pairs, "plan", domain.PLANS, None)
    kind = lexer.decode_word(pairs, "kind", domain.KINDS, None)
    sort_key = lexer.decode_word(pairs, "sort", search.SORTS, "score")
    min_score = lexer.decode_int(pairs, "min_score", 0, domain.SCORE_CAP, 0)
    limit = lexer.decode_int(pairs, "k", 0, 100, 0)
    selected = search.filter_patients(
        engine.registry, status, plan, min_score, kind, sort_key, limit,
    )
    return metrics.filter_block(selected)


def handle_leaderboard(engine, pairs):
    lexer.reject_extra(pairs, ("k",))
    top_k = lexer.decode_int(pairs, "k", 1, 50)
    if engine.registry.size() == 0:
        raise domain.DomainError("EMPTY")
    return metrics.leaderboard_block(search.leaderboard(engine.registry, top_k))


def handle_rollback(engine, pairs):
    lexer.reject_extra(pairs, ("id", "steps"))
    pid = pairs.get("id")
    steps = lexer.decode_int(pairs, "steps", 1, 99, 1)
    return [engine.rollback(pid, steps)]


ROUTES = {
    "REGISTER": handle_register,
    "MILESTONE": handle_milestone,
    "UPDATE": handle_update,
    "REPORT": handle_report,
    "FILTER": handle_filter,
    "LEADERBOARD": handle_leaderboard,
    "ROLLBACK": handle_rollback,
}


def run(stream_in, stream_out):
    """Consume the protocol loop until EXIT, QUIT or EOF."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for raw in stream_in:
        line = raw.rstrip("\r\n")
        if not line.strip():
            continue
        try:
            tokens = lexer.split_tokens(line)
            command = lexer.decode_command(tokens)
            if command in ("EXIT", "QUIT"):
                return 0
            pairs = lexer.decode_pairs(tokens)
            handler = ROUTES.get(command)
            if handler is None:
                raise lexer.LexError("UNKNOWN_CMD")
            lines = handler(engine, pairs)
        except lexer.LexError as err:
            lines = ["ERR %s" % err.code]
        except domain.DomainError as err:
            lines = ["ERR %s" % err.code]
        except (KeyError, ValueError):
            lines = ["ERR ARG"]
        for item in lines:
            stream_out.write(item + "\n")
    return 0


def main(argv=None):
    del argv
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
