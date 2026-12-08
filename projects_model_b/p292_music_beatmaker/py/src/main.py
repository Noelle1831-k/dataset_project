"""stdin-to-stdout command router for the Music Beatmaker engine."""

import sys

from domain import Config
from journal import JournalLog
from lexer import InputError, as_choice, as_int, as_word, parse_line
from ops import OperationEngine
from registry import Repository
import metrics
import search

FIELDS = {
    "DEFINE": ("id", "sound", "steps", "velocity"),
    "PLACE": ("id", "step", "velocity"),
    "REMOVE": ("id", "step"),
    "CONFIG": ("bpm", "swing", "quantize"),
    "FILTER": ("sound", "min_hits", "max_hits", "order", "top"),
    "ROLLBACK": ("count",),
    "REPORT": ("id", "mode", "metric", "top"),
    "EXIT": (),
    "QUIT": (),
}


def validate_fields(verb, fields):
    """Reject unknown keys before a handler can silently ignore them."""
    allowed = FIELDS[verb]
    for key in fields:
        if key not in allowed:
            raise InputError("BAD_FIELD", "unknown field " + key)


def handle_report(engine, fields):
    """Dispatch the detail, summary and leaderboard report modes."""
    mode = as_choice(fields, "mode", ("summary", "leaderboard"), default="detail")
    if mode == "detail":
        ident = as_word(fields, "id")
        if "mode" in fields or "metric" in fields or "top" in fields:
            raise InputError("BAD_FIELD", "detail report takes id only")
        pattern = engine.repo.get(ident)
        return [metrics.render_inspection(pattern)]
    if "id" in fields:
        raise InputError("BAD_FIELD", "summary/leaderboard report cannot take id")
    if mode == "summary":
        return [metrics.build_summary(engine.repo, engine.config)]
    metric = as_choice(fields, "metric", search.METRICS)
    top = as_int(fields, "top", 1, 100, required=False)
    chosen = search.select_top(engine.repo.all(), metric, 100 if top is None else top, engine.config)
    return metrics.render_leaderboard(chosen, metric, engine.config)


def handle_filter(engine, fields):
    """Run a predicate filter and format each selected pattern."""
    selected = search.filter_patterns(engine.repo, fields, engine.config)
    if not selected:
        return ["NONE"]
    return [search.render_filter_row(item, engine.config) for item in selected]


def run_stream(stream, sink):
    """Process lines until EOF or an explicit exit token."""
    repo = Repository()
    config = Config()
    journal = JournalLog()
    journal.start(repo, config)
    engine = OperationEngine(repo, config, journal)
    for raw in stream:
        try:
            request = parse_line(raw)
            if request is None:
                continue
            validate_fields(request.verb, request.fields)
            if request.verb in ("EXIT", "QUIT"):
                break
            if request.verb == "FILTER":
                lines = handle_filter(engine, request.fields)
            elif request.verb == "REPORT":
                lines = handle_report(engine, request.fields)
            elif request.verb == "CONFIG":
                lines = engine.configure(request.fields)
            else:
                handler = getattr(engine, request.verb.lower())
                lines = handler(request.fields)
            for line in lines:
                sink.write(line + "\n")
        except InputError as error:
            sink.write("ERR " + error.code + "\n")
        except Exception:
            sink.write("ERR INTERNAL\n")
    return 0


def main():
    return run_stream(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
