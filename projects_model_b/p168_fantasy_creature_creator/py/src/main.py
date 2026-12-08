"""Command table, argument validation and the stdin -> stdout CLI loop."""

import sys

import domain
import lexer
import metrics
import ops
import search
from journal import JournalLog
from registry import Registry

FILTER_KEYS = ("id", "species", "min_score", "max_score", "sort", "order", "limit")
LEADERBOARD_KEYS = ("k",)
STATS_KEYS = ("species",)
SCORE_CEILING = 1000000000
MAX_LINE = 4096


def emit(line):
    """Write one protocol line to stdout."""
    sys.stdout.write(line + "\n")


def handle_filter(engine, fields):
    """Validate FILTER arguments and render the selected population."""
    lexer.require_keys(fields, FILTER_KEYS)
    cid = lexer.text_field(fields, "id", required=False)
    species = lexer.text_field(fields, "species", required=False)
    minimum = lexer.bounded_int(fields, "min_score", 0, SCORE_CEILING, False)
    maximum = lexer.bounded_int(fields, "max_score", 0, SCORE_CEILING, False)
    sort_key = lexer.text_field(fields, "sort", False) or "score"
    order = lexer.text_field(fields, "order", False) or "desc"
    limit = lexer.bounded_int(fields, "limit", 0, 100, False)
    if limit is None:
        limit = 0
    if cid is not None and not lexer.token_ok(cid):
        raise lexer.LexError("ARG")
    if species is not None and not domain.species_known(species):
        raise lexer.LexError("ARG")
    if sort_key not in search.SORT_KEYS or order not in search.ORDERS:
        raise lexer.LexError("ARG")
    rows = search.select(engine.registry.all(), species, cid, minimum, maximum,
                         sort_key, order == "desc", limit)
    return search.format_filter(rows)


def handle_leaderboard(engine, fields):
    """Validate the K argument and render the ranking."""
    lexer.require_keys(fields, LEADERBOARD_KEYS)
    k = lexer.bounded_int(fields, "k", 1, 50)
    return search.format_leaderboard(search.leaderboard(engine.registry.all(), k))


def handle_stats(engine, fields):
    """Validate the optional species scope and render integer statistics."""
    lexer.require_keys(fields, STATS_KEYS)
    species = lexer.text_field(fields, "species", required=False)
    if species is not None and not domain.species_known(species):
        raise lexer.LexError("ARG")
    population = engine.registry.all()
    if species is not None:
        population = [c for c in population if c.species == species]
    calculator = metrics.MetricsCalculator(domain.score)
    stats = calculator.compute(population)
    return [metrics.format_stats(stats, metrics.species_counts(population))]


def build_table(engine):
    """Map every protocol verb onto its validated handler."""
    return {
        "CREATE": engine.create,
        "EVOLVE": engine.evolve,
        "REMOVE": engine.remove,
        "ROLLBACK": engine.rollback,
        "FILTER": lambda fields: handle_filter(engine, fields),
        "LEADERBOARD": lambda fields: handle_leaderboard(engine, fields),
        "STATS": lambda fields: handle_stats(engine, fields),
    }


def run(stream):
    """Read protocol lines until EOF or an explicit exit verb."""
    engine = ops.OperationEngine(Registry(), JournalLog())
    table = build_table(engine)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        if len(line) > MAX_LINE:
            emit("ERR SYNTAX")
            continue
        try:
            verb, fields = lexer.parse_line(line)
        except lexer.LexError as error:
            emit("ERR " + error.code)
            continue
        if verb in ("EXIT", "QUIT"):
            return 0
        handler = table.get(verb)
        if handler is None:
            emit("ERR SYNTAX")
            continue
        try:
            for output in handler(fields):
                emit(output)
        except lexer.LexError as error:
            emit("ERR " + error.code)
        except Exception:
            emit("ERR ARG")
    return 0


def main():
    """Entry point wiring stdin to the protocol loop."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
